# ub — where can the leaders' +5…8 points exist? Upper bounds on proxy v2 (2026-12-15)

**Bottom line.**
1. **Rigorous relaxation bounds cannot locate 8 points.** The strongest assignment-type bound I could make (`ubx`) is valid
   everywhere I could check. It never falls below a proven optimum. But it is **2–57 % above the true optimum** on the
   15 small and medium instances where the optimum is known exactly. On proxy v2 it leaves **60.2 points of
   "rigorous slack"**: 22.2 on the tests called converged and 38.0 on the others. That number measures the bound's
   looseness, not available points, so the "< 2 points on the converged tests" test cannot be passed with relaxation
   bounds.
2. **Where an exact method works, the slack is tiny.** Exact band DP (state = placed subset of the active window + last
   agent; budget by Lagrangian μ) solves test 12 **exactly on both instances**: optimum 27.103 / 27.740, and sol_g4 at
   4.6 s is 0.18 % / 0.23 % below. Test 20 is bounded to within +0.06 % / +0.28 %. Test 25 exceeds 150 M states.
   Together with pxb's near-exact beam for 25 (gap ≈ 0) and px13's analysis of 13 (≲ 0.5 %), the dense and small tests hold
   **≲ 0.3 points in total**.
3. **Scale check:** sol_g4 on proxy v2, scaled to the judge test by test (judge score × v2 ratio), totals **909.10 at 18.4 s,
   909.82 at 60 s and 910.92 at 300 s** (4.6 s = 905.98). A saturating fit total(t) = T∞ − a·t^(−0.58) through the four
   points gives **T∞ ≈ 911.3**, the same as rank 20 (911.28). The top 20 (911.3–914.0) therefore sit *at or above sol_g4's
   own infinite-time asymptote*. Even unlimited time would not take this annealer to 1st place (914.0). The leaders reach
   orders that g4 does not find at any time scale we can run, worth about +0.1…0.3 % beyond its asymptote. **Corrected
   for the judge's speed (§5.6): 907.6 / 907.7 / 909.4 at judge-equivalent 9.9 / 32 / 161 s, T∞ ≈ 909.3–910.9, so the
   gap to the leaders is 0.4–4.7 points, not ~0.** (The other
   reading, a judge time curve steeper than v2's, is ruled out by section 5: v2's time sensitivity matches the judge's
   on every test within noise.) A solver at the rigorous bound
   would total 906.0 + 60.2 = 966 points. That number is meaningless, because the bound is loose.
4. **Time calibration (section 5).** The judge's TL 1.0 s run agrees with proxy v2's time sensitivity on every usable test
   within noise. That needs two corrections to the coordinator's first comparison: a single 1.0 s run is noisier
   (sd 0.1–0.6 %, not 0.2 %), and **the judge searches ≈ 1.9× faster per second than our 2.1 GHz containers**
   (a = 1.86, CI 1.54–2.32). The only test outside noise is 4, the known CPU starvation. No spec was changed. Practical
   rule: the judge's 4.6 s ≈ local TL 8.6 s. sol_g4 on proxy v2 at TL 7.8 s totals 906.32 (judge 3-run mean 906.46).
   **This lowers item 3's asymptote to T∞ ≈ 909.3–910.9** (§5.6), below rank 20 in every variant.

## 1. Rigorous bounds per test (`ubx.cpp`; proxy v2 instances s1, s2; vs sol_g4 4.6 s, mean of solver seeds 1, 2)

`ubx` = px13's `ub13.cpp` plus four rigorous improvements:
- **(a) forced pairs.** Pairs ordered by precedence or by disjoint tightened windows (hi_a < lo_b) are fixed. Their
  inversion cost is added to the Smith minimum and is never charged again.
- **(b) forced-aware between-charges.** For an adjacency i→j (Smith rank i < j), every k with a rank between them must be
  before i or after j. If one side is forced, the full cost of that side is charged.
