# fleet/cost: follow-up on "g4 freezes in excess positional disorder"

## Bottom line
Nothing beyond the sol_loo cost-weight schedule helps, so **integrate `sol_loo.cpp`** (+0.163% ± 0.046 on gated
loose files; see `fleet/loo/RESULT.md`).

`sol_cost.cpp` = sol_loo + two default-off knobs:
- `PULA`/`PULS`/`PULE`: a late cost-weight pulse;
- `SMITHSTART`: a cost-first start.

With defaults it is byte-identical to sol_loo at fixed MAXIT (p10_s1, p15_s2, p03_s1, p24_s1). It is 60,256 bytes and
compiles with MinGW g++ 13.

All comparisons below are concurrent pairs (`pair.sh`, A and B on the same file at the same time), on fresh solver seeds.
Large-N loose = p02 p06 p10 p14 p15 p23 with instance seeds 1-3.

## (1) Where the cost excess sits (`tools/invscale.py`)
The excess over the Smith minimum equals the sum, over inverted pairs, of O_i·pin_j − O_j·pin_i. Shares of the excess
by position distance of the inverted pair:

| solution | excess/B | d≤8 | 9-16 | 17-32 | 33-64 | 65-128 | 129-256 |
|---|---|---|---|---|---|---|---|
| p02 4.6 s | 0.0332 | 0.0068 | 0.0056 | 0.0082 | 0.0086 | 0.0037 | 0.0003 |
| p02 60 s | 0.0301 | 0.0062 | 0.0055 | 0.0073 | 0.0073 | 0.0035 | 0.0003 |
| p15 4.6 s | 0.0391 | 0.0071 | 0.0059 | 0.0093 | 0.0105 | 0.0057 | 0.0006 |
| p15 60 s | 0.0366 | 0.0067 | 0.0058 | 0.0089 | 0.0095 | 0.0052 | 0.0005 |
| p06 4.6 s | 0.0977 | 0.0097 | 0.0088 | 0.0156 | 0.0230 | 0.0246 | 0.0142 |
| p06 60 s | 0.0924 | 0.0097 | 0.0087 | 0.0149 | 0.0220 | 0.0229 | 0.0127 |

- About 60-65% of the excess is in inversions 16-128 positions apart. The 60 s runs remove excess at the same mid and
  long range.
- Pairs at most 8 positions apart (inside chains) carry only 10-20%, and that share barely changes between 4.6 s and
  60 s.

## (2) Is it whole chains being misplaced? No
**Upper bound on what any chain-level reordering can recover** (`tools/chainbound.py`):
- Cut the k weakest solution edges and put the resulting chains in block-Smith order (ΣO/Σpin), ignoring junction
  edges and all constraints.
- Chains of about 12 agents (k=40): only 5-11% of the excess is removable.
- Chains of about 6: 12-19%. Chains of about 3: 30-35%.
- Every cut breaks a good edge, worth roughly 1e-3 in log score, far more than the cost it frees.
- Conclusion: the excess is **inside** the chains. Every good edge jumps about 52 Smith ranks, so each chain zig-zags in
  rank space.
- Only more rank-local edges can remove it. The sol_loo weight does exactly that: final cost −0.0076·B, edge part
  −0.0060.

**Non-adjacent block swaps X Y Z → Z Y X** (`tools/bswap.cpp`):
- Setup: |X|,|Z| ≤ 30, |Y| ≤ 60, exact objective, exact windows via range-min slack, precedence via range-min of the
  earliest successor; 18-24 M candidates per solution.
- **Finished solutions have no feasible improving swap.** Counts are 0 for p02, p15 and p06 at 4.6 s, and 0, 0 and 1
  (+0.017%) at 60 s.
- On p06 at 4.6 s, 12,782 swaps would improve without constraints. 12,575 of them are blocked by the window of an agent
  inside X, so they are genuinely infeasible.
- So a late or periodic block-swap phase has nothing to find. I did not build the move into the annealer.

## (3) Schedule variants
| variant | pairs | result |
|---|---|---|
| late pulse: weight ×1.25 at 0.6-0.7 on top of sol_loo | 36 | +0.055 ± 0.076 (noise) |
| weight forced on for loose n=254-319 (p01 p11 p19) | 36 | -0.013 ± 0.030, so the n ≥ 350 gate stays |
| weight forced on for mid families (p03 p04 p05 p08 p16 p17 p18 p21) | 48 | +0.012 ± 0.027, so the loose-only gate stays |
| λ=2, plateau 0.55, end 0.85 vs sol_loo's λ=1.5/0.4/0.8 | 72 | -0.074 ± 0.049 |
| no segment reversal stacked on sol_loo (REVMAX=1) | 54 | +0.025 ± 0.046 |

Earlier sweeps (λ 1.3-2.5, exponential or plateau shapes, end at 0.7-1.0) were all +0.06 to +0.18, indistinguishable
from each other. The optimum is flat.

A schedule driven by temperature instead of schedule fraction was not built. Under the acceptance controller T/base sits
near 0.15 for 10-85% of the run (traces in fleet/loo), so it would be nearly the same schedule.

## (4) Start order
- The start is not the source of the excess. The start order (EDF or assignment-patch) has cost excess about 0.15·B;
  the annealer brings it down to about 0.03.
- Cooler start (T0BIG=0.3 instead of 0.6), with sol_loo: −0.026 ± 0.053 (36 pairs).
- Cost-first start (Smith-priority deadline order, excess 0.012·B on p15) plus T0BIG=0.3: +0.005 ± 0.068 (36 pairs).
- The formative phase (T/base ≈ 0.15, schedule 0.1-0.6) sets the final disorder whatever the start.

## Takeaways for the fleet
- The excess positional disorder is the zig-zag of good edges in rank space, not misplaced blocks. It is reduced only by
  choosing more rank-local edges while the edge set forms.
- A stronger cost weight in that phase is the lever, and its optimum is flat at about +0.16% on large loose tests.
- The rest of the 60 s advantage is better edges at equal cost: the glassy edge problem itself. No schedule or move
  tested here touches it.
- Block-level moves are dead for this family. The finished-solution search finds no feasible improving 2- or 3-block
  rearrangements. The infeasible ones are blocked by windows inside the moved block, not by precedence or budget.

## Files
- `sol_cost.cpp`: sol_loo plus the default-off knobs.
- `fleet/cost/pair.sh`: concurrent paired benchmark.
- `fleet/cost/tools/`: `invscale.py`, `chainbound.py`, `bswap.cpp`, `inst.py`.
- Raw runs in `fleet/cost/r/` are not committed.
