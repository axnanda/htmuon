"""Staggered Rotational Topology (MoUE, arXiv:2603.04971, Sec. 4.2 / App. C).

Global expert ids are laid out as one contiguous block of layer-local experts
per layer, followed by the Universal Expert (UE) pool::

    [ layer 0 locals | layer 1 locals | ... | layer L-1 locals | UE_0 ... UE_{Nu-1} ]

Layer ``l`` (0-indexed) belongs to connectivity group ``g = l // G``. Every
layer of a group reaches the same window of ``W`` UEs on the ring, and the
window start advances by ``stride`` per group (Eq. 5)::

    C(UE_j, l) = 1  iff  j in { g*s, ..., g*s + W - 1 }  (mod Nu)
"""

from dataclasses import dataclass
from typing import List

import torch

SCHEMES = ("staggered", "fixed_window", "all_to_all", "local_only")


@dataclass(frozen=True)
class MoUETopology:
    num_layers: int
    local_per_layer: int  # layer-private experts per layer
    num_universal: int  # Nu, size of the shared pool
    window: int  # W, UEs reachable from one layer
    group_size: int = 5  # G, layers sharing one UE window (paper: 5)
    stride: int = 1  # s, ring shift between adjacent groups
    scheme: str = "staggered"

    def __post_init__(self):
        if self.scheme not in SCHEMES:
            raise ValueError(f"scheme must be one of {SCHEMES}")
        if self.num_layers < 1 or self.local_per_layer < 0 or self.group_size < 1:
            raise ValueError("invalid topology sizes")
        if self.scheme != "local_only" and not 0 < self.window <= self.num_universal:
            raise ValueError("need 0 < window <= num_universal")
        if self.reachable_per_layer < 1:
            raise ValueError("every layer needs at least one reachable expert")

    # ---- sizes -----------------------------------------------------------
    @property
    def universal_offset(self) -> int:
        return self.num_layers * self.local_per_layer

    @property
    def num_experts(self) -> int:
        """Physical experts in the pool (what total parameters are paid for)."""
        return self.universal_offset + self.num_universal

    @property
    def universal_per_layer(self) -> int:
        if self.scheme == "local_only":
            return 0
        if self.scheme == "all_to_all":
            return self.num_universal
        return self.window

    @property
    def reachable_per_layer(self) -> int:
        return self.local_per_layer + self.universal_per_layer

    @property
    def num_groups(self) -> int:
        return (self.num_layers + self.group_size - 1) // self.group_size

    # ---- connectivity ----------------------------------------------------
    def group_of(self, layer: int) -> int:
        return layer // self.group_size

    def universal_window(self, layer: int) -> torch.Tensor:
        """Ring positions (0..Nu-1) of the UEs reachable from ``layer``."""
        n = self.universal_per_layer
        if self.scheme == "staggered":
            start = self.group_of(layer) * self.stride
        else:
            start = 0
        return (start + torch.arange(n)) % max(self.num_universal, 1)

    def allow_list(self, layer: int) -> torch.Tensor:
        """Global expert ids reachable from ``layer``: locals first, then UEs."""
        local = layer * self.local_per_layer + torch.arange(self.local_per_layer)
        return torch.cat([local, self.universal_offset + self.universal_window(layer)])

    def allow_lists(self) -> List[torch.Tensor]:
        return [self.allow_list(l) for l in range(self.num_layers)]

    def connectivity(self) -> torch.Tensor:
        """Boolean ``(num_layers, num_experts)`` matrix ``C``."""
        c = torch.zeros(self.num_layers, self.num_experts, dtype=torch.bool)
        for l in range(self.num_layers):
            c[l, self.allow_list(l)] = True
        return c

    def exposure(self) -> torch.Tensor:
        """``c_j``: number of layers each global expert is reachable from."""
        return self.connectivity().sum(0)

    def virtual_experts(self) -> int:
        """Sum of per-layer reachable experts (the 'virtual width' budget)."""
        return self.num_layers * self.reachable_per_layer