- **(c) sharper weights.** A pair {a, b} with rank a < b can be claimed only by the inverted adjacency b→a, a's out-edge,
  and b's in-edge, so wa + 2wb ≤ 1 suffices (ub13 used wa + 4wb ≤ 1). Weights tried: (1, 0), (.5, .25), (.2, .4), (0, .5).
- **(d) Lagrangian budget multiplier** μ ∈ {1, 1.5, 2.5, 5, 12, 40}, plus golden-section search of the ln-tangent point G*.

Unchanged from ub13: edges forbidden by windows/precedence are removed, and the path is relaxed to an assignment.

| test | bound − g4 | ≈ judge points | called converged |
|---|---|---|---|
| 1 | +6.16 % | 3.05 |  |
| 2 | +5.97 % | 2.67 |  |
| 3 | +7.89 % | 2.84 |  |
| 4 | +6.31 % | 2.15 |  |
| 5 | +5.76 % | 1.77 | yes |
| 6 | +8.99 % | 3.58 |  |
| 7 | +8.36 % | 2.80 | yes |
| 8 | +2.35 % | 0.94 | yes |
| 9 | +5.15 % | 1.55 | yes |
| 10 | +14.54 % | 5.73 |  |
| 11 | +5.34 % | 2.57 |  |
| 12 | +0.26 % | 0.07 | yes |
| 13 | +4.70 % | 1.22 | yes |
| 14 | +5.58 % | 2.67 |  |
| 15 | +5.21 % | 2.37 |  |
| 16 | +6.80 % | 2.54 | yes |
| 17 | +5.66 % | 1.94 |  |
| 18 | +6.46 % | 2.00 | yes |
| 19 | +7.82 % | 3.27 |  |
| 20 | +0.17 % | 0.05 | yes |
| 21 | +3.03 % | 1.27 | yes |
| 22 | +5.84 % | 1.79 | yes |
| 23 | +13.65 % | 5.20 |  |
| 24 | +7.24 % | 3.58 | yes |
| 25 | +9.01 % | 2.62 | yes |

Sum: **60.2 points** (converged 22.2, others 38.0). Tests 12 and 20 use the exact DP bound (§2).

**Validity and looseness check** (`ubx` vs proven optima, small and medium tight/pinned instances where the exact band DP
certified sol_g4 optimal): c10_n25 +6.1 %, c10_n80 +7.4 %, c10_n200 +4.6 %, c10_n400 +5.3 %, c12_n25 +6.3/+19 %,
c12_n80 +16/+17 %, c12_n200 +18 %, c11_n25 +14 %, t9_n20 +2.3 %, t9_n100 +27 %, t9_n300 +53 %, t7_n50 +26 %. The bound
is never below the optimum, and it is never tight.

**What the slack is made of** (p14_s1, bound +5.3 %): the relaxed assignment picks S/e 93.7 and R/e 0.065 against g4's
90.4 and 0.096. With uniform random S/R the assignment value is within O(1/n) of the best Hamiltonian path, so subtour
elimination (Held–Karp) would recover almost nothing. The slack is the **cost coupling**: good edges between agents far
apart in Smith order force inversions with every agent whose key lies between. Charged edge by edge this is cheap; in
any real order it is not.

A rigorous incumbent-based pruning (`ubx2`) removes adjacencies whose own forced cost exceeds what an order beating
g4 could afford. It removes **0 of 135,036** edges on p14: no single edge is expensive, only the arrangement is.
Closing this gap needs a relaxation that keeps transitivity of the order (linear-ordering constraints). That is a
research-size project, not done here.

## 2. Exact and near-exact results

| test | instance | method | upper bound | best order | sol_g4 4.6 s (seed 1) | g4 gap |
|---|---|---|---|---|---|---|
| 12 | s1 | exact band DP (max active 43, 107 s) | 27.1032 | 27.1032 (exact, μ = 1) | 27.0555 | 0.18 % |
| 12 | s2 | exact band DP (275 s) | 27.7400 | 27.7400 (exact) | 27.6756 | 0.23 % |
| 20 | s1 | band DP, Lagrangian | 28.7375 | g4's order | 28.6579 | ≤ 0.28 % |
| 20 | s2 | band DP, Lagrangian | 28.7966 | g4's order | 28.7806 | ≤ 0.06 % |
| 25 | s1 | band DP | – (> 150 M states at p = 31) | – | 27.5144 | pxb's near-exact beam: ≈ 0 |
| 7, 24 | s1 | band DP | – (band 90 / cap) | – | | |

