# fleet/syn — direction 1 executed: is proxy v2 a faithful *response model* of the judge?

**Bottom line.**
- Proxy v2 reproduces sol_g4's own judge numbers by construction. It also reproduces the judge's time profile
  (0.2 s probe vs 4.6 s) within about 0.5% on most tests.
- But it does **not** reproduce how the judge's **loose** tests respond to solver changes. Five solvers were measured on the
  judge (sol.cpp 897.07, d1 903.46, submit7 903.91, sol_g4 905.98, 0.2 s probe 884.06).
- Every step of our solver lineage after sol→d1 was worth, on the judge's loose tests, **only about a quarter of what v2
  predicts**:

| step | v2 predicts | judge measured |
|---|---|---|
| d1 → g4 | +0.90% | +0.24% |
| sol → d1 (calibration fixes) | +1.16% | +1.21% (transfers fully) |

- The mid family transfers fine (mismatch ≈ 0). The constrained and small tests are mostly fine.
- Machine speed does not explain it: running at 2× time leaves the v2 differences unchanged.
- **Consequences:**
  - Loose-test gains measured on v1/v2 should be expected to transfer at about 25–50%. This includes sol_merge's loo and
    scan pieces (+0.38% on v2 loose pairs).
  - "Converged / no headroom" verdicts for loose tests rest on a model that is demonstrably wrong about what the real
    instances reward.
  - This is the first judge-data evidence for SYNTHESIS C6(b): the real loose instances differ from our proxies in a way
    that matters for the ranking of solvers. That is exactly where the leaders' +5..8 points can hide.

## Method

**Instances.** Proxy v2 from `claude/fleet-bb2:cf2291A/fleet/pv2` (mk.sh, specs.txt as of this session), instance seeds
1–4, 100 files.

**Solvers.** The four judge-measured ones, built from this branch: `sol.cpp`, `sol_d1.cpp` (= sol_submit unminified),
`ext/submit7.cpp`, `sol_g4.cpp`.
- All four ran **at the same time on cores 0–3, on the same file and seed**, so VM speed drift cancels. Run seeds 1 and 2:
  8 pairs per test.
- d1 got exactly the CPU time the judge gave it on each test (HANDOFF table: e.g. 2.81 s on test 10, 2.08 s on test 17).
- Judge per-test scores:
  - sol / d1: HANDOFF table;
  - submit7 and the 0.2 s probe: `probes/decoded.json` columns 12/13;
  - g4: `fleet/pv2/judge.py`.

**Statistic.**
- For each solver X and test t: mismatch = (v2 paired mean of 100·ln(X/g4)) − (judge 100·ln(X/g4)).
- Noise model for one judge instance and one run per solver: sd² = var_instance(diff) + var_run(X) + var_run(g4), all
  estimated from the v2 runs.

**Tools.** `run4.py` (concurrent runner), `judge_hist.py`, `anal.py`, `znoise.py`, all in `fleet/syn/tools/`.

## 1. Mismatch by family (v2 − judge, % of log score; per-test values in `steps.txt` / below)

| solver vs g4 | loose (10 tests) | mid (6) | other (9) |
|---|---|---|---|
| sol.cpp | −0.61 ± 0.25; χ² = 97 (df 10); worst 6, 19, 2 | +0.09 ± 0.08; χ² 4 | −0.09 ± 0.09; χ² 19 (5, 13, 22) |
| d1 | −0.66 ± 0.28; χ² = 82; worst 10, 23, 6, 19, 2 | +0.17 ± 0.16; χ² 14 (test 3) | −0.03 ± 0.12; χ² 16 (5, 9) |
| submit7 | −0.37 ± 0.16; χ² = 28; worst 6 | +0.10 ± 0.09; χ² 3 | −0.11 ± 0.07; χ² 8 |

Negative means that on the judge the older solver is **closer to g4** than v2 predicts.

Worst single tests (z-scores under the noise model):

| test | sol | d1 | submit7 | v2 says | judge says |
|---|---|---|---|---|---|
| 6 | −7.1 | −4.4 | −4.4 | submit7 0.90% below g4 | submit7 0.58% **above** g4 (38.30 vs 38.08) |
| 19 | −4.8 | −3.0 | | sol 1.70% below g4 | sol equal to g4 (40.197 vs 40.20) |
| 2 | −4.3 | −2.8 | | | |
| 10 (d1 at its judge time of 2.8 s) | | −2.5 | | d1 1.78% below g4 | d1 equal to g4 |
| 23 | | −1.96% | | | |
| 5 | −2.8 | −2.5 | | | |

**The uniform-S loose tests 1, 11, 14 and 15 match well:** all |z| < 1.4.

## 2. Which solver changes do not transfer (lineage decomposition, mean gain 100·ln(B/A))

