"""Turn a routing decision into the work list the expert kernels consume."""

from dataclasses import dataclass

import torch

TILE_M = 128  # rows per GEMM thread block; must match kernels/pooled_grouped_gemm.py


@dataclass
class DispatchPlan:
    """Routed slots sorted by global expert id.

    A *slot* is one (token, chosen expert) pair; there are ``R = T * k``.
    """

    num_tokens: int
    top_k: int
    order: torch.Tensor  # (R,)   int64  sorted row -> original slot (t * k + i)
    tok_of_row: torch.Tensor  # (R,)   int64  sorted row -> token
    slot_of: torch.Tensor  # (T, k) int32  token's i-th expert -> sorted row
    experts: torch.Tensor  # (A,)   int64  global ids of experts with >= 1 row
    starts: torch.Tensor  # (A,)   int64  first sorted row of each active expert
    counts: torch.Tensor  # (A,)   int64  rows of each active expert
    tiles: torch.Tensor  # (Nt, 4) int32 [expert, row_begin, row_end, 0]

    @property
    def num_rows(self) -> int:
        return self.order.numel()

    def segments(self):
        """``(expert, start, count)`` python ints for every active expert."""
        return zip(self.experts.tolist(), self.starts.tolist(), self.counts.tolist())


@torch.no_grad()
def build_plan(expert_ids: torch.Tensor, tile_m: int = TILE_M) -> DispatchPlan:
    """Build the dispatch plan for ``expert_ids`` of shape ``(T, k)`` (global ids)."""
    num_tokens, top_k = expert_ids.shape
    flat = expert_ids.reshape(-1)
    sorted_ids, order = torch.sort(flat, stable=True)
    tok_of_row = torch.div(order, top_k, rounding_mode="floor")

    rows = torch.arange(flat.numel(), device=flat.device)
    slot_of = torch.empty_like(order)
    slot_of[order] = rows
    slot_of = slot_of.view(num_tokens, top_k).to(torch.int32)

    experts, counts = torch.unique_consecutive(sorted_ids, return_counts=True)
    starts = torch.cumsum(counts, 0) - counts

    # Split every expert's row range into tiles of at most ``tile_m`` rows.
    tiles_per = torch.div(counts + tile_m - 1, tile_m, rounding_mode="floor")
    first_tile = torch.cumsum(tiles_per, 0) - tiles_per
    seg = torch.repeat_interleave(torch.arange(experts.numel(), device=flat.device), tiles_per)
    within = torch.arange(seg.numel(), device=flat.device) - first_tile[seg]
    begin = starts[seg] + within * tile_m
    end = torch.minimum(begin + tile_m, starts[seg] + counts[seg])
    tiles = torch.stack([experts[seg], begin, end, torch.zeros_like(begin)], dim=1)

    return DispatchPlan(
        num_tokens=num_tokens,
        top_k=top_k,
        order=order,
        tok_of_row=tok_of_row,
        slot_of=slot_of,
        experts=experts,
        starts=starts,
        counts=counts,
        tiles=tiles.to(torch.int32).contiguous(),
    )