The exact optimum on test 12 differs from g4's order mainly in R. The time curve agrees: 60 s gains +0.14 % there.

## 3. Empirical long runs and the scale check

Instance s1 of every test. 4.6 s = mean of solver seeds 1, 2; longer runs are one seed each (per-test noise about ±0.2 %).
Judge-scaled = judge sol_g4 score × (v2 long run / v2 4.6 s).

| test | 18.4 s | 60 s | 300 s | judge pts | judge × ratio(300 s) | +points (300 s) |
|---|---|---|---|---|---|---|
| 1 | +0.45 % | +0.28 % | +0.46 % | 47.90 | 48.12 | +0.22 |
| 2 | +0.46 % | +0.46 % | +0.72 % | 43.47 | 43.78 | +0.31 |
| 3 | +1.02 % | +1.02 % | +1.53 % | 34.60 | 35.13 | +0.53 |
| 4 | +0.40 % | +0.50 % | +0.54 % | 32.94 | 33.12 | +0.18 |
| 5 | +0.49 % | +0.46 % | +0.50 % | 29.86 | 30.01 | +0.15 |
| 6 | +0.35 % | +0.34 % | +0.63 % | 38.08 | 38.32 | +0.24 |
| 7 | +0.08 % | +0.06 % | +0.08 % | 32.09 | 32.12 | +0.03 |
| 8 | +0.18 % | +0.25 % | +0.19 % | 39.73 | 39.80 | +0.07 |
| 9 | +0.37 % | +0.47 % | +0.58 % | 29.38 | 29.55 | +0.17 |
| 10 | +0.60 % | +0.46 % | +0.77 % | 36.59 | 36.87 | +0.28 |
| 11 | +0.14 % | +0.23 % | +0.24 % | 46.86 | 46.97 | +0.11 |
| 12 | +0.02 % | +0.14 % | +0.20 % | 27.48 | 27.54 | +0.06 |
| 13 | +0.16 % | +0.16 % | +0.29 % | 25.42 | 25.49 | +0.07 |
| 14 | +0.42 % | +0.47 % | +0.81 % | 46.60 | 46.98 | +0.38 |
| 15 | +0.52 % | +1.08 % | +0.84 % | 44.28 | 44.65 | +0.37 |
| 16 | +0.15 % | +0.29 % | +0.31 % | 36.06 | 36.17 | +0.11 |
| 17 | +0.60 % | +0.55 % | +0.88 % | 33.23 | 33.52 | +0.29 |
| 18 | +0.48 % | +0.66 % | +0.74 % | 30.00 | 30.22 | +0.22 |
| 19 | +0.45 % | +0.56 % | +0.71 % | 40.20 | 40.49 | +0.29 |
| 20 | +0.00 % | +0.00 % | +0.00 % | 29.28 | 29.28 | +0.00 |
| 21 | +0.39 % | +0.33 % | +0.43 % | 41.16 | 41.34 | +0.18 |
| 22 | +0.24 % | +0.60 % | +0.65 % | 29.80 | 29.99 | +0.19 |
| 23 | +0.03 % | +0.48 % | +0.76 % | 35.55 | 35.82 | +0.27 |
| 24 | +0.07 % | +0.23 % | +0.17 % | 47.67 | 47.75 | +0.08 |
| 25 | +0.43 % | +0.37 % | +0.45 % | 27.75 | 27.87 | +0.12 |
| **total** | 909.10 | 909.82 | 910.92 | 905.98 | 910.92 | **+4.94** |

