# fleet/merge: one submission file from the verified, independent gains

## Result

**`cf2291A/sol_merge.cpp`** (61,393 bytes, under the 64,000 limit with about 2.6 KB to spare). It combines:

| feature | branch / pinned commit | what it does | where it acts |
|---|---|---|---|
| spd2 (base) | claude/fleet-spd e6db1cc | sol_spd plus a global AVX2 target and inlined kernels; same algorithm as g4, about 1.18 × 1.047 iterations | everywhere |
| scan | claude/fleet-pxb 74ffe1c | loose defaults: pickCut 5 tries instead of 9, no skip-path move, tournament of 3 | loose (mixed/openRoute) N ≥ 200, not mid |
| px13 | claude/fleet-px13 29ad995 | temperature base from the double-centred S/R spread | test-13-like (agent-structured) matrices |
| rev | claude/fleet-rev 57c6459 | exact-wall final phase and equal-length block exchange | N < 200 |
| mid | claude/fleet-mid (this branch) | A0 0.07, no skip moves, no Metropolis moves, bonus to 0.94 | mid family (tests 3, 4, 8, 16, 17, 21) |
| loo | claude/fleet-loo 4751e66 | cost weight ×1.5 until 40% of the schedule, back to 1 at 80% | loose family, n ≥ 350, corr(S,R) ≤ 0.15 |
| xfer | claude/fleet-pxb 44b9496 | the bonus gate is armed when phase 0 ends (g4 left it off for the whole run); a bonus refresh that finds the fast path off waits for the next 5% mark instead of switching the bonus off for good | only when the start is over budget (phase 0) or the fast path is off at a refresh: on no local file |

Versions: **v1** (c6215e3) had the first six rows. **v2** (this one) adds xfer, and keeps scan after a direct test with loo
present (below). v2 gives the same output as v1 on all 335 local files at a fixed MAXIT, because xfer's paths never fire
there. So the paired results for v1 carry over to v2.

**bb1 was left out because of size.** With bb1 the compacted file is 64,949 bytes before loo was added, and 65,754 bytes
with loo (spd base). Removing newlines could make it fit, but it would leave no room for later winners. bb1 is inert on all current
tests (insurance for budget-cliff siblings), so it is the right one to drop. `merge.py --feats px13,rev,mid,loo,bb1` still
builds it.

### Paired benchmarks against sol_g4

Method: A and B run at the same time on neighbouring cores, on the same file with the same seed (`pair.sh`, method from
fleet/loo). Solver seeds 31-34 were never used before. Values are % in log score, mean ± se.

| set | pairs | all | mid | loo+scan | px13+scan | scan only (loose N<350) | rev (N<200) | nothing gated (spd2 only) |
|---|---|---|---|---|---|---|---|---|
| old proxies (50 + 8 pinned mid), 4 seeds | 232 | **+0.222 ± 0.024** (166 wins) | +0.242 ± 0.034 | +0.519 ± 0.066 | n/a | +0.054 ± 0.042 | -0.018 ± 0.018 | +0.044 ± 0.027 |
| proxy v2 (100 files), 2 seeds | 200 | **+0.144 ± 0.022** (125 wins) | +0.173 ± 0.044 | +0.382 ± 0.058 | +0.136 ± 0.029 | +0.075 ± 0.027 | -0.000 ± 0.024 | -0.016 ± 0.026 |

Zero invalid outputs in every run (about 1,100 pairs including the earlier spd-based build: +0.148 ± 0.028 over 176 pairs).

**Per piece.** Each piece was isolated by benchmarking against a build without it; the gated pieces act on disjoint
instance classes.

