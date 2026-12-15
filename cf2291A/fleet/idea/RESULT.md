# idea — first-principles look at the uniform loose family

## Summary

- **No missing big structure found.** On loose instances g4's solution is near the *assignment–locality frontier*:
  - Its edges equal the assignment (AP) bound for successors restricted to a Smith-rank window of about 60–100.
  - Its cost is only about 0.03 B above the Smith minimum.
  - Banded or assignment-based constructions are dominated by a wide margin.
- **The 4.6 s → 300 s gain is fine pairing (edges), not coarse order.** It is about the same on constraint-free copies.
  A power-law fit of the g4 time curve extrapolates to roughly +1.7% at infinite time. A +1.2% lead on these tests would
  therefore mean about our 100 s quality in 5 s, i.e. a much better fine-pairing optimizer, not a decomposition trick.
- **One small, confirmed gain: a colder cost term during the anneal (`sol_idea.cpp`).** g4 at finite temperature
  overspends cost (entropic disorder of the global order). Scaling the cost term ×1.5 at the start, linearly back to ×1
  at 90% of the run (CW0=1.5, CWE=0.9), gives **+0.060% ± 0.024 on all 50 proxies × 3 fresh seeds** (85/150 wins;
  p10 +0.53%, p06 +0.27%). It is neutral on the test-13 and test-9-like stand-ins and passes all validity gates.
- **Side finding, possibly where points really are:** judge tests 9/22 report S/edge ≤ 71 but R/edge normal, against
  88 on their proxies. A family with 80% agent-level S variance and i.i.d. R reproduces that (S/e 69.3, R/e 0.098 in a
  test-9 setting). So the proxies for 9/22 (and maybe 12/25) are not faithful, just like 13's was. "Converged on
  proxies" does not cover them.

## (a) What does a 300 s solution have that a 4.6 s one lacks? (`ana.cpp`, g4 TL=300 vs 4.6, same seed)

| file | gain | ln(Q+G) | risk | cost | Cost/B (Smith) | successor rank by value (median, top-5) |
|---|---|---|---|---|---|---|
| p02 | +0.36% | +0.0028 | −0.0014 | +0.0021 | 0.709→0.707 (0.676) | 4→4, 229→224 of 399 |
| p14 | +0.49% | −0.0004 | +0.0049 | +0.0003 | 0.637→0.636 (0.609) | 5→4, 188→194 of 382 |
| p15 | +0.95% | +0.0084 | −0.0017 | +0.0028 | 0.693→0.691 (0.656) | 4→4, 244→259 of 478 |

- The gain is mostly gain/risk pairing, with a small cost part.
- 4.6 s and 300 s solutions share 44–49% of their edges.
- Successors lie a median 33–44 Smith ranks away. The excess cost comes mostly from inversions at rank distance 32–128.
- Constraint-free copies (windows and precedence removed) score +2.5..+2.9% higher at 4.6 s, and gain about the same
  from 300 s (+0.38 / +0.09 / +0.56% vs +0.36 / +0.49 / +0.95%). So windows/precedence are an inherent loss, not
  mainly a search bottleneck.

## (b) Linear-ordering view, bands and assignment constructions

