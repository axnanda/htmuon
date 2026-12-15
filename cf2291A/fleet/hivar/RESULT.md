# fleet/hivar — why tests 10 and 23 are "lucky or unlucky", and whether that can be fixed

**Bottom line**

1. **Proxy v2 reproduces the variance.** sol_g4 on the v2 stand-ins: run-to-run sd of points p10 0.37% / 0.67%,
   p23 0.43% / 0.54%, vs p06 0.19% / 0.20% and p02 0.13% / 0.09% (12 seeds × 2 instances each, 4.6 s, pinned cores).
   The judge's three runs give t10 0.74%, t23 0.76%, t6 0.25%, t2 0.29%. A 3-run sd has a wide interval, and the ranking
   of tests matches, so v2 is usable for this question.
2. **The luck is not decided early. It accumulates gradually from ~10% to ~85% of the run** (diffusive record
   dynamics):
   - the prefix score does not predict the final: corr(best at el = 0.05…0.30, final) is between −0.56 and +0.38 on four instances, i.e. ≈ 0;
   - in deterministic fork experiments (same run, fresh random stream from fraction x on), the share of final variance
     already fixed is 0% at x = 0.1, 0–37% at 0.3, 32–38% at 0.5 and 72–84% at 0.7.
   So **restarts-with-early-selection cannot work**: there is nothing to select on early.
3. **Lucky runs differ only in S/edge.** Top third vs bottom third of 24 runs: +0.5…0.9% in score, S/edge
   +0.4…0.75. R/edge, cost/B, top-5-successor share, displacement from the Smith order and the number of zero-S edges
   are the same (correlations with the score are −0.4…+0.4). Iterations, mean T and acceptance rate do not explain it
   either. Lucky runs simply found a better successor matching by chance. There is no frozen decision (heavy edge,
   cluster order, budget multiplier path, controller trajectory) to steer.
4. **The "fast path off / memory signature" on 10/23 is expected and harmless.** On Q = 0 tests `fast` is off for the
   first 0.02% of the schedule (startup G ≈ 22k > 8k turns it on). The persistence bonus is armed and active in every
   run, at G ≈ 41k by el = 0.10. That is xdiag's a = 2, b = 10 case. Only b < 10 on the judge would mean a bonus kill.
5. **No fix for the luck itself was found: negative.** Every variant was paired against sol_merge: bonus window,
   reset-to-best, periodic quenches, earlier bonus. All are null or negative once replicated on fresh instances
   (table §4). Two configurations looked real at first:
   - one at 3.8 se during screening on s1–s4: +0.009% ± 0.042 on fresh s5–s8 (96 pairs), a winner's-curse pick among
     ~10 configs;
   - one at 3.0 se on fresh instances on top of GB 0.45: −0.011% ± 0.042 on newer instances s9–s12 (104 pairs).
6. **What is controllable on the judge: CPU time.** On the sparse stand-ins, sol_merge loses −0.28% ± 0.09 at
   TL 3.0 s and −0.59% ± 0.10 at TL 2.3 s, against 4.6 s. The judge sometimes gives a test only 2.2–3.4 s CPU inside
   our wall-clock guard. On 10/23 such a run costs 0.1–0.2 points, about one sd of the intrinsic luck. Coordinator's
   judge times: run 1 of test 23 got 2.39 s CPU, which explains its 35.55. All other 10/23 runs got 4.58–4.66 s, so
   the 36.59/36.81/37.13 spread on test 10 and 35.68/36.07 on test 23 is genuine run-to-run luck, as on v2.
7. **sol_merge already lowers the variance on the sparse stand-ins.** On the four instances measured, pooled sd
   0.52% → 0.31% (F ≈ 2.8, 44 df each), with +0.73…0.98% mean on p10/p23 (same seeds, not paired). On fresh
   instances s5–s12, sol_merge's sd is 0.17–0.53% (pooled 0.34–0.40%). Expect the merge submission to lift 10/23 by
   ~0.8%.

8. **PANEL_VERDICT BRIEF 6 is dead (§5b).** On p10/p23 only 6–7% of accepted moves are near-neutral (|dF| < 0.2T),
   and T stays well inside its clamps. Forced geometric cooling (T0 0.15–0.6, T1 0.004–0.016 × base) costs −2.0 to
   −8.2% at both TL 4.6 and 8.8 (0 wins in 192 pairs). A controller that counts only |dF| > 0.5T is null (+0.03% ± 0.07,
   −0.01% ± 0.08). Lucky runs are closer to a 60 s reference in edges (corr +0.1…+0.73) as much as in deciles
   (+0.05…+0.52).
