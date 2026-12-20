"""Universal Router (MoUE, arXiv:2603.04971, Sec. 4.4 / App. E).

Routing logits are the sum of a semantic pathway and a contextual pathway
(Eq. 7)::

    z = h Wg + bg  +  beta * <U_j, h Wk>

``U`` is a fast-weight state shared by all layers of a connectivity group. It
is not trained by backprop; after each routing decision it takes one online
step towards predicting that decision from the token keys (Eq. 8)::

    p_hat = softmax(K U^T),   U <- U - eta * (p_hat - p*)^T K / N_tok

Interpretation choices where the paper leaves room:

* layers of a group share their UE window but each has private local experts,
  so the shared state ``U`` has one row per UE of the window and the
  contextual pathway biases the universal experts only;
* the target ``p*`` is the router's own (detached) probability over the UE
  window, renormalised;
* ``U`` is updated in training mode only, so evaluation does not depend on
  batch composition (set ``update_in_eval=True`` to change that).
"""

from dataclasses import dataclass
from typing import Optional

import torch
import torch.nn as nn
import torch.nn.functional as F


class FastWeightState(nn.Module):
    """The fast-weight matrix ``U`` of one connectivity group."""

    def __init__(self, num_universal_slots: int, key_dim: int):
        super().__init__()
        self.register_buffer("u", torch.zeros(num_universal_slots, key_dim))

    @torch.no_grad()
    def update(self, keys: torch.Tensor, target: torch.Tensor, lr: float):
        keys = keys.to(self.u.dtype)
        delta = F.softmax(keys @ self.u.t(), dim=-1) - target.to(self.u.dtype)
        # Out-of-place on purpose: the old ``u`` may still be needed by autograd.
        self.u = self.u - lr * (delta.t() @ keys) / max(keys.shape[0], 1)


@dataclass
class RouteResult:
    expert_ids: torch.Tensor  # (T, k) int64 global expert ids
    gates: torch.Tensor  # (T, k) float32, sums to 1 over k (Eq. 1)
    probs_mean: torch.Tensor  # (n,)  mean routing probability per reachable expert
    load_frac: torch.Tensor  # (n,)  share of routed slots per reachable expert


class UniversalRouter(nn.Module):
    """Router of one layer over that layer's allow-list."""

    def __init__(
        self,
        hidden_size: int,
        allow_list: torch.Tensor,
        num_local: int,
        top_k: int,
        state: Optional[FastWeightState] = None,
        key_dim: int = 64,
        beta: float = 0.1,
        fast_lr: float = 0.1,
        update_in_eval: bool = False,
    ):
        super().__init__()
        n = allow_list.numel()
        if top_k > n:
            raise ValueError("top_k exceeds the number of reachable experts")
        self.num_local = num_local
        self.num_universal = n - num_local
        self.top_k = top_k
        self.beta = beta
        self.fast_lr = fast_lr
        self.update_in_eval = update_in_eval
        self.register_buffer("allow_list", allow_list.clone())
        # Additive bias on the universal logits. Driven by a schedule: positive
        # for the UELB exploration warmup, large negative for the warm-start
        # logit suppression (Eq. 9). See moue.uelb.universal_logit_bias.
        self.register_buffer("universal_bias", torch.zeros(()))
        self.gate = nn.Linear(hidden_size, n)
        nn.init.normal_(self.gate.weight, std=0.02)
        nn.init.zeros_(self.gate.bias)
        self.contextual = state is not None and self.num_universal > 0 and beta != 0.0
        if self.contextual:
            self.key = nn.Linear(hidden_size, key_dim, bias=False)
            nn.init.normal_(self.key.weight, std=0.02)
        # Shared between the layers of a group; held in a list so that it is
        # registered once (by the owner), not once per router.
        self._state = [state]

    @property
    def state(self) -> Optional[FastWeightState]:
        return self._state[0]

    def forward(self, h: torch.Tensor) -> RouteResult:
        """Route tokens ``h`` of shape ``(T, hidden)``."""
        h = h.to(self.gate.weight.dtype)  # routing always runs in full precision
        logits = self.gate(h)
        keys = None
        if self.num_universal > 0:
            uni = logits[:, self.num_local :] + self.universal_bias
            if self.contextual:
                keys = self.key(h)
                uni = uni + self.beta * (keys @ self.state.u.t())
            logits = torch.cat([logits[:, : self.num_local], uni], dim=-1)

        probs = F.softmax(logits, dim=-1)
        top_p, top_i = torch.topk(probs, self.top_k, dim=-1)
        gates = top_p / top_p.sum(-1, keepdim=True)

        if self.contextual and (self.training or self.update_in_eval):
            target = probs[:, self.num_local :].detach()
            target = target / target.sum(-1, keepdim=True).clamp_min(1e-9)
            self.state.update(keys.detach(), target, self.fast_lr)

        load = torch.zeros_like(probs[0])
        load.scatter_add_(0, top_i.reshape(-1), torch.ones_like(top_p).reshape(-1))
        return RouteResult(
            expert_ids=self.allow_list[top_i],
            gates=gates,
            probs_mean=probs.mean(0),
            load_frac=load / top_i.numel(),
        )
