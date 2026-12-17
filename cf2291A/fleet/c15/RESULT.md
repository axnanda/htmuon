# c15 LOOSE family specialist (tests 2, 14, 15 large; 1, 11, 24 smaller): results

Baseline: `cf2291A/sol_final_r2.cpp` (CPU-clock build: `wallSlack=3.75 -> 100`), TL 4.75 s unless stated.
Scores are 100 ln(points); "gain" = 100 ln(cand/base), paired per job (same instance, same seed, arms run at the same time on
separate cores with rotated core assignment). Stand-ins p02/p14/p15 s1-s4 = `fleet/ref/inst`; p01/p11/p24 s1-s4 and fresh
s5-s12 of all six families were generated with `pv3/gen6.py` + `specs_v3.txt` (p02_s1 reproduces byte for byte).
Tools: `fleet/c15/tools/` (`ev.py` term decomposition and assignment bound, `ablate.py` constraint ablation, `plant.py` planted
constraints, `pair.py` paired runner, `mkexp.py` env-knob experiment build, identical to r2 with no env set).

## Step 0a: constraint ablation (the question in the brief)

One seed per cell. `none` = no precedence and all windows [1,N]; `noprec` = windows kept; `nowin` = precedence kept.
Loss = 100 ln(variant / none) at the same run time.

| instance | variant | 4.75 s | 300 s | 300 s gain | loss vs none at 4.75 s | at 300 s |
|---|---|---|---|---|---|---|
| p15_s1 | full   | -80.984 | -80.458 | +0.53 | 2.88 | 2.60 |
| p15_s1 | noprec | -80.233 | -79.622 | +0.61 | 2.13 | 1.76 |
| p15_s1 | nowin  | -79.564 | -79.041 | +0.52 | 1.46 | 1.18 |
| p15_s1 | none   | -78.104 | -77.863 | +0.24 | 0 | 0 |
| p02_s1 | full   | -82.954 | -82.864 | +0.09 | 1.89 | 2.14 |
| p02_s1 | noprec | -82.240 | -82.051 | +0.19 | 1.17 | 1.32 |
| p02_s1 | nowin  | -81.742 | -81.476 | +0.27 | 0.68 | 0.75 |
| p02_s1 | none   | -81.067 | -80.727 | +0.34 | 0 | 0 |

- 300 s (63x the time) recovers 0.3 % of the 2.9 % constraint loss on p15_s1 and none of it on p02_s1. The constrained
  variants gain only 0.1-0.4 % more from time than the unconstrained one. The bulk of the loss (2.1-2.6 %) is either the true
  constrained optimum or a glass that 60x more annealing cannot leave.
- Unconstrained, the solver is 1.47 % (S/R part) + 1.45 % (cost over Smith) below the naive bound "assignment on S/den-0.002R
  plus Smith cost" on p15_s1; that bound ignores the cost/edge trade-off, so it is not tight.

### Planted test (search failure check)
`plant.py`: same Q, O, pin, pout, S, R, B; precedence pairs (same M, pv3 pairs recipe, span 1.0) and windows (80 % full, u2
extents, w = 0.1N) regenerated along a known excellent order (the 300 s unconstrained solution). That order is feasible for the
planted instance, so the planted instance's optimum is at least its score.

| planted instance | reference (planted order) | 4.75 s, 4 seeds (mean) | 60 s | unconstrained 4.75 s vs 300 s |
|---|---|---|---|---|
| p15_s1 | -77.863 | -79.006 -79.047 -79.121 -78.889 (-79.016: 1.15 below) | -78.638 (0.78 below) | 0.24 below |
| p02_s1 | -80.727 | -81.171 -80.727 -81.105 -81.221 (-81.056: 0.33 below) | -80.892 (0.17 below) | 0.34 below |

- On p02 (strong cost potential, random order costs 5.5 B) the solver finds the planted optimum's quality under constraints
  (one seed of four returns the planted order exactly).
- On p15 (O and pin correlated 0.98, random order costs only +4.9 % over Smith) it stays 1.15 % below a known solution at
  4.75 s and 0.78 % below at 60 s, against 0.24 % without constraints. So on the weak-cost sub-family the constraints do slow
  the search: about 0.9 % at 4.75 s.

## Step 0b: headroom map (r2, one seed per cell)

| stand-in | 4.75 -> 60 s | 4.75 -> 300 s |
|---|---|---|
| p02 s1..s4 | -0.06 +0.28 +0.24 +0.07 (mean +0.13) | s1 +0.09, s2 +0.41 |
| p14 s1..s4 | +0.33 +0.18 +0.08 +0.35 (mean +0.23) | s1 +0.16, s2 +0.30 |
| p15 s1..s4 | +0.48 +0.53 +0.41 +0.75 (mean +0.54) | s1 +0.53, s2 +0.48 |
| p01 s1, s2 | +0.26 +0.10 | |
| p11 s1, s2 | +0.28 +0.09 | |

- Class headroom is about +0.3 % and is reached by 60 s (60 -> 300 s adds nothing measurable). p15 has the most (+0.5 %).
- What the long runs fix: fewer bad edges. p15_s1: successors ranked > 20 by edge value 27 -> 17, edges with R > 0.3 5 -> 0,
  mean edge deficit 19.6 -> 18.9 S-units. Constraints that bind locally are few (3-4 precedence pairs at slack 1, 3-6
  windowed agents at a wall), but the unconstrained optimum violates 25 % of the precedence pairs and 82 % of the windows.