9. **Side check for the next merge:** sol_sparse's bonus strength GB 0.45 on the **sol_merge** base gives
   +0.099% ± 0.039 (112 fresh pairs), a third of the +0.31% measured on g4. It is still worth merging.

There is no new solver: nothing beat sol_merge on fresh instances. The experimental build `sol_hv.cpp`
(sol_merge_full plus knobs) and the analysis tools are here.

## 1. Variance on v2 (`runs/var1`, `varstat.py`, `decomp.py`)

sol_g4 (`g4_`) and sol_merge (`mg_`), seeds 101–112, TL 4.6, one process per pinned core:

| inst | g4 mean | g4 sd% | merge mean | merge sd% | merge − g4 |
|---|---|---|---|---|---|
| p02_s1 | 43.750 | 0.133 | 43.833 | 0.120 | +0.19% |
| p02_s2 | 43.586 | 0.085 | 43.663 | 0.088 | +0.18% |
| p06_s1 | 38.118 | 0.194 | 38.282 | 0.187 | +0.43% |
| p06_s2 | 38.213 | 0.199 | 38.393 | 0.118 | +0.47% |
| p10_s1 | 36.776 | 0.365 | 37.044 | 0.176 | +0.73% |
| p10_s2 | 36.246 | **0.670** | 36.536 | 0.407 | +0.80% |
| p23_s1 | 35.455 | 0.433 | 35.799 | 0.283 | +0.97% |
| p23_s2 | 35.569 | 0.543 | 35.918 | 0.322 | +0.98% |

On fresh instances s5–s8 sol_merge's sd is 0.27–0.49% on p10/p23 (pooled 0.40%, 12 seeds each, `runs/s1`). The
per-instance spread of the variance is large.

**Split of the log score into ln(Q+G), −C/B and −0.002E** (sd in % of points):
- p10/p23: the three swings are 0.2–0.6% each and roughly independent, so they add up.
- p02/p06: the ln G and risk swings are anti-correlated (a trade-off along the same front), so the total is small.

## 2. When is the luck decided?

**Trajectories** (`runs/traj1`, 24 seeds × 4 instances, VERB; `trajcorr.py`):

| el | corr(best(el), final), 4 instances |
|---|---|
| 0.05–0.30 | −0.56 … +0.38 (≈ 0) |
| 0.50 | +0.49 … +0.84 |
| 0.75 | +0.81 … +0.92 |
| 0.85 | +0.93 … +0.98 |

T/base stays flat at about 0.26–0.28 from el 0.05 to 0.85: the acceptance controller holds T while the acceptance
rate falls with the target. cur F keeps rising: slow glassy relaxation at constant T.

The mean best improves by ~0.3% per 0.05 of the schedule at el 0.3–0.6 and by ~0.1–0.15% per 0.05 at 0.8–0.85.
After the bonus is removed at 0.87 it is flat: +0.06–0.09% from el 0.85 to the end, of which +0.01–0.02% comes after
0.90, including the final quench. The same
holds on p02/p06 (`runs/traj2`).

**Fork experiment** (`sol_diag.cpp`: `MAXIT` = 12M for determinism, `RSAT`=x `RESEED`=r reseeds the RNG at el = x;
6 base seeds × 6 reseeds per point, `runs/fork1`):

| fork at | p10_s2 within-fork sd / total sd | share of variance fixed before the fork | p23_s2 | share |
|---|---|---|---|---|
| 0.1 | 0.346 / 0.347 | 0.00 | 0.350 / 0.351 | 0.01 |
| 0.3 | 0.296 / 0.373 | 0.37 | 0.310 / 0.309 | 0.00 |
| 0.5 | 0.263 / 0.334 | 0.38 | 0.222 / 0.269 | 0.32 |
| 0.7 | 0.143 / 0.356 | 0.84 | 0.166 / 0.312 | 0.72 |

## 3. What lucky runs have (`runs/traj1`, top 8 vs bottom 8 of 24)

