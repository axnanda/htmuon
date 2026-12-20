"""MoUE feed-forward stack and a small decoder-only LM built on it."""

from dataclasses import dataclass
from typing import List, Optional, Tuple

import torch
import torch.nn as nn
import torch.nn.functional as F

from .dispatch import build_plan
from .pool import ExpertPool, expert_ffn_cute, expert_ffn_reference
from .router import FastWeightState, RouteResult, UniversalRouter
from .topology import MoUETopology
from .uelb import universal_logit_bias


@dataclass
class MoUEConfig:
    hidden_size: int = 768
    num_layers: int = 18
    expert_hidden: int = 192  # FFN hidden size per expert
    top_k: int = 2
    local_per_layer: int = 4  # layer-private experts
    num_universal: int = 16  # Nu
    window: int = 8  # W
    group_size: int = 5  # G
    stride: int = 1  # s
    scheme: str = "staggered"
    key_dim: int = 64
    router_beta: float = 0.1
    fast_lr: float = 0.1
    backend: str = "auto"  # "auto" | "cute" | "torch"
    compute_dtype: str = "bfloat16"  # kernel precision: "bfloat16" | "float16"
    # LM wrapper only
    vocab_size: int = 32000
    num_heads: int = 12
    max_seq_len: int = 4096

    def topology(self) -> MoUETopology:
        return MoUETopology(
            num_layers=self.num_layers,
            local_per_layer=self.local_per_layer,
            num_universal=self.num_universal,
            window=self.window,
            group_size=self.group_size,
            stride=self.stride,
            scheme=self.scheme,
        )


class MoUEExperts(nn.Module):
    """All MoE sublayers of a model: one expert pool, one router per layer."""

    def __init__(self, cfg: MoUEConfig):
        super().__init__()
        self.cfg = cfg
        self.topology = topo = cfg.topology()
        self.pool = ExpertPool(topo.num_experts, cfg.hidden_size, cfg.expert_hidden)
        n_uni = topo.universal_per_layer
        stateful = n_uni > 0 and cfg.router_beta != 0.0
        self.states = nn.ModuleList(
            [FastWeightState(n_uni, cfg.key_dim) for _ in range(topo.num_groups if stateful else 0)]
        )
        self.routers = nn.ModuleList(
            [
                UniversalRouter(
                    cfg.hidden_size,
                    topo.allow_list(l),
                    topo.local_per_layer,
                    cfg.top_k,
                    state=self.states[topo.group_of(l)] if stateful else None,
                    key_dim=cfg.key_dim,
                    beta=cfg.router_beta,
                    fast_lr=cfg.fast_lr,
                )
                for l in range(topo.num_layers)
            ]
        )

    # ---- scheduling ------------------------------------------------------
    def set_progress(self, progress: float, **schedule):
        """Set the universal-logit bias for training ``progress`` in [0, 1]."""
        bias = universal_logit_bias(progress, **schedule)
        for r in self.routers:
            r.universal_bias.fill_(bias)

    # ---- forward ---------------------------------------------------------
    def backend_for(self, h: torch.Tensor) -> str:
        want = self.cfg.backend
        if want == "torch":
            return "torch"
        from .kernels import runtime

        ok = h.is_cuda and self.pool.supports_cute() and runtime.available()
        if want == "cute" and not ok:
            raise RuntimeError(
                "backend='cute' needs a CUDA tensor, nvidia-cutlass-dsl + apache-tvm-ffi, "
                "and hidden_size / expert_hidden divisible by 8"
            )
        return "cute" if ok else "torch"

    def begin(self, h: torch.Tensor):
        """Per-forward context. Casts the pool once for all layers."""
        backend = self.backend_for(h)
        if backend == "cute":
            return backend, self.pool.cast(getattr(torch, self.cfg.compute_dtype))
        return backend, (self.pool.w_in, self.pool.w_out)

    def layer(self, index: int, h: torch.Tensor, ctx) -> Tuple[torch.Tensor, RouteResult]:
        """MoE sublayer ``index`` applied to ``h`` of shape ``(..., hidden)``."""
        backend, (w_in, w_out) = ctx
        x = h.reshape(-1, h.shape[-1])
        route = self.routers[index](x)
        plan = build_plan(route.expert_ids)
        if backend == "cute":
            pool = self.pool if torch.is_grad_enabled() else None
            y = expert_ffn_cute(x, w_in, w_out, plan, route.gates, pool)
        else:
            y = expert_ffn_reference(x, w_in, w_out, plan, route.gates)
        return y.reshape(h.shape), route


class _Block(nn.Module):
    def __init__(self, cfg: MoUEConfig):
        super().__init__()
        self.num_heads = cfg.num_heads
        self.norm1 = nn.RMSNorm(cfg.hidden_size)
        self.norm2 = nn.RMSNorm(cfg.hidden_size)
        self.qkv = nn.Linear(cfg.hidden_size, 3 * cfg.hidden_size, bias=False)
        self.proj = nn.Linear(cfg.hidden_size, cfg.hidden_size, bias=False)

    def attend(self, h: torch.Tensor) -> torch.Tensor:
        b, t, d = h.shape
        q, k, v = self.qkv(self.norm1(h)).view(b, t, 3, self.num_heads, -1).unbind(2)
        a = F.scaled_dot_product_attention(
            q.transpose(1, 2), k.transpose(1, 2), v.transpose(1, 2), is_causal=True
        )
        return self.proj(a.transpose(1, 2).reshape(b, t, d))


class MoUETransformer(nn.Module):
    """Minimal causal LM whose FFNs are MoUE layers. Returns logits and routes."""

    def __init__(self, cfg: MoUEConfig):
        super().__init__()
        self.cfg = cfg
        self.embed = nn.Embedding(cfg.vocab_size, cfg.hidden_size)
        self.pos = nn.Embedding(cfg.max_seq_len, cfg.hidden_size)
        self.blocks = nn.ModuleList([_Block(cfg) for _ in range(cfg.num_layers)])
        self.experts = MoUEExperts(cfg)
        self.norm = nn.RMSNorm(cfg.hidden_size)
        self.head = nn.Linear(cfg.hidden_size, cfg.vocab_size, bias=False)
        self.head.weight = self.embed.weight

    def forward(self, tokens: torch.Tensor) -> Tuple[torch.Tensor, List[RouteResult]]:
        h = self.embed(tokens) + self.pos(torch.arange(tokens.shape[1], device=tokens.device))
        ctx = self.experts.begin(h)
        routes = []
        for i, block in enumerate(self.blocks):
            h = h + block.attend(h)
            y, route = self.experts.layer(i, block.norm2(h), ctx)
            h = h + y
            routes.append(route)
        return self.head(self.norm(h)), routes
