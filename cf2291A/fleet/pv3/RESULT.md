# pv3 — proxy v3: the stand-ins re-fitted at the judge-equivalent budget (2026-12-16)

Branch `claude/fleet-pv3`, directory `cf2291A/fleet/pv3/`. Build: `OUT=proxy3/inst SPECS=fleet/pv3/specs_v3.txt fleet/pv3/mk_v3.sh`
(8 instance seeds per family by default; same `pNN_sK.txt` naming as v2/v2.1, so scripts only swap `SPECS`/`OUT`).

## Bottom line

1. **Speed.** In this container (Xeon 2.1 GHz, 4 cores, P = 4 concurrent solvers) local CPU / judge CPU for the same v5
   iteration budget is 0.73–1.16 per test (median 0.85). So **judge 4.6 s ≈ local 3.9 s here, not 8.8 s**: everything
   validated at TL 8.8 got about 2.2× the judge's search. Containers differ (speed_r2's box read about 1.0), so
   measure the ratio on your own box (recipe in §1); never assume a constant.
2. **v2.1 levels were not fitted at 1.9×.** bb2 (pv2 RESULT §3) and pxb (standins.txt) fitted g4 at local 4.6 s. At the
   correct budget the totals agree within 0.15%:
   - g4: judge 906.61, v2.1 905.21;
   - merge v1: judge 907.98, v2.1 906.59;
   - v5: judge 908.21, v2.1 907.08.

   Per test, however, 8 families were off by 0.7–1.8% on every lineage element, including v5 replayed at the judge's
   exact iteration budget, which involves no time conversion at all. Too easy: 1, 6, 9. Too hard: 8, 10, 16, 23. Level
   χ² is 353 over 163 terms.
3. **Time sensitivity is the real miscalibration, and it is family-specific.** g4's gain from 1.0 to 4.6 s at the
   judge-equivalent budget, stand-in vs judge:

   | family | stand-in / judge gain | pooled z |
   |---|---|---|
   | loose uniform (1 2 10 11 14 15 17 23 24) | 1.03× | +0.1 |
   | lowS (6 19) | 2.0× | −2.5 |
   | constrained (5 7 8 9 12 13 16 18 21 25) | **2.2×** | −3.7 |
   | test 3 | 0.77× (the judge is steeper) | |

4. **v3 fixes the levels and part of the time sensitivity.**
   - Level χ² 353 → 77 over 163 terms. Every test is within ±0.35%, except 4 (+0.64, z 1.6) and 25 (+0.56, z 1.1).
   - Pattern χ² 100 → 78 over 120 terms.
   - lowS stand-in/judge gain ratio 2.0× → 1.47×.
   - Constrained families stay **≈ 2× too time-sensitive** (2.22× → 2.05×). No generator knob I found lowers their gain
     while keeping S/edge inside the judge's buckets. A shorter precedence span does flatten it, but it costs 5–9 S/edge.
   - Practical rule: **scale stand-in time gains (headroom, speed-ups, schedule length) on constrained families by about
     0.5**, and on 6/19 by about 0.7.
5. **Headroom and seed sd** (merge v5, measured from the true judge-equivalent point; §5):
   - **Σ seed sd = 1.31 judge points on v3** (v2.1 at the same budget 1.16), vs the 1.05 the fleet uses (measured at
     8.2 s). The judge's own seed variance at a fixed budget (rounds 3/4, 16 tests) agrees within its noise.
   - **Headroom to 60 s: +3.70 points** (v2.1 at the same budget +3.32). **To 300 s: +4.46** (one instance per family).
     After the time-sensitivity transfer correction: **≈ +3.3 to 60 s and ≈ +3.9 to 300 s**.
   - About 60% of it sits on 23, 10, 3, 6, 17, 19, 14, 2 and 11.
   - Merge v5 is close to its plateau: 60 → 300 s adds only about +0.7 points.

## 1. Method: the judge-equivalent budget without a speed assumption

- **v5 deterministic replay.** Merge v5 deterministic runs (seed rounds 2–4; `seedlog/`) give, per test, the judge's
  score at a *known iteration budget*: maxIt = rate(N, M, full, sparse) · JF0 · TGT · mul.
  - `sol_det4` = `sol_seed_r4.cpp` with GUARD/WGUARD lifted and CH 0. Run with `SEED=k JF=mul_k` it does the same
    number of iterations on the stand-in as the judge did on the real test, within the ~2% by which N/M/full/sparse
    differ.
  - So **v5's level comparison needs no time conversion.**
  - Rounds marked truncated (≥ 4.70 s; tests 2–6, 14, 19 in round 3, 13 in round 2) are excluded.