| inst | Δ ln pts | S/edge | R/edge | top-5 successor share | mean abs(rank − Smith rank) |
|---|---|---|---|---|---|
| p10_s1 | +0.67% | 86.32 → 86.68 | 0.1928 → 0.1908 | 0.620 → 0.626 | 44.1 → 43.7 |
| p10_s2 | +0.87% | 85.64 → 86.35 | 0.1998 → 0.2003 | 0.593 → 0.606 | 44.8 → 45.0 |
| p23_s1 | +0.53% | 85.10 → 85.64 | 0.1981 → 0.1991 | 0.610 → 0.617 | 42.6 → 42.5 |
| p23_s2 | +0.61% | 85.15 → 85.90 | 0.1975 → 0.2013 | 0.611 → 0.612 | 42.8 → 42.4 |

Zero-S edges per solution are 0–7 (`zcount.py`). Their correlation with the score is −0.38, −0.33, +0.39, −0.31
across the four instances: no consistent sign.

## 4. Fix attempts (paired, simultaneous on neighbouring pinned cores, same file and seed; `pairq.py`, `pstat.py`; B vs sol_merge)

| variant (knobs of `sol_hv.cpp`) | instances | pairs | B vs A | note |
|---|---|---|---|---|
| bonus kept to 0.94 (`FU=0.06`) | p02/06/10/23 s1,s2 | 48 | +0.111% ± 0.054 | p10 +0.37 ± 0.15 |
| same | s1–s4 | 28 | +0.049% ± 0.065 | not confirmed |
| bonus kept to 0.97 (`FU=0.03`) | s1,s2 | 48 | +0.074% ± 0.050 | variance up |
| reset to best every 0.05 from 0.5 (`RTBS=0.5`) | s1,s2 | 48 | +0.069% ± 0.051 | sd 0.26 → 0.22 |
| FU=0.06 + RTB | s3,s4 | 64 | +0.037% ± 0.061 | |
| periodic quench 1% every 5% from 0.5 at 0.2T (`PQS=0.5`) | s1,s2 | 48 | **−0.170% ± 0.059** | quenching the chain costs exploration |
| periodic quench from 0.3 at 0.3T | s1,s2 | 26 | −0.049% ± 0.062 | |
| bonus from 0.05 (`GE2=0.05`) | s1–s4 | 54 | −0.034% ± 0.053 | |
| bonus window [0.05, 0.94] (`GE2=0.05 FU=0.06`) | s1–s4 (screening) | 64 | +0.145% ± 0.038 | p10 +0.37 ± 0.10 |
| **same, fresh instances and seeds** (S1) | p10/p23 s5–s8 | 96 | **+0.009% ± 0.042** | **not confirmed** |
| same, on top of GB = 0.45 (sparse worker's change; A = GB 0.45) (S2) | p10/p23 s5–s8 | 102 | +0.114% ± 0.038 | p23 +0.16 ± 0.05 |
| **S2 replicated on new instances and seeds** (S3) | p10/p23 s9–s12 | 104 | **−0.011% ± 0.042** | **not confirmed** |
| same window, other loose tests (L1) | 01 02 06 11 13 14 15 19, s5–s8 | 104 | +0.036% ± 0.021 | neutral |

Pooled over S1–S3 (302 pairs on 16 fresh sparse instances, two bases), the window change is worth ≈ +0.04% ± 0.024: nothing.
`sol_hivar.cpp` (sol_merge + sparse detector + GB 0.45 + window [0.05, 0.94]) was built and checked to equal the knob
build at fixed MAXIT. It was **not** kept.

**Side check for the next merge: the sparse worker's GB 0.45 on the sol_merge base** (B = merge with `GBK=0.45`, which
equals sol_sparse's gate on p10/p23):

| instances | pairs | B vs merge |
|---|---|---|
| p10/p23 s9–s12 | 48 | +0.073% ± 0.061 (p10 +0.13, p23 +0.01) |
| p10/p23 s5–s8 | 64 | +0.118% ± 0.051 (p10 +0.05, p23 +0.19) |
| **both** | **112** | **+0.099% ± 0.039 (2.5 se), 66/112 wins** (p10 +0.084 ± 0.059, p23 +0.114 ± 0.051) |

fleet/sparse measured +0.31% ± 0.06 against **g4**. On the sol_merge base it is still positive but about a third as
large: sol_merge's loo/scan pieces already add +0.7–1.0% on these tests. It is worth merging (≈ +0.07 judge points
on 10+23, ×4 on the final), but at +0.1%, not +0.3%.

Not tried, and why:
- **Restarts with early selection:** the premise (the prefix predicts the final) is refuted by §2.
- **Hotter or slower early schedule:** the first 10–30% does not influence the outcome. fleet/sparse measured A0/A1
  in both directions as negative (−0.18…−1.88%).