| step | family | v2 | judge | mismatch |
|---|---|---|---|---|
| sol → d1 (temperature-base fix for sparse / Q=0, phase-0 blocks, adaptive long segments) | loose | +1.16 | +1.21 | −0.05 ± 0.19 |
| | mid | +0.55 | +0.47 | +0.08 ± 0.13 |
| | other | +0.40 | +0.32 | +0.08 ± 0.05 |
| d1 → submit7 (proxy-tuned refinements) | loose | +0.25 | −0.04 | +0.29 ± 0.20 |
| | mid | +0.02 | +0.08 | −0.07 ± 0.22 |
| | other | +0.01 | +0.09 | −0.08 ± 0.06 |
| submit7 → g4 (mainly the g3/g4 persistence bonus; CPU clock, start fix) | loose | **+0.65** | **+0.28** | **+0.37 ± 0.16** |
| | mid | +0.31 | +0.41 | −0.10 ± 0.09 |
| | other | +0.13 | +0.02 | +0.10 ± 0.07 |

- The fix that repaired a gross miscalibration (sol → d1) transfers **exactly**, even on the sparse tests 10/23. There the
  judge gave +3.2/+3.6% against v2's +2.1/+2.5%.
- The refinements tuned on proxies afterwards were worth +0.90% on v2 loose tests but only +0.24% on the judge's.
- Test 6 is the extreme case: submit7 → g4 is +0.90% on v2 and −0.58% on the judge.

## 3. Alternative explanations ruled out

- **Faster judge machine (compression of differences).** All four solvers at TL = 9.2 s on tests 2, 6, 19, 1 and 15
  (4 instances, concurrent): the v2 differences barely move.

  | test 6 vs g4 | 4.6 s | 9.2 s | judge |
  |---|---|---|---|
  | submit7 | −0.68 | −0.98 | +0.58 |
  | d1 | −1.32 | −1.38 | +0.37 |
  | sol | −2.76 | −2.28 | −0.87 |

  Test 19 behaves the same way. Speed is not the cause.
- **"The real loose tests are simply easier or more converged."** The judge's 0.2 s probe / g4 ratio is matched by local
  s8 at TL 0.15 s on v2 within about 0.5% on the loose and mid tests (loose mean −0.31, mid +0.02; test 6: −4.64 vs judge
  −4.57). Exceptions: test 19 (−1.5) and test 13 (+7, the known gen13 early-time gap).
  So the real loose instances reward *search time* as v2 predicts, but not our *specific refinements*.
- **Judge starvation of g4** (2.2–3.4 s CPU on about 3 tests per run) costs at most about 0.3–0.5%. It cannot produce
  1.5–2% on test 6, and it cannot produce a family-wide pattern.
- **One unlucky g4 judge run.** The three solvers' mismatches share g4's judge value. But the lineage table locates the
  loss in specific steps (d1 → submit7 → g4), and sol → d1, which uses no g4 value, transfers exactly.

## 4. What it means for the fleet

1. **Discount v1/v2 loose-test gains.** Expect about 25–50% transfer for anything that is a refinement rather than a
   calibration fix. sol_merge's v2 gain is +0.144% overall: mid +0.17, which should transfer; loose loo+scan +0.38, which
   may be about +0.1–0.2 on the judge. Expected judge gain of sol_merge ≈ +0.8–1.1 points, not 1.3.
2. **Stop treating "converged on proxies" as a verdict for the loose tests.** The real loose instances respond
   differently. Tests 2, 6, 10, 19 and 23 carry structure v2 lacks. Uniform-S tests 1, 11, 14 and 15 look faithful. So do
   mid and most constrained tests.
3. **Direction 2 of SYNTHESIS.md (one differential + structure probe) is now the top priority, and it can be targeted.**
   - Measure on tests 2, 6, 10, 19 and 23, with 1, 11, 14 and 15 as controls:
     - agent-level (row/column) variance share of S and R;
     - S and R marginals (point mass at 0, grid or integers, quantiles);
     - within-pair corr(S, R);
     - the O/pin dispersion.
   - The differential part (a structurally different solver) would say whether simpler or memory-free annealing is
     *better* on those real tests.
   - Judge evidence already points that way: submit7 beats g4 on test 6, sol.cpp equals g4 on 19, d1 equals g4 on 10 and
     23.
4. A **cheap local hypothesis test** before spending a submission is in §5 (running).

## 5. Next: which structure reproduces the judge's lineage response? (in progress)

- Take the mismatching tests (6, 19, 2, 10).
- Build variants that keep g4's judge numbers (score, S/edge, R/edge) but change the generative structure (agent-level
  S/R share, discrete S/R grids, S–R correlation).
- Keep the variant whose sol/d1/submit7/g4 differences match the judge. That variant becomes the proxy-v3 candidate for
  these tests, and it tells the probe what to measure.