- **Speed ratio per stand-in instance.** r_i = local CPU of those det runs / judge CPU, geometric mean over the
  non-truncated rounds. Measure it under the same load as the runs it is used for; here that is P = 4.
- **Time-based solvers** run at TL_local = TL_judge × r_i:
  - g4 at 1.0 s (the judge's tprobe run) and 4.6 s (3 judge runs);
  - merge v1 c6215e3 at 4.40 s (the sprobe run);
  - d1 at its judge CPU ms (D1MS).
- **Statistics** (`an_lin.py`).
  - d = 100·ln(judge / stand-in mean).
  - z uses the predictive sd of one judge instance: s_I²(1 + 1/n) + s_R²(1/k_J + 1/(nm)), where s_I is the
    between-instance sd and s_R the within-instance run sd.
  - Pattern terms are paired per instance: gain 1.0 → 4.6 s, mv1 − g4, v5 − g4, v5 short (round 2) − full, d1 − g4.
- **Recipe on another box:**
  1. `python3 fleet/pv3/mkjobs_v5.py INSTDIR 1,2,... TAG > jobs`
  2. `python3 fleet/pv3/run.py jobs res P=4`
  3. `python3 fleet/pv3/mkjobs_lin.py res INSTDIR ...`. Its `ratios()` gives r_i per instance; the judge-equivalent
     TL for 4.6 s is 4.6·r_i.

Measured r (median per test, v2.1 / v3 instances): 0.73–0.95 on 23 tests; 1.04–1.16 on 7 and 20 (N ≤ 129). Overall
median 0.85, p10–p90 0.75–0.98. Instance-to-instance spread within a test is ±10%; this is timing noise plus stand-in
variation, and it is why r is taken per instance.

## 2. v2.1 at the correct budget (the miscalibration; `data/fp_v21.tsv`, 4 instances × lineage, 996 runs)

| test | level d% (z), common mode | level χ² / terms | g4 gain 1.0→4.6 judge / stand-in (z) | pattern χ² / terms |
|---|---|---|---|---|
| 1 | -0.74 (-2.4) | 31.8/7 | 0.83/0.81 (+0.1) | 1.5/5 |
| 2 | -0.17 (-0.8) | 2.6/6 | 0.99/0.88 (+0.3) | 1.9/5 |
| 3 | +0.62 (+1.0) | 4.3/6 | 2.16/1.67 (+0.9) | 7.3/5 |
| 4 | +0.48 (+0.8) | 2.3/5 | - | 2.9/4 |
| 5 | +0.36 (+0.9) | 3.7/6 | 0.35/0.71 (-1.8) | 4.5/5 |
| 6 | -0.79 (-2.9) | 32.0/6 | 0.98/2.02 (-2.1) | 12.9/5 |
| 7 | -0.67 (-0.5) | 1.5/7 | 0.04/0.16 (-0.9) | 1.3/5 |
| 8 | +1.07 (+2.9) | 42.0/7 | 0.09/0.27 (-1.4) | 7.1/5 |
| 9 | -0.88 (-4.1) | 60.0/7 | 0.42/0.90 (-1.1) | 5.7/5 |
| 10 | +1.79 (+2.2) | 24.6/7 | 2.31/2.13 (+0.2) | 10.1/5 |
| 11 | +0.35 (+0.7) | 2.5/7 | 0.66/0.48 (+1.0) | 1.2/5 |
| 12 | -0.05 (-0.0) | 0.2/7 | 0.03/0.36 (-1.5) | 5.6/5 |
| 13 | +0.26 (+0.4) | 0.9/6 | 0.19/0.52 (-2.6) | 7.4/4 |
| 14 | -0.08 (-0.2) | 0.3/6 | 0.84/0.83 (+0.0) | 2.5/5 |
| 15 | -0.15 (-0.5) | 3.1/7 | 0.87/1.17 (-0.8) | 1.8/5 |
| 16 | +0.92 (+3.3) | 35.7/7 | 0.15/0.38 (-0.9) | 1.1/5 |
| 17 | +0.27 (+0.8) | 4.4/7 | 0.79/1.07 (-0.9) | 1.1/5 |
| 18 | +0.08 (+0.3) | 1.8/7 | 0.40/0.78 (-0.9) | 3.0/5 |
| 19 | -0.30 (-0.6) | 5.4/6 | 0.51/0.96 (-1.4) | 9.3/5 |
| 20 | +0.71 (+0.4) | 1.1/6 | - | 0.0/4 |
| 21 | +0.17 (+0.4) | 1.3/7 | 0.22/0.31 (-0.4) | 1.6/5 |
| 22 | -0.07 (-0.2) | 2.0/6 | - | 3.9/4 |
| 23 | +1.72 (+5.2) | 82.2/7 | 1.72/2.04 (-0.3) | 2.7/5 |
| 24 | -0.04 (-0.0) | 0.1/7 | 0.28/0.16 (+0.5) | 2.5/5 |
| 25 | +0.44 (+1.2) | 6.6/6 | 0.28/0.39 (-0.3) | 0.7/4 |

Totals:
- level χ² 352.5 / 163;
- pattern χ² 99.7 / 120;
- mean gain: judge 0.687, stand-in 0.864 (1.26×), 15 of 22 tests with a larger stand-in gain, pooled z −3.0.

Other lineage misfits:
- d1 − g4:
  - test 6: judge +0.09 vs stand-in −1.16, z +2.7;
  - test 10: −0.68 vs −2.19, z +2.7;
  - test 3: −1.52 vs −0.53, z −2.3.
- S/edge of g4 at the judge-equivalent 4.6 s sits at or above the top of the judge's r3 bucket on 1, 2, 3, 5, 6, 15,
  17, 19, 23 and 25.

## 3. v3: what changed, and what the data can and cannot identify

`specs_v3.txt`, generator `gen6.py`.
- gen6.py is loo's generator (a gen5 superset with clc/plant/rank/cSR). pv3 adds `qmean`.
- **Without structure keys the model equals gen5, but its RNG stream differs**: v3 instances are new draws even for
  unchanged families.

**qmean, all tests with Q > 0.** Each instance's mean Q is set to the judge test's probe-3 value, minus the +1 MB decode
bias (−0.42).
- Mean decoded Q over 23 tests is 50.34, which confirms the bias.
- The effect on score is (q + s_e)/(q + 100) per edge. It is small except on:
  - 13: −0.6% (Q 47.5);
  - 3: +0.24% (54.2, a 3.2σ draw for U(0, 100));
  - 6, 12, 14, 19, 20: ±0.15–0.35%.

| test | v2.1 → v3 | why | identified? |
|---|---|---|---|
| 01 | S U(0,100) → U(1.5, 98.5) | level −0.74 (z −2.4), S/edge 91.45 above the bucket 89–91 | yes: S/edge bucket and level agree; band edge 1–2 |
| 05 | + hnoise=0 (hidden order = Smith order) | gain 0.71 vs judge 0.35 | **no**: lowers the gain on 5 (and 8 on 3 instances), raises it on 12 and 18 |
| 06 | 95·U^2.33, span 0.2 → + two symmetric communities clc=2:0.7 (exact marginals), span 0.5 | level −0.79, gain 2.02 vs 0.98, d1 ceiling | **partly**: the judge's round-3 symmetry probe reads corr(S_ij, S_ji) ∈ [0.5, 0.7) on 6 and 19 only (iid elsewhere), which clc=2:0.7 gives (+0.63); clc=4:0.6 (+0.46) does not. Span is a level knob: 0.2 → +1.3%, 1.0 → −1.3% |
| 19 | same model, span 0.4 | gain 0.96 vs 0.51 | as 6 |
| 08 | + hnoise=0 + plant=1.0:1 rank=1 | level +1.07 (z +2.9) at the Smith-cost floor; only S/edge can move inside the buckets | **no**: any "easier" knob that keeps S/edge ≤ 93 works |
| 04 | + plant=0.7:1 rank=1 | level +0.84 on 8 fresh instances | no (as 08); still +0.64 |
| 09 | + wdist=exp (exponential window extents, same mean width) | level −0.88 (z −4.1); κ does not move it | **no**: 22 (S band 22–78 too) fits with u2 windows. Either 9 is a 3σ instance or its windows differ |
| 10 | κ 0.630 → 0.620, + OP=corr:0.45 | level +1.79 | **no**: κ and the O/pin correlation trade off. The pair is fixed only up to "solver cost spend −0.012·B". The judge's test-10 runs spread 0.9% (basin luck), so ±0.5% |
| 23 | κ 0.632 → 0.624, + OP=corr:0.6 | level +1.72 (κ alone does nothing) | as 10 |
| 12 | random pairs, span 0.26 → pipeline layers pmode=layer:16 | gain 0.36 vs 0.03 | **weak**: K is sharp (12: +5.1%, 16: −0.1, 19: −2.2) and S/edge is in the bucket, but layering itself is a 1σ preference. sprobe4's LV/Cb fields would decide |
| 13 | gen5 copula S=corr:0.97 → gen6 cSR=0.97 (same model), κ 0.70 → 0.675 | qmean shifts the level by −0.6% | κ ± 0.01. **Gain 0.48 vs 0.19 (z −3.1) not fixed** |
| 16 | κ 0.848 → 0.842 | level +0.92 (z +3.3) | κ ± 0.004 |
| 18 | unchanged | OP=logu looked good on 3 instances (gain 0.56) but not on 8 (0.80) and cost +0.6% level; reverted | – |
| others | v2.1 line + qmean | fits within noise | – |

### Knob response map (screens 1-6; 3 fresh instances per variant, lineage at the judge-equivalent budget)

`level` = common-mode d (judge − stand-in, %); positive = stand-in too hard. `gain` = g4 1.0 → 4.6 s (judge-equivalent), stand-in.
Screens are 3 instances: the gain's se is about ±0.1, the level's ±0.2–0.6 (instance spread). Two screen "wins" on the gain
(8: hnoise=0 0.16; 18: OP=logu 0.56) did not replicate on 8 instances.

| knob | families tried | effect on level | effect on gain | verdict |
|---|---|---|---|---|
| `wdist=exp` (exponential window extents, same mean) | 5 8 9 12 16 18 | +1.2 … +2.4 (harder) | none | used on 9 only (level) |
| shorter precedence span (0.08–0.1) | 5 8 9 12 16 18 | +4 … +15 (much harder) | → 0.07–0.20 (flat, like the judge) | **refuted**: S/edge falls 5–9 below the judge buckets |
| `wcen=smith` | 5 8 9 12 16 18 | none | none | – |
| `plant=0.7:1` (hidden-order path, latent +0.7, exact marginals) | 5 8 9 12 16 18 | −0.3 … −0.7 (easier) | −10 … −35 % | used on 4, 8 (level) |
| `plant=1.5:1` / `3:1` | 5 8 9 12 16 | −1.0 … −3.0 | ≈ none | – |
| `Rplant=1:1` | 5 12 | −2.3 … −3.4 | small | – |
| `OP=logu` / `OP=corr:0.95` | 5 12 18 | −0.6 … +0.4 / −1.0 … +0.4 | mixed (±0.15) | – |
| `hnoise=0` (hidden order = Smith order) | 5 8 12 18 | −0.4 … +0.1 | 5: 0.59 → 0.33 (8 inst: 0.56); 12, 18 worse | used on 5, 8 |
| `pmode=layer:K` (pipeline stages), M = 11N | 12 | K 12 / 16 / 19 / 25 / 50: +5.1 / −0.1 / −2.2 / −5.2 / −9.5 | K 12: 0.09; 16: 0.23; ≥ 19: 0.26–0.56 | used on 12 (K = 16) |
| `pmode=layer:K`, M = 5N | 5 18 | K 10 / 15 / 25: +9.5…+11.7 / +5.3 / −0.4…−0.9 | 0.2–0.8 | – |
| S band narrower (1.5–98.5 / 3–97) | 1 | −0.72 → +0.17 / +1.09 | small | used on 1 (S/edge back in bucket) |
| κ (hidden-order cost) | 10 13 16 23 9 | 13: 0.66 / 0.68 / 0.70 → −0.6 / +0.4 / +1.3; 16: −0.3 per −0.006; 10: −0.6 per −0.01; 23, 9: none | none | used on 10, 13, 16 |
| `OP=corr:C` with κ ≈ ρ (loose sparse) | 10 23 | C 0.45 / 0.6 / 0.9: 10 +0.5 / −0.6 / −2.2; 23 – / +0.1 / −2.2 | none | used on 10 (0.45), 23 (0.6) |
| two symmetric communities `clc=2:0.7 rank=1` (+ pxb's 95·U^2.33 tail) | 6 19 | span 0.2 / 0.4 / 1.0: 6 +1.3 / −0.1 / −1.3; 19 +1.3 / −0.2 / −0.9 | 6: 2.0 → 1.4–1.7; 19: 0.96 → 0.6–0.76 | used on 6 (span 0.5), 19 (span 0.4) |

## 4. Fit quality, v2.1 vs v3 (judge-equivalent budget; v2.1 4 instances, v3 8 instances; `data/cmp_v21_v3.md`)

| test | v2.1 level d% (z) | v2.1 chi2 lvl | v2.1 gain J/S (z) | v2.1 chi2 pat | v3 level d% (z) | v3 chi2 lvl | v3 gain J/S (z) | v3 chi2 pat |
|---|---|---|---|---|---|---|---|---|
| 1 | -0.74 (-2.4) | 31.8/7 | 0.83/0.81 (+0.1) | 1.5/5 | +0.10 (+0.2) | 0.7/7 | 0.83/0.61 (+0.7) | 0.9/5 |
| 2 | -0.17 (-0.8) | 2.6/6 | 0.99/0.88 (+0.3) | 1.9/5 | -0.12 (-0.2) | 0.6/6 | 0.99/0.92 (+0.3) | 1.1/5 |
| 3 | +0.62 (+1.0) | 4.3/6 | 2.16/1.67 (+0.9) | 7.3/5 | +0.36 (+0.8) | 6.3/6 | 2.16/1.42 (+1.4) | 10.9/5 |
| 4 | +0.48 (+0.8) | 2.3/5 | - | 2.9/4 | +0.64 (+1.6) | 10.5/5 | - | 1.6/4 |
| 5 | +0.36 (+0.9) | 3.7/6 | 0.35/0.71 (-1.8) | 4.5/5 | +0.01 (+0.0) | 0.3/6 | 0.35/0.56 (-0.6) | 1.1/5 |
| 6 | -0.79 (-2.9) | 32.0/6 | 0.98/2.02 (-2.1) | 12.9/5 | +0.24 (+0.4) | 2.1/6 | 0.98/1.49 (-1.1) | 6.8/5 |
| 7 | -0.67 (-0.5) | 1.5/7 | 0.04/0.16 (-0.9) | 1.3/5 | -0.13 (-0.1) | 0.1/7 | 0.04/0.16 (-0.7) | 0.8/5 |
| 8 | +1.07 (+2.9) | 42.0/7 | 0.09/0.27 (-1.4) | 7.1/5 | +0.25 (+0.6) | 2.4/7 | 0.09/0.21 (-0.8) | 1.4/5 |
| 9 | -0.88 (-4.1) | 60.0/7 | 0.42/0.90 (-1.1) | 5.7/5 | +0.19 (+0.7) | 4.6/7 | 0.42/0.76 (-0.8) | 3.0/5 |
| 10 | +1.79 (+2.2) | 24.6/7 | 2.31/2.13 (+0.2) | 10.1/5 | -0.21 (-0.3) | 4.9/7 | 2.31/2.59 (-0.3) | 10.4/5 |
| 11 | +0.35 (+0.7) | 2.5/7 | 0.66/0.48 (+1.0) | 1.2/5 | +0.25 (+0.6) | 2.5/7 | 0.66/0.37 (+1.6) | 2.9/5 |
| 12 | -0.05 (-0.0) | 0.2/7 | 0.03/0.36 (-1.5) | 5.6/5 | -0.08 (-0.2) | 1.2/7 | 0.03/0.24 (-1.0) | 2.9/5 |
| 13 | +0.26 (+0.4) | 0.9/6 | 0.19/0.52 (-2.6) | 7.4/4 | -0.02 (-0.0) | 0.5/6 | 0.19/0.48 (-3.1) | 9.8/4 |
| 14 | -0.08 (-0.2) | 0.3/6 | 0.84/0.83 (+0.0) | 2.5/5 | -0.09 (-0.2) | 0.5/6 | 0.84/0.75 (+0.3) | 2.0/5 |
| 15 | -0.15 (-0.5) | 3.1/7 | 0.87/1.17 (-0.8) | 1.8/5 | -0.30 (-2.3) | 12.6/7 | 0.87/1.18 (-0.7) | 1.4/5 |
| 16 | +0.92 (+3.3) | 35.7/7 | 0.15/0.38 (-0.9) | 1.1/5 | +0.25 (+0.3) | 0.6/7 | 0.15/0.43 (-0.7) | 1.0/5 |
| 17 | +0.27 (+0.8) | 4.4/7 | 0.79/1.07 (-0.9) | 1.1/5 | +0.26 (+0.9) | 4.5/7 | 0.79/1.18 (-1.1) | 2.4/5 |
| 18 | +0.08 (+0.3) | 1.8/7 | 0.40/0.78 (-0.9) | 3.0/5 | +0.31 (+0.7) | 3.4/7 | 0.40/0.79 (-1.1) | 1.7/5 |
| 19 | -0.30 (-0.6) | 5.4/6 | 0.51/0.96 (-1.4) | 9.3/5 | +0.25 (+0.5) | 3.7/6 | 0.51/0.71 (-0.7) | 6.1/5 |
| 20 | +0.71 (+0.4) | 1.1/6 | - | 0.0/4 | -0.06 (-0.0) | 0.0/6 | - | 0.0/4 |
| 21 | +0.17 (+0.4) | 1.3/7 | 0.22/0.31 (-0.4) | 1.6/5 | +0.28 (+0.8) | 3.7/7 | 0.22/0.32 (-0.8) | 1.9/5 |
| 22 | -0.07 (-0.2) | 2.0/6 | - | 3.9/4 | +0.04 (+0.1) | 0.6/6 | - | 2.3/4 |
| 23 | +1.72 (+5.2) | 82.2/7 | 1.72/2.04 (-0.3) | 2.7/5 | -0.23 (-0.3) | 4.2/7 | 1.72/2.01 (-0.3) | 2.6/5 |
| 24 | -0.04 (-0.0) | 0.1/7 | 0.28/0.16 (+0.5) | 2.5/5 | +0.06 (+0.1) | 0.6/7 | 0.28/0.21 (+0.5) | 1.7/5 |
| 25 | +0.44 (+1.2) | 6.6/6 | 0.28/0.39 (-0.3) | 0.7/4 | +0.56 (+1.1) | 5.6/6 | 0.28/0.46 (-0.6) | 1.0/4 |
v2.1: level chi2 352.5/163, pattern chi2 99.7/120, gain chi2 27.7/22, mean gain judge 0.687 stand-in 0.864, sum z(gain) -14.0 (pooled z -3.0)
v3: level chi2 76.8/163, pattern chi2 77.9/120, gain chi2 24.2/22, mean gain judge 0.687 stand-in 0.812, sum z(gain) -9.8 (pooled z -2.1)

Remaining known misfits in v3:
- **Constrained time sensitivity**: stand-in gain 2.05× the judge's, pooled z −3.2. Worst: 13 (z −3.1), 12, 18, 9, 16.
- **Test 3**: the judge is steeper (gain 2.16 vs 1.42), and d1 lags g4 more on the judge (z −2.8). bb2 could not make
  3 steeper either; it is the one test where the judge may have more late headroom than the stand-in.
- **d1 − g4 on 10 (z +2.4) and 6 (z +1.8)**: on the judge the older solvers lose less to g4 (a "ceiling"). Clusters
  halve the effect on 6.
- **Test 10 mv1 − g4 (z +2.0)**: the judge's test-10 runs spread about 0.9% across seeds and solvers (g4 36.59–37.13,
  mv1 37.50, v5 37.03–37.38). The stand-in's basin spread is half that.
- **Levels**: 4 +0.64 (z 1.6), 25 +0.56 (z 1.1), 3 +0.36.

## 5. Headroom and seed sd at the judge-equivalent budget (merge v5, time-based `sol_mv5`)

Protocol (`mkjobs_hr.py`, `an_hr.py`; raw runs in `data/res_hr.tsv`). Each solver is `sol_mv5`, time-based merge v5:
- **base:** TL = 4.6·r_i (the judge-equivalent 4.6 s, about 3.9 s here). Seeds 1–4 on instances s1 and s2; seed sd is
  pooled within-instance (6 dof per test).
- **60 s:** local TL 60 (about 70 judge s), seed 1, on s1 and s2.
- **300 s:** local TL 300, seed 1, on s1.

Headroom = 100·ln(long / mean of the base seeds on the same instance). Points = headroom% × judge v5 score / 100.
**The same protocol was run on v2.1** (the control: base + 60 s), so the family change and the time correction can be
told apart.

| test | judge v5 | seed sd % v2.1 / v3 | headroom → 60 s % v2.1 / v3 | headroom → 300 s % v3 | v3 time-gain transfer (judge/stand-in, 1.0→4.6 s) |
|---|---|---|---|---|---|
| 1 | 47.95 | 0.118 / 0.178 | +0.36 / +0.23 | +0.15 | 0.83/0.61 (class ×0.94) |
| 2 | 43.66 | 0.179 / 0.101 | +0.37 / +0.41 | +0.52 | 0.99/0.92 (class ×0.94) |
| 3 | 34.77 | 0.240 / 0.191 | +0.70 / +1.06 | +1.34 | 2.16/1.42 (class ×1.50) |
| 4 | 32.93 | 0.110 / 0.077 | +0.33 / +0.23 | +0.68 | - (class ×0.49) |
| 5 | 29.96 | 0.098 / 0.070 | +0.13 / +0.14 | +0.25 | 0.35/0.56 (class ×0.49) |
| 6 | 38.15 | 0.094 / 0.266 | +0.60 / +0.78 | +0.81 | 0.98/1.49 (class ×0.68) |
| 7 | 32.09 | 0.020 / 0.087 | +0.02 / +0.14 | +0.05 | 0.04/0.16 (class ×0.49) |
| 8 | 39.77 | 0.044 / 0.078 | +0.08 / +0.07 | +0.17 | 0.09/0.21 (class ×0.49) |
| 9 | 29.30 | 0.142 / 0.114 | +0.34 / +0.31 | +0.42 | 0.42/0.76 (class ×0.49) |
| 10 | 37.22 | 0.285 / 0.430 | +0.93 / +1.07 | +1.13 | 2.31/2.59 (class ×0.94) |
| 11 | 46.83 | 0.087 / 0.159 | +0.17 / +0.36 | +0.54 | 0.66/0.37 (class ×0.94) |
| 12 | 27.48 | 0.074 / 0.047 | +0.12 / +0.06 | +0.10 | 0.03/0.24 (class ×0.49) |
| 13 | 25.40 | 0.060 / 0.050 | +0.27 / +0.34 | +0.33 | 0.19/0.48 (class ×0.49) |
| 14 | 46.73 | 0.096 / 0.103 | +0.34 / +0.47 | +0.56 | 0.84/0.75 (class ×0.94) |
| 15 | 44.31 | 0.267 / 0.140 | +0.81 / +0.48 | +0.48 | 0.87/1.18 (class ×0.94) |
| 16 | 36.07 | 0.090 / 0.136 | +0.13 / +0.04 | +0.07 | 0.15/0.43 (class ×0.49) |
| 17 | 33.21 | 0.158 / 0.235 | +0.50 / +0.73 | +0.77 | 0.79/1.18 (class ×0.94) |
| 18 | 30.09 | 0.107 / 0.194 | +0.07 / +0.31 | +0.29 | 0.40/0.79 (class ×0.49) |
| 19 | 40.08 | 0.176 / 0.127 | +0.36 / +0.52 | +0.64 | 0.51/0.71 (class ×0.68) |
| 20 | 29.28 | 0.000 / 0.000 | +0.00 / +0.00 | +0.00 | - (class ×0.49) |
| 21 | 41.17 | 0.056 / 0.035 | +0.09 / +0.05 | +0.03 | 0.22/0.32 (class ×0.49) |
| 22 | 29.81 | 0.092 / 0.095 | +0.38 / +0.38 | +0.56 | - (class ×0.49) |
| 23 | 36.31 | 0.359 / 0.443 | +1.40 / +1.50 | +1.91 | 1.72/2.01 (class ×0.94) |
| 24 | 47.77 | 0.089 / 0.076 | +0.15 / +0.18 | +0.18 | 0.28/0.21 (class ×0.94) |
| 25 | 27.78 | 0.067 / 0.099 | +0.27 / +0.15 | +0.13 | 0.28/0.46 (class ×0.49) |

| | v2.1 (corrected budget) | v3 |
|---|---|---|
| Σ seed sd (judge points) | 1.16 | **1.31** |
| Σ headroom to 60 s (judge points) | +3.32 | **+3.70** |
| Σ headroom to 300 s (judge points) | – | **+4.46** (25 tests, 1 instance and 1 seed each: per-test noise ±0.1–0.3%) |
| Σ headroom to 60 s, transfer-corrected (constrained ×0.49, lowS ×0.68, loose ×0.94, 3 ×1.5) | | **≈ +3.3** |
| Σ headroom to 300 s, transfer-corrected | | **≈ +3.9** |

By family class (judge points, 60 s): constrained (4 5 7 8 9 12 13 16 18 20 21 22 25) v2.1 +0.68 / v3 +0.67;
lowS (6 19) +0.37 / +0.51; loose (1 2 10 11 14 15 17 23 24) +2.02 / +2.16; test 3 +0.24 / +0.37.
Seed sd: constrained 0.30 / 0.34, lowS 0.11 / 0.15, loose 0.67 / 0.75, 3 0.08 / 0.07.

**Comparison with the v2.1-based figures the fleet uses.**
- **Seed sd: Σ 1.05 at local 8.2 s (bestk) → 1.31 at the true judge-equivalent budget (v3); v2.1 1.16.**
  - The judge runs fewer iterations than 8.2 s local, so outcomes spread more.
  - The direct check on the judge points the same way. Rounds 3 and 4 of the seed campaign ran equal budgets with
    different seeds on 16 tests, and their variance is 1.5 ± 0.5× the stand-ins' (median ratio 0.6–1.3).
  - Best-of-k selection is therefore worth about 25% more than the SEED.md table: best-of-5 ≈ +1.5 points, best-of-10
    ≈ +2.0, on the preliminary board only.
  - Per-test sd values are noisy (±30%); only the sum is robust.
- **Headroom.** The quoted v2.1 figure is +0.6–1.4% to 1 h on tests 14/06/03, from TL 8.8. At the true budget v3 gives:
  - to 60 s: 14 +0.47%, 6 +0.78%, 3 +1.06%;
  - to 300 s: 14 +0.56%, 6 +0.81%, 3 +1.34%.

  The start point is now about 2.2× fewer iterations, so headroom measured from the judge-equivalent point is larger
  than from 8.8 s. But two things pull the other way:
  - merge v5 converges faster than g4, so pv2's g4 60-s map (+0.43% mean) overstates v5's headroom;
  - on constrained families the stand-ins over-respond to time by about 2×, so their headroom is about halved on the
    judge.

  Net: **about +3.3 judge points to 60 s (≈ 15× the judge's search) and about +3.9 to 300 s (≈ 77×)**. These come almost entirely from
  the loose tests (23, 10, 3, 6, 17, 19, 15, 14, 2). Constrained families carry ≤ 0.1 point each after the transfer
  correction.
- **Caveat on the transfer factors.** They come from the 1.0 → 4.6 s gain and are applied to 4.6 → 60/300 s. That
  assumes the stand-in/judge ratio of time sensitivity holds on the longer interval. Nothing measures it there.


## 6. What this changes for the strategy

1. **Validate at the judge-equivalent TL, not 8.8 s.**
   - Measure r on your box with the v5 det replay (§1); TL = 4.6·r, about 3.9 s here.
   - Every decision validated only at TL 8.8 was taken at about 2.2× the judge's search. This matters most for
     time-dependent changes: schedules, cooling length, restarts, speed-ups.
   - A 1.18× speed-up measured at 8.8 s is worth more at 3.9 s on loose tests. On constrained tests it is worth about
     half of what any stand-in shows.
2. **Use v3 for levels and for anything that is not about time.**
   - Level χ² 353 → 77; every test within ±0.35% except 4 and 25.
   - Where a decision depends on time, weight the constrained families (4 5 7 8 9 12 13 16 18 20 21 22 25) by about
     0.5 and 6/19 by about 0.7. Loose tests transfer at about 1.
3. **Where points can still come from time.**
   - Brute time with merge v5 gives about +3.3 judge points after the transfer correction at 60 s local (≈ 15× the
     judge's search), and about +3.9 at 300 s (≈ 77×).
   - From our 908.2–908.6 (v5 rounds 3–4) that reaches about rank 20 (911.3), never rank 1 (914.0). The leaders'
     margin is not brute time with this solver.
   - It is concentrated in 23, 10, 3, 6, 17, 19, 15, 14 and 2.
   - **Test 3 is the one test where the judge is steeper than every stand-in** (1.0 → 4.6 s gain 2.16% vs 1.42%), so its
     real late headroom is probably about 1.5× the stand-in's (≈ +1.6% to 60 s).
   - The constrained families converge about 2× faster on the judge than on any stand-in: ≤ 0.1 point each there.
4. **Seed selection is worth about 25% more than SEED.md says** (Σ sd 1.31 vs 1.05; best-of-5 ≈ +1.5, best-of-10 ≈
   +2.0, preliminary board only).
   - The largest per-test sd are on 23, 10, 6, 17, 18, 3 and 1 (0.18–0.44%).
   - The judge's own seed variance at fixed budget agrees within its 16-dof uncertainty.
5. **Unidentified, and worth one probe if a slot is free:** why the constrained judge tests converge about 2× faster.
   - Refuted as the whole explanation, because each either keeps the gain or breaks the S/edge buckets: shorter span,
     window-shape, planted-path, O/pin and loose-layer knobs.
   - Pipeline layers (K = 16) are the one structure that fits test 12. sprobe4's LV/Cb/Wb fields would settle the
     precedence structure on 5, 8, 12, 18, 21 and 25 in one upload.


## Files

| file | what |
|---|---|
| `specs_v3.txt` | v3 specs |
| `mk_v3.sh` | v3 build script |
| `gen6.py` | generator (loo's gen6 + qmean) |
| `specs_v21.txt`, `gen5.py`, `mk.sh` | v2.1, for reference |
| `run.py` | parallel runner (per-job CPU via wait4; scorer parse; resumable) |
| `judge_v5.py`, `judge_data.py` | judge facts (v5 det rounds; g4/merge v1/d1 lists) |
| `mkjobs_v5.py`, `mkjobs_lin.py`, `mkjobs_hr.py` | job generators |
| `an_v5.py`, `an_lin.py`, `an_obs.py`, `an_hr.py`, `cmp_fp.py` | analysis |
| `fit.py` | batch candidate fitter (generate → v5 det → ratio → lineage → report) |
| `data/fp_v21.tsv`, `data/fp_v3.tsv` | per-element fingerprints |
| `data/cmp_v21_v3.md` | fit-quality table |
| `data/rep_s1..s6.txt`, `data/cands_s*.txt` | screens |
| `data/res_*.tsv` | raw runs |
| `data/rep_hr3.txt`, `data/rep_hr21.txt` | headroom / seed sd |