- **Heavy-edge handling:** v2 has no heavy-edge structure, and zero-S edges do not track the luck (§3).

## 5. Judge timing (`runs/tl30`, `runs/tl30s`, `runs/tl23s`)

sol_merge at a shorter TL vs 4.6 s, paired:

| TL | instances | pairs | vs 4.6 s |
|---|---|---|---|
| 3.0 | p02/06/10/23 s1,s2 | 32 | −0.231% ± 0.072 (p10 −0.495 ± 0.196, p06 −0.272 ± 0.050, p02 −0.206 ± 0.098) |
| 3.0 | p10/p23 s1–s4 | 32 | −0.280% ± 0.093 (p10 −0.236 ± 0.113, p23 −0.324 ± 0.152) |
| 2.3 | p10/p23 s1–s4 | 32 | **−0.591% ± 0.097** (p10 −0.603 ± 0.157, p23 −0.578 ± 0.119) |

A judge run that gets 2.3–3.0 s CPU on test 10 or 23 loses 0.3–0.6%, i.e. 0.1–0.2 points. That is about 1 sd of the
intrinsic luck: real, but not the whole spread.

## 5b. PANEL_VERDICT BRIEF 6 (sparse tests: is the controller polluted by near-neutral moves?), on sol_merge + GB 0.45

Build `sol_b6.cpp` = `sol_hv.cpp` plus:
- `HIST=1`: a histogram of |dF|/T over every accepted move (exactly the events the controller counts), per decile of
  the schedule. Heat-bath moves record the chosen candidate's dF; Metropolis moves record their dF.
- `VERB`: prints T, thi and tlo every 0.05 of the schedule.
- `CTH=c`: the controller counts only accepted moves with |dF| > c·T.
- `GT0`/`GT1`: forced geometric T(el) = GT0·base·(GT1/GT0)^el for N ≥ 200. The controller is bypassed; the reset to the
  best before the final 3% is kept.

With no knob set, the output is byte-identical to sol_merge at fixed MAXIT, with or without HIST. GB 0.45 =
`GBK=0.45`, which equals sol_sparse's gate on p10/p23.

**Step 1** (`runs/b6s1/summary.txt`, `b6sum.py`; p10/p23 s1,s2 × 2 seeds, 8 runs per TL):

| | TL 4.6 | TL 8.8 |
|---|---|---|
| accepted moves with \|dF\| < 0.2T | **6–7%** per decile (10% in the last decile) | **6–7%** |
| \|dF\| < 0.5T | 15–16% (21% in the last decile) | 16% |
| modal \|dF\|/T | 2–4 (29%), then 1–2 (25%), 4–8 (14%) | same |
| T/thi (el 0.1 … 0.8 … 0.95) | 0.33 … 0.89 … 0.68 | 0.33 … 0.81 … 0.72 |
| T/tlo | ≥ 7 everywhere | ≥ 7 |

The spectrum is the same in every decile: the controller holds T where the accepted moves look alike in units of T.
**Kill criterion met** (< 30% near-neutral, T off both clamps for most of the run). The controller is not polluted.
The flat T ≈ 0.27·base is the controller's honest answer for this landscape.

**Step 2 anyway** (the coordinator asked for it): paired vs merge + GB 0.45 on p10/p23 s1–s4, solver seeds 101–102
(16 pairs per cell):

| T0 / T1 (× base), forced geometric | TL 4.6 | TL 8.8 |
|---|---|---|
| 0.15 / 0.004 | −8.22% ± 0.27 (0/16) | −7.50% ± 0.23 (0/16) |
| 0.15 / 0.016 | −7.58% ± 0.29 (0/16) | −7.39% ± 0.20 (0/16) |
| 0.3 / 0.004 | −3.10% ± 0.14 (0/16) | −2.56% ± 0.20 (0/16) |
| 0.3 / 0.016 | −2.61% ± 0.12 (0/16) | −2.28% ± 0.15 (0/16) |
| 0.6 / 0.004 | −2.37% ± 0.14 (0/16) | −2.56% ± 0.11 (0/16) |
| 0.6 / 0.016 | −2.16% ± 0.10 (0/16) | −2.02% ± 0.12 (0/16) |
| controller counts only \|dF\| > 0.5T (`CTH=0.5`) | −0.13% ± 0.12 (7/16) | −0.01% ± 0.13 (10/16) |
| same, more pairs on fresh s5–s8 (seeds 111–114) | +0.10% ± 0.08 (32 pairs) | −0.01% ± 0.11 (16 pairs) |
| **CTH=0.5 pooled** | **+0.026% ± 0.067 (48 pairs)** | **−0.008% ± 0.082 (32 pairs)** |

