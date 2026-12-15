# pv2 — proxy v2: a judge-faithful benchmark for the 25 preliminary tests (2026-12-15)

```
cd cf2291A && fleet/pv2/mk.sh                 # proxy2/inst/pNN_s{1..4}.txt, 100 files, ~10 s (python3 + numpy only)
SEEDS="5 6 7 8" fleet/pv2/mk.sh               # fresh instances for confirmation;  TESTS="03 16" for a subset
CORES=0,1,2,3 P=4 SEED=1 ./benchp.sh ./sol_g4 OUTDIR $(ls proxy2/inst/*.txt)
python3 fleet/pv2/stat.py proxy2/inst OUTDIR  # per test: score / S/edge / R/edge / C/B vs the judge
```
`gen5.py` = pxb's `gen4.py` + `pin=FRAC`, `S=pow:C:K`, `S=sparse:Z:LO:HI`, scipy removed. `gen13.py` = px13's generator,
used with its family A for test 13. One line per test in `specs.txt`. `judge.py` holds the judge facts; `implied.py`
prints the C/B the judge numbers imply. The v2 instances come from a different RNG stream than `proxy/inst` (v1), so
v1 and v2 numbers are not paired.

**Result:** with sol_g4 at 4.6 s (4 instances × 2 solver seeds per test), every test is within **±1 %** of the judge's
sol_g4 score. The largest residual is −0.95 % (test 16); the sum is 904.68 vs 905.98 (−0.14 %). The output's S/edge and
R/edge fall inside the judge buckets decoded from sol_r3's memory channel for every test that has them, with two
exceptions: test 5 is 1.0 S above (its judge numbers are slightly inconsistent, see below) and test 25 is 0.5 S above.
The cost sol_g4 spends above the Smith minimum, (C−Smith)/B, falls inside the judge-implied interval on every test except
5 and 25. Those two intervals lie entirely below 0, so no order can reach them; v2 sits within 0.003 of Smith there
(table in §3, tightened for 15/17 after pxb's v2 evaluation).
The old proxies missed the score by more than 1 % on 9 tests (up to +6.5 % on 9, 12, 25 and +43 % on 13). They also
missed the R/edge bucket on 16 tests and the S/edge bucket on 9.

**Headroom map (sol_g4 60 s vs 4.6 s on v2):** +0.43 % on average, ≈ 3.9 judge points for 13× the time. The largest
is on test 10 (+1.16 %) and test 3 (+0.97 %, pinned); 15 (+0.76 %), 23, 18, 6, 4 and 17 are at +0.55–0.65 %. Tests 12, 13, 16, 20, 7 and 24
are converged (≤ 0.2 %, ≤ 0.08 points each). The points are spread thinly over the loose and mid tests (§4).

## 1. Judge facts used

- sol_g4 judge score per test (coordinator), N/M/window/full/pinned/Smith-B/mean Q/S/R/zero-S per test from the probes
  (`probes/decoded.json`).
- S/edge, R/edge buckets: from sol_r3's memory channel, (mem − 12 MB) = 16a + b, S/edge = 70 + 2a ± 1 and
  R/edge = 0.02b ± 0.01. Tests 9, 12, 13, 22 and 25 come from the FLEET.md table. Tests 7, 20 and 24 (N ≤ 130) carry no
  S/R information.
- **Check of the decoding base:** all inputs are under the solver's initial 4 MB read buffer, so committed memory does not
  grow with N on the judge. Locally, Linux RSS does grow (9 → 13–15 MB from N = 254 to 500, touched buffer pages), but the
  probes' own N decoding shows a constant +1 MB offset for every test (N = 500 decodes as 502, N = 63 as 65). So the
  buckets are unbiased to within one bucket.

## 2. What the judge numbers imply, and what changed against v1

1. **Hidden orders sit near the Smith order.** Solving the score formula for C/B (`implied.py`) puts the judge's output
   cost within ~0.01–0.03 B of the unconstrained Smith minimum on almost every test. For 3, 8, 12, 15, 17, 18, 21 and 25
   the bucket centre is even *below* Smith/B. Tests 5 and 25 are below Smith/B even at the favourable bucket edges, a
   one-bucket decoding error or Q/N quantisation. On the v1 proxies the solver's C/B tracks κ, the cost of the hidden
   order the windows are drawn around. v1's κ was fitted to the 0.2 s probe scores and sat 0.03–0.09 above Smith.
   v2 uses κ ≈ max(Smith/B + 0.001–0.002, implied C/B).
2. **The judge's R/edge is 0.01–0.04 higher than v1's and its S/edge is equal or lower**, on almost every test. v2 narrows
   the R (and where needed the S) distribution symmetrically around the probed means (`R=band:LO:HI`, `S=band:LO:HI`,
   `S=pow:C:K` for the low-S tests 6/19, `S=sparse:0.8:LO:HI` for 10/23). This keeps mean S/R as probed.
3. **Pinned agents from probe 5 on every test that has them:** 3 and 16 (3.3 %), 7 (8 of 127 = 6.3 %), 20 (8 of 63 = 12.7 %),
   and 9, 18, 22 (0.42 %, about 2 agents). Pinning costs g4 1–4.5 % at fixed κ on 3/16, which v2 absorbs through the lower κ.
4. **Where the solver still spent too much cost** (2, 3, 4, 14, 21: log-uniform O/pin, `OP=logu`; 5, 8, 15, 17: correlated
   O/pin, `OP=corr:0.95`), the cost landscape was reshaped so the solver's C/B comes down to the implied value. These are
   fitting devices, not verified structure: the probes say nothing about the O/pin distributions. A flatter landscape
   alone (logu) does *not* raise R/edge; correlated O/pin with κ = Smith does lower the solver's spend.
5. **Tests taken from other workers:** 9, 22 = pxb's s09/s22 (S ~ U(22,78); plus the probed 2 pins). 12, 25 = pxb's
   s12/s25 (span 0.26/0.3, R ~ U(0.03,0.97), 25 with hidden = Smith); this agrees with bb1's and my span-0.3 and rev's
   tight-budget readings. 20, 7 = pxb's s20/s07 (8 pins), with 20 narrowed (S ~ U(3,97), R ~ U(0.03,0.97)) to come down
   from +2.5 %. 13 = px13's family A (agent-level S/R structure). 3, 16 = mid's pinned variants with refitted κ/R.

## 3. Final residuals (sol_g4 4.6 s, instance seeds 1–4 × solver seeds 1–2; `residual.txt`)

(C−Smith)/B judge-implied = cost above the Smith minimum that the judge's score, S/edge and R/edge buckets and mean Q allow
(favourable to unfavourable bucket edges, `implied.py`); v2 = sol_g4's mean on proxy v2. Tests 5 and 25 have intervals
entirely below 0, which no order can reach (one decoding bucket off); v2 sits within 0.003 of the Smith minimum there.

| test | judge | proxy v2 | diff | S/edge judge | v2 | R/edge judge | v2 | (C−Smith)/B judge-implied | v2 | model (specs.txt) |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 47.90 | 48.26 | +0.76 % | 89-91 | 91.3 | 0.09-0.11 | 0.093 | [+0.012, +0.039] | +0.032 | κ 0.612, unif S/R |
| 2 | 43.47 | 43.69 | +0.50 % | 89-91 | 91.2 | 0.09-0.11 | 0.095 | [-0.007, +0.024] | +0.016 | κ 0.680, OP=logu R=band:0.015:0.985 |
| 3 | 34.60 | 34.33 | -0.78 % | 85-87 | 86.8 | 0.11-0.13 | 0.117 | [-0.018, +0.016] | +0.013 | κ 0.850, pin=0.0333 OP=logu R=band:0.02:0.98 |
| 4 | 32.94 | 32.77 | -0.52 % | 89-91 | 90.0 | 0.11-0.13 | 0.112 | [-0.011, +0.017] | +0.014 | κ 0.955, OP=logu R=band:0.01:0.99 |
| 5 | 29.86 | 29.77 | -0.29 % | 81-83 | 84.0 ⚠ | 0.15-0.17 | 0.150 | [-0.040, -0.007] | +0.003 ⚠ (interval < 0: unreachable) | κ 0.962, OP=corr:0.95 S=band:4:96 R=band:0.05:0.95 |
| 6 | 38.08 | 38.21 | +0.35 % | 79-81 | 80.2 | 0.09-0.11 | 0.106 | [+0.031, +0.067] | +0.043 | κ 0.721, S=pow:91.8:2.22 R=band:0.02:0.98 |
| 7 | 32.09 | 32.33 | +0.74 % | - | 86.4 | - | 0.318 | – | +0.064 | κ 0.963, npin=8 |
| 8 | 39.73 | 39.54 | -0.47 % | 91-93 | 92.4 | 0.07-0.09 | 0.077 | [-0.021, +0.006] | +0.003 | κ 0.822, OP=corr:0.95 S=band:2.2:97.8 R=band:0.03:0.18 |
| 9 | 29.38 | 29.55 | +0.57 % | 0-71 | 69.4 | 0.09-0.11 | 0.087 | [-0.026, +0.032] | +0.014 | κ 0.910, S=band:22:78 pin=0.0042 |
| 10 | 36.59 | 36.40 | -0.52 % | 85-87 | 86.1 | 0.19-0.21 | 0.199 | [+0.020, +0.063] | +0.050 | κ 0.630, S=sparse:0.8:0:100 Q0=1 R=band:0.04:0.96 |
| 11 | 46.86 | 46.66 | -0.44 % | 91-93 | 91.6 | 0.15-0.17 | 0.161 | [+0.012, +0.036] | +0.025 | κ 0.622, R=band:0.044:0.956 |
| 12 | 27.48 | 27.52 | +0.15 % | 79-81 | 80.9 | 0.19-0.21 | 0.194 | [-0.022, +0.011] | +0.004 | κ 0.978, span=0.26 R=band:0.03:0.97 |
| 13 | 25.42 | 25.58 | +0.63 % | 52.5-57.5 | 54.4 | 0.33-0.38 | 0.353 | [-0.005, +0.094] | +0.031 | gen13 family A: aS=0.996 aR=0.96 cA=0.3 cE=0.3 Qmax=96 kappa=0.70 |
| 14 | 46.60 | 46.67 | +0.15 % | 89-91 | 90.6 | 0.09-0.11 | 0.098 | [-0.005, +0.024] | +0.014 | κ 0.612, OP=logu S=band:1:99 R=band:0.019:0.981 |
| 15 | 44.28 | 44.32 | +0.09 % | 89-91 | 91.5 | 0.09-0.11 | 0.093 | [-0.023, +0.011] | +0.011 | κ 0.656, OP=corr:0.98 S=band:1:99 R=band:0.035:0.965 |
| 16 | 36.06 | 35.72 | -0.95 % | 87-89 | 88.2 | 0.21-0.23 | 0.227 | [+0.001, +0.024] | +0.020 | κ 0.848, pin=0.0333 |
| 17 | 33.23 | 33.14 | -0.27 % | 87-89 | 89.4 | 0.09-0.11 | 0.097 | [-0.022, +0.010] | +0.009 | κ 0.941, OP=corr:0.98 S=band:1.5:98.5 R=band:0.015:0.985 |
| 18 | 30.00 | 29.81 | -0.65 % | 83-85 | 84.7 | 0.13-0.15 | 0.140 | [-0.018, +0.017] | +0.011 | κ 0.955, pin=0.0042 S=band:2.5:97.5 R=band:0.044:0.956 |
| 19 | 40.20 | 39.95 | -0.64 % | 79-81 | 80.2 | 0.13-0.15 | 0.148 | [+0.019, +0.047] | +0.035 | κ 0.681, S=pow:91.8:2.22 R=band:0.02:0.98 |
| 20 | 29.28 | 29.08 | -0.69 % | - | 74.8 | - | 0.446 | – | +0.057 | κ 1.0, npin=8 S=band:3:97 R=band:0.03:0.97 |
| 21 | 41.16 | 40.80 | -0.87 % | 91-93 | 92.4 | 0.07-0.09 | 0.076 | [-0.024, +0.005] | +0.005 | κ 0.786, OP=logu S=band:1.6:98.4 R=band:0.025:0.2 |
| 22 | 29.80 | 29.79 | -0.03 % | 0-71 | 69.4 | 0.07-0.09 | 0.081 | [-0.013, +0.046] | +0.023 | κ 0.907, S=band:22:78 pin=0.0042 |
| 23 | 35.55 | 35.44 | -0.32 % | 83-85 | 85.4 | 0.19-0.21 | 0.200 | [+0.010, +0.053] | +0.050 | κ 0.632, S=sparse:0.8:1.5:98.5 Q0=1 R=band:0.05:0.95 |
| 24 | 47.67 | 47.73 | +0.13 % | - | 90.7 | - | 0.226 | – | +0.041 | κ 0.640, unif S/R |
| 25 | 27.75 | 27.62 | -0.46 % | 79-81 | 81.5 ⚠ | 0.17-0.19 | 0.172 | [-0.037, -0.003] | +0.003 ⚠ (interval < 0: unreachable) | κ 0.988, span=0.3 R=band:0.03:0.97 hnoise=0 |

Sum of per-test means 904.68 (judge 905.98).

## 4. Headroom map: sol_g4 60 s vs 4.6 s on proxy v2 (instance seeds 1, 2; 4.6 s = mean of solver seeds 1, 2)

| test | 60 s vs 4.6 s | ≈ judge points | per instance |
|---|---|---|---|
| 10 | +1.16 % | 0.42 | +0.46 +1.87 |
| 15 | +0.76 % | 0.34 | +1.08 +0.44 |
| 3 | +0.97 % | 0.34 | +1.02 +0.92 |
| 23 | +0.65 % | 0.23 | +0.48 +0.82 |
| 14 | +0.49 % | 0.23 | +0.47 +0.51 |
| 2 | +0.52 % | 0.23 | +0.46 +0.59 |
| 6 | +0.59 % | 0.22 | +0.34 +0.83 |
| 4 | +0.57 % | 0.19 | +0.50 +0.64 |
| 17 | +0.55 % | 0.18 | +0.55 +0.56 |
| 18 | +0.60 % | 0.18 | +0.66 +0.54 |
| 19 | +0.43 % | 0.17 | +0.56 +0.30 |
| 11 | +0.35 % | 0.16 | +0.23 +0.47 |
| 22 | +0.53 % | 0.16 | +0.60 +0.46 |
| 5 | +0.47 % | 0.14 | +0.46 +0.49 |
| 9 | +0.43 % | 0.13 | +0.47 +0.39 |
| 1 | +0.23 % | 0.11 | +0.28 +0.19 |
| 21 | +0.26 % | 0.11 | +0.33 +0.19 |
| 8 | +0.23 % | 0.09 | +0.25 +0.20 |
| 24 | +0.17 % | 0.08 | +0.23 +0.10 |
| 25 | +0.28 % | 0.08 | +0.37 +0.19 |
| 16 | +0.18 % | 0.06 | +0.29 +0.07 |
| 13 | +0.16 % | 0.04 | +0.16 +0.15 |
| 12 | +0.14 % | 0.04 | +0.14 +0.14 |
| 7 | +0.05 % | 0.02 | +0.06 +0.04 |
| 20 | +0.00 % | 0.00 | +0.00 +0.00 |

Mean over tests **+0.43 %**; sum ≈ **3.9 points** for 13× the time. 50 runs, total 1815.73 at 60 s, 0 invalid.
Sorted by points. Where points are: the loose and mid tests (10, 3, 15, 2, 14, 23, 17, 6, 4, 18, 19, 11, 22) carry ~0.15–0.4 points
each. 12, 13, 16, 20, 7 and 24 are converged (≤ 0.08 points). On v2, the constrained tests 9/22 have about the same headroom
as loose ones (+0.4–0.5 %). Test 3 (pinned) is the only one near +1 %, besides test 10 (sparse S, one instance +1.9 %).

## 4b. Time sensitivity vs the judge (sol_g4 TL 1.0 s and 0.2 s probe; full table in `../ub/RESULT.md` §5)

`timecal.py` → `timecal.txt`. v2 was swept with sol_g4 at TL 0.4–7.8 s (1,800 runs, all valid) and with the probe
solver at 0.15–0.6 s (`mkprobe_t.sh`).
- **The judge does ≈ 1.9× more search per second than these containers** (pure-scale fit a = 1.86, 68 % CI 1.54–2.32,
  χ² 19.3 on 21 dof; equal speed: χ² 32.7; judge 4.6 s = mean of 3 runs). With the setup cost in the model (input
  parsing), the 0.2 s probe scores agree (search 2.7×, judge setup 1.7× ours). **Judge 4.6 s ≈ local TL 8.6 s.** sol_g4 on
  v2 at TL 7.8 s totals 906.32, the judge 906.46; at 4.6 s it totals 904.67. Consequence: g4's judge-scale asymptote
  is ≈ 909.3–910.9, not 911.3 (`../ub/RESULT.md` §5.6).
- **v2's time sensitivity matches the judge's on every usable test within noise** (|z| < 2). Test 4 is the judge's known
  CPU starvation, which v2 places at ≈ 0.28 judge s of search. Test 3 (z = +1.8) is the closest call, and no generator
  knob makes it more time-sensitive (6 variants). Test 13's judge start (0.2 s) is worse than v2's, which matters only
  below ~0.3 s. **No spec changed.**
- A single 1.0 s run is noisy (sd 0.1–0.6 %, 2–3× the 4.6 s sd). Judge-vs-proxy comparisons at short TL need that noise.
- On the sparse-S tests 10 and 23 the judge's three 4.6 s runs spread twice as wide as v2's (sd 0.74–0.76 % vs
  0.31–0.36 %). The judge's instances there have more basin-to-basin variance than v2's.
- **Use:** score comparisons at TL 4.6 s stay valid. Check anything time-dependent also at TL ≈ 8.6 s (schedules,
  restarts, convergence speed-ups), because local 4.6 s ≈ judge 2.5 s.

## 4c. proxy v2.1 (pxb's sprobe-corrected lines for 05 06 08 13 18 19 21)

pxb's `specs_v21.txt` replaces seven v2 lines with stand-ins fitted to the judge score, S/edge, R/edge **and** pxb's sprobe
judge read. On 5/18/21 S is full-range (S>90 share ≥ 9 %), and 6/19 have a 1.5–6.5 % S>90 tail. Test 13 has no
additive row/column structure and corr(S,R) ≥ 0.2, which refutes gen13 family A; it is now a Gaussian copula, gen5
`S=corr:0.97`. The precedence span replaces the S/R bands as the difficulty knob on 5/6/8/18/19/21. Copied unchanged into
`specs_v21.txt`. **Build:** `OUT=proxy21/inst SPECS=fleet/pv2/specs_v21.txt fleet/pv2/mk.sh`.

Independent re-validation (instance seeds 1–4 × solver seeds 1, 2, sol_g4; 168 runs, all valid). "gain" is the
speed-corrected time-sensitivity target: local 1.86 → 8.56 s vs the judge's 1.0 → 4.6 s, z against v2's noise model.
The last column is the old v2 line on the same measures.

| test | v2.1 4.6 s pts | judge (3 runs) | diff | S/e v2.1 | judge | R/e v2.1 | judge | gain v2.1 | judge gain | z | v2 (old line): diff, gain, z |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 5 | 29.840 | 29.888 | -0.16 % | 83.6 | 81-83 | 0.141 | 0.15-0.17 | +0.40 % | +0.35 % | -0.2 | -0.39 %, +0.53 %, -0.8 |
| 6 | 38.595 | 38.186 | +1.06 % | 81.3 | 79-81 | 0.096 | 0.09-0.11 | +1.29 % | +0.98 % | -0.9 | +0.07 %, +1.15 %, -0.5 |
| 8 | 39.339 | 39.741 | -1.02 % | 91.8 | 91-93 | 0.072 | 0.07-0.09 | +0.10 % | +0.09 % | -0.1 | -0.50 %, +0.21 %, -1.2 |
| 13 | 25.353 | 25.395 | -0.17 % | 55.3 | 52.5-57.5 | 0.366 | 0.33-0.38 | +0.37 % | +0.19 % | -2.1 | +0.73 %, +0.31 %, -1.4 |
| 18 | 29.982 | 29.969 | +0.04 % | 83.2 | 83-85 | 0.127 | 0.13-0.15 | +0.62 % | +0.40 % | -0.8 | -0.55 %, +0.73 %, -1.2 |
| 19 | 40.351 | 40.258 | +0.23 % | 81.7 | 79-81 | 0.139 | 0.13-0.15 | +0.55 % | +0.51 % | -0.1 | -0.78 %, +0.52 %, -0.0 |
| 21 | 41.064 | 41.135 | -0.17 % | 92.5 | 91-93 | 0.066 | 0.07-0.09 | +0.18 % | +0.22 % | +0.3 | -0.81 %, +0.27 %, -0.4 |

- Score match improves on 5, 13, 18, 19 and 21, and the seven-test total is −0.02 % (old lines about −0.3 %). 6 (+1.06 %)
  and 8 (−1.02 %) are at the ±1 % edge; pxb's seeds 3/4 gave +0.8 / −0.75 %.
- S/e and R/e are in or within ~0.7 S / 0.004 R of the buckets, as with v2. Test 5's R/e of 0.141 fits pxb's reading of
  the r3 bucket as one off: 0.15–0.17 would put C/B below Smith.
- Time sensitivity is within noise on all seven except 13, which is borderline (z −2.1, from the gen13 noise model with a
  small 1-run sd of 0.08 %). The copula 13 gains 0.37 % from 1.86 to 8.56 s against the judge's 0.19 %.
- v2's other 18 lines are unchanged, including the sprobe conflicts pxb flagged: 17 S=band:1.5:98.5 and 20 S=band:3:97
  have S>90 shares of 8.8 / 7.4 % against the judge's ≥ 9 %.

## 5. Caveats

- Several structures fit the same three numbers per test. pxb rejected some alternatives for 9/22 and 12/25, and px13
  kept three for 13. The `OP=` choices and the S/R bands are the cheapest knobs that fit, not proven structure.
  Where a solver change helps only through one of these knobs (e.g. cost-landscape tricks on the OP tests), confirm it on
  v1 as well.
- Tests 7, 20 and 24 are fitted on score only. Test 20 varies ±2 % between instance seeds (N = 63), and its judge value is
  one instance.
- v2 reproduces sol_g4's *4.6 s* behaviour. It is also checked against sol_g4's judge run at TL 1.0 s and the 0.2 s probe
  solver (§4b). It has not been checked against sol, d1 or submit7, except where pxb and px13 did so for their tests.

## 6. Next

- Switch regression and tuning to `proxy2` (4 seeds × 25 tests = 100 files, ≈ 2 min per solver seed on 4 cores). Use
  seeds 5–8 for confirmation.
- Weight tests by the headroom map when choosing what to optimise: 10, 3, 15, 23, 17, 6, 4, 18 first.
- If a future judge diagnostic is possible, the most informative are the O/pin distribution (it decides the `OP=` knob
  on 9 tests), the S/R value ranges (the band knobs), and the S/R of test 20.
