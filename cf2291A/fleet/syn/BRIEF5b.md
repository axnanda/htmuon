# BRIEF 5(b) — convergence faithfulness of v2 on the constrained tests 5, 9, 12, 18, 22, 25: CONFIRMED (12 borderline early)

**Question.** Does v2 understate how much these tests gain from search time? A proxy gain under half the judge gain would
void the "≤ 0.3% headroom" verdict for that test.

**Answer: no test is voided.**
- The 0.2 s → 4.6 s gain on v2 is 0.99–1.63× the judge's for 5, 9, 18, 22 and 25.
- Test 12 is borderline at 0.53–0.61×. But on 12 the judge's own late-phase gain (g4 at 1.0 s → 4.6 s) is *smaller* than
  v2's, so the real test 12 is, if anything, more converged at 4.6 s than its proxy.
- The same holds for 5 and 18: at 1.0 s → 4.6 s the judge is flatter than v2, z ≈ −2.1 to −2.2.
- So for these tests v2 overstates late headroom; it does not understate it.

## Method

- **Judge gain** = 100·ln(submit7 at 4.6 s / 0.2 s probe), per test (`probes/decoded.json`, fields 11 and 12 of each row, 0-based; read by `tools/judge_hist.py`). The probe
  solver is s8 plus side channels.
- **v2 gain** = 100·ln(submit7 at TL_end / s8 at TL_short), paired by instance and seed on all 100 v2 files (seeds 1–2):
  - TL_end ∈ {4.6, 8.8}, where 8.8 is the judge-equivalent per the 1.9× speed factor;
  - TL_short ∈ {0.1, 0.15, 0.25, 0.38}.
- **Calibration.** Choose TL_short so that v2 reproduces the judge gain on average over the 16 loose and mid tests, where
  v2's time sensitivity is already validated.

| s8 at TL_short → submit7 at TL_end | mean (v2 − judge) over 16 loose+mid tests | sd over tests |
|---|---|---|
| 0.10 → 4.6 / 8.8 | +1.04 / +1.19 | 1.1 |
| **0.15 → 4.6 / 8.8** | **−0.01 / +0.15** | **0.70 / 0.65** |
| 0.25 → 4.6 / 8.8 | −0.78 / −0.62 | 1.0 |
| 0.38 → 4.6 / 8.8 | −1.10 / −0.94 | 1.2 |

So the judge's 0.2 s probe corresponds to local s8 at about 0.15 s. This matches px13's earlier calibration: the probe
spends part of its 0.2 s touching memory. The residual spread over tests (0.65–0.70) is the per-test noise of a single
judge probe run.

## The six tests

| test | judge gain | v2: 0.15 → 4.6 | ratio | v2: 0.15 → 8.8 | ratio | v2: 0.25 → 8.8 | ratio | judge 1.0 → 4.6 s vs v2 (g4, from RESULT revision) |
|---|---|---|---|---|---|---|---|---|
| 5 | +1.74 | +2.09 ± 0.14 | 1.20 | +2.21 ± 0.12 | 1.27 | +1.76 | 1.01 | judge flatter (−0.35 vs −0.87, z −2.2) |
| 9 | +1.66 | +1.63 ± 0.09 | 0.99 | +1.92 ± 0.08 | 1.16 | +1.44 | 0.87 | matches (z −0.6) |
| 12 | +1.44 | +0.77 ± 0.07 | **0.53** | +0.84 ± 0.08 | **0.58** | +0.88 | **0.61** | judge flatter (−0.03 vs −0.44, z −2.2) |
| 18 | +1.42 | +2.18 ± 0.15 | 1.54 | +2.31 ± 0.13 | 1.63 | +1.76 | 1.24 | judge flatter (−0.40 vs −1.02, z −2.1) |
| 22 | +1.70 | +1.99 ± 0.12 | 1.17 | +2.08 ± 0.10 | 1.22 | +1.59 | 0.94 | matches (the judge 1.0 s run was CPU-starved here) |
| 25 | +1.01 | +1.22 ± 0.08 | 1.21 | +1.23 ± 0.09 | 1.22 | +0.93 | 0.92 | matches (z −0.8) |

**Flag on test 12 (minor).**
- Its proxy (span-0.26 precedence) converges a little faster in the first 0.15 s → 4.6 s than the real test: a shortfall
  of about 0.6, about 1 sd of the single-run probe noise.
- In the late phase the real test is the flatter one, so this is an early-dynamics misfit, not hidden headroom.
- pxb's near-exact beam DP on the 12 stand-in (0.25% gap) stays the relevant bound.

Data (all v2, 100 files × solver seeds 1–2):
- `data/b5b_runs.csv`: s8 at 0.38 s, submit7 at 8.8 s.
- `data/b5b_s8_short.csv`: s8 at 0.1, 0.15 and 0.25 s.
- `data/v2_4solvers_seeds12.csv`: submit7 at 4.6 s, from the earlier validation.

Script: `tools/b5b_anal.py`. Its output is `data/b5b_out.txt`; it reproduces from the repo files alone.