C(π) − C(Smith) is exactly the sum over pairs ordered against the Smith ratio of |O_i·pin_j − O_j·pin_i|.
- **Rigid bands lose.** A random order inside Smith-rank bands of 25 / 50 / 100 / 150 costs 0.003 / 0.010 / 0.040 /
  0.078 B (p02; g4's whole excess is 0.026 B on free p02). The best in-band edges are capped at AP(window ≈ m/2):
  10.836 (w=20), 10.880 (w=40), 10.901 (w=60), against g4's 10.910 in log units. Rigid bands lose on edges at every m
  and lose on cost for m ≥ 100. g4 keeps its excess low because the successors it picks run forward in Smith rank.
- **Assignment construction scrambles the order.** Edge weights with cost-aware penalties, Hungarian on N+1 nodes, then
  greedy patching (`asg.cpp`) gives edges +4.4% better in log terms (S/e 95.8, R/e 0.04, top-1 successor for 210/399).
  But patching scrambles the global order: Cost/B 1.13–1.56, over budget. Per-edge penalties cannot express global order.
- **Block re-sort polish loses.** Cut g4's final path at its weakest edges and re-sort the blocks by composite Smith
  ratio (`resort.py`): −0.1..−11%. The blocks are already in ratio order; the excess cost is inside the chains.
- **Locality-window AP duals are good successor predictors.** With a ±80-rank window, the chosen successors are the
  top-1 by AP reduced cost for 46–52% of edges, against 14–18% by raw value; top-5 covers 72% vs 54%. This is the
  α-nearness analogue for this problem, a candidate-list source for the Or-opt/ILS work. But the 300 s improvement is
  only weakly aligned with it (top-1 220→226 and 232→247).

## (c) Exchange rate and cost weight (`sol_idea.cpp`, env knobs)

- **Exchange-rate floor (GF/GE): null.** Flooring Q+G in the move linearisation at 0.85·(Q + Σ row max S), decaying to
  exact by el = GE, gives −0.10 ± 0.16 (GE=0.5) and −0.03 ± 0.11 (GE=0.9).
- **Relaxing cost early (CW0 < 1) hurts:** −0.22% (0.5) and −0.46% (0.25) on p01/02/14/15.
- **Colder cost (CW0 > 1, released at CWE):**

  | setting | instances / seeds | result |
  |---|---|---|
  | 1.5 / 0.6 | 16 types (s1), seeds 1–3 | −0.006 ± 0.030 |
  | **1.5 / 0.9** | 16 types (s1), seeds 1–3 | +0.126 ± 0.039 (selection) |
  | 1.5 / 0.9 | 16 types (s2, fresh instances), seeds 4–6 | +0.121 ± 0.051 |
  | 2 / 0.9 | 16 types (s2), seeds 4–6 | +0.120 ± 0.048 |
  | 1.5 / 0.97, 2 / 0.95, 3 / 0.9 | p10/p23, seeds 7–9 | +0.38..+0.42 (se ~0.2) |
  | **1.5 / 0.9 (default)** | **all 50 proxies, seeds 11–13** | **+0.060 ± 0.024, 85/150 wins** |
  | 1.5 / 0.9 | test-13 stand-ins A/R/N | −0.04 ± 0.04 |
  | 1.5 / 0.9 | test-9-like stand-ins | −0.03 ± 0.05 |

  Mechanism: the variant ends with lower Cost/B (p10 0.697→0.688, p06 0.766→0.758, p02 0.711→0.706,
  p15 0.694→0.688) and slightly worse edges. Per type (confirmation run): loose Smith/B < 0.7 mean +0.12%,
  constrained ≈ +0.01%.

`sol_idea.cpp` = sol_g4 + this schedule (default CW0=1.5, CWE=0.9; CW0=1 gives g4) + the GF floor (off). 59,150 bytes.
- tight / pinned / small: zero_or_invalid = 0.
- samples sum to 14.2551175793.
- MinGW 13.2 builds.

It is independent of sol_px13's double-centred base, which is inactive on all proxies; the two can be merged.

## Test-9 side finding (gen13.py from fleet/px13, N 400, M 410, 25% full, Smith/B 0.906, kappa 1)

| S structure | pts | S/e | R/e | Cost/B |
|---|---|---|---|---|
| i.i.d. (proxy-like) | 31.47 | 88.9 | 0.113 | 0.989 |
| aS = 0.8 | 27.58 | 69.3 | 0.098 | 0.981 |
| aS = 0.9 | 26.57 | 63.5 | 0.084 | 0.980 |
| aS = 0.99 | 25.23 | 55.5 | 0.063 | 0.975 |
| **judge test 9** | **29.26** | **≤ 71** | **0.10** | — |

Only agent-level S with i.i.d. R reproduces "S/e low, R/e normal". px13 and idea are neutral there.

## What I would do next

1. Build faithful stand-ins for 9/22 (and check 12/25: judge S/e 80 vs proxy 85, R/e 0.20 vs 0.13) before calling
   them converged. Measure their 300 s headroom: test 13's lesson was that the proxy was wrong, not the solver.
2. Merge the CW schedule (+0.06%) and px13's double-centred base (+0.1% where agent-level structure exists).
3. For fine pairing, give the Or-opt/ILS worker the locality-window AP reduced costs as candidate lists.

Tools: `ana.cpp` (solution structure vs Smith), `asg.cpp`/`asgw.cpp`/`apmap.cpp` (assignment constructions, windowed AP,
reduced-cost ranks), `band.py`, `resort.py`, `pair.py` (paired benchmark: the variants of one file/seed run
simultaneously on separate cores, so VM speed drift cancels). Results: `conf_cw15e9.txt`.