*This table assumes judge 4.6 s = local 4.6 s. With the measured speed factor (§5.6: judge 4.6 s ≈ local 8.6 s) every
judge-scaled value drops by v2's 4.6 → 8.6 s gain, about 0.2 % (totals 907.6 / 907.7 / 909.4).*

The 300 s gain on the 13 tests called converged is **1.45 points** (5: .15, 7: .03, 8: .07, 9: .17, 12: .06, 13: .07, 16: .11,
18: .22, 20: 0, 21: .18, 22: .19, 24: .08, 25: .12). On the other 12 tests it is **3.49 points**; the largest are 3 (+0.53), 14, 15, 2, 17, 19, 10, 23
and 6. Fit through the totals: T∞ = 911.27, b = 0.58 (sse 0.12 points²). Several tests gain less at 60 s than at 18.4 s
(15, 23 the other way), which is single-seed noise.


## 4. Interpretation of the puzzle

- **What is known with certainty.** On test 12 the exact optimum is 0.2 % above g4. On 20 it is at most 0.06–0.28 % above.
  On 25 (pxb's beam) and 13 (px13's bound plus time curve) it is about the same. These four tests cannot hide more than
  ~0.3 points together.
- **What rigorous bounds cannot tell.** On the other 21 tests no rigorous method here is tighter than +2…+15 %, because
  the cost coupling (Smith-order inversions) is invisible to assignment-type relaxations. So "< 2 points on the
  converged tests" can neither be proven nor refuted rigorously. The empirical slack (300 s) on those 13 tests is 1.45
  points, and the extrapolated infinite-time slack is ≈ 1.8 points.
- **Where the leaders' points must be.** Our total would rise to ≈ 911 with 65× the time, which is the bottom of the
  top 20. The leaders are +5.3…8 above 906. That means our infinite-time quality plus ~0…2.7 points that g4 never
  reaches. By the per-test 300 s gains, about 70 % of whatever g4 can still find is on 1, 2, 3, 4, 6, 10, 11, 14, 15, 17,
  19, 23. So the coordinator's reading holds empirically, though not rigorously: the leaders' lead is our
  infinite-time quality, mostly on the loose and mid tests, plus a small extra that needs a different search, not more
  time. The flat totals between 18 s and 300 s (+1.8 points for 16× the time) say the same: this annealer saturates
  near 911.
- **(3) Digging into a converged test with slack.** None qualifies. Every large rigorous slack is a looseness artefact:
  the bound's assignment picks long-range edges whose inversion cost no order can avoid. Where the bound is exact (12,
  20) the slack is small, and the exact optimum on 12 differs from g4 only in a few local edges (mostly R).

## 5. Time-sensitivity calibration of proxy v2 against the judge's TL 1.0 s run

Judge: sol_g4 at TL 1.0 s (one run, 900.19, test 4 CPU-starved) and at 4.6 s (three runs: 906.00, 906.56, 906.82).
Proxy v2: sol_g4 at TL 0.4, 0.6, 0.8, 1.0, 1.25, 1.6, 2.2, 4.6 and 7.8 s × solver seeds 1, 2 × all 100 instances:
1,800 runs, all valid (zero_or_invalid = 0). Also the judge's 0.2 s probe solver (`probes/probe5.cpp`,
`fleet/pv2/mkprobe_t.sh`) at 0.15–0.6 s.
Analysis: `fleet/pv2/timecal.py`, output `fleet/pv2/timecal.txt`. Per test, v2's mean log score is fitted as
L(T) = L∞ − A·T^(−b). The z-scores use v2's own noise model: single-run sd near 1 s (pooled over TL 0.8–2.2), 4.6 s run sd,
instance-to-instance sd of the gain and curve-fit residual. The judge's 4.6 s run sd from its three runs matches v2's on
23 tests (rms 0.15 % vs 0.14 %). On the sparse-S tests 10 and 23 it is about twice v2's (0.74 / 0.76 % vs 0.31 / 0.36 %),
because the third run scored +1.2 / +1.3 % above the other two on both.