| piece | old proxies | proxy v2 | verdict |
|---|---|---|---|
| mid (vs spd2 alone) | +0.210 ± 0.045 | +0.142 ± 0.040 (test 3 +0.44) | keep |
| loo (on top of scan) | +0.248 ± 0.095 | +0.104 ± 0.050 | keep (smaller on v2, as expected for a cost-related gain, still positive) |
| loo+scan together (vs spd2) | +0.223 ± 0.063 | +0.306 ± 0.052 | keep |
| scan with loo present (loose n ≥ 350: merge without scan → merge, seeds 51-54) | +0.076 ± 0.034 (112 pairs) | **+0.164 ± 0.037** (96 pairs, 66 wins) | keep: proxy v2 supports it at 4.4 se |
| scan alone on loose N<350 (dedicated, 6 seeds) | +0.004 ± 0.032 | -0.001 ± 0.020 | neutral there; its gain is on n ≥ 350, where loo also fires |
| xfer, phase 0 forced (`BADSTART=1` on both sides, A = `XFIX=0`; v2, seeds 61-62) | n/a | **+0.379 ± 0.045** on the 4 tests that enter phase 0 (04 +0.33, 09 +0.26, 17 +0.64, 22 +0.29; 29/32 wins); +0.009 ± 0.035 on the 4 that stay feasible | keep: zero cost where it does not fire (identical outputs on all 335 local files) |
| px13 (+scan) on test-13 shape | n/a (no old proxy) | +0.126 ± 0.030 (7/8) | keep |
| rev (dedicated, p07/p24, 8 seeds) | -0.013 ± 0.021 | +0.003 ± 0.014 | neutral. It is a robustness fix (1152/1152 optimal on rev's exact checker vs 1147 for g4), not a score gain. Kept |
| spd2 base (classes where nothing is gated, vs g4) | +0.044 ± 0.027 | -0.016 ± 0.026 | throughput only, same decisions; keep |

**No piece turns negative on proxy v2, so nothing was dropped on that criterion.** The only piece left out is bb1, for
size. On scan: another worker's v2 A/B of sol_scan alone against sol_g4 was not significant (+0.069 ± 0.045). Measured where
it acts in the merge (loose n ≥ 350, with loo present, removing only scan), it is +0.164 ± 0.037 on v2 and
+0.076 ± 0.034 on the old proxies (+0.117 ± 0.025 over all 208 pairs). So it stays.

xfer inside the merge also covers mid tests: v2 04 and 17 are mid-family and enter phase 0 under `BADSTART`, so
mid's longer bonus window (to 0.94) runs with xfer's late arming there. They gain the most (+0.33, +0.64).

Rough judge expectation if the proxies carry over: about +0.15..0.2% over sol_g4 overall, i.e. +1.3..1.8 points on the
25-test set. The largest gains are on the loose tests with sparse S (10, 23), test 3 and the other mid tests.

## How the merge is built (scripted, repeatable)

`python3 fleet/merge/merge.py` writes two files:
- `sol_merge_full.cpp`: readable, with every env knob and the VERB diagnostics.
- `sol_merge.cpp`: compacted, the submission.

The steps:
1. **Pinned sources.** Each feature file is copied from its pinned commit into `fleet/merge/src/` (git-ignored). The
   commits are in `PIN` in merge.py.
2. **Porting.** `port.py G4 FEATURE TARGET OUT` turns each feature's line diff against sol_g4 into string replacements
   and applies them to the current target, starting from sol_spd2. Each replacement carries enough unchanged g4 context to
   match exactly once, and is asserted to. If another feature changed the lines on one side, it anchors on the other
   side. All features were written against sol_g4, so this works for any later g4-based winner.
3. **Seam fixes.** These are rewrites with assertions:
   - **Precedence-position slots.** sol_spd keeps per-agent precedence-position slots (`PPs`) that are valid only if
     every position change goes through `setPos(v,x)`. rev's block exchange wrote `pos[v]=x` directly. That leaves stale
     slots, and the precedence kernel would then work with wrong positions, which can produce invalid orders. All raw
     `pos[]=` stores are rewritten to `setPos`, and the script asserts that none remain outside `setPos` itself.
   - **Float prefix sums.** sol_spd keeps `POf/PPf` next to `POd/PPd` for its float prefilter. rev's exact-wall reset
     (and bb1's phase-0 rescue) refreshed only the double copies. Every such refresh now updates both, and the script
     asserts that every `POd/PPd` store has its float twin.
   - **Disjoint gates.** mid's gate allowed up to 65% full windows and loo's needs at least 60%, so for 60-65% both could
     fire. mid now requires < 60%; its judge tests have 25% and 50%.
   - **scan vs mid.** Both switch skip moves off. scan's loose defaults could in principle also fire on a mid-family
     instance with weak precedence (mixed is true when ≤ 50% of the tightened windows are narrow). scan now requires
     `!midF`, so only tested combinations run. No judge test or proxy is affected.
   - **scan as a parameter-only port.** sol_scan's kernel changes (pz masks, multi-length scans) are off at its default
     settings. Only its three loose defaults were ported (`mkscanlite.py`). On all 27 proxy files at 1M iterations this
     is output-identical to sol_scan.
   - **xfer needed no seam fix.** Its four hunks port unchanged: the `XFIX` switch, the `BADSTART` test start, the arming at
     phase-0 end, and the refresh skip. Setting `gS=1` late is safe in the merge for these reasons:
     - the bonus arrays (`gn`, `cand`, `gw`, `ema`), `lastEma` and `gE2` are set unconditionally before the loop, and
       phase 0 does not touch them;
     - mid only moves the bonus window's end (0.94 instead of 0.87);
     - rev's N < 200 never arms (n ≥ 200 in both places);
     - the `double gS` in px13's double-centring block is a different, inner-scope variable.

     `BADSTART` rebuilds through `rebuildAll()`, which uses `setPos`, before the first `POd/POf` initialisation.
4. **Compaction.** `compact.py` removes comments, every env knob except `TL`/`SEED`/`MAXIT`, the VERB diagnostics and
   indentation. Test switches written as blocks (`if(getenv("K")){...}`, xfer's `BADSTART`) are dropped with their block.
   Default behaviour is unchanged: outputs are identical to the full build at a fixed MAXIT (see (a)).

To add a later winner `sol_X.cpp` (g4-based):
1. Add it to `PIN` and to the default feature list in merge.py, and rerun.
2. Add an `X` class to `verify_a.sh`: the instances where only X fires, compared against `merge.py --feats X --name ref_X`.
3. Rerun `pair.sh` / `cmpp.py` and `gates.sh`.

If the winner changes shared per-move state the way spd did, extend the seam rules.

## Verification

**(a) Equality at a fixed MAXIT** (`verify_a.sh`). The spd-based build was run at 0.3M iterations seed 3 and 2M iterations
seeds 11 and 5; the final spd2-based build at 1M iterations seed 7, over 82 files including proxy v2. The merged build was
compared, per instance class, with the build that has only the firing pieces on the same base:

| class | files | merge vs reference | compacted vs readable |
|---|---|---|---|
| mid proxies (p03 p04 p08 p16 p17 p21 + pinned p03q p16q) | 8 | 0 differences | 0 |
| test-13 stand-ins (px13's gen13 families A, R) | 4 | 0 | 0 |
| loose n ≥ 350 (p02 p06 p10 p13 p14 p15 p23) | 9 | 0 | 0 |
| N < 200 (p07 p20 p24, small, tight, pinned, samples) | 28 | 0 | 0 |
| none fires (other proxies, main/tight/pinned n ≥ 400) | 17-24 | 0 (merge = sol_spd / sol_spd2) | 0 |
| final build: scan only (loose N<350), loo+scan, px13+scan (incl. v2 p13) | 6 / 14 / 6 | 0 | 0 |

Each spd-based single-feature build was also compared with its g4-based original, and spd2 with spd and g4. They are identical, with one
exception: px13 on R_s1 at 2M iterations, seed 5. That exception disappears with `SKIPRATE=0`, so it is sol_spd's
documented rounding-level skip-stretch change (about 3% of fixed-MAXIT runs diverge), not a porting error.

**xfer** (`verify_x.sh`, `verify_x2.sh`, 1M iterations, seed 9):
- **Unforced runs.** Merge v2 against v1 (the same merge without xfer) on all 335 local files: 0 differences. The files are
  old proxies with mid seeds, proxy v2, pinned mid, tight, pinned, small, the test-13 stand-ins and the samples. Compacted
  against readable: 0 differences.
- **Phase 0 forced** (`BADSTART=1`). The comparisons are merge against spd2+xfer (none class: v2 05 09 12 18 22 25, old
  09 22) and merge against spd2+mid+xfer (mid class: 04, 17). 44 files were run and 28 entered phase 0.
  - Phase 0's temperature cycle runs on wall-clock time even at a fixed MAXIT, so these runs are not repeatable. With
    plain builds run 4 at a time, 14 files differed between builds. Rerun one at a time, the first of them (old p09_s3)
    matched.
  - `mkdet.py` makes test-only builds where that cycle counts iterations, with the same patch in every build compared.
    With those builds: repeat runs 0 differences, merge against the firing-piece reference 0 differences, spd2+xfer against
    the g4-based sol_xfer 0 differences (32 files).
- **Seam checker** on the merge with `BADSTART=1` (v2 04 09 17 22, 2 instances each, full time): 0 mismatches in
  156,296 checks.

**v2 against the per-class references:** `verify_a.sh` at 1M iterations, seed 7, rerun on the final file. Every class
(scan 6, px13+scan 6, mid 14, loo+scan 14, rev 22, none 18 files) has 0 differences against its firing-piece reference,
and compacted against readable is also 0. All port checks (scan, rev, mid, loo, px13, spd2 vs spd vs g4) are 0 as well.

**(d) Seams, checked at run time.** `mkdbg.py` builds a test binary that checks, every 1024 iterations:
- POd/PPd/POf/PPf against PO/PP;
- pos against p;
- sl/sr/pl;
- every precedence slot against pos of its agent;
- the exact cost.

About 200k checks ran across all feature classes, including tight-budget N < 200 runs where rev's reset fires: 0
mismatches. The same checker on the merge *without* the setPos fix finds 27 mismatches on p07, so the fix is required
and the checker works.

Code read of every seam:
- the order of the gates before window tightening;
- the midF overrides on variables that exist in spd;
- rev's block exchange: bounds, sentinels, precedence checks, and the state update through `setPos` and `syncFast`, which
  in spd also refreshes the float sums;
- px13's arrays, which are MAXN-sized; n = 1 exits earlier;
- loo's `invB` factor, which only applies while μ = 1, with integer budget checks unchanged.

No issues remain.

**(c) Gates on sol_merge.cpp v2** (`gates.sh`; v1's numbers were the same within noise):
- Size 61,393 bytes.
- tight / pinned / small: zero_or_invalid = 0 (348.74 / 743.48 / 1662.32). With every gate forced on the readable build
  (`MIDF=1 LAMG=1 DCTH=10`), also 0 invalid.
- Samples: 14.0714859355 + 0.1836316438 = 14.2551175793.
- Stress (`fleet/mid/stressb.sh`): 600 × n ≤ 14 at TL 0.03 and 200 × n ≤ 130 at TL 0.15 give 0 bad, with and without the
  forced gates.
- Stress with phase 0 forced (`BADSTART=1`): 80 × n ≤ 500 at TL 0.3 and 200 × n ≤ 130 at TL 0.15 give 0 bad, as does
  sol_xfer on the same instances.
- CPU 4.56-4.58 s user + 0.02-0.04 s sys on N=500 files (p03q, p06, p13, p25, a test-13 stand-in). Peak RSS 15.1-15.6 MB.
- `x86_64-w64-mingw32-g++ -O2 -std=c++20` (GCC 13-posix) compiles and links (PE32+). `chkw.sh` (from fleet/spd): 0 aligned
  ymm stack moves; all 119 ymm stack moves are unaligned (vmovups), which is safe under the Windows ABI.
- Only `TL`, `SEED` and `MAXIT` are read from the environment.

## Files

`fleet/merge/`:
- `merge.py`, `port.py`, `compact.py`: the build.
- `verify_a.sh`: fixed-MAXIT equality.
- `verify_x.sh`, `verify_x2.sh`, `mkdet.py`: xfer checks; `mkdet.py` makes test builds where phase 0 is repeatable.
- `mkdbg.py`: seam checker.
- `pair.sh`, `cmpp.py`, `split_ov.py`: simultaneous paired benchmark, method from fleet/loo.
- `bench_s3.sh` (scan with loo present), `bench_x.sh` (xfer with phase 0 forced), plus the earlier `bench_*.sh`.
  Numbers are in `BENCH_NOTES.md`.
- `gates.sh`: validity.
- `chkw.sh`: from fleet/spd, MinGW ymm stack alignment.
- `tools/gen13.py`, `tools/mk13.sh`: from fleet/px13, for the stand-ins.

`cf2291A/sol_merge.cpp` is the submission; `cf2291A/sol_merge_full.cpp` is the same with knobs and diagnostics.
