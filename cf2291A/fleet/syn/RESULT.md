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

## REVISION 22:45 — judge noise on both sides (3 judge runs of g4, coordinator data). Supersedes the numbers above.

Method: g4's judge value is now the geometric mean of 3 runs. Judge run sd per test comes from those runs: t10 0.74%,
t23 0.76%, t6 0.26%, most others 0.05–0.28%. sol/d1/submit7 still have one judge run each, so their run noise is the local
run sd per test. Files: `tools/anal2.py`, `data/anal2.txt`, `data/steps2.txt`.

**What survives (z = mismatch / predicted sd):**

| test | survives? | sol | d1 | submit7 |
|---|---|---|---|---|
| 6 | yes, decisively, for every solver | −7.7 | −4.1 | −4.1 |
| 19 | yes | −4.3 | −2.5 | −0.8 |
| 2 | yes, for sol | −3.0 | −1.7 | −0.3 |
| 23 | marginal, d1 only | | −2.8 | |
| 10 | **no**: within its 0.7% run noise | 0.0 | −1.9 | −0.3 |

- Test 6: on v2, submit7 is 0.90% below g4; on the judge it is 0.30% above g4's 3-run mean.
- Loose χ² (df 10): sol 88, d1 41, submit7 22. Without test 6, submit7 is consistent with v2 (χ² 5 on df 9).
- Mid and other families: consistent, apart from d1 on test 3 (z +3.9, opposite sign) and sol on 22 (−2.9).

**Lineage transfer, judge gain / v2 gain:**

| step | loose (all) | loose without 6 | uniform-S loose 1/11/14/15 | mid |
|---|---|---|---|---|
| sol → d1 | 104% | 108% | 96% | 86% |
| d1 → submit7 | −18% (v2 +0.25, judge −0.04) | −33% | 284% (small numbers) | n/a |
| submit7 → g4 (mostly the persistence bonus) | 71% | 88% | 83% | 115% |
| d1 → g4 | **47%** | 56% | 111% | 134% |
| sol → g4 | 79% | 86% | 102% | 104% |

**Time sensitivity of g4 (TL 1.0 s run on the judge, 900.19) is matched by v2:**

| family | χ² | df |
|---|---|---|
| loose | 7.5 | 10 |
| mid | 8.3 | 5 |
| other | 23.7 | 8 |

The "other" misfit is test 13 (z −2.9, judge flatter, as px13 knew) plus 12, 18 and 5 (|z| ≈ 2.1–2.2).

**Corrected bottom line.**
- v2 is a faithful response model for mid, constrained and uniform-S loose tests.
- It fails decisively on test 6 (lowS) and partly on 19 (lowS) and 2.
- On the loose family as a whole, refinements since d1 transfer at about 50%, not 27%. The earlier figure used g4's run 1
  only, which was a low run on 6, 10 and 23.
- Expected judge value of sol_merge: about +1.0–1.2 points (v2: +1.3).

