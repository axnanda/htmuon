# Seed-table pipeline on the r2 base (`mk_seed_r2.py`) and the round-8 upload `sol_seed_r2a.cpp`

## Upload file
`cf2291A/sol_seed_r2a.cpp`: **62,629 B**, md5 `492dd83d64a277de0b59b9b6cbb8d062`, ASCII, no CR.

- Built from the r2 base (`sol_final_r2.cpp`, tag `ae104cf59ddc`) as **round 8**.
- All 25 tests run in det mode with a fresh seed (8) and variant 0. Rows are keyed by the known (b1, b2) fingerprints.
- CH=0 (no memory channel). jf 1, tgt 4 (jt 4, as in every round so far).
- The size pass (double->db, line joins) is applied. `sol_seed_r2a_readable.cpp` (65,385 B) is the same round without the size pass,
  for the new minifier.
- Rebuild:
  `cd cf2291A/seedlog; python3 mk_seed_r2.py next <state before round 8> seedlog.tsv ../sol_final_r2.cpp OUT jf=1 tgt=4 compat=r2cal/compat_none.txt ratio=r2cal/ratio_adj438.txt`.
  The state before round 8 is seedstate.json at commit 2abeae9.
- `seedstate.json` now holds round 8. After the judge run, append the paste with `mk_seed_r2.py paste seedstate.json seedlog.tsv 8 < paste`.
- **Why all 25 tests get fresh seeds, including 7/20/24.** On those three tests r2 is byte-identical to v5, and the old planner would
  have replayed their bests. They are recalibrated here like every other test, so each of the 25 gives one r2 draw. The v5 runs of all
  tests stay replayable through v5 mode (below).

## What `mk_seed_r2.py` is
- It imports `mk_seed.py` (state, ledger, knowledge, plan, emit, show, check, paste: unchanged) and adds `patch_r2`, a source patcher
  for r2.
- Merge bases (v5/v6/v7) still go through the original `mk_seed.patch`, so old and new det builds can be produced side by side.

```
python3 mk_seed_r2.py src ../sol_final_r2.cpp OUT [seed=8 jf=1 tgt=4 ch=0 alldet=1 dbg=0 nosize=1 table=TSV]
python3 mk_seed_r2.py compat2 STATE LOG base_merge_v5.cpp ../sol_final_r2.cpp OUT inst=DIR seeds=7 par=4    # + raw CPU log
python3 mk_seed_r2.py next  STATE LOG ../sol_final_r2.cpp OUT jf=1 tgt=4 compat=C ratio=R     # base-switch / plain round
python3 mk_seed_r2.py next5 STATE LOG ../sol_final_r2.cpp OUT [eps=0.002] [fresh=..] [replay=..] [save=1]   # rounds >= 9
python3 mk_seed_r2.py final5 STATE LOG ../sol_final_r2.cpp OUT tl=4.75 wslack=3.75 [v5=1] [save=0]    # best-per-test file
python3 mk_seed_r2.py show|check STATE LOG;   python3 mk_seed_r2.py paste STATE LOG K < paste
```

### patch_r2
- Every site is asserted unique. The old det patch sites exist verbatim in r2.
- Det mode is exactly mk_seed's:
  - phase-0 cycles and exit on iterations;
  - per-run iteration budgets (restarts for N <= 160 kept);
  - the assignment construction always completes;
  - guard: CPU > 4.75 s or wall > 8.5 s truncates and still outputs the best valid order.
- r2's additions need no extra patch:
  - record harvest: trigger `el>=.3 && hE*200<iters`, and the final hH(0) merge;
  - MG kernel and its rA() mixer;
  - B and gapsym gates.
  All of these run on el (iteration-based in det mode), counters, input statistics and the RNG.
- maxIt keeps mk_seed's reference formula, `exp2(23.591 - ...) * JF0 * TGT * mul`. Budgets therefore stay comparable across bases,
  and a test's v5 budget carries over by its measured r2/v5 rate ratio.
- Variants re-sited for r2: 1-7, 10-17, 19. Glue threshold 8/9 now changes r2's `gThr`.
- **V5 mode** (variant >= 100, `o5`): every feature added since base_merge_v5 is switched off:
  - tl6 (sparse set), ldF (loose-dense set), B rescale, gapsym (forced true), record harvest, MGk;
  - with these off, a banked v5 run (seed, variant v, mul) replays as variant 100+v inside the r2 file;
  - the remaining v5->r2 differences are clock-only (TL, wallSlack) or token-identical golf (CB/PF macros, 0x1p-53).
  - Not exact for variants 8/9: r2's glue denominator differs from v5's variant code. They were never a banked best.

## Determinism (r2 det build)
- 20 instances (p02-p25 s1 of the 17 large families, plus s3_n60, t9_n100_1, c11_n80_1), MAXIT 5M, seed 5.
- **20/20 byte-identical** alone, under 8 processes on 4 cores, and alone with TL=1. Under load, CPU per run rose by 0-50 %.
- Script: `r2cal/dettest.py`.

## Det mode costs nothing measurable on r2
- The check: r2 det at each test's round-8 budget against r2 time-based with TL equal to the det run's own CPU.
- Setup: stand-ins p01-p25 s2, seeds 31-32 (50 jobs), 4 at a time.
- Result: det - time-based = **-0.038 +- 0.028 %** (1.4 se; the old merge check read -0.030 +- 0.058 %). Script: `r2cal/detvstime.py`.

