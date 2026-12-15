# fleet/merge: one submission file from the verified, independent gains

## Result

**`cf2291A/sol_merge.cpp`** (61,328 bytes, under the 64,000 limit with about 2.7 KB to spare). It combines:

| feature | branch / pinned commit | what it does | where it acts |
|---|---|---|---|
| spd2 (base) | claude/fleet-spd e6db1cc | sol_spd plus a global AVX2 target and inlined kernels; same algorithm as g4, about 1.18 × 1.047 iterations | everywhere |
| scan | claude/fleet-pxb 74ffe1c | loose defaults: pickCut 5 tries instead of 9, no skip-path move, tournament of 3 | loose (mixed/openRoute) N ≥ 200, not mid |
| px13 | claude/fleet-px13 29ad995 | temperature base from the double-centred S/R spread | test-13-like (agent-structured) matrices |
| rev | claude/fleet-rev 57c6459 | exact-wall final phase and equal-length block exchange | N < 200 |
| mid | claude/fleet-mid (this branch) | A0 0.07, no skip moves, no Metropolis moves, bonus to 0.94 | mid family (tests 3, 4, 8, 16, 17, 21) |
| loo | claude/fleet-loo 4751e66 | cost weight ×1.5 until 40% of the schedule, back to 1 at 80% | loose family, n ≥ 350, corr(S,R) ≤ 0.15 |

**bb1 was left out because of size.** With bb1 the compacted file is 64,949 bytes before loo was added, and 65,754 bytes
with loo (spd base). Removing newlines could make it fit, but it would leave no room for later winners. bb1 is inert on all current
tests (insurance for budget-cliff siblings), so it is the right one to drop. `merge.py --feats px13,rev,mid,loo,bb1` still
builds it.

BENCH_PLACEHOLDER

## How the merge is built (scripted, repeatable)

`python3 fleet/merge/merge.py` writes two files:
- `sol_merge_full.cpp`: readable, with every env knob and the VERB diagnostics.
- `sol_merge.cpp`: compacted, the submission.

The steps:
1. **Pinned sources.** Each feature file is copied from its pinned commit into `fleet/merge/src/` (git-ignored). The
   commits are in `PIN` in merge.py.
2. **Porting.** `port.py G4 FEATURE TARGET OUT` turns each feature's line diff against sol_g4 into string replacements
   and applies them to the current target, starting from sol_spd. Each replacement carries enough unchanged g4 context to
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
4. **Compaction.** `compact.py` removes comments, every env knob except `TL`/`SEED`/`MAXIT`, the VERB diagnostics and
   indentation. Default behaviour is unchanged: outputs are identical to the full build at a fixed MAXIT (see (a)).

To add a later winner `sol_X.cpp` (g4-based):
1. Add it to `PIN` and to the default feature list in merge.py, and rerun.
2. Add an `X` class to `verify_a.sh`: the instances where only X fires, compared against `merge.py --feats X --name ref_X`.
3. Rerun `pair.sh` / `cmpp.py` and `gates.sh`.

If the winner changes shared per-move state the way spd did, extend the seam rules.

## Verification

**(a) Equality at a fixed MAXIT** (`verify_a.sh`; 0.3M iterations seed 3, and 2M iterations seeds 11 and 5). The merged
build was compared, per instance class, with the build that has only the firing feature on the same spd base:

| class | files | merge vs reference | compacted vs readable |
|---|---|---|---|
| mid proxies (p03 p04 p08 p16 p17 p21 + pinned p03q p16q) | 8 | 0 differences | 0 |
| test-13 stand-ins (px13's gen13 families A, R) | 4 | 0 | 0 |
| loose n ≥ 350 (p02 p06 p10 p13 p14 p15 p23) | 9 | 0 | 0 |
| N < 200 (p07 p20 p24, small, tight, pinned, samples) | 28 | 0 | 0 |
| none fires (other proxies, main/tight/pinned n ≥ 400) | 17-24 | 0 (merge = sol_spd) | 0 |

Each spd-based single-feature build was also compared with its g4-based original. They are identical, with one
exception: px13 on R_s1 at 2M iterations, seed 5. That exception disappears with `SKIPRATE=0`, so it is sol_spd's
documented rounding-level skip-stretch change (about 3% of fixed-MAXIT runs diverge), not a porting error.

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

GATES_PLACEHOLDER

## Files

`fleet/merge/`:
- `merge.py`, `port.py`, `compact.py`: the build.
- `verify_a.sh`: fixed-MAXIT equality.
- `mkdbg.py`: seam checker.
- `pair.sh`, `cmpp.py`: simultaneous paired benchmark, method from fleet/loo.
- `gates.sh`: validity.
- `chkw.sh`: from fleet/spd, MinGW ymm stack alignment.
- `tools/gen13.py`, `tools/mk13.sh`: from fleet/px13, for the stand-ins.

`cf2291A/sol_merge.cpp` is the submission; `cf2291A/sol_merge_full.cpp` is the same with knobs and diagnostics.
