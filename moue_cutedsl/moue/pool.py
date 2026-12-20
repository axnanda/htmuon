"""The expert pool: every expert of the model in two tensors.

Layer-local experts and Universal Experts share one pool and are addressed by
global expert id (see :mod:`moue.topology`). Each expert is a bias-free SwiGLU
FFN (Qwen-3 style)::

    E(x) = W_out ( silu(W_gate x) * (W_up x) )

``w_in[e]`` stacks ``W_gate`` on top of ``W_up`` so the two input projections
are a single GEMM.

Two interchangeable forward paths:

* :func:`expert_ffn_reference` -- plain PyTorch, runs anywhere, ordinary autograd;
* :func:`expert_ffn_cute` -- the CuTe DSL kernels (NVIDIA GPU, fp16 / bf16).
"""

import math
from typing import Optional

import torch
import torch.nn as nn
import torch.nn.functional as F

from .dispatch import DispatchPlan


class ExpertPool(nn.Module):
    def __init__(self, num_experts: int, hidden_size: int, expert_hidden: int):
        super().__init__()
        self.num_experts = num_experts
        self.hidden_size = hidden_size
        self.expert_hidden = expert_hidden
        self.w_in = nn.Parameter(torch.empty(num_experts, 2 * expert_hidden, hidden_size))
        self.w_out = nn.Parameter(torch.empty(num_experts, hidden_size, expert_hidden))
        nn.init.normal_(self.w_in, std=0.02)
        nn.init.normal_(self.w_out, std=0.02 / math.sqrt(2))

    def supports_cute(self) -> bool:
        return self.hidden_size % 8 == 0 and self.expert_hidden % 8 == 0

    @torch.no_grad()
    def cast(self, dtype: torch.dtype):
        """Half-precision copy of the pool for the kernels.

        Call once per forward pass and hand the result to every layer: a
        Universal Expert reused by many layers is cast once, not once per use.
        """
        return self.w_in.to(dtype).contiguous(), self.w_out.to(dtype).contiguous()


def expert_ffn_reference(
    x: torch.Tensor,
    w_in: torch.Tensor,
    w_out: torch.Tensor,
    plan: DispatchPlan,
    gates: torch.Tensor,
) -> torch.Tensor:
    """``y[t] = sum_i gates[t, i] * E_{expert_ids[t, i]}(x[t])`` in plain PyTorch."""
    hidden = w_out.shape[2]
    xs = x.index_select(0, plan.tok_of_row)
    g = gates.reshape(-1)[plan.order].to(x.dtype)
    outs = []
    for e, s, c in plan.segments():
        gu = xs[s : s + c] @ w_in[e].to(x.dtype).t()
        hid = F.silu(gu[:, :hidden]) * gu[:, hidden:] * g[s : s + c, None]
        outs.append(hid @ w_out[e].to(x.dtype).t())
    out = torch.cat(outs, dim=0)
    return out[plan.slot_of.long()].sum(1)


# ---------------------------------------------------------------------------
# CuTe DSL path
# ---------------------------------------------------------------------------


def _accumulate_weight_grad(param: nn.Parameter, plan: DispatchPlan, dc, a):
    """``param.grad[e] += dC_e^T @ A_e`` for the experts this layer used.

    Written straight into ``param.grad`` (fp32) instead of being returned to
    autograd: a dense gradient the size of the whole pool per layer would
    cost one pool-sized allocation for every layer of every step.
    """
    if param.grad is None:
        param.grad = torch.zeros_like(param)
    grad = param.grad
    for e, s, c in plan.segments():
        grad[e].addmm_(dc[s : s + c].t().to(grad.dtype), a[s : s + c].to(grad.dtype))


class _PooledGemm(torch.autograd.Function):
    """``C = A @ pool[expert]^T`` per tile.

    ``anchor`` is the trainable parameter behind ``pool`` (or ``None``). It is
    only an autograd input so that ``backward`` runs even when ``a`` itself
    does not require grad; its gradient is written by hand, see above.
    """

    @staticmethod
    def forward(ctx, a, pool, anchor, holder, plan):
        from .kernels import runtime

        ctx.save_for_backward(a, pool)
        ctx.holder, ctx.plan = holder, plan
        return runtime.grouped_gemm(a, pool, plan.tiles)

    @staticmethod
    def backward(ctx, dc):
        from .kernels import runtime

        a, pool = ctx.saved_tensors
        dc = dc.contiguous()
        param = ctx.holder[0]
        if param is not None and param.requires_grad:
            _accumulate_weight_grad(param, ctx.plan, dc, a)
        da = None
        if ctx.needs_input_grad[0]:
            da = runtime.grouped_gemm(dc, pool, ctx.plan.tiles, transpose_b=True)
        return da, None, None, None, None


class _SwigluScale(torch.autograd.Function):
    @staticmethod
    def forward(ctx, gu, scale):
        from .kernels import runtime

        ctx.save_for_backward(gu, scale)
        return runtime.swiglu_scale(gu, scale)

    @staticmethod
    def backward(ctx, dout):
        gu, scale = ctx.saved_tensors
        hidden = gu.shape[1] // 2
        wide = torch.float64 if gu.dtype == torch.float64 else torch.float32
        gate, up = gu[:, :hidden].to(wide), gu[:, hidden:].to(wide)
        dout = dout.to(wide)
        sig = torch.sigmoid(gate)
        act = gate * sig
        ds = dout * scale.to(wide)[:, None]
        dgate = ds * up * (sig * (1.0 + gate * (1.0 - sig)))
        dup = ds * act
        dscale = (dout * act * up).sum(1).to(scale.dtype)
        return torch.cat([dgate, dup], dim=1).to(gu.dtype), dscale


class _CombineTopK(torch.autograd.Function):
    @staticmethod
    def forward(ctx, out, plan):
        from .kernels import runtime

        ctx.plan = plan
        return runtime.combine_topk(out, plan.slot_of)

    @staticmethod
    def backward(ctx, dy):
        return dy.index_select(0, ctx.plan.tok_of_row), None


def expert_ffn_cute(
    x: torch.Tensor,
    w_in: torch.Tensor,
    w_out: torch.Tensor,
    plan: DispatchPlan,
    gates: torch.Tensor,
    pool: Optional[ExpertPool] = None,
) -> torch.Tensor:
    """Same result as :func:`expert_ffn_reference`, computed by the CuTe DSL kernels.

    ``w_in`` / ``w_out`` are the half-precision copies from :meth:`ExpertPool.cast`.
    Pass ``pool`` to train: weight gradients are then accumulated directly into
    ``pool.w_in.grad`` / ``pool.w_out.grad`` during ``backward()`` (they are not
    visible to ``torch.autograd.grad``).
    """
    dtype = w_in.dtype
    xs = x.to(dtype).index_select(0, plan.tok_of_row)
    g = gates.reshape(-1)[plan.order]
    p_in = pool.w_in if pool is not None else None
    p_out = pool.w_out if pool is not None else None
    gu = _PooledGemm.apply(xs, w_in, p_in, [p_in], plan)
    hid = _SwigluScale.apply(gu, g)
    out = _PooledGemm.apply(hid, w_out, p_out, [p_out], plan)
    return _CombineTopK.apply(out, plan).to(x.dtype)
