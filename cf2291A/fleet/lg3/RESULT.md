# lg3 — long-run gap round, angle: the objective itself

Families: p01, p11, p24 (loose) and p16 (windowed), all as N = 450 stand-ins. Base: `sol_final_r3_readable.cpp`, CPU clock.

## Verdict (clean negative for the objective route)

1. **The long-run orders sit at the same trade-off as the short ones, and that trade-off is set by the cost-weight schedule,
   not found by search depth.** Excess cost over the Smith minimum, the distribution of |position − Smith rank|, and the split
   of the score along the order are the same in 600 s and 4.75 s orders (excess cost within −0.0013 … +0.0004 B on all 12
   instances). The long runs win on the edge terms (pairing and risk, in proportions that vary by instance) at the same cost. Without the early cost weight (lamL), a 600 s run ends 0.0045–0.005 B higher in cost
   with more pairing (p01_s1 excess 0.0328 vs 0.0277/0.0285, p24_s1 0.0428 vs 0.0380/0.0383) and the same or lower F
   (p24 −0.01 %, p01 −0.30 %): the coarse cost level is frozen in during el < 0.4 and F is flat across it (stationary in the
   weight, so any Lagrange steering is second order). There is no cost, risk or displacement target to steer toward, and the
   arms I ran are null (lamL off −0.006 ± 0.040, late cost ×1.15 +0.013 ± 0.035, late risk ×1.25 −0.045 ± 0.033; c15 had
   already nulled early cost weight 1.3/1.8, risk weight 0.87–1.3, temperature scale 0.85/1.15 and quench length on the
   loose class).
2. **The working objective is not the true objective, and it has to be that way.** The annealer's plateau (el 0.05–0.85) runs
   at T ≈ 1.9e-4 on the loose families, which is about twice the melting temperature of the true objective: started from a
   600 s order at that T with the true objective alone, F falls 4.5–4.8 % within 0.05 s (p16: T 2.3e-4, −3.6 %). Structure is
   held only by the self-generated edge bonuses (glue ≈ 3T, gap60 ≈ 2T on persistent edges); ~60 % of current edges carry a
   glue bonus by el 0.3 and ~89 % by el 0.7. The record grows +1.3 % in el 0.1–0.3, +1.1–1.3 % in 0.3–0.5, +0.2–0.5 % in
   0.5–0.7 and only 0.0–0.17 % in the last 30 % of the run: the skeleton freezes the search at el ≈ 0.75.
3. **End-game and bonus-shape changes that follow from (2) are null:** bonus hand-over below the melting point −0.002 ± 0.024
   and bonuses kept to the quench +0.019 ± 0.023 (64 jobs each, 40 of them on fresh instances); rank-aware glue −0.183 …
   −0.001 (24 jobs). Quench probes of mid-run thermal states only reach the record level.
4. So the gap to 600 s on these families (p01 +0.40, p11 +0.27, p24 +0.44, p16 +0.62 %, 3 instances each) is search depth
   inside a bonus-held glass, not a mis-weighted objective or a mis-set temperature. Two 600 s orders agree with each other more
   than with the short ones (edge overlap 0.54–0.69 vs 0.46–0.57; higher on 12/12 instances), on the high-value, top-ranked partner
   edges, but are separated from each other by the same 4 % single-insertion barrier; nothing in the input predicts which
   agents the short run misplaces.

Numbers, method and files below.

## Setup
- Stand-ins: `fleet/pv3/gen6.py` with the `specs_v3.txt` lines of tests 01, 11, 24, 16, N raised to 450 and M scaled with N
  (01: M 440; 11: M 553; 24: M 620; 16: M 527), seeds 1–4. Commands: `data/gen_cmds.txt`, md5: `data/inst_md5.txt`.
  At N = 450 the solver's family flags are: p01/p11/p24 → looseF + ldF (cost weight ×1.5 until el 0.4, ramp to 1 at 0.8;
  glue until el 0.886; gap60 edge bonus el 0.35–0.87); p16 → midF + c3F (the test-3 path; the judge's test 16 has N = 200,
  where c3F is off, so p16 here is really a test-3-like instance with uniform O/pin).