1. **A 1.0 s run is noisier than 0.2 %.** On v2 a single sol_g4 run near 1 s has sd 0.1–0.6 % (23: 0.59 %, 10: 0.46 %).
   That is 2–3× its 4.6 s sd. The gain also varies between instances (10: 0.7 %).
2. **Same TL on both sides, v2 is more time-sensitive on 16 of 22 usable tests** (mean +0.16 percentage points; χ² 32.7 on
   21 dof). **One global speed factor removes this.** With judge t s ≡ local a·t s, a = **1.86** (68 % CI 1.54–2.32),
   χ² 19.3 on 21 dof; a = 1 is 3.7 σ worse. This container is a KVM Xeon @ 2.1 GHz. Four concurrent solvers cost each
   other only 6 % (fixed-iteration timing at P = 1/2/4: 1.63/1.66/1.75 s), so the factor is the judge's faster core, not
   our parallel benchmarking. Per family: loose tests a = 1.49 (1.23–1.86); mid/constrained a = 4.1 (2.5–6.0).
   The difference is suggestive but not significant (Δχ² 3.8).
3. **Independent check with the 0.2 s probe scores.** Same-TL comparison gives a ≈ 0.8, because input parsing (~0.1 s at
   n = 500) eats half of a 0.2 s run. The model T_local = o + s·(t − r·o) (o = measured local setup time per test) fits
   both judge data sets together: s = 2.7, r = 1.7 (judge setup ≈ 1.7× ours), χ² 31.4 on 43 dof (identical machines:
   57.2). Every test fits at 0.2 s except 13, whose judge score at 0.2 s (23.35, −8.4 %) is below what v2's gen13 gives
   with zero search (24.19 at 0.09 s, −4.9 %). The judge's test 13 starts from a worse initial order, which matters only
   in the first ~0.2 s (at 1.0 s, z = −1.4).
4. **Score check at the corrected TL.** sol_g4 on v2 at TL 7.8 s totals **906.32** vs the judge's 906.46 (v2 at 4.6 s:
   904.67). Fitted on TL ≤ 4.6 s, the curve predicted the measured 4.6 → 7.8 s gain within 0.09 % rms (bias +0.035 %).
5. **Per test, no v2 difficulty model is wrong beyond noise.** After the speed factor every test has |z| < 2 except 4,
   the known starvation. v2 puts the judge's effective search on test 4 at 0.52 local s ≈ 0.28 judge s.
   - The coordinator's raw flags (23 +1.36, 6 +0.72, 3 −0.79 percentage points; two 4.6 s runs) become 23 +0.93, 6 +0.69 and
     3 −0.73 points with three runs. Their raw z are −1.1, −1.8 and +1.6, and after the speed factor 0.0, −0.5 and +1.8.
   - **Test 3 (z = +1.8)** is the largest remaining deviation: the judge gains 2.2 % from 1.0 to 4.6 s, v2 1.4 %. No
     generator change makes v2's test 3 more time-sensitive. At the speed-corrected pair 1.6 → 7.3 s
     (`fleet/pv2/tvar2.sh`; baseline 1.29 %): wdist=exp 1.07 %, wdist=pow:3 1.22 %, span=0.05 1.31 %, wcen=smith 1.44 %.
     At 1.0 → 4.6 s (baseline 1.43 %): OP=unif 1.44 %, pin=0.05 1.51 %. Four of the six also put the 4.6 s score
     2.1–4.3 % below the judge's (baseline −0.9 %). Its 0.2 s probe point fits (z = 0.0). The judge's test-3 run maps to
     0.88 local s against an expected 1.86. Starved test 4 maps to 0.52 s, and the two tests ran back to back. If the
     judge's time report for test 3 at TL 1.0 is low, test 3 was starved too.
   - **I changed no spec.** v2 stays as published (b96427d).
