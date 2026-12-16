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
5. **Headroom and seed sd** at the correct budget: see §5. They are larger than the v2.1-at-8.8 s figures because the
   judge-equivalent start point is lower. On constrained families the stand-in headroom must be halved (point 4).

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

HEADROOM

## 6. What this changes for the strategy

STRATEGY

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
