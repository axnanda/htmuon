# fleet/plain — alternative DAG shapes (tests 12/25, 5/18, 8/21) and pinned compartments (3/16/7)

**Verdict: no shape reaches 1%.** No DAG shape that is consistent with the judge observables gives ≥ 1% over sol_merge at
judge-equivalent time (local TL 8.8). Over all consistent shapes, the best-known orders are **+0.07% to +0.59%** above
sol_merge 8.8 s. Exact DP was used where it is tractable, otherwise a beam DP or a 300 s sol_merge run. A 300 s sol_merge
run recovers most of each gap, so the gap is convergence, not structure the heat-bath cannot reach.

Pinned compartments: a perfect agent→compartment assignment is worth **+0.51% (p03), +0.19% (p16) and 0 (p07)** at TL 8.8.
A cost-only min-cost assignment is **strongly negative** (−3% to −6%).

sol_merge = claude/fleet-mid 9cdcb3e (v3). Instances come from bb2's gen5.py (pv2), with v2.1 parameters per test and
seed 1; each shape replaces only the precedence model. "Consistent" means the TL 8.8 score, S/edge and R/edge are close to
the judge's (12: 27.52 / 80 / 0.18–0.20). Format of the score cells: pts (S/edge, R/edge).

## Update: exact optima and multi-seed checks (bb2's `bandb.cpp`, claude/fleet-bb2 842f8c8 fleet/hr21)
- **Stages of 15:** `bandb` proves UB = found = **27.179588**, identical to my `dagdp` result. sol_merge 8.8 s (seed 1) is
  **0.081%** below the optimum.
- **Stages of 20:** `bandb` with a 2e8 state cap, 320 s, proves UB = found = **28.226135**. sol_merge 8.8 s is **0.123%** below;
  sol_merge 300 s is 0.004% below; my beam DP was 0.02% below.
- **Fork-join, 8 chains of 22: exact is infeasible.** `width` gives max antichain 8, but the frontier has 0.8M masks per layer
  on 12 and > 1M by position 35 on 25. The best-known order is therefore only a lower bound on the optimum. sol_merge at
  8.8 s, 5 seeds (gaps below are against the mean):

| shape | mean of 5 at 8.8 s | best-known order | gap |
|---|---|---|---|
| test 12, 8 chains | 27.627 | 27.800 (beam DP) | **+0.62%** |
| test 25, 8 chains | 27.195 | 27.371 (300 s, seed 3) | **+0.65%** |

  The 300 s / 900 s runs reach 27.75 / 27.76 / 27.77 / 27.79 on test 12 and 27.34 / 27.37 / 27.37 on test 25. Long runs
  and the beam agree to within ~0.1%, so the optimum is very probably below +1%. This is the largest gap of any
  consistent shape.

## Test 12 (N 450, M 4941, 50% full windows, Smith/B 0.976)
| shape | M | merge 8.8 s | consistent | merge 300 s | structured method | best-known gap |
|---|---|---|---|---|---|---|
| random pairs, span 0.26 (v2.1) | 4941 | 27.070 (80.8 / 0.212) | yes | 27.095 | bb2: exact optima on stand-ins | +0.09% |
| stages of 11 (layer:11, contiguous) | 4829 | 25.738 (77.1 / 0.240) | no, too hard | — | **exact DP 25.757** | +0.07% |
| stages of 15 | 4941 | 27.158 (80.6 / 0.209) | **yes** | 27.177 | **exact DP 27.180** | +0.08% |
| stages of 20 | 4941 | 28.191 (81.5 / 0.174) | borderline (+2.4%) | 28.225 | beam DP (1M) 28.219 | +0.12% |
| stages of 30 | 4941 | 29.368 (84.4 / 0.150) | no, too easy | | | |
| chains L=20, step ≤ 0.05N | 4941 | 20.441 (64.2 / 0.377) | no | | | |
| geometric spans, mean 9 / 22 | 4941 | 16.520 / 21.158 | no | | | |
| fork-join, 3 or 4 chains of 22 per stage (closed) | 4671 / 4708 | 23.311 / 24.773 | no | | | |
| **fork-join, 8 chains of 22 per stage** | 4376 | 27.682 (80.1 / 0.181) | **yes** | 27.792 (+0.40%) | beam DP with future-cost ranking (600k) **27.800** | **+0.43%** |
| fork-join, 8 chains of 14 | 3120 | 27.512 (81.1 / 0.197) | yes, M too low | 27.607 | | +0.35% |
| fork-join, 12 / 16 chains of 22 | 4266 / 4204 | 28.839 / 29.655 | no, too easy | | | |

