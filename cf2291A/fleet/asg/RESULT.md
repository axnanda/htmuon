# asg — the slow variable on loose instances, and attempts to find it fast

## 1. Diagnostic (b): YES — the coarse layout is the slow variable (details in `DIAG.md`)
- Method: g4 4.6 s on an instance whose windows are cut to the decile band (or ±k positions) that each agent occupies in a
  reference solution; scored on the original instance.
- With the **deciles of a g4 60 s solution** a 4.6 s run recovers **95% of the 60 s gain**: mean +0.73% of +0.77% over
  p02 p10 p15 p06 p14 p23. On p10 and p23 it reproduces the 60 s order exactly (500/500 positions). Quintiles recover 60%,
  quartiles 32%, ±15 positions about 100%.
- With the deciles of **another 4.6 s solution** it recovers nothing (lands at that solution's own score). So it is the 60 s
  coarse layout, not the smaller search space.
- **What the better layout buys** (log-F decomposition of the 60 s gain): mostly adjacency, not cost. Examples (cost | gain | risk):
  - p10: +0.21 | +0.77 | +0.75%;
  - p23: −0.38 | +1.01 | +0.74%;
  - p06: −0.07 | +0.59 | −0.10%.

## 2. Attempts to get a good layout fast: all negative
| idea | test | result |
|---|---|---|
| layout prior from Smith order | mean \|pos − Smith rank\| and decile agreement with Smith order, 60 s vs 4.6 s | identical (e.g. p10: 62.6 vs 62.6–63.5; 28–30% same decile). The 60 s layout is not more cost-ordered |
| population vote on layouts | restrict to the consensus layout (mean position of 3 runs, decile band or ±15) of three 4.6 s runs | **−2.5% … −19%**, and infeasible on p10. Averaging positions mixes incompatible layouts |
| cheap layout surrogate for an assignment-level search (idea a) | per decile band: max-weight successor assignment (Hungarian, edge value S/(Q+G) − 0.002R), plus cost of bands-in-order with Smith order inside | ranks the 60 s layout above all three 4.6 s layouts on only 2 of 4 proxies (p10, p15), with margins at noise level. Not a usable objective |
| keep coarse moves hotter (`sol_far.cpp` = sol_merge + FARK/FARD) | heat-bath insertion and swap candidates more than 30 positions away sampled at k·T, k → 1 by el = 0.9; paired A/B vs sol_merge, 18 loose files × 3 seeds | k=2: +0.006% ± 0.041; k=1.5: +0.001% ± 0.042 |
| layouts of different runs | decile agreement between solutions | 50–60% for any pair (60 s vs 4.6 s ≈ 4.6 s vs 4.6 s): many very different layouts of similar quality |

## 3. Assessment
- On loose instances "the coarse layout" is the global structure of the order: which agents share a region.
- Given the layout, the local order is easy: a 4.6 s run solves the decile-restricted problem exactly.
- Finding a better layout faster is therefore the original hard problem. 60 s finds it by spending 13× longer in the formative
  phase.
- No cheap prior (Smith), vote (consensus) or surrogate (assignment bound) predicts which layout is better. Coarse-move heating
  doesn't help either.
- The pinned case differs in that there the layout is a compartment assignment, and the coordinated mixing knobs (sol_mid's
  warmer schedule, or two-temperature cross-pin swaps) do help there.
- **What I would try next, if anything:** a layout-level search that uses a short decile-restricted anneal as the evaluator. A
  restricted anneal converges quickly and scores a layout faithfully, unlike the surrogate. Candidates would be layout perturbations
  (block moves between bands). The budget is the problem: a 60 s-quality layout would have to come within ~2–3 s.

## Files
- `restrict.py`, `consensus.py`: restricted instances.
- `surr.py`: surrogate check.
- `sol_far.cpp`: sol_merge plus the far-move temperature knobs (FARK, FARD, FARE); off by default, so identical to sol_merge.
- `sol_merge_ref.cpp`: the merge base, copied from claude/fleet-mid c6215e3.
- `pair.sh`: concurrent A/B.
- `DIAG.md`: the full diagnostic table.