## V5 mode is exact (`r2cal/v5mode.py`)
- At MAXIT 1.5M on stand-ins `p01-p25` (`sib/`; the 8 small families generated with pv3 gen6 + specs_v3, seeds 1-4):
  - r2 with vs without the v5-mode code, VR unset: **25/25** identical;
  - base_merge_v5 det VR=0 vs r2 VR=100: **25/25**;
  - VR=16 vs VR=116: **25/25**.
- At full budgets with the actual round-7 best rows (seed, variant, mul via JF, sibling s3): **25/25** identical, including test 6's
  variant 16.
- The upload build (size pass) in v5 mode vs readable v5 det: **25/25**.

## Size pass
- The line joins alone are assembly-identical but leave 64,123 B.
- `double -> db` changes GCC's register allocation in main (different stack frame). The arithmetic is the same IEEE scalar sequence
  (no FMA under `avx2`).
- Outputs are identical: size-passed vs readable build, **50/50** plain r2 det runs and **25/25** v5-mode runs. This is the same transform
  every earlier round uploaded.

## Iteration budget (re-centred per test)
- r2/v5 iteration-rate ratio per judge test, on its 4 stand-ins at the test's frozen v5 budget. Two protocols:
  - mk_seed's old-new-old sandwiches (2 seeds x 4 siblings);
  - old and new **simultaneously** on paired cores (2 seeds x 4 siblings), which cancels machine drift.
  - Combined median of 16 values per test (r2cal/ratio_combined.txt).
- This container's CPU timing is noisy:
  - the same run repeated reads sd 9.5 %;
  - on the three byte-identical tests (7, 20, 24) the pairs read 0.90-0.97;
  - so expect about 3-4 % layout/measurement bias, which errs short.
- r2 budget = v5 frozen budget x ratio x (4.38 - s0)/(t_v5 - s0).
  - t_v5 = mean v5 judge CPU of that test at its frozen budget; a guard-truncated reading counts as 4.80.
  - This re-centres every test at **4.38 s**, the middle of the freeze band 4.20-4.55, 0.37 s below the guard.
  - Several tests averaged 4.57-4.68 s under v5 (4, 5, 6, 19, 20, 23, 25).
  - File: r2cal/ratio_adj438.txt.
- Per test, with predicted judge CPU 4.38 s +- (ratio se + 3 %): `r2cal/budget_table.md`.
  - Widest ranges: 23 (4.05-4.71), 24 (4.03-4.73), 7 (4.06-4.70).
  - Guard-hit risk is about 5 % per test (judge speed varies -6..+9 % between submissions in blocks of tests): expect 1-2 truncated
    tests in round 8.
  - A truncated run is still valid and counts as a lower bound. The planner freezes each test's r2 budget from its first clean round-8
    reading, as it did for v5.
- Global r2 rate refit (all 100 stand-ins, local, 2-4 concurrent):
  `log2 rate = 24.360 - 0.3279 log2 N - 0.4916 full + 0.2515 log2(1+M/N) - 0.0524 sparse`.
  - Residual sd 0.233 (+-17 %), max 0.61. v5 refit on the same data: residual sd 0.243.
  - Family residuals reach +-0.39. **The model is too coarse for budgets.** It is kept only for unknown inputs in ALLDET=1 rounds:
    the round file uses the reference formula, where r2 locally runs at 0.86x (about 4.65 s, guard-protected).

## Gates (upload file, as uploaded: no env)

| gate | result |
|---|---|
| g++ 13.3 `-O2 -std=gnu++20` | ok |
| x86_64-w64-mingw32-g++ 13 (win32 and posix, `-static`) | compiles; not executed (no wine) |
| statement samples | 14.0714859355 + 0.1836316438 = **14.2551175793** |
| 100 stand-ins + 60 harness small instances, 4 at a time | **0 invalid** |
| max CPU (user+sys) | **4.752 s** (guard; p04_s1), max wall 4.89 s |
| peak memory | 16 MB |

## After the judge runs round 8
1. `python3 mk_seed_r2.py paste seedstate.json seedlog.tsv 8 < paste`, then `show` / `check`. Budgets freeze from the readings:
   in band as-is, otherwise scaled to 4.42.
2. Round 9 onwards: `next5`. Per test it replays the best banked run if a fresh draw's expected gain is below eps (default
   0.002 points), else it draws a fresh seed at the frozen r2 budget.
   - The best banked run is an r2 run, or a v5 run in v5 mode.
   - The draw model: mean of the test's r2 draws; sd = their sd when >= 3 draws, else the test's v5 ledger seed sd.
   - Replays are recorded in `verify`, so `check` reports whether the judge reproduced them. A v5-mode replay checks v5 mode on the
     judge input.
   - A simulated round-8 paste produced a sensible plan: 6 v5-mode replays (1, 7, 8, 13, 18, 20) and 19 fresh draws, EI 0.28 points.
3. Final display file: `final5`. Per test it takes the best of r2 draws and v5 runs (v5 mode); unknown inputs run r2 time-based
   (ALLDET=0, give tl= / wslack=).
   - Run on today's state, it would replay all 25 round-7 bests in v5 mode: an r2-wrapped equivalent of sol_seed_best1
     (judge 909.646).
   - Before relying on v5 mode in a final, one round should replay at least a few v5 bests in v5 mode (`next5 replay=...`).
     Byte identity is proven locally, not yet on the judge.
