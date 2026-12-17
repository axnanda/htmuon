# c13 (COPULA, judge test 13): family specialist, round 3 — clean negative

**Verdict: no patch.** Test 13 is converged for `sol_final_r2.cpp` at TL 4.75 s. The 300 s headroom is +0.13 % on the four stand-ins
(+0.22 % on p13_s2 with 5 long seeds) and the judge responds to time about 0.4x as much as the stand-ins.

The leads were all tested. Bounded-displacement DP polish, alternating-cycle recombination, warm start from a 300 s order, cost homotopy,
35 calibration knobs and fixed schedules: none gives a resolved gain. The best re-measured candidate is +0.003 +- 0.011 % on fresh
instances.

The reason is structural. On this family the optimizable part of the log score (pairing minus voluntary cost) is only about 0.17 log units,
and r2 already reaches a sharp plateau on it. Five 300 s seeds agree to within 0.02 %, and r2's final orders are exactly optimal in the
whole displacement < 13 neighbourhood.

Baseline: `cf2291A/sol_final_r2.cpp`, CPU-clock build (`wallSlack=100`), TL 4.75 s, 4 cores. Gain = 100 ln(cand/base), paired per job.
Stand-ins: `fleet/ref/inst/p13_s1..s4` (pv3 gen6, Gaussian copula, latent cSR 0.97 -> Pearson corr(S,R) 0.967).
Fresh instances (`tools/mk_fresh.sh`): gen6 spec line 13 (N 500, M 526, full 0.80, rho 0.613, kappa 0.675, qmean 47.5), seeds 11-22.
- latent cSR 0.97 / 0.9541 / 0.8135 / 0.5176 gives Pearson 0.97 / 0.95 / 0.80 / 0.50 (`c13r97_s*`, `c13r95_s*`, `c13r80_s*`, `c13r50_s*`);
- the same seed shares S, Q, O, pin and the constraints; only R changes.

## 1. Headroom (Step 0)

r2, one seed per run, CPU clock, points:

| inst | 0.2 s | 0.5 s | 1 s | 2 s | 4.75 s | 60 s | 300 s |
|---|---|---|---|---|---|---|---|
| p13_s1 | 25.257 | 25.369 | 25.395 | 25.430 | 25.490 | 25.505 | 25.506 |
| p13_s2 | 25.309 | 25.408 | 25.514 | 25.571 | 25.597 | 25.647 | 25.659 |
| p13_s3 | 25.130 | 25.283 | 25.329 | 25.346 | 25.419 | 25.445 | 25.440 |
| p13_s4 | 25.387 | 25.497 | 25.541 | 25.580 | 25.591 | 25.613 | 25.629 |

- **4.75 -> 60 s: +0.11 %. 4.75 -> 300 s: +0.13 %** (s1 +0.06, s2 +0.24, s3 +0.08, s4 +0.15; one run each, per-run sd about 0.05 %).
- p13_s2 with more seeds:
  - five 300 s runs: log 3.24489 / 3.24461 / 3.24430 / 3.24458 / 3.24460, sd 0.021 %;
  - four 4.75 s runs: mean 3.24237;
  - **+0.22 %**. The best of the five 300 s runs is +0.25 % over the 4.75 s mean.
- The terms show no systematic movement between 4.75 s and 300 s. Per instance, ln(Q+G) moves +-0.006, C/B +-0.001 and 0.002E +-0.005;
  the run simply finds a slightly better arrangement of the same kind.
- 0.2 -> 4.75 s is only +1.0 % with r2. The "steepest time curve" (judge +8.8 % for 0.2 -> 4.6 s) was measured with an older build.
- The judge is flatter than the stand-ins. pv3 measured judge vs stand-in gain for g4 1.0 -> 4.6 s: 0.19 % vs 0.48 %.
  **Expect the judge to see about 0.4x of any stand-in time or schedule gain on test 13.**
- 4.75 -> 60 s at other correlations (fresh instances, one seed):

| corr | gains | mean |
|---|---|---|
| 0.95 (s11-s14) | +0.04 / +0.20 / +0.16 / +0.12 | +0.13 % |
| 0.80 (s11, s12) | +0.35 / +0.50 | |
| 0.50 (s11, s12) | +0.69 / +0.91 | |

## 2. Which correlation is test 13? About 0.96-0.97 (the probe's ">= 0.2" is only its top bucket)

Judge readings on test 13 (old builds):
- S/edge 55, bucket [52.5, 57.5);
- R/edge 0.35, bucket [0.325, 0.375);
- g4 scored 25.398 and 25.329.

Stand-ins at 4.75 s:

| corr | r2: S/edge, R/edge, pts | g4 (the judge-era build): S/edge, R/edge, pts |
|---|---|---|
| 0.97 | 56-57, 0.37-0.38, 25.4-25.6 | 56.7-56.8, 0.378-0.380, 25.39-25.40 |
| 0.95 | 58.2-59.3, 0.346-0.355, 26.5 | - |
| 0.80 | 70, 0.23, 32.6 | 69.8, 0.236, 32.6 |
| 0.50 | 82, 0.14, 39.5 | 82.2, 0.142, 39.6 |

- The score level, S/edge and g4's own judge score all put test 13 at corr ~0.96-0.97 under the copula with uniform marginals.
- The stand-in's R/edge of 0.378 is just above the judge's bucket. That hints at a slightly lower correlation (0.95-0.965), where the headroom
  is the same (+0.13 % at 0.95).
- At corr 0.8 or 0.5 the score would be 28-56 % higher than the judge's 25.4. Those regimes are ruled out for test 13; the brief asked for
  checks there, and they are reported here for completeness.

## 3. Why it is converged: the optimizable part is small (p13_s1)

**Scales.**
- The pairing value v = S/den - 0.002R has sd 1.47e-4 per pair; S/den and 0.002R each have sd 5.7e-4. They cancel because corr(S,R) is 0.967.
- Cost = weighted inversion count against the Smith order. A Smith-adjacent swap costs 3.9e-8; a pair at rank distance 50 costs 3.2e-6.
  So locally the order is free, and globally each agent is confined to about +-50-100 ranks (r2's displacement from Smith: median 28,
  p90 77).

**Budget of the log score.**
- Cost: the constraints alone force C/B 0.629 (r2 run on the same instance with S = R = 0); Smith is 0.613 and r2 ends at 0.646.
  r2 spends 0.017 of voluntary cost to buy +0.188 of pairing (0.179 against -0.009 for the cost-only order).
- So the whole optimizable part is about 0.17 log units. **+1 % in points would need about 6-7 % better optimization of it.**
  The SA plateau and the DP result below say it is not there to be had.

**Controller trace** (`logs/trace_*.txt`).
- At corr 0.97 the acceptance controller holds T/base at 0.27-0.33 from el 0.1 to 0.85 while the target falls 6x (0.050 -> 0.0086).
  The energy is flat over that whole stretch: G 27.8-28.9k, C/B 0.6466-0.6485.
- Glue-off at el 0.886 drops T to about 0.18; the final quench adds about 0.001 log.
- The same isothermal pattern holds at corr 0.8 (T/base 0.26-0.30) and 0.5 (0.15-0.16).
- The coarse structure is decided in the first ~10 % of the run and is then glassy.

**Upper bounds** (only to document that they are loose).
- Assignment bound on pairing alone: 0.221, against 0.174 for the 300 s order at its own den.
- Banded AP: 0.189 at D=100, 0.169 at D=50.
- A valid bound that charges each edge a quarter of the cheapest displacement cost its endpoints need leaves a 5.6 % gap. It is loose: its
  cost side covers only 40 % of the true cost of our own order. **Not conclusive; the empirical plateau is the better evidence.**

## 4. Leads tested (all null)

### 4a. Balas-Simonetti bounded-displacement DP polish (the brief's lead): exactly +0.000 %
- `tools/bsdp.cpp` is an exact DP over all orders where every agent moves fewer than K positions from the current order.
  - State: first unplaced index, bitmask of K-1 later placed agents, last agent.
  - The token cost is exact, because the placed set fixes the prefix sum.
  - ln(Q+G) is linearised at the current den and the result re-evaluated exactly; windows and precedence are enforced; double precision.
  - Cost: 0.04 s at K=8, 0.2 s at K=10, 1.1 s at K=12, 2.1 s at K=13 (k^2 2^k).
- Verified: after 5 random adjacent swaps (-0.54 %) it restores the original order exactly (+0.5431 %).
- On r2 outputs it finds nothing:
  - p13_s1 4.75 s output, K = 8, 10, 12: no improvement. K=10 and 12 return an order that is better on the linearised objective by
    rounding and 2e-6 worse when evaluated exactly.
  - p13_s1 0.2 s output (0.9 % worse than its 300 s order), K = 8 and 12: no improvement.
  - p13_s2 4.75 s output, K=12, and p13_s3 4.75 s output, K=13: no improvement.
- **r2's final orders, even after 0.2 s, are optimal in the whole displacement < 13 neighbourhood.** All differences between runs are coarse
  (displacements >= 13 positions), which matches the zone finding from round 2.

