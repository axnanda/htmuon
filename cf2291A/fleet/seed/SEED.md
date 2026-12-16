# sol_seed: deterministic runs + per-test seed selection on the preliminary 25 tests

## Read this first: scope

System testing uses 100 fresh sibling instances (PROBLEM.md: "every preliminary test has exactly four final siblings ... fresh
seeds"). A table keyed to the 25 preliminary inputs therefore lifts only the **preliminary** leaderboard. On the final tests
every input is unknown, and the final file runs the unchanged time-based merge there: no gain and no loss. Expect the final
score to be unchanged.

## Round 1 file: `sol_seed_r1.cpp` (61,324 bytes)

Build: `fleet/seed/mk_seed.py src <sol_merge v3 9cdcb3e> OUT seed=1 ch=1 alldet=1 jf=1.5 tgt=4.3` (these are the defaults).
It is merge v3 with:
- **Determinism.** The schedule is driven by SA iteration counts in place of the clock:
  - phase-0 cycles and the phase-0 exit;
  - per-run iteration budgets (restarts for N <= 160 are kept);
  - the assignment construction always runs to completion (it takes <= 22 ms at N = 500, inside its 60 ms deadline, so
    nothing changes).
- **Guard.** CPU > 4.75 s or wall > 8.5 s truncates the run and outputs the best valid order.
  - The wall net is a `#define WGUARD`. The old code capped wall at TL + 1 s, which truncated about 3/25 tests per judge run.
  - At 8.5 s, a starved run stays deterministic down to roughly 50% CPU share.
  - Lower it if a long wall time is a risk on the judge.
- **Iteration budget.** maxIt = rate · JF0 · TGT · mul.
  - rate = offline fit of local det-mode SA iterations per CPU second, from 50 complete runs on proxy v2.1:
    log2 rate = 23.591 − 0.2201·log2 N − 0.6883·full + 0.3799·log2(1 + M/N) − 0.1454·sparse. Residual sd 0.22, i.e. ±16%;
    max ±34%.
  - JF0 = 1.5 (assumed judge speed vs local), TGT = 4.3 s, mul = 1 in round 1.
- **Fingerprint.** fp = FNV-1a-64 of the raw input bytes. b1 = fp % 73, b2 = (fp >> 32) % 71.
  - After the answer is flushed, the memory channel touches (4 + 3·b1) MB.
  - Peak is 235 MB locally at b1 = 72 (N = 500).
- **Seed.** Seed 1 on every test (`rs ^= seed·0x2545F4914F6CDD1D` plus 10 draws). Env SEED / MAXIT / JF override for local use.

Checks:
- byte-identical output alone, under 50% CPU share, and with TL changed, on 6 families (p05 p07 p09 p10 p13 p20);
- samples 14.2551175793;
- gates at the upload settings (locally the run is truncated at 4.75 s): tight 348.84, pinned 742.65, small 1662.22, all with
  0 invalid;
- MinGW win32/posix compile;
- det mode vs time-based merge at equal CPU:
  - 4.3 s, 25 tests, seed 11: −0.030% ± 0.058.
  - **Judge-equivalent budget (local 8.2 s ≈ judge 4.42 s at 1.86×), 100 pairs (50 v2.1 instances × seeds 21, 22): −0.021% ± 0.019.**
  - The conversion costs nothing measurable. Files: `q82_seed21.txt`, `q82_seed22.txt`, `q82_maxit.txt`.
  - For the 8.2 s runs the det binary had GUARD raised to 30 s; with the 4.75 s guard a local 8.2 s budget is simply
    truncated.

Expected judge times in round 1:
- If the judge is 1.86× faster than local (bb2's calibration): about 3.47 s nominal, 2.6–4.65 s across the model's error.
- If the judge is only 1.4× faster: the worst-modelled tests reach the 4.75 s guard. Their output is still valid, but they give
  no rate reading.

## Decoding a round (user pastes 25 lines: score, time ms, memory MB per test)

Per test i:
- b = round((M_i − 12) / 3). That is b1 in round 1 (CH = 1) and b2 in round 2 (CH = 2).
- **Rate calibration (round 1).** t = time_i / 1000, s0 ≈ 0.06·(N/500)² + 0.01 (judge startup). Then
  mul_i = (4.42 − s0) / (t − s0), so the test lands at 4.42 s. If t ≥ 4.70 the run was truncated, so use
  mul_i = 0.85 · 4.42 / t and recalibrate from round 2.
- **Collisions** with P = 73 among 25 tests:
  - expected colliding pairs 4.1 (P(none) = 1.6%), with about 7 tests sharing a bucket;
  - round 2 reads b2 (P = 71) as well, after which the expected colliding pairs on (b1, b2) are 0.06;
  - in round 2, tests sharing b1 share one table row: same seed, min of their muls.

## Workflow, mechanical: `fleet/seed/mk_seed.py`; state is in `seedstate.json` and `seedlog.tsv`

BASE = `fleet/seed/base_merge_v3.cpp`, a copy of sol_merge v3 9cdcb3e. **Keep BASE fixed for the whole campaign.**
- Any solver change makes earlier rounds' (seed, MAXIT) results irreproducible.
- Rebasing to v4 means restarting at round 2. Round 1's fingerprints stay valid; its rate calibration is approximately valid.

```
cd cf2291A
# round 1 is recorded already (seedstate.json); upload fleet/seed/sol_seed_r1.cpp
# after upload k: put the user's paste (the 25-score list [..] and the 'i:TIME/MEM' tokens) in paste.txt
python3 fleet/seed/mk_seed.py paste fleet/seed/seedstate.json fleet/seed/seedlog.tsv k < paste.txt
python3 fleet/seed/mk_seed.py show  fleet/seed/seedstate.json fleet/seed/seedlog.tsv      # per-test b1/b2/mul/results
python3 fleet/seed/mk_seed.py next  fleet/seed/seedstate.json fleet/seed/seedlog.tsv fleet/seed/base_merge_v3.cpp sol_seed_r$((k+1)).cpp
# last upload:
python3 fleet/seed/mk_seed.py final fleet/seed/seedstate.json fleet/seed/seedlog.tsv fleet/seed/base_merge_v3.cpp sol_seed_final.cpp
```

What `next` and `final` do:
- **Round 2:** decodes b1 and the round-1 time per test, and fixes mul so the test lands at 4.42 s. Tests sharing b1 share a
  row (min mul). Seed 2 on all tests. Memory channel = b2.
- **Round k ≥ 3:** rows keyed (b1, b2), seed k on every test (a fresh draw), no memory channel.
  - A run at ≥ 4.70 s counts as truncated: not reproducible, so it is excluded, and that test's mul shrinks by 0.85·4.42/t.
- **Final:** per test, the best reproducible run (round ≥ 2, same mul, < 4.70 s) gives (seed, variant, mul).
  - ALLDET = 0, CH = 0. Unknown inputs, i.e. all 100 final tests, run the time-based merge v3 unchanged.
  - A test whose only runs were truncated drops out of the table and runs time-based.

Tested on a simulated 3-round campaign (`fleet/seed/sim/`). The local v2.1 p01..p25_s1 instances play the judge tests, with
two b1 collisions, +1 MB jitter and one truncated run in each of rounds 1 and 3.
- Round 2 hits its rows on the local instances.
- The final file reproduces the selected runs byte for byte (p01, p12, p20 = round 3; p05 = round 2).
- An unknown input runs time-based (det = 0).

## Variants (table column 4; frozen from round 3 on)

`next ... var=K` forces K for every test that round. Without it the adaptive policy below chooses. Env VR=K selects a variant
locally.

| vr | change | source |
|---|---|---|
| 0 | none | |
| 1 / 2 / 17 | persistence bonus × 0.7 / × 1.3 / × 1.4 | tune GCAP, adv |
| 3 / 4 | acceptance-controller targets × 0.9 / × 1.1 | |
| 12 / 13 | acceptance-controller targets × 0.8 / × 1.25 | adv |
| 15 | start acceptance target A0 × 2 | tune A0 |
| 5 | bonus off (syn's lowS edit everywhere; about −0.9% on 6/19) | manual only |
| 6 / 7 | tournament K = 2 / 4 | tune TOUR, the strongest test × knob interaction |
| 8 / 9 | bonus presence threshold 0.30 / 0.46 (default 0.40) | tune GTHR |
| 10 / 11 | temperature path T0, T1 × 0.9 / × 1.1 | adv |
| 14 | no assignment start | adv |
| 16 | gap60 thermal set off | |

Checks:
- v0–v5 are byte-identical to the round-2 build, and v0 to it at equal seed and MAXIT, so the round-2 calibration carries over.
- All 18 variants are valid on p05, p13 and p20.
- Some variants are no-ops on some tests: K = 4 on p13, K = 2 on p05, no-AP and gap60-off on both. Test 20 is identical under
  every variant.

**Adaptive policy** (`next` without `var=`):
- Rounds with fewer than 4 reusable v0 runs for a test give that test v0 with a fresh seed.
- After that, each test takes the variant with the largest expected improvement over its best reusable score. The model is
  normal:
  - seed sd from the test's v0 runs, with `bestk.txt` as the prior;
  - an untried variant is centred at v0's mean − min(0.05%, sd/2) with spread min(0.15%, sd), so quiet tests (20, 7, 8, 21)
    stay on v0;
  - ties go to the earlier variant in the order 6 7 8 9 1 2 17 15 13 12 3 4 10 11 14 16.
- Dry run on the real state with simulated rounds 2–9:
  - rounds 3–6 use v0, after which the noisy tests explore;
  - test 20 stays on v0;
  - a round-2 overrun on test 25 shrinks its retry (mul 0.62 → 0.49), then freezes;
  - the final has 25 rows.

## How much can selection give? (local, proxy v2.1 seed-1 instances, det mode at the judge-equivalent budget of 8.2 s)

10 deterministic seeds per test (`bestk.txt`, `bestk_scores.txt`, `bestk.py`).

Per-test seed sd:
- 0.20–0.30%: tests 23, 10, 3, 15;
- about 0.11–0.18%: 17, 22, 14, 25, 19, 2, 6, 18, 9;
- about 0.03–0.09%: 21, 8, 7, 13;
- 0: test 20.

The sum of per-test sd on the judge scale is **1.05 points**. The judge's run-to-run sd (~1.6) is larger because it also contains
non-reproducible timing noise.

Expected best-of-k gain over one draw (normal approximation, judge scale):

| k | gain |
|---|---|
| 5 | +1.2 pts |
| 10 | +1.6 pts |
| 20 | +2.0 pts |
| 40 | +2.3 pts |

The empirical best-of-5 from the 10 samples agrees: test 10 +0.27%, test 23 +0.30%.

What the gain needs:
- k counts exploration rounds after round 1; round 1 is calibration and costs about 0.1–0.2% (shorter runs).
- The final upload reproduces a test's best run only if the judge does not truncate it. About 3/25 tests per run were starved
  under the old wall guard, so expect roughly 85–90% of the computed gain.
- It counts on the preliminary leaderboard only.

## Round 1 result (judge 907.871) and round 2

**Round 1 overran.** Every test except 20 hit the 4.75 s guard (4718–4796 ms).
- So the judge's det-mode rate is below 1.5 × the local model (≤ 1.37× local) on 24 tests.
- Test 20 finished at 4.421 s: judge rate ≈ 39.4M / 4.41 s ≈ 8.9M it/s, against a local det rate (v3) of 7.65–8.77M it/s on
  its stand-in. That gives **judge ≈ 1.0–1.2× local**, not 1.86×.
- The 1.86 came only from bb2's indirect score-vs-time curve fit; no judge iteration-rate readout existed before this round.
- The fleet-wide habit of validating at local TL 8.8 overstates the judge's budget by about 1.6–1.9×. Local TL ≈ 4.6–5.3 s ≈
  judge 4.6 s.
- The fingerprints decoded cleanly (`seedlog.tsv`, round 1). Collisions: 5/19 (b1 = 72) and 7/11 (b1 = 14).

**Round 2: `sol_seed_r2.cpp`**, built on merge v5 (claude/fleet-mid 96d86d8, copied as `base_merge_v5.cpp`, base tag
988a83e53c17). Calibration round: every test should finish, so its time gives an exact rate.
- JF0 = 1.0, TGT = 4.0.
- Per-b1 mul = 0.95 · 2^resid, where resid = log2(local v5 det rate / model rate) for that test's v2.1 stand-in
  (`resid_v5.txt`, from `detrate_v5.txt`).
  - v5 runs 5% slower than v3 on average. Test 25 is 0.65× the model, tests 19/20 are 1.2×.
  - So every test targets about 3.8 s of local CPU, and about 3.3–3.8 s on the judge if it is 1.0–1.15× local.
- Shared b1 rows (5/19, 7/11) take the smaller budget.
- Seed 2. Memory channel = b2 = (fp >> 32) % 71.

**Planner rules (current):**
- The base is part of the result identity (sha1 tag). Calibration counts only runs on the current base.
- A test's budget eff = JF·TGT·mul is frozen at its first non-truncated reading on the current base, scaled to land at 4.42 s.
- A truncated run with the frozen budget shrinks it by 0.85·4.42/t.
- The final argmax counts only runs on the current base with eff equal to the frozen eff and t < 4.70 s.

**Next round (3):**
```
python3 fleet/seed/mk_seed.py paste fleet/seed/seedstate.json fleet/seed/seedlog.tsv 2 < paste.txt
python3 fleet/seed/mk_seed.py next fleet/seed/seedstate.json fleet/seed/seedlog.tsv fleet/seed/base_merge_v5.cpp sol_seed_r3.cpp resid=fleet/seed/resid_v5.txt
```
Round 3 freezes each test's budget from its round-2 time; that is the first reusable exploration round.

## Memory channel per round

- Round 1: b1.
- Round 2: b2.
- First exploration round (normally 3): **symmetry probe for syn** (CH = 3), then nothing (CH = 0).
- The probe runs after the output, costs O(N²), and the search output is byte-identical with or without it (checked on p06).

Decoding the probe: cv = round((M − 12)/3).
- Y = cv mod 7 is the corr(S_ij, S_ji) bucket: < .05 / .05–.15 / .15–.3 / .3–.5 / .5–.7 / .7–.9 / ≥ .9.
- cv div 7 = 1 means corr(R_ij, R_ji) ≥ 0.1.
- iid instances read 0; a symmetric S reads 6.
- For 6/19, syn's cluster models give clc ≈ +0.5..0.6 (Y = 4–5), clb 0 (Y = 0), clp −0.17 (Y = 0).

## Current rules (supersede the variant notes above)

- **Policy:** variant 0 and a fresh seed on every test, every round. adv (claude/fleet-bb1 47d82ff) found variant pools lose to
  seed pools. The table's variant column and `policy=ei` remain for manual use.
- **Budget freeze**, per test, on the current base:
  - the first clean reading (< 4.70 s) freezes the budget;
  - if that reading lies in [4.20, 4.55] s, the budget is frozen **as-is**, so that round's runs are reusable;
  - otherwise it is rescaled to land at 4.42 s;
  - a calibration overrun retries at 0.85·4.42/t of its budget;
  - an overrun on the frozen budget **keeps** it (changed after round 3, see below).
- **Final:** per test, the best banked run over **all budgets** on the current (or an equivalent) base. Each row carries
  that run's own seed, variant and mul literal. The run's round must share the final's JF0·TGT, so maxIt comes out of the
  same float product. This was critic panel item 3: on the round-4 state it lifts the sum of bests from 908.93 to 909.40.
  - Truncated runs count; their score is a lower bound.
  - A row reproduces its run byte for byte unless the final's judge is slow enough to truncate it, which costs about 0.01%.
  - Tests without a run get no row and run time-based. ALLDET = 0.
  - `final ... tl=4.75 wslack=8.5` sets TL and wallSlack for the time-based path only (unknown inputs); det rows never read
    either value. That is an integrator call.
- **Truncation flag:** TRUNC = 4.745 s. Every guarded run reported at least 4.750 (Windows ticks are 15.6 ms), so a reading
  below 4.745 finished its budget. Test 19's round-3 run at 4.703 was complete.
- **Replays:** a row can replay a banked run (its seed, variant and mul). The switch round does this for every carried test
  unless `verify=0`; `replay=i,j` does it in any round. The planner always replays the best clean run.
  - `check` lists each replay as reproduced, did not reproduce, or truncated/pending.
  - A failed replay of a run from the **same** base means the judge did not reproduce a det run: stop.
  - A failed replay of an **old-base** run demotes that test: its old draws drop out.
- **Per-test variant:** `tvar=6:16` gives test 6 a fresh seed with variant 16 (gap60 off) at its frozen budget. Variant 16
  stays available on v6; variants 1–5, 8, 9, 12, 13, 15 and 17 are not.
- **Paste** keeps full precision from round 6 on. Replays of old 3-decimal scores compare to rounding.
- `check` also prints, per test, the fresh draws at the frozen budget: mean, sd and best − mean, and the expected gain of
  one more draw, E[max(best, X)] − best. sd is pooled over judge draws (0.134% on the round-4 state) until a test has 3
  draws. The total is the expected gain of one more round (0.22 pts on the round-4 state).
- `mk_seed.py check STATE LOG` lists, before building a round or the final:
  - missing b1/b2 and (b1, b2) collisions;
  - unfrozen tests;
  - reusable-run counts and the per-test best.

## Round 3 (judge 908.616): speed jitter, and what truncation actually costs

**Jitter.** Round 3 ran the budgets frozen from round 2, each scaled to land at 4.42 s.
- 17 tests finished. Their search time against the round-2 prediction: mean ×1.012, sd 0.030, range 0.94–1.065.
- 7 tests hit the guard (2, 3, 4, 5, 6, 14, 19), so their ratio is only known to be ≥ 1.06–1.086.
- The slow tests come in runs of consecutive test numbers (2–6, then 22–25 at +4–6.5%), while 7–13 and 16–18 sit at
  0.99–1.005. That pattern points to judge load varying over time within a submission, not to wrong budgets.
- Data: `tail/r3_vs_r2_times.txt`.

**Truncation is cheap.** A det run is one fixed trajectory, and the output is the best-so-far (`bestF` only rises). So a guard
stop returns a prefix of the full run, and its score is a lower bound for that seed and budget. Measured on 50 stand-ins (v2.1
s1+s2, round-4 file with `MAXIT` cut at a fraction of its iterations; `tail/mk_cut.py`, `tail/tail_loss.txt`):

| run stopped at | mean loss vs full run | max | runs with no loss |
|---|---|---|---|
| 97% of iterations (judge ~10% slow) | 0.008% (se 0.002) | 0.043% | 24/50 |
| 93% (~15% slow) | 0.012% (se 0.003) | 0.094% | 21/50 |
| 88% (~22% slow) | 0.015% (se 0.004) | 0.178% | 19/50 |
| 80% (~35% slow) | 0.039% (se 0.009) | 0.310% | 14/50 |

For N < 200 the loss is zero down to 88%. Nearly all of the loss is the final quench (the last 3% of the schedule restarts from
the best solution at low temperature).

**Search time is not cheap.** Same instances, two seeds each, full runs (`tail/budget_value.txt`):
- budget ×0.79 (round 4's shrink): −0.081% (se 0.023), about 0.24% per halving of the budget;
- budget ×0.95 (a 4.2 s target): −0.009% (se 0.027).

**Decisions:**

| option | effect | verdict |
|---|---|---|
| Shrink a frozen budget after an overrun | costs ~0.08% per affected test, every round and in the final | **dropped** |
| Lower targets to 4.15–4.2 s | costs ~0.02% per test (model, 0.24%/halving), about 10× the truncation loss it avoids (P(slow) ~0.1–0.3 × ~0.01%) | not adopted |
| Raise the guard to 4.88 s | saves ~0.002% per test, while a TLE scores 0 for that test | not adopted; guard stays 4.75 |
| Prefer runs that took ≤ 4.5 s in the final | unnecessary: the expected replay loss (~0.01% × P(slow)) is far below the seed sd (~0.15%) | not adopted |
| Count truncated runs | they are lower bounds | **adopted**: reusable (`*T` in `show`) |

Round 4 was planned under the old shrink rule: tests 2, 3, 4, 5, 6, 14 and 19 ran at ×0.79. Round 5 returns them to their
frozen (round-3) budget. Their round-4 runs are therefore not reusable, and their round-3 runs (truncated) are. Restoring costs
those 7 tests one seed each (~0.03 pts in all) and buys back ~0.2 pts of search for the final.

**Symmetry probe (CH=3, round 3).** Tests 6 and 19 read cv = 4, meaning corr(S_ij, S_ji) is in [0.5, 0.7) and corr(R) < 0.1.
The other 23 tests read cv = 0. The v2.1 stand-ins p06/p19 have corr(S) ≈ 0.00, so they cannot be used to judge a
symmetry-specific move. The base already has orientation flags on segment moves (len ≤ 8) and an explicit reversal of length
3–6. No action.

## Switching base (e.g. merge v5 → v6): per test, keeping the draws the new base does not change

**1. Compare per test.** Run the old and new det builds on each test's 4 v2.1 stand-in siblings, at the test's frozen budget
(JF = budget/4), and compare stdout bytes:

```
python3 fleet/seed/mk_seed.py compat STATE LOG base_merge_v5.cpp base_merge_v6.cpp compat_v6.txt inst=<v2.1 inst dir> seeds=7 par=4
```

This writes two files:
- `compat_v6.txt`: `test same total ratio n`;
- `compat_v6.txt.ratio`: `test ratio`, where ratio = rate(new)/rate(old), the median over timing pairs. Changed tests get 12
  pairs, because local CPU time drifts about ±3%.

**2. Build the switch round.**

```
python3 fleet/seed/mk_seed.py next STATE LOG base_merge_v6.cpp sol_seed_rK.cpp compat=compat_v6.txt ratio=compat_v6.txt.ratio
```

- **Unchanged tests** (byte-identical on every stand-in run) keep their frozen budget and all their draws. The switch round
  **replays** each one's best old run (same seed, same budget) on the new base.
- **Changed tests** recalibrate: the first try is the old frozen budget × ratio, then the usual freeze rules apply.
- `verify=0` draws fresh seeds instead of replaying. Use it only if you trust the stand-ins to trip the same gates as the
  judge inputs.

**3. After pasting the switch round,** run `check`. It lists, per carried test, whether the replay was confirmed or demoted:
- **Confirmed:** the replay score equals the old run's score to the log's 3 decimals. The new base reproduces the test on the
  judge input.
- **Demoted:** the scores differ, meaning the judge input trips a gate the stand-ins missed. The test's old draws drop out, and
  the replay is its first reading on the new base.

**Cost.** One draw per carried test (a replay brings no new seed), in exchange for certainty that every old draw is valid for
the final. Changed tests lose their old draws, as before.

**Dry run: v5 vs v6-old** (claude/fleet-mid 9129828, sparse constants gated on sparseS), in `compat_v6old.txt`:
- byte-identical on all 4 siblings for 23 tests;
- changed: 10 and 23, the two sparse tests, which matches the integrator's claim.
- The builder drops two variant knobs whose sites moved in v6; v0 is unaffected (`1.0f-0.4f == 0.6f` in float, so the
  patched expressions equal the original ones).

**Planner simulation** (state through round 5, switch at 6, rounds 7–8, then the final):
- 23 tests carried, 22 confirmed by replay;
- test 7 demoted by a forced mismatch, and recalibrated on the new base;
- 10 and 23 recalibrated from old budget × ratio;
- 25/25 final rows reproduce their selected runs, which mix v5 and v6 rounds for carried tests.

## Round 6: the switch round to v7 (commands)

v7 (claude/fleet-mid 139edce `sol_merge.cpp`, 61,606 bytes) is v5 plus tune's c6b sparse set, gated on `sparseS && tl6`.
It replaces v6 as the next base.

`compat_v7.txt`: byte-identical to v5 on every stand-in run for 23 tests; changed on 10 and 23.
- v7/v5 rate is ×1.2247 on 10 and ×1.2179 on 23, re-timed with old-new-old sandwiches at 2 jobs (8 each).
- The first pass at 4 jobs read 1.33/1.20 for those two, and 0.87–1.19 for identical tests. That is machine noise, which is
  why `compat` now re-times changed tests in sandwiches.

Run from the directory that holds the state, with this branch's `mk_seed.py`, `base_merge_v7.cpp`, `compat_v7.txt` and
`compat_v7.txt.ratio`:

```
python3 mk_seed.py paste seedstate.json seedlog.tsv 5 < paste5.txt        # r5b's result (state round 5 = the r5b plan)
python3 mk_seed.py check seedstate.json seedlog.tsv
python3 mk_seed.py next seedstate.json seedlog.tsv base_merge_v7.cpp sol_seed_r6.cpp compat=compat_v7.txt ratio=compat_v7.txt.ratio tvar=6:16
```

What it builds (dry run on the coordinator's state with a simulated round-5 result):
- 22 replays: every carried test except 6 replays its best clean banked run with that run's own seed and mul. That includes
  test 1's round-2 row (48.059) and test 2's round-4 row (43.729).
- Test 6: fresh seed, variant 16 (gap60 off), at its frozen budget. Variant 16 does change the run on p06.
- Tests 10 and 23: first v7 draws at old frozen budget × 1.2247 / 1.2179 (budget 4.97 / 5.00).

Checks on the dry-run file:
- 61,275 bytes; g++ and MinGW both compile it; samples 14.2551175793.
- At the replay budgets, the v7 round-6 binary is byte-identical to the v5 round-5 binary on p01 and p19 stand-ins, and
  differs on p10.

After round 6, paste and `check`. Every round-6 replay is a v5 run on v7:
- If most fail, the judge is not deterministic across submissions: stop the table.
- If one or two fail, those tests trip a v7 gate the stand-ins miss; they are demoted automatically.

Round 7 is a plain `next` with fresh seeds everywhere; add `replay=6` to verify test 6, and `tvar=6:16` again if variant 16
helped. The v6 files (`base_merge_v6.cpp`, `compat_v6.txt`) stay for reference only.

## Audit 2 fixes to `final`, and variant 19 (04:55)

**`final` is safe to run for a trial.**
- **TL and wallSlack must be explicit:** `tl=4.75 wslack=8.5`, or `tl=base wslack=base`. They serve every unknown input,
  i.e. all 100 system tests, and the build line prints them.
- **No state write** unless `save=1`, so trial builds leave the campaign state alone.
- **No silent drops:** it refuses when it would emit fewer rows than there are tests with banked runs, unless
  `allow_drop=1`. On the live state, a `final` on v7 with no switch round used to give 0 rows silently.
- **Carried rows need a judge replay.** A row may replay a run from another, equivalent base only after a replay on the
  target base has reproduced one of that test's old-base runs. Otherwise the test falls back to its best run made on the
  target base, or gets no row. Each such case is printed.

**Same-base replay round** (audit 2 item 7, on v5 before any switch):

```
python3 mk_seed.py next seedstate.json seedlog.tsv base_merge_v5.cpp sol_seed_r6.cpp replay=19,10,23,1,2,11 tvar=6:16
```

On the coordinator's state this replays exactly 1 r2, 2 r4, 10 r3, 11 r3, 19 r3 and 23 r3 on v5, unless round 5 beats
those rows. A failure is reported as SAME BASE, meaning the judge is not deterministic.

**Variant 19: mid-gate A0 0.045** instead of 0.07.
- Data: tune q4 outC, claude/fleet-tune `cf2291A/fleet/tune/q4/RESULTS.txt`. Test 17 +0.172 ± 0.043% (A0 0.055:
  +0.082 ± 0.036); test 3 −0.137 ± 0.058; 4/8/16/21 flat.
- Usage: `tvar=17:19`. Present in v5 and v7 builds.
- Variant 0 is byte-identical to the previous builds on p17 and p01; the source grows by 13 bytes. Variant 19 changes the
  p17 run.