6. **Consequence for g4's asymptote (correcting §3 and the bottom line).** §3 scaled the judge's 4.6 s score by v2's
   ratio long run / 4.6 s. With the speed factor the right denominator is v2 at 4.6·a ≈ 8.6 s local. Judge-scaled totals
   (3-run judge mean, `tinf.py`) at judge-equivalent 9.9 / 32 / 161 s are **907.60 / 907.70 / 909.42**; at a = 1 they were
   909.58 / 909.68 / 911.40. Four points cannot fix the decay exponent b: b = 0.58 gives **T∞ = 909.3**, b = 0.5 gives
   909.5 and b = 0.3 gives 910.5. Per-test power laws through each test's 0.4–300 s curve give 910.9; at a = 1 the same
   fits give 911.5–913.2 and 912.5. **The corrected asymptote, 909.3–910.9, is below rank 20 (911.28) in every variant.**
   Since every test's time curve matches the judge's within noise, the conclusion transfers test by test, and it gets
   stronger: the leaders (911.3–914.0) are 0.4–4.7 points above what g4 reaches with unlimited time.
   The open directions are 3 (judge curve steeper, z = +1.8) and 10/23 (judge 4.6 s outcomes spread 2× wider than v2's).
   On those three tests the judge may have more upside than v2 shows.

Columns: judge gain 1.0 → 4.6 s (3-run mean); judge 4.6 s run sd from 3 runs / v2's; v2 gain over the same TL pair,
measured; v2 single-run sd near 1 s; z at a = 1; v2 gain for the speed-corrected pair (1.86 → 8.56 s, fitted curve);
z at a = 1.86; the local time whose gain to 8.56 s equals the judge's (expected 1.86 if v2 is right); z of the 0.2 s
probe point under the setup+speed model.

| test | judge gain 1.0→4.6 s | judge 4.6 s sd (3 runs) / v2 | v2 gain, same TL | v2 1-run sd | z (a=1) | v2 gain, TL×1.86 | z | local s = judge 1.0 s | z probe 0.2 s (b) | verdict |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | +0.83 % | 0.08 / 0.07 | +0.78 % | 0.20 | +0.2 | +0.48 % | +1.2 | 1.09 | -0.5 | ok |
| 2 | +0.88 % | 0.28 / 0.11 | +0.79 % | 0.21 | +0.3 | +0.50 % | +1.6 | 1.09 | +0.4 | ok |
| 3 | +2.16 % | 0.21 / 0.08 | +1.43 % | 0.32 | +1.6 | +1.40 % | +1.8 | 0.88 | -0.0 | ok |
| 4 | +1.43 % | 0.25 / 0.10 | +0.70 % | 0.20 | +2.2 | +0.48 % | +2.8 | 0.52 | +0.1 | judge run CPU-starved (v2 says ≈0.45 local s of search) |
| 5 | +0.35 % | 0.18 / 0.16 | +0.68 % | 0.20 | -1.4 | +0.53 % | -0.8 | 2.83 | -1.0 | ok |
| 6 | +0.98 % | 0.26 / 0.26 | +1.67 % | 0.28 | -1.8 | +1.15 % | -0.5 | 2.19 | +0.3 | ok |
| 7 | +0.04 % | 0.01 / 0.09 | +0.17 % | 0.13 | -0.9 | +0.14 % | -0.7 | 5.35 | -0.3 | ok |
| 8 | +0.09 % | 0.02 / 0.05 | +0.34 % | 0.09 | -2.0 | +0.21 % | -1.2 | 3.89 | +1.3 | ok |
| 9 | +0.42 % | 0.22 / 0.21 | +0.56 % | 0.19 | -1.0 | +0.55 % | -0.6 | 2.54 | +0.8 | ok |
| 10 | +2.31 % | 0.74 / 0.31 | +2.13 % | 0.46 | +0.1 | +1.42 % | +1.0 | 1.15 | +0.9 | ok |
| 11 | +0.66 % | 0.07 / 0.12 | +0.43 % | 0.24 | +0.9 | +0.32 % | +1.4 | 0.74 | -0.3 | ok |
| 12 | +0.03 % | 0.10 / 0.10 | +0.37 % | 0.16 | -1.6 | +0.25 % | -1.2 | 6.64 | +0.4 | ok |
| 13 | +0.19 % | 0.08 / 0.04 | +0.45 % | 0.08 | -2.7 | +0.31 % | -1.4 | 3.04 | judge 0.2 s score below v2's zero-search start | ok |
| 14 | +0.84 % | 0.09 / 0.06 | +0.79 % | 0.22 | +0.0 | +0.66 % | +0.7 | 1.39 | +0.4 | ok |
| 15 | +0.87 % | 0.20 / 0.22 | +1.20 % | 0.25 | -0.9 | +0.77 % | +0.4 | 1.63 | +0.2 | ok |
| 16 | +0.15 % | 0.12 / 0.17 | +0.43 % | 0.17 | -0.9 | +0.23 % | -0.4 | 2.70 | +0.6 | ok |
| 17 | +0.79 % | 0.18 / 0.15 | +1.02 % | 0.25 | -0.7 | +0.76 % | +0.1 | 1.80 | -0.0 | ok |
| 18 | +0.40 % | 0.15 / 0.16 | +0.81 % | 0.25 | -1.8 | +0.73 % | -1.2 | 3.38 | -1.7 | ok |
| 19 | +0.51 % | 0.15 / 0.21 | +0.83 % | 0.26 | -0.7 | +0.52 % | -0.0 | 1.88 | -1.5 | ok |
| 20 | +0.00 % | 0.00 / 0.00 | +0.01 % | 0.01 | -0.7 | +0.01 % | -0.3 | 7.18 | – | solved, no information |
| 21 | +0.22 % | 0.05 / 0.09 | +0.34 % | 0.14 | -0.9 | +0.27 % | -0.4 | 2.38 | +0.1 | ok |
| 22 | +0.69 % | 0.07 / 0.15 | +0.79 % | 0.22 | -0.7 | +0.67 % | +0.1 | 1.79 | -0.6 | ok (judge run possibly starved) |
| 23 | +1.42 % | 0.76 / 0.36 | +2.35 % | 0.59 | -1.1 | +1.43 % | -0.0 | 1.88 | +0.4 | ok |
| 24 | +0.28 % | 0.06 / 0.09 | +0.33 % | 0.17 | +0.4 | +0.17 % | +0.5 | 0.90 | +0.1 | ok |
| 25 | +0.28 % | 0.02 / 0.11 | +0.29 % | 0.21 | -0.4 | +0.24 % | +0.1 | 1.66 | -0.1 | ok |

**What this means for the fleet.** The judge's 4.6 s is ≈ 8.6 s of our container time. v2 at TL 4.6 s here is a judge run
of ~2.5 s. That is a fine stand-in for score comparisons (−0.2 % total), but anything time-dependent should also be
checked at TL ≈ 8.6 s: cooling schedule, restarts, quench length, or a change that only speeds convergence. Gains from
faster convergence look larger locally than they will be on the judge.

## Files

`ub13.cpp` (px13's, unchanged) · `ubx.cpp` improved rigorous bound (`UBV=1` prints each μ/weight combination) · `ubx2.cpp`
plus incumbent-based pruning (`INC=order`) · `slack.py`/`slack.txt` per-test table · `ubx_v2.txt` bounds per instance ·
`ub_exact.txt` exact DP values · `tot300.py` 300 s scale check · `band_*.log` DP logs. The exact DP is `../bb2/band.cpp`.
Long-run solutions on instance s1 (4.6/7.8 s × 2 seeds, 18.4/60/300 s): `longsol/` (see `longsol/README.md`). `tinf.py`
speed-corrected asymptote. Time calibration (section 5): `../pv2/timecal.py` → `../pv2/timecal.txt` (judge data in
`../pv2/tjudge.py`), `../pv2/tvar2.sh`
(variant tester at speed-corrected TLs), `../pv2/mkprobe_t.sh` (0.2 s probe solver with TL from env).