### 4b. Alternating-cycle recombination (closed idea, reopened because the time curve is flat): null
- `tools/gpx.cpp` crosses two independent 4.75 s r2 orders on the same instance (seeds 101 and 102).
- They share only 233-304 of 501 successors, and the union forms 7-11 huge alternating cycles.
- **0 valid children** from single-cycle flips on all 4 stand-ins (every child is a subtour or infeasible).
- Near-equal values (+-0.05 %) with about 45 % different edges: a glassy plateau with many near-degenerate optima.

### 4c. Warm start: null
- A 4.75 s run seeded with each instance's 300 s order (env INIT, `knob4`) returned the 300 s order unchanged on 4/4 instances.
- The hot early phase melts the basin, and the run's own states never beat the record. A better initial order cannot help with this schedule.

### 4d. Calibration and schedule
- First, four screens with a **shared baseline** (base arms run once, candidates later): `logs/screen*_shared_base.txt`, 24 jobs =
  (4 p13 + 4 fresh corr-0.97) x 3 seeds.
- **Warning for other specialists: that design is biased by about +0.03 %** (machine-speed drift and a common baseline draw).
  - In the move-mix screen nearly every arm came out +0.02..+0.06, including opposite directions (pHB 50 and 80, pSw 5 and 25,
    pLong 5 and 30).
  - Re-measure anything with simultaneous arms.
- Screen readings (biased): KA0 x2 +0.057, KA0 x0.5 -0.113, glue off -0.059, glue x2 -0.035, KQM 0.05 +0.041; everything else within
  -0.03..+0.05. Knobs covered:
  - base scale KB 0.5 / 0.7 / 1.4;
  - T0 x2, T1 x0.5 / x2;
  - acceptance targets adA0 x0.5 / x2 / x3 / x4, adA1 x0.5 / x2;
  - clamps adHi x2;
  - quench qM 0.05 / 0.5, qF 0.01 / 0.10;
  - glue GB x0 / x2;
  - fixed geometric schedules T/base 0.45->0.15, 0.6->0.1, 0.4->0.2, 0.35->0.25, 0.3->0.3, 0.5->0.2, 0.45->0.1;
  - move mix: pHB 50 / 80, pHS 0 / 24, lenMax 12 / 40, pCy 10 / 35, pRv 0, pSw 5 / 25, pLong 5 / 30.
- Re-measured with **simultaneous arms**: `tools/pair.py`, every job runs its 4 arms at once on 4 cores with rotated assignment.

| arm | jobs | gain % |
|---|---|---|
| adA0 x2 | fresh corr-0.97 s15-s22 x 3 seeds (24) | **+0.003 +- 0.011** |
| lenMax 12 | same | -0.028 +- 0.010 |
| fixed T/base 0.35->0.25 | same | -0.011 +- 0.012 |
| adA0 x2 (copy 1 / copy 2) | the 24 screening jobs | +0.025 +- 0.012 / +0.010 +- 0.015 |
| floor base2 - base | same | -0.004 +- 0.013 |
| cost weight x1.5 early (looseF homotopy, lamP 0.4, lamE 0.8) | fresh 24 | -0.008 +- 0.014 |
| cost weight x1.25 early | fresh 24 | +0.005 +- 0.014 |
| cost weight x0.8 early | fresh 24 | -0.081 +- 0.017 |

- The base scale of item B is flat around its shipped value: KB 0.5 / 0.7 / 1.4 read -0.014 / +0.026 / -0.004 in the biased screen.
  **Keep B as shipped.**

## 5. What would transfer, and what to do
- Nothing to ship for c13; r2 stays as is. No detector was needed, so no identity check was run.
- Remaining stand-in headroom is +0.13..+0.22 % at 60-300 s, about 0.05-0.1 % on the judge (0.4x). It is not reachable at 4.75 s by any
  calibration, schedule, polish, recombination or warm start tried here.
- If anyone revisits test 13, only a different optimizer for the coarse structure could matter: which agents sit in which rank region of
  a band-confined random ATSP. The local level is provably optimal (4a), and the upside is capped at about +0.2 % on the stand-in.

## Files
- `tools/`:
  - `mk_fresh.sh`: fresh instances;
  - `ev.cpp`: score decomposition;
  - `an.py`, `apb.cpp`, `ub2.cpp`: analysis and bounds;
  - `bsdp.cpp`: DP polish;
  - `gpx.cpp`: crossover;
  - `sweep.py`: shared-baseline screen (biased, see 4d);
  - `pair.py`: simultaneous arms;
  - `mkknob.py` and `mkknob_extra.txt`: env-knob builds of r2, defaults byte-identical to r2 at MAXIT=300000 SEED=37.
- `logs/`: screen tables, paired tables and controller traces.
