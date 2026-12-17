# fleet/lk: Lin-Kernighan / ejection-chain deep moves (engine tournament, 17 Dec)

Status: in progress. Numbers marked "local q4" come from the referee script (`fleet/ref/ref.py`, q4 protocol, TL 4.75,
baseline sol_final with wallSlack=100) run on pv3 stand-ins `p{02..25}_s{1..4}` (68 files, large tests only), because the
official referee commit 1558aca has no `inst/` and no `base/`. They are NOT referee numbers.

## 1. What the long run finds that the short run misses (difftool.py, relink.py)

Instances p03_s1, p06_s1, p14_s1; A = sol_final TL 4.75 (seed 1), B = sol_final TL 300 (seed 7).

| inst | B-A | common edges | blocks K | LIS | regions | block moves lb/ub | relink A->B (greedy, B-directed block moves) |
|---|---|---|---|---|---|---|---|
| p03 (N 500) | +0.864% (S +0.28, risk +0.67, cost -0.09) | 192/499 | 308 | 91 | 1 (475 agents) | 103 / 217 | 264 moves, one compound move, barrier -11.1% |
| p06 (N 500) | +0.564% (S +0.19, risk +0.37, cost 0.00) | 246/499 | 254 | 66 | 1 (498 agents) | 85 / 188 | 213 moves, barrier -5.7%; last move (a 22-agent block) +0.29% only once everything else is in place |
| p14 (N 383) | +0.299% (S +0.12, risk +0.24, cost -0.06) | 229/382 | 154 | 49 | 1 (368 agents) | 51 / 105 | 117 moves, one compound move, barrier -2.5% |
| p14, two 4.75 s seeds | 0.065% | 188/382 | 195 | 53 | 1 (382 agents) | 65 / 142 | 156 moves, barrier -4.0% |

- The difference between a 4.75 s and a 5 min solution is global. There is one region (no position cut where both
  orders hold the same set of agents), at least 50-100 segment moves, and no improving intermediate state on the way.
  There is no small compound move for a deeper local search to find.
- The long run's gain is mostly in the edge terms (risk first, then S), at equal or slightly worse cost.

## 2. Are 4.75 s solutions local optima for deep moves? (lkprobe.cpp)

| inst | single segment moves (len <= 200, all destinations = orientation-preserving 3-opt) | linked depth 2, exhaustive (len <= 3, any destination; the second move ejects a segment at an endpoint of an edge the first created) | beam depth 3-6 (width 128, tau 3 base, tabu) |
|---|---|---|---|
| p14_s1 | 0 improving (21.8M moves) | 4 improving pairs, best +0.0204% | nothing better than +0.0204% |
| p06_s1 | 0 improving (40.1M) | 0 improving (42.2M pairs) | 0 |
| p03_s1 | 0 improving (40.1M) | 0 improving (16.2M pairs) | 0 |

## 3. Engines (sol_lk.cpp = sol_final + LK code, env-switched)

- LK step: breadth-limited variable-depth chain (breadth 4,2,1,1,1, depth 5). First move: segment (len 1-3) with the agent
  at an end, destinations from 8 good-predecessor / 8 good-successor candidate lists. Next move: eject a segment
  (len 1-3) starting or ending at an endpoint of one of the three edges the previous move created. Agents moved once
  are tabu within the chain. Partial-gain floor -tau (2 base). Exact O(1) cost delta from prefix sums; windows,
  precedence and the hard budget checked per step; edges linearised at the current Q+G; accept on gain > 0.
- Wrapper A (LKF=f): the annealer runs on (1-f)·TL, then LK-ILS from its best order (don't-look queue, kicks =
  1-2 random segment moves within 30 positions, accept if better) until TL.
- Wrapper B (LKIN=1): greedy chain (best candidate per step, depth 5) as a move type every 1024 iterations once
  el >= 0.5, best prefix accepted by Metropolis at the annealer's current temperature.

| candidate | local q4 (68 jobs) cand-base | both copies | notes |
|---|---|---|---|
| A, f = 0.10 | -0.051 ± 0.030 | -0.040 ± 0.017 | 0 invalid; no family significantly positive; LK phase itself: +0.004..+0.031% in 0.47 s, 0-2 accepted kicks of 1,000-14,000 |