- Solver builds: `r3cpu.cpp` = r3 readable with `wallSlack=100` (CPU clock). `v1.cpp` = r3cpu + run-time switches (below) +
  TRACE; with no switch set it is byte-identical to r3cpu at fixed MAXIT (checked: md5 of the output order).
  Switches: LAML/LAMP/LAME/LAMF (cost-weight schedule), RW/RWP/RWE (early risk weight), LCW/LCS and LRW/LRS (late cost / risk
  weight from el LCS/LRS), EGS/EGE/EGT/EGB (end game: from el EGS freeze the controller and ramp T to EGT×T and both bonuses to
  EGB× by el EGE), GEND (glue and gap60 end), RKF/RKK (glue weight × RKF unless the edge is a top-RKK value partner of either
  end), INIT (start order), TFIX (fixed T, true objective: lamL, glue, gap60 and quench off), DUMPAT/DUMPF (dump the thermal
  state at el).
- Short: TL 4.75, SEED 1–4. Long: TL 600, SEED 101/102, one per core. Caveat: the s2 SEED-102 long runs were cut by the
  100 s wall slack while I oversubscribed the machine and got 429–454 s CPU (still ≥ 90× the short run); all later long runs
  use `wallSlack=100000`.
- Screens: `tools/screen.py`, every (instance, seed) job runs all arms at once, one per core, arm→core rotated
  (core = (i + k + k // nfiles) % 4); gain = 100·(F_arm − F_base) = 100 ln(points ratio), mean ± se over jobs.

## Step 1 — evidence

### 1. Long minus short, decomposed (per instance: mean over all short × long pairs, 4 × 2; % of score = 100 ln ratio)
Columns: dF = pairing ln(Q+G) + cost −C/B + risk −0.002E; then excess cost over the Smith minimum, edge overlap and the
share of agents more than 20 positions apart for long-long (LL), long-short (LS) and short-short (SS) pairs (`tools/final_tables.py`).
| instance | long runs | dF % | pairing | cost | risk | excess cost/B long / short | edge overlap LL / LS / SS | >20 apart LL / LS / SS |
|---|---|---|---|---|---|---|---|---|
| p01_s1 | 2 | +0.406 | +0.236 | +0.025 | +0.145 | 0.0281 / 0.0283 | 0.679 / 0.544 / 0.489 | 0.22 / 0.35 / 0.35 |
| p01_s2 | 2 | +0.472 | +0.294 | +0.128 | +0.050 | 0.0268 / 0.0281 | 0.621 / 0.563 / 0.490 | 0.24 / 0.31 / 0.35 |
| p01_s3 | 2 | +0.329 | +0.032 | +0.019 | +0.279 | 0.0303 / 0.0305 | 0.646 / 0.573 / 0.507 | 0.28 / 0.32 / 0.39 |
| p11_s1 | 2 | +0.395 | +0.363 | −0.043 | +0.075 | 0.0243 / 0.0239 | 0.606 / 0.569 / 0.533 | 0.25 / 0.25 / 0.30 |
| p11_s2 | 2 | +0.229 | +0.196 | +0.034 | −0.001 | 0.0219 / 0.0222 | 0.568 / 0.565 / 0.551 | 0.29 / 0.28 / 0.31 |
| p11_s3 | 2 | +0.199 | +0.020 | +0.049 | +0.130 | 0.0253 / 0.0258 | 0.624 / 0.533 / 0.517 | 0.30 / 0.33 / 0.32 |
| p24_s1 | 2 | +0.492 | +0.133 | +0.091 | +0.267 | 0.0381 / 0.0390 | 0.639 / 0.536 / 0.474 | 0.26 / 0.34 / 0.37 |
| p24_s2 | 2 | +0.393 | +0.020 | +0.078 | +0.295 | 0.0363 / 0.0371 | 0.610 / 0.489 / 0.446 | 0.28 / 0.35 / 0.41 |
| p24_s3 | 2 | +0.441 | +0.109 | −0.045 | +0.377 | 0.0366 / 0.0362 | 0.693 / 0.537 / 0.488 | 0.19 / 0.30 / 0.30 |
| p16_s1 | 2 | +0.601 | +0.576 | +0.092 | −0.067 | 0.0154 / 0.0164 | 0.543 / 0.459 / 0.412 | 0.16 / 0.19 / 0.22 |
| p16_s2 | 2 | +0.632 | +0.453 | +0.082 | +0.097 | 0.0154 / 0.0162 | 0.635 / 0.462 / 0.403 | 0.12 / 0.20 / 0.22 |
| p16_s3 | 2 | +0.637 | +0.054 | +0.009 | +0.574 | 0.0167 / 0.0168 | 0.693 / 0.458 / 0.412 | 0.10 / 0.19 / 0.22 |

p01: mean over 3 instances dF +0.402 (pairing +0.187, cost +0.057, risk +0.158)
p11: mean over 3 instances dF +0.274 (pairing +0.193, cost +0.013, risk +0.068)
p24: mean over 3 instances dF +0.442 (pairing +0.087, cost +0.041, risk +0.313)
p16: mean over 3 instances dF +0.623 (pairing +0.361, cost +0.061, risk +0.201)
By position decile the gain is spread over the whole order (no head/tail concentration; `tools/bypos.py`).

### 2. Same trade-off
- Excess cost over Smith minimum (/B), long vs short: table 1 (difference −0.0013 … +0.0004 B on all 12 instances).
- |pos − Smith rank| quantiles 25/50/75/90/99 %: p01_s1 long 13/26/45/66/116, short 11/26/45/67/122; p11_s1 10/23/40/62/112
  vs 11/23/40/61/109; p24_s1 12/27/52/79/146 vs 12/29/53/78/152; p16_s1 6/14/27/42/97 vs 6/15/28/41/85.
- Scale: moving one agent d positions away from its Smith rank costs about 6e-8 (d=1), 1.1e-6 (5), 1.7e-5 (20), 1.1e-4 (50)
  in F units, against edge values with sd 7.3e-4 and T ≈ 1.9e-4: displacement is cheap up to ~50 positions, which is why the
  orders sit 26 positions (median) from their Smith ranks.

### 3. Long vs long
- Edge overlap and >20-position displacement per instance: table 1. LL overlap exceeds LS on 12/12 instances (by +0.003 …
  +0.235), LL displacement is below LS on 10/12 (p11_s1 tied at 0.247, p11_s2 0.29 vs 0.28). The two long orders score within 0.02–0.08 % of each other on s1 (p01
  +0.020, p11 −0.079, p24 +0.050, p16 +0.027 %); pair inversions LL vs LS on s1: 0.049/0.069, 0.055/0.057, 0.052/0.066,
  0.033/0.041.
- Two long runs agree more with each other than with short runs, but are still far from identical (a third to a half of the
  edges differ). Partial convergence: the gain is mostly a property of search depth, with a weak common target.

### 4. What the long runs agree on
- Edges present in both long orders (54–68 % of edges) have the highest value: mean v = S/(Q+G) − 0.002R ×1e4: consensus
  12.6–13.5, long-only 11.5–12.3, short-not-long 11.1–12.2 (difference ≈ 0.7 T per edge). A short order contains 60–76 % of
  them (vs 46–57 % of a single long order's edges); edges in ≥ 3 of 4 short orders are in a long order 87–95 % of the time.
- Partner rank (0 = agent's best partner by value): consensus edges median out/in-rank 3–4 (p16: 6), short-only edges 8–10
  (p16: 16); among partners within ±60 Smith positions: consensus median 0–1, short-only 3–4.

### 5. Who is displaced
- Only the window predicts mobility (|dpos| long−short vs full-window flag / window width: corr +0.26 … +0.53). Smith rank,
  O, pin, log O/pin, precedence degree, best-3/best-10 partner values: all |corr| ≤ 0.15, and none predicts the per-agent
  change in excess cost (|corr| ≤ 0.16).
- Per-agent |dpos| long−short correlates +0.77 … +0.85 with short−short and +0.55 … +0.70 with long−long: the agents that differ
  between long and short are the generically mobile ones, not a predictable set.
- From the short order alone (`tools/predict_short.py`, all short × long pairs): an agent's edge deficit (best-3 in + best-3
  out partner values minus its two current edge values) correlates +0.22 … +0.27 with "gets a new neighbour in the long
  order" but only +0.02 … +0.05 with "moves > 20 positions"; its share of the excess cost correlates +0.03 … +0.22 with moving
  > 20. Weak agents are locally predictable; the coarse moves are not.

### 6. Path relinking (greedy best feasible single insertion, `tools/relink.py`)
| short → long (s1) | moves (LCS) | median length | > 20 positions | barrier below start | end − start |
|---|---|---|---|---|---|
| p01 | 220 (+48 blocked) | 27 | 70 % | 5.96 % | +0.53 % |
| p11 | 223 | 21 | 51 % | 4.84 % | +0.44 % |
| p24 | 226 (+22 blocked) | 26 | 60 % | 7.35 % | +0.66 % |
| p16 | 83 (+125 blocked) | 9 | 10 % | 11.3 % | +0.61 % |
Not monotone; half the agents must move; single-insertion paths cross a 5–7 % barrier (windows block parts of the path).
Long → long (k102 → k101, s1): p01 149 moves (+22 blocked), barrier 4.06 %; p11 193 (+8), 4.17 %; p24 161 (+29), 4.18 %;
p16 86 (+94), 8.92 %; median lengths 23/22/26/8. Two long orders are separated by nearly the same barrier as long and short:
the landscape is uniformly rugged at this scale, and the long run's advantage is not a shallower basin the short run fails
to roll into.

### 7. The annealer's working objective over time (TRACE)
- G jumps from 23,000 to 97 % of its final value by el 0.05 (0.24 s), so ln(Q+G) is linearised around an almost constant G
  for 95 % of the run; the S weight is 1.37× its final value only at el = 0. With lamL the cost:pairing weight ratio, relative
  to the final one, is 1.09 at el 0, 1.47 at 0.05, 1.5 until 0.4, then ramps to 1.0 at 0.8.
- T: adaptive controller gives a flat plateau ≈ 1.9e-4 (p01/p11/p24; p16 2.3e-4) from el 0.05 to 0.85, ≈ 1.1e-4 in the
  post-glue phase (0.886–0.97), ≈ 7.5e-5 in the quench (the controller lifts 0.2·Tad back up).
- Record (bestF and the harvest record) by phase, three loose traces: 0.1–0.3 +1.29/+1.38/+1.35 %, 0.3–0.5 +1.27/+1.12/+1.34 %,
  0.5–0.7 +0.41/+0.53/+0.21 %, 0.7–0.8 +0.17/+0.13/+0.00 %, 0.8–0.886 +0.00/+0.05/+0.06 %, 0.886–0.97 0/0/0, quench
  +0.003/0/0 %. The current state's true F in the post-glue phase is below the plateau's (cost rises 0.604 → 0.607–0.611 B).
- Glue skeleton (p01_s1): agents with a glue partner 269/356/407/418 at el 0.3/0.5/0.7/0.85; glued edges in the current order
  212/309/388/400 of 449; gap60 marks 2,183 candidate edges, of which ~400–417 are in the current order from el 0.35 on.

### 8. Melting test (true objective at fixed T, start from the 600 s order, 2 s, `TFIX`, `tools/melt.py`)
| instance | T = 0.8e-4 | 1.2e-4 | 1.8e-4 | 2.3e-4 | 3.0e-4 |
|---|---|---|---|---|---|
| p01_s1 | −0.02 % | −0.68 % | −4.81 % | | |
| p11_s1 | −0.03 % | −0.48 % | −4.54 % | | |
| p24_s1 | −0.01 % | −0.60 % | −4.67 % | | |
| p16_s1 | −0.02 % | −0.05 % | −0.62 % | −3.63 % | −7.07 % |
(mean current F over el 0.6–1 of the 2 s run, relative to the start.) From a short order or from scratch the same plateau
values are reached; from scratch at fixed T the best in 2 s is 10.349 (0.8e-4), 10.366 (1.2e-4), 10.351 (1.8e-4) against
10.378 for the normal 4.75 s run on p01_s1: the bonus mechanism is worth far more than any fixed temperature.

### 9. Quench probes
Thermal state dumped at el 0.5 / 0.8 (p01_s1, seed 1) and quenched with the true objective at T 0.4–0.8e-4 for 0.1–0.3 s:
el 0.5 state (F_cur 10.3676, record 10.3717, harvest 10.3718) → 10.3709 … 10.3725; el 0.8 state (10.3767; record 10.3782,
harvest 10.3786) → 10.3782 … 10.3787. Thermal states hide no quality beyond the record.

### 10. What lamL does (p01_s1, 3 seeds each, TRACE)
With lamL (×1.5 early) the thermal state's cost is 0.007–0.010 B lower in every decile (0.6142 vs 0.6240 at el < 0.1,
0.6076 vs 0.6115 at the end) and its current F is +0.3 … +0.5 % higher in the plateau; final orders 0.6060–0.6089 B vs
0.6110–0.6131 B and F +0.15 % on this instance. Over 12 instances × 2 seeds (lag1 screen) removing it is −0.006 ± 0.040.

### 11. Is the long-run trade-off found by search depth or set by the schedule? (600 s with lamL off, SEED 101)
| run | F | C/B | excess /B | S/edge | R/edge | median abs(pos − Smith) |
|---|---|---|---|---|---|---|
| p01_s1 long, lamL on (k101 / k102) | 10.38330 / 10.38310 | 0.60571 / 0.60648 | 0.0277 / 0.0285 | 90.04 / 90.15 | 0.0709 / 0.0710 | 26 / 25 |
| p01_s1 long, lamL off | 10.38020 | 0.61078 | 0.0328 | 90.24 | 0.0702 | 28 |
| p01_s1 short, lamL on (4 seeds) | 10.37913 | 0.60635 | 0.0284 | 89.76 | 0.0726 | 25–27 |
| p01_s1 short, lamL off (3 seeds) | 10.37821 | 0.61196 | 0.0340 | 90.06 | 0.0697 | 28–29 |
| p24_s1 long, lamL on (k101 / k102) | 10.37445 / 10.37394 | 0.61596 / 0.61628 | 0.0380 / 0.0383 | 90.54 / 90.40 | 0.0701 / 0.0692 | 27 / 24 |
| p24_s1 long, lamL off | 10.37431 | 0.62079 | 0.0428 | 91.21 | 0.0701 | 27 |
The 600 s run does not move to the other trade-off: the cost level is fixed by the early cost weight (el < 0.4) at any run
length, and F is nearly flat across a 0.005 B range of cost (p24) — the final F is stationary in the weight, which is why every
cost/risk Lagrange arm is second order.

## Step 2 — screens (12 instances: s1–s3 of each family; 2 seeds; 24 pairs per arm; gain % ± se)
| screen | arm | p01 | p11 | p24 | p16 | ALL |
|---|---|---|---|---|---|---|
| eg1 (seeds 1,2) | hand-over: EGS 0.8 (T → 0.45 T, bonuses → 0 by 0.97) | +0.074 ± 0.096 | +0.003 ± 0.052 | −0.006 ± 0.029 | +0.005 ± 0.165 | +0.019 ± 0.047 |
| | GEND 0.97 (glue + gap60 to the quench) | +0.051 ± 0.045 | +0.033 ± 0.090 | +0.070 ± 0.070 | +0.007 ± 0.101 | +0.040 ± 0.037 |
| | EGS 0.7, EGT 0.4 | +0.017 ± 0.034 | +0.025 ± 0.056 | +0.033 ± 0.057 | −0.040 ± 0.061 | +0.009 ± 0.025 |
| lag1 (seeds 3,4) | lamL off (LAML 1.0; on p16 identical to base = noise floor) | −0.030 ± 0.059 | −0.039 ± 0.059 | −0.090 ± 0.079 | +0.135 ± 0.102 | −0.006 ± 0.040 |
| | late cost ×1.15 from el 0.5 | −0.033 ± 0.062 | +0.077 ± 0.055 | −0.002 ± 0.060 | +0.008 ± 0.104 | +0.013 ± 0.035 |
| | late risk ×1.25 from el 0.5 | −0.081 ± 0.039 | +0.049 ± 0.045 | −0.122 ± 0.066 | −0.025 ± 0.095 | −0.045 ± 0.033 |
| rk1 (seeds 1,2) | glue × 0.5 unless top-3 partner | −0.012 ± 0.080 | +0.081 ± 0.052 | −0.082 ± 0.045 | −0.112 ± 0.073 | −0.031 ± 0.034 |
| | glue × 0 unless top-3 partner | −0.088 ± 0.070 | −0.035 ± 0.085 | −0.197 ± 0.036 | −0.412 ± 0.078 | −0.183 ± 0.044 |
| | glue × 0.5 unless top-6 partner | +0.031 ± 0.050 | +0.083 ± 0.070 | −0.062 ± 0.027 | −0.054 ± 0.101 | −0.001 ± 0.034 |
| gl1 (seeds 5,6) | glue starts at el 0.2 (GST; default 0.1) | +0.129 ± 0.029 | −0.015 ± 0.083 | +0.010 ± 0.074 | +0.051 ± 0.147 | +0.044 ± 0.045 |
| | glue starts at el 0.05 | +0.090 ± 0.042 | −0.114 ± 0.055 | +0.079 ± 0.122 | −0.020 ± 0.117 | +0.009 ± 0.046 |
| | slower persistence average (GSAMP 120; default 200 samples per run) | +0.040 ± 0.083 | +0.007 ± 0.069 | +0.004 ± 0.093 | −0.029 ± 0.073 | +0.005 ± 0.038 |

Resolution of the two end-game arms on fresh instances (cf1: s4–s8 of each family, seeds 11/12, 40 jobs, 4 arms per job
including a duplicate base as the noise floor):
| arm | p01 | p11 | p24 | p16 | ALL (40) |
|---|---|---|---|---|---|
| GEND 0.97 | +0.024 ± 0.072 | −0.032 ± 0.052 | −0.014 ± 0.043 | +0.047 ± 0.064 | +0.006 ± 0.029 |
| EGS 0.8 hand-over | −0.007 ± 0.079 | +0.010 ± 0.041 | +0.013 ± 0.041 | −0.075 ± 0.048 | −0.015 ± 0.027 |
| duplicate base (floor) | +0.032 ± 0.067 | +0.054 ± 0.046 | −0.023 ± 0.060 | −0.115 ± 0.061 | −0.013 ± 0.030 |
Pooled with eg1 (64 jobs): GEND 0.97 ≈ +0.019 ± 0.023, hand-over ≈ −0.002 ± 0.024. Null.

Resolution of the glue-start lead (gl1 p01 +0.129 ± 0.029 on 6 jobs) on fresh instances (cf2: s4–s8, seeds 21/22, 40 jobs):
| arm | p01 | p11 | p24 | p16 | ALL (40) |
|---|---|---|---|---|---|
| glue starts at el 0.2 | +0.085 ± 0.044 | −0.005 ± 0.069 | −0.007 ± 0.083 | −0.092 ± 0.045 | −0.005 ± 0.032 |
| glue starts at el 0.15 | +0.002 ± 0.065 | +0.005 ± 0.058 | +0.099 ± 0.051 | −0.052 ± 0.056 | +0.014 ± 0.029 |
| duplicate base (floor) | +0.050 ± 0.024 | +0.027 ± 0.041 | +0.138 ± 0.053 | −0.107 ± 0.070 | +0.027 ± 0.028 |
Null; the duplicate-base floor itself reaches ±0.14 within one family of 10 jobs, so single-family leads from 6–10 jobs mean
nothing here.

All 704 screen outputs valid (0 invalid), max user CPU 4.754 s. Nothing reaches the +0.15 % bar.

## Why the gap cannot be reached by this route
- A Lagrange weight needs a target: the long-run orders have the short runs' cost, displacement and position profile, so the
  only "steering" left is toward better edges at the same cost, which is the search problem itself.
- The temperature that matters is the one of the bonus-held glass, not of the true objective; its parameters (plateau T via
  acceptance targets, glue/gap60 strength and timing, quench) are at the class optimum (c15's 57 arms plus my 14 arms,
  two of them resolved on fresh instances). The end game cannot add anything because the record stops growing when the glue
  skeleton freezes (el ≈ 0.75), and a later, slower or rank-selective freeze trades consolidation for exploration at a loss
  or at zero.

## What I would do next (not done)
- The freezing point is the lever: a run whose skeleton freezes later but consolidates as fast (e.g. glue with forgetting so
  that frozen mediocre edges, rank 8–10, can be released without unfreezing the whole skeleton) is the only objective-side
  change the evidence leaves open; my rank-selective version lost because it denied the bonus outright.
- For the fleet: the melt test (TFIX + INIT) is a cheap diagnostic for any new kernel or bonus: it measures how much of the
  plateau's structure is carried by the bonuses.

## Files
- `tools/`: `ana.py` (loader, evaluator, validity), `cmp.py` (decomposition, overlap, displacement), `agents.py` (per-agent
  features), `bypos.py`, `consensus.py`, `ranks.py`, `predict_short.py`, `relink.py`, `melt.py`, `final_tables.py`,
  `screen.py` (paired screens with core rotation), `runq.py` (pinned job queue).
- `v1.cpp` (all switches above; `bin/v3` in the screens), `r3cpu.cpp` (CPU clock), `r3cpu_long.cpp` / `v2long.cpp`
  (`wallSlack=100000` for long runs on a shared machine), `r3trace.cpp`.
- `data/lg3_outputs.tar.xz`: every short and long order, traces, melt runs, screen outputs and logs; `data/final_tables.txt`;
  instance commands and md5 (`gen_cmds.txt`, `inst_md5.txt`; regenerate with `fleet/pv3/gen6.py` from origin/claude/fleet-pv3).
- Nothing here is a solver candidate: no arm passed, so there is no `sol_lg3.cpp`.