Real cooling is catastrophic on the sparse class at both run lengths: it has to stay hot. This matches fleet/sparse's
acceptance-target sweep. The near-neutral filter changes the counted rate by only ~15%, so T barely moves.
**BRIEF 6 is dead.**

**Coarse placement (asg's decile-lock finding).** I compared the 24 final orders per instance (`runs/traj1`) with a
60 s sol_merge reference on the same instance (`runs/ref60`: +0.26/+1.85/+0.53/+0.76% over the 4.6 s mean on p10_s1,
p10_s2, p23_s1, p23_s2). Correlation with the score:

| measure | p10_s1 | p10_s2 | p23_s1 | p23_s2 |
|---|---|---|---|---|
| shared edges | +0.10 | +0.48 | +0.61 | +0.73 |
| mean \|pos − pos_ref\| | −0.19 | −0.57 | −0.66 | −0.54 |
| decile agreement | +0.05 | +0.52 | +0.19 | +0.37 |

Lucky runs are further along the same path, in edges as much as in layout. The p10_s1 reference is weak; one 60 s run
is itself a single draw. Does the prefix *coarse order* predict the final? The fork runs in §2 answer this without a
model. Copies share the whole state at el = 0.3, coarse order included, and that state fixes only 0–37% of the final
variance (0% at 0.1).

## 6. Recommendations

1. Submit sol_merge as planned. On v2 it raises p10/p23 by ~0.8% and cuts their run-to-run sd from ~0.5% to ~0.3%.
   sol_sparse's GB 0.45 adds +0.10% ± 0.04 on top of sol_merge (§4).
2. For the three judge runs of 10/23, compare the reported CPU times. If the low scores coincide with < 4 s CPU, part
   of the "luck" is the wall-clock guard. If Codeforces' real-time limit is known to allow more, a larger `wallSlack`
   is worth ≈ 0.12 × 25 tests × 0.3–0.5% ≈ +0.4 points per run. Do not change it without that knowledge: one TLE
   costs a whole test.
3. Making every run "lucky" on 10/23 means shifting the mean by ~1 sd ≈ 0.35%. That equals ~1.4× more effective search
   on these tests, which have the steepest time curves. Throughput gains and the sparse worker's bonus strength pay
   most there. A selection mechanism cannot do it.
4. To ask "when is the outcome decided" for any other test, use `sol_diag.cpp` with `MAXIT` + `RSAT` + `RESEED`
   (fork) and `trajcorr.py` (VERB trajectories).

## Files

- `sol_diag.cpp`: sol_merge_full + `DIAG` prints (fast/bonus state) + fork knobs `RSAT`/`RESEED`.
- `sol_hv.cpp`: sol_merge_full + knobs `FU`, `GE2`, `GBK`, `LTM`, `RTBS`/`RTBI`/`RTBD` (reset to best), `PQS`/`PQI`/
  `PQL`/`PQM`/`PQE` (periodic quench). Output is byte-identical to sol_merge at fixed MAXIT when no knob is set.
- `sol_merge_full.cpp`: copy of the readable merge (from claude/fleet-mid).
- `sol_b6.cpp`: sol_hv + BRIEF 6 knobs `HIST` (|dF|/T histogram of accepted moves), `CTH` (controller counts only
  |dF| > CTH·T), `GT0`/`GT1` (forced geometric T), VERB clamp log; `b6sum.py` summarises its stderr.
- `runq.py` (one job per pinned core), `pairq.py` (paired A/B), `varstat.py`, `decomp.py`, `trajcorr.py`,
  `zcount.py`, `pstat.py`.
- `gen5.py`, `gen13.py`, `specs.txt`, `mk.sh`, `stat.py`, `judge.py`: proxy v2 from claude/fleet-bb2.
  `OUT=proxy2/inst SPECS=fleet/hivar/specs.txt SEEDS="1 2 3 4 5 6 7 8" fleet/hivar/mk.sh`.
- `runs/*/res.txt`, `runs/*/pairs.txt`: raw results (per-run outputs are not committed).