**Run-to-run sd, local v2 vs judge (coordinator's question):**

| test | local g4 sd | judge sd |
|---|---|---|
| 10 | 0.58% | 0.74% |
| 23 | 0.24% | 0.76% |
| 2 | 0.09% | 0.28% |
| 4 | 0.09% | 0.25% |
| 9 | 0.05% | 0.22% |
| 19 | 0.06% | 0.15% |
| 5 | 0.10% | 0.18% |

- v2 reproduces test 10 but not test 23.
- The judge sd is 2–4× larger on several tests. Part of that is very likely CPU starvation (2.2–3.4 s on about 3 tests per
  run). g4 at 2.2 s loses 0.3–0.8% on these tests (§5), which adds that much spread on time-sensitive tests.
- So the sd is a discriminator only once starvation is modelled, e.g. by sampling TL from the judge's time distribution.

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

## 5. Which structure reproduces the judge's lineage response? Local search for a v3 model (test 6)

`fleet/syn/tools/gen13x.py` is px13's gen13 plus pow, sparse and band marginals and `Rdec`. All 4 solvers ran concurrently
on 4 instances, seed 1. The judge says: sol −0.87, d1 +0.37, submit7 +0.58 vs g4.

| variant on top of v2's test-6 model | sol | d1 | submit7 | g4 pts | g4 S/e | g4 R/e |
|---|---|---|---|---|---|---|
| v2 model, gen13x replica | −2.44 | −1.15 | −0.84 | 38.09 | 79.6 | 0.103 |
| agent-level S, aS 0.3 / 0.6 | −2.65 / −2.20 | −0.89 / −1.09 | −0.75 / −0.83 | 36.2 / 33.3 | 74 / 63 | 0.11 |
| agent-level R, aR 0.5 | −2.42 | −1.38 | −0.73 | 35.1 | 79.6 | 0.184 |
| aS 0.3 aR 0.3 cA 0.5 | −2.47 | −1.07 | −0.72 | 34.8 | 73.6 | 0.145 |
| S–R pair correlation cE +0.3 / −0.3 | −2.29 / −2.79 | −0.96 / −1.01 | −0.91 / −0.60 | 35.0 / 40.2 | | |
| R on a 2-decimal grid; S and R on 2-decimal grids | −2.66 / −2.59 | −1.03 / −1.42 | −1.08 / −0.78 | 38.1 | | |
| uniform R | −2.38 | −0.82 | −0.49 | 38.6 | | |
| log-uniform O and pin | −2.68 | −1.23 | −0.84 | 38.7 | | |
| local precedence, span 0.05 | −1.93 | −0.61 | −0.68 | 36.3 | | |
| narrow windows, wfrac 0.03 / 0.3 | −2.23 / −2.98 | −0.46 / −1.28 | **−0.18** / −0.82 | 37.2 / 38.6 | | |
| low Q (Qmax 10) | −3.85 | −1.93 | −1.35 | 35.7 | | |
| κ 0.65 / 0.80 | −2.99 / −2.55 | −1.38 / −1.05 | −1.16 / −0.80 | 38.9 / 36.9 | | |

None of the 14 structures flips submit7 vs g4, and sol stays 1.9–3.9% behind (judge: 0.87%). The closest is narrower
windows on the constrained 20% (submit7 −0.18%). **This family of generators cannot express what the real test 6 does.**

**Starvation bound** (the judge starves about 3 tests per run; g4's and submit7's per-test judge CPU times are not in the
repo). g4 at 2.2 s vs 4.6 s on v2:

| test | 2 | 6 | 10 | 19 | 23 |
|---|---|---|---|---|---|
| g4 at 2.2 s vs 4.6 s | −0.46% | −0.29% | −0.74% | −0.52% | −0.82% |

Starvation can explain at most these amounts per test, so not test 6 (1.5–2%). **Ask:** with g4's and submit7's per-test
judge CPU times, the residual loose mismatch could be computed exactly.

**The component that fails is the persistence bonus** (`sol_pt.cpp` with `GBM`; R = 1 is byte-identical to g4):

| v2, 8 pairs each, vs g4 | test 6 | test 19 |
|---|---|---|
| bonus off (GBM 0) | −0.92% | −0.62% |
| submit7 | −0.76% | −0.65% |
| bonus ×2 (GBM 0.6) | −0.11% | −0.19% |

- On v2, the whole submit7 → g4 gain on 6 and 19 is the bonus.
- On the judge the same step is −0.58% (test 6) and +0.23% (test 19).
- So on the real lowS tests the bonus is worth about −0.6% to +0.2% instead of +0.6% to +0.9%.
- The fleet's biggest late gain is therefore the piece that does not carry over to the real loose instances.

**§5 addendum (23:05), after sprobe1 showed a full-range S tail on 6/19** (S>90 share 1.5–6.5%; v2 caps S at 91.8):

| variant on test 6 (S = 100·U^2.5) | sol | d1 | submit7 | g4 pts | S/e |
|---|---|---|---|---|---|
| full-range tail only | −2.43 | −1.18 | −0.78 | 39.8 | 86.5 |
| + high-S between Smith-distant agents (gen13 geometry, geoS < 0, geox=smith, w 0.1), −0.4 / −0.8 / −1.5 | −3.1 / −3.0 / −3.0 | −1.7 / −1.6 / −1.0 | −0.9 / −1.2 / −0.9 | 37.5 / 36.0 / 34.6 | 84.0 / 81.8 / 80.3 |
| geometry geow 0.03 | −3.6 | −1.4 | −0.8 | 38.2 | 84.5 |
| geometry on hidden-order rank | −3.4 | −1.5 | −1.2 | 36.4 | 82.2 |

- "Cost-incompatible tails" do pull S/edge into the judge bucket (80.3 at −1.5), but they do not create the judge's
  ceiling: the lineage stays 0.8–3.6% apart.
- Together with §5 and loo's harness (clusters, rank-2, symmetric, planted route, skewed O/pin), about 25 structures are
  now refuted for the d1 ≈ submit7 ≈ g4 ceiling on 6/19.
- The cleanest remaining test is the judge itself: `sol_syn.cpp` (PROBE.md).

## 6. Recommendations (revised 22:55; supersedes the earlier §6)

1. **Trust v2 for mid, constrained and uniform-S loose tests.** sol → g4 transfers at 102–104% there, and the time
   sensitivity matches. **Do not trust it for the lowS tests 6 and 19, nor fully for test 2.**
2. **Withdrawn: the earlier "bonus-off on loose" probe arm.**
   - With the 3-run judge mean, submit7 → g4 (the persistence bonus) transfers at 71% on loose tests, 88% without test 6.
   - A bonus-off arm would most likely lose about 1–1.5 points on the judge. It would gain only on test 6 (≈ +0.3–0.6%).
   - The structure probe already sent to the user (pxb's sol_sprobe1: additive share of Var(S), S > 90 share, residual top
     singular value, corr(S, R)) covers the structure question.
3. **What the judge shows on the lowS tests is a ceiling.**
   - Test 19: sol.cpp 40.197, d1 40.233, submit7 40.111, g4 runs 40.197 / 40.320 / 40.258. All within 0.4%, against a
     predicted spread of 1.7%.
   - Test 6: d1 38.22, submit7 38.30, g4 38.08 / 38.27 / 38.21. g4 at 1.0 s already reaches 37.81, against v2's 1.6% drop.
   - So on the real lowS instances the solvers converge to about the same value early. v2's lowS model (i.i.d.
     S = 91.8·U^2.22) has no such ceiling.
   - Consequences:
     - v2's 60 s headroom for 6 (+0.59%) and 19 (+0.43%), ≈ 0.4 pts, is probably overstated.
     - Whatever structure creates the ceiling must make the best edges easy to find: concentrated or structured top-S
       entries. These are loo's low-rank, cluster and planted-order candidates, not the agent-level, grid or correlation
       ones that §5 excluded.
   - The probe's "residual top singular value" and "share of S > 90" channels are exactly the right readings for 6 and 19.
4. **Per-test judge CPU times of the g4 and submit7 runs** would remove the remaining starvation confounder at zero cost.