## Test 25 (N 479, M 4960, Smith/B 0.988; hidden order equals the Smith order, hnoise 0)
| shape | merge 8.8 s | merge 300 s | structured | gap |
|---|---|---|---|---|
| random pairs, span 0.3 (v2.1) | 27.587 (81.3 / 0.170); judge 27.76 | 27.677 | — | +0.33% |
| fork-join, 8 chains of 22 | 27.199 (80.8 / 0.181) | 27.342 | beam DP (600k) **27.358** | **+0.59%** |

## Tests 5 and 8 (siblings 18 and 21)
| test | shape | merge 8.8 s | consistent | merge 300 s | structured | gap |
|---|---|---|---|---|---|---|
| 5 (judge 29.90) | random pairs, span 0.22 | 29.911 | yes | | | |
| 5 | stages of 6 / 8 / 12 | 24.219 / 26.168 / 27.938 | no | | | |
| 5 | stages of 20 | 29.683 | yes | 29.737 | DP dead end (topological order offset > 64) | +0.18% |
| 5 | fork-join, 4 / 8 chains of 11 | 25.327 / 28.509 | no | | | |
| 5 | fork-join, 12 chains of 11 | 29.536 | yes (−1.2%) | 29.660 | beam DP weaker (29.391) | +0.42% |
| 8 (judge 39.84) | random pairs, span 0.2 | 39.400 | close (−1.1%) | | | |
| 8 | stages of 4 / 6 / 10 | 34.705 / 36.794 / 38.535 | no, too hard | | | |
| 8 | fork-join, 4 / 8 chains of 7 | 36.253 / 38.491 | 8 chains: close (−3.4%) | 38.528 | **exact DP 38.552** | +0.16% |

Reading:
- At fixed M, the DAG shape moves the score from 16.5 to 29.4 on test 12. The judge's 27.5 therefore leaves only three
  families: random pairs with span ≈ 0.26–0.3, stages of about 15–20 agents, or about 8 parallel chains per stage.
- On stages, the exact downset DP proves sol_merge 8.8 s is within **0.08%** of the optimum.
- Parallel chains are the hardest shape for the heat-bath: every agent's walls are its chain neighbours. Their gap is the
  largest, at +0.43% on 12 and +0.59% on 25. Even there, sol_merge at 300 s gets +0.40% / +0.53%. The beam DP needs
  3–5 minutes, so a time-limited version cannot deliver 1%.
- A judge reading of detector (b) from `SETTER.md` would identify which of the three families tests 12/25 belong to:
  random pairs give many longest-path levels and long edges; stages give N/K levels with only consecutive-level edges;
  parallel chains give about chain-length levels per stage.

## Pinned compartments (v2 p03 / p16 / p07, TL 8.8, merge seeds 1–3; scored on the original instance)
Each free agent's window is narrowed to one compartment between consecutive pins. The narrowing is undone for
precedence-conflicting pairs, and the narrowed instance is checked feasible with modified-deadline EDF.

| test (pins, compartment sizes) | base merge (mean of 3) | oracle: compartments of the 300 s solution | min-cost assignment, cost-only |
|---|---|---|---|
| p03 (17 pins, sizes 0–85, median 19) | 34.887 | **35.066 (+0.51%)**; 300 s run 35.080 | 32.840 (−6.0%) |
| p16 (7 pins, sizes 4–64) | 35.982 | 36.050 (+0.19%) | 34.876 (−3.1%) |
| p07 (8 pins, sizes 4–32) | 32.284 (identical on every seed and at 300 s) | 32.284 (0) | 30.873 (−4.4%) |

The cost-only assignment is a Hungarian assignment over free slots with cost sens_a·|q − SmithRank_a| inside windows and
pinned-precedence bounds. It ignores gain and risk, and the resulting compartments destroy the routes. The oracle row
bounds every assignment method at the 300 s headroom, which is < 1%.

## Tools (in this directory)
- `dag/dagdp.cpp`: exact or beam DP over downsets. State is (m, X ⊆ next 64 in topological order, last agent); exact
  cost per transition, windows, deadlines, and a Lagrangian μ for the budget.
  Usage: `dagdp INST G0 mu CAP D`. Env `FC` sets the future-cost beam-ranking weight.
- `dag/asg.cpp`: cost-only Hungarian assignment of free agents to slots, printed as compartment indices.
- `dag/spgen.py`: fork-join series-parallel precedence from a gen5 instance and its hidden order.
- `dag/narrow.py`: narrows windows to compartments, from an order or from an assignment, with an EDF feasibility check.
- gen5 needs a one-line patch to dump the hidden order (`hidout=FILE`); see `spgen.py`'s header.
