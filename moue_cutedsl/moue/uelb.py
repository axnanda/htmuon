"""Universal Expert Load Balance (MoUE, arXiv:2603.04971, Sec. 4.3 / App. D).

Eq. 6, with the Switch-style ``n * sum(f * P)`` scale per layer::

    L = a_loc * sum_l  n_l * sum_{i local}      f_i^l P_i^l
      + a_u   * sum_l  n_l * sum_{j universal}  f_j^l P_j^l / c_j

``c_j`` is the number of layers expert ``j`` is reachable from, so a Universal
Expert is penalised for being over-preferred where it is available, not for
being reachable from many layers. The result is averaged over layers so the
coefficient does not need retuning when depth changes.

The paper estimates ``f`` and ``P`` per connectivity group by concatenating
the layers of a group; this implementation evaluates Eq. 6 layer by layer.
"""

import math
from typing import List, Sequence

import torch

from .router import RouteResult
from .topology import MoUETopology


def uelb_loss(
    routes: Sequence[RouteResult],
    topology: MoUETopology,
    alpha_loc: float = 1.0,
    alpha_u: float = 0.5,
    connectivity_normalization: bool = True,
) -> torch.Tensor:
    """UELB auxiliary loss for one forward pass (one ``RouteResult`` per layer)."""
    n_loc = topology.local_per_layer
    exposure = topology.exposure().to(routes[0].probs_mean)
    total = routes[0].probs_mean.new_zeros(())
    for layer, r in enumerate(routes):
        n = r.probs_mean.numel()
        fp = r.load_frac.detach() * r.probs_mean
        loss = alpha_loc * fp[:n_loc].sum()
        if n > n_loc:
            uni = fp[n_loc:]
            if connectivity_normalization:
                ids = topology.allow_list(layer)[n_loc:].to(exposure.device)
                uni = uni / exposure[ids]
            loss = loss + alpha_u * uni.sum()
        total = total + n * loss
    return total / len(routes)


def standard_load_balance_loss(routes: Sequence[RouteResult]) -> torch.Tensor:
    """Eq. 2 per layer (the 'w/o UELB' ablation), averaged over layers."""
    total = routes[0].probs_mean.new_zeros(())
    for r in routes:
        total = total + r.probs_mean.numel() * (r.load_frac.detach() * r.probs_mean).sum()
    return total / len(routes)


def universal_logit_bias(
    progress: float,
    warmup_bias: float = 0.75,
    warmup_frac: float = 0.05,
    suppression: float = 0.0,
    suppression_frac: float = 0.0,
) -> float:
    """Additive bias for the universal logits at training ``progress`` in [0, 1].

    * UELB warmup: ``+warmup_bias`` annealed linearly to 0 over the first
      ``warmup_frac`` of training, to encourage early use of the shared pool
      (paper: b0 = 0.75, r = 5%).
    * Warm-start logit suppression (Eq. 9): ``-suppression`` annealed linearly
      to 0 over ``suppression_frac``; use a large value (e.g. 1e4) when
      converting an existing MoE checkpoint.
    """
    bias = 0.0
    if warmup_frac > 0 and progress < warmup_frac:
        bias += warmup_bias * (1.0 - progress / warmup_frac)
    if suppression_frac > 0 and progress < suppression_frac:
        bias -= suppression * (1.0 - progress / suppression_frac)
    return bias


def max_mean_ratio(routes: Sequence[RouteResult]) -> List[float]:
    """Routing skew per layer: max expert load over mean expert load."""
    return [float(r.load_frac.max() * r.load_frac.numel()) for r in routes]


def log_path_count(topology: MoUETopology, top_k: int) -> float:
    """Natural log of the number of depth-L expert paths, ``prod_l C(n_l, k)``."""
    n = topology.reachable_per_layer
    return topology.num_layers * math.log(math.comb(n, top_k))
