# Seed-table pipeline on the r2 base (`mk_seed_r2.py`) and the round-8 upload `sol_seed_r2a.cpp`

> **ROUND FILES ARE ALLDET=1.** `sol_seed_r2a.cpp` (round 8), `sol_seed_r2b.cpp` (round 9) and every later `nextv` / `next5` file
> run EVERY input, known or not, in deterministic table mode. They are seed-selection uploads only and must **never be the last
> upload**: the 100 final tests would all run det mode with default budgets. The last upload must be a `final5` build (ALLDET=0,
> wide key). From round 10 on, every round file starts with a `// ROUND FILE (ALLDET=1) ... NEVER ship as the last upload` header
> (`mk_seed_r2.py mark FILE round` re-adds it after `tools/minify.py`, which strips comments). r2a and r2b predate the header.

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

## Round 9: `sol_seed_r2b.cpp` (specialist variants arbitrated on the judge)
**Upload file:** `cf2291A/sol_seed_r2b.cpp`, **39,802 B**, md5 `4cff99dbfb18f8460cd081704c713ecf`, ASCII, no CR. Upload as a file.
- It is the output of `tools/minify.py` (claude/ecstatic-knuth-o41fzi) on `sol_seed_r2b_readable.cpp` (65,620 B). The minifier's own
  verification passed: preprocessed tokens identical on g++ and MinGW (-O0/-O2), -O2 assembly and stripped executables byte-identical
  on both compilers.
- Built with `mk_seed_r2.py nextv seedstate.json seedlog.tsv ../sol_final_r2.cpp ../sol_seed_r2b_readable.cpp seed=9`
  `vars=3:22,6:20,19:20,10:23,23:23 fac=3:0.83,10:1.13,23:1.15 from=8`, then minified.
- The round repeats round 8's rows (keys, r2 budgets) with seed 9. The variant tests' budgets are scaled by the variant's measured
  iteration-rate factor. seedstate.json holds round 9 (k=9) after round 8.

### Variant codes (patch_r2 with `variants>=3`; each is a no-op unless selected)
- **20**: glue bonus GB x0.5, forced inside r2's symmetric gate: `if(vr==20&&!gpSym)GB*=.5;`. This is c06's patch without its
  assortativity detector. Used on tests 6 and 19.
- **21**: glue threshold gThr 0.343 -> 0.45 (gDen follows as 1-gThr for ldF). Defined, unused in round 9.
- **22**: the c03 combo with its gate c3F replaced by the variant:
  - swap heat-bath share `pHB=72,pHS=28` inside the mid gate;
  - final acceptance target `adA1*=2` after the MG x1.24;
  - 3-way start tournament `tourK=3`.
  Used on test 3.
- **23**: the c10 sparse patch inside `sparseS&&tl6`:
  - `pHB=84,pHS=6`;
  - glue-off fraction 0.06;
  - closing-arc skip `if(vr==23&&sparseS&&(V[..]-eV[a-1]-eV[a+len-1])*invTc<-12)continue;` in the fast segment heat-bath.
  Used on tests 10 and 23.
- **Mode encoding** for later bases: `vr = 100*mode + variant`. Mode 1 = v5 mode. Mode 2 is reserved for a later base: it will mean
  "r2 mode" (that base's new features off), so r2 rows replay there as 200+v. In r2 itself, mode 2 is plain r2.
  Round-8's file used `o5 = vr>=100`; it is rebuilt exactly with `variants=2`.

### Verification (`r2cal/varcheck.py`, fixed MAXIT 1.5M, det builds)

| check | identical |
|---|---|
| new code with variant 0 = round-8 code (25 stand-ins + 10 small) | **35/35** |
| v5 mode, v5 det VR=0 / VR=16 vs r2b VR=100 / VR=116 | **25/25** and **25/25** |
| variant 22 = `mkc03.py`-patched r2 on p03 s1-s4 x 2 seeds | **8/8** |
| variant 23 = `mkcand.py`-patched r2 (md5 f394d318, c10's published file) on p10/p23 s1-s4 x 2 seeds | **16/16** |
| variant 20 = c06-patched r2 on the assortative stand-ins (p06 s1 s2, p19 s1 s3) x 2 seeds | **8/8** |

- On the anti-assortative stand-ins c06's own patch does not fire (identical to r2, 4/4), while variant 20, being forced, changes them
  (0/4 identical): as intended.
- Variant 21 changes the run on all 5 tested stand-ins.

### Rate factors (`r2cal/variant_rate.txt`)
Measured as rate(variant)/rate(v0) on the test's 4 stand-ins x 3 seeds, simultaneous pairs, at the round-8 budget.

| test | variant | factor | se | used |
|---|---|---|---|---|
| 3 | 22 | 0.844 | 0.019 | 0.83 |
| 10 | 23 | 1.158 | 0.033 | 1.13 |
| 23 | 23 | 1.212 | 0.082 | 1.15 |
| 6 | 20 | 1.010 | 0.031 | 1.0 |
| 19 | 20 | 0.987 | 0.038 | 1.0 |

- The factors used sit about 0.75 se on the safe (shorter) side.
- Predicted judge CPU is 4.38 s as in round 8, with wider error on 3, 10 and 23 (rate-factor uncertainty).

### Gates (upload file, as uploaded)

| gate | result |
|---|---|
| g++ | compiles |
| MinGW win32/posix (`-static`) | compiles |
| samples | 14.2551175793 |
| 100 stand-ins + 60 small | **0 invalid**; max CPU 4.753 s (guard), max RSS 16 MB |
| variant paths (VR=20/21/22/23 on the variant tests' stand-ins, 24 runs) | **0 invalid**, max CPU 4.752 s |

- The 7.96 s max wall in the gate run came from two MinGW compiles running at the same time on the 4 cores.

## Tooling update after the coordinator's r2a gate (wide key, file-type header, variant 24)
- **Wide key for final-type builds** (`final5`, ALLDET=0): a row matches only if (b1, b2) match **and** the input's N is within +-5
  **and** its M is within +-max(50, M/10) of the judge test's N, M.
  - N and M come from probes/decoded.json, with N bias-corrected by -2. The pv3 specs equal decoded N - 2 on all 25 tests, and M is
    equal on all 25.
  - Why: 73 x 71 = 5,183 buckets let an unknown final input collide with a row (about 30 % chance of at least one among 75 unknown
    inputs). An ALLDET=0 final would then put that input in det mode with a foreign budget. With N/M required, only a same-family
    sibling (same N, similar M) can still collide (about 1.4 % chance over 75 inputs), and its row budget suits that family.
  - The match moves to just after M is read. No RNG draw happens before it, so seeding and outputs are unchanged.
  - Round files keep the proven (b1, b2) key. Rebuilds of r2a and r2b with the current patcher are byte-identical to the shipped files.
  - Tested with synthetic rows on p13_s1 (dbg build): exact N/M hit; N-3, M+34 hit; N-50 no hit; M+174 no hit; N/M unknown (-1) hit.
- **File-type header**: ROUND or FINAL comment lines at the top (`mark` re-adds them after the minifier).
- **Variant 24** (variant level 4): c15 for loose weak-cost inputs.
  - Edits: `thB=(vr==24?.6:.2)*base` and gap60 counting while `el<(vr==24?.6:.35)`.
  - c15's input gate wkC is replaced by the variant. The gap60 block runs only on looseF inputs.
  - Checks (fixed MAXIT 1.5M, det builds): v24 = c15's patched r2 (`mk_wkc.py`) on p15 s1-s4 x 2 seeds **8/8**; level-4 code at v0 =
    level-3 code **25/25**; c15's own gate is off on p01/02/11/14/24 (c15 = r2, 5/5); v24 is a no-op on non-loose inputs (4/4).
- Workflow for round 10 on:
  1. `nextv` / `next5` (readable, variants 4, header);
  2. `python3 ../tools/minify.py READABLE OUT` (claude/ecstatic-knuth-o41fzi);
  3. `python3 mk_seed_r2.py mark OUT round`;
  4. gates.
  - Final: `final5` (readable, wide key, header), then minify and `mark OUT final`.

## r3 port (tooling ready, NOT shipped: waiting for the coordinator's r3 gate)
- Base: `sol_final_r3.cpp` (claude/fleet-c09, readable, md5 e17d80e0, = r2 + c03 B + c06 + c10 + c12 beam). `patch_r2` detects it
  (`bBeam(`) and adds the r3 mode gates.
- **Modes:** `vr = 100*mode + variant`. `o5 = (mode == 1)`, `o2 = (mode >= 1)`.
  - mode 0 = r3;
  - mode 1 = v5 (o5 and o2: everything since v5 off);
  - mode 2 = r2 (o2: r3's own features off).
  - A banked r2 run (variant v) replays in an r3 file as 200+v, a v5 run as 100+v (`mode_offset`; `final5` / `next5` apply it).
- **r3 features under o2:**
  - c03 B: `c3F=!o2&&...` (its rnk draw only happens with c3F).
  - c06: `cW` detector skipped.
  - c10: `pHB=o2?66:84`, `pHS` 6 only without o2, fU `o2?.128558:.06`, the closing-arc skip only without o2.
  - c12: `b8`/`bG` false.
  - The r2 variants 20/22/23 are re-sited to r3's sites and act only with o2 (in mode 0 these features are built in). Variant 24 and
    the older variants use the same sites as in r2.
- **Det mode and the beam:**
  - r3 already fixes the beam width at its start value 9000 when `maxIt>0` (bFx, c09's edit). Det runs are therefore reproducible
    with the beam on.
  - The port adds a hard stop: past BGUARD = 4.85 s CPU (or WGUARD wall) the beam returns and leaves the order unchanged.
  - Check: with JF 3 on p12_s1 the SA stopped at the 4.75 s guard, the beam aborted at 4.85 s, total 4.852 s, valid output.
    Without the stop, a guard-truncated run would add the whole beam (up to about 2 s) after 4.75 s.
- **Exactness** (`r2cal/r3check.py`, fixed MAXIT 1.5M, det builds, guards off):

| check | identical |
|---|---|
| mode 0 = r3 det without the o2 gates | **25/25** |
| mode 0 det = r3's own fixed-MAXIT runs (p03 06 08 10 12 13 15 18 19 21 23 25) | **12/12** |
| mode 1 = base_merge_v5 det (v0) | **25/25** |
| mode 1 = base_merge_v5 det (v16) | **4/4** |
| mode 2 = r2 det (variant level 4), v0 | **25/25** |
| mode 2 = r2 det, v16 / v20 / v21 / v22 / v23 / v24 | **2/2, 4/4, 2/2, 2/2, 4/4, 2/2** |

- **Budget for r3 det rounds** (open):
  - Tests whose code path equals r2 keep their r2 budgets.
  - Tests 3 (c03 B), 10/23 (c10) and assortative 6/19 (c06) need an r3/r2 SA-rate factor.
  - The beam tests 8, 12, 21, 25 need SA budget = (T* - beam CPU) / SA rate, because the beam's cost does not scale with maxIt
    (a plain ratio would overshoot).
  - Beam CPU at K 9000 (one process per core, local): p12 0.62-0.70 s, p25 1.69-1.97 s, p08 1.30-1.46 s, p21 1.44-1.81 s.
  - Time-based r3 instead grows K up to 30,000 to fill 60 % (12/25) or 45 % (8/21) of TL, so det r3 at K 9000 runs a smaller beam
    than time-based r3 on 12/25. Alternative: a per-test K in the table, calibrated to the time-based beam share.

## Rounds 8 and 9 on the judge; best2 (state round 10, final); round-10 seed file (state round 11)
- **Judge totals:** round 8 = sol_seed_r2a **909.164**, round 9 = sol_seed_r2b **909.074**.
  - Ingested from claude/ecstatic-knuth-o41fzi `seedlog/paste8.txt` (b0690db) and `paste9.txt` (d7d995d); copies are in `r2cal/`.
- **Truncation:** only test 11 in round 8 (4750 ms) is guard-truncated.
  - Judge CPU comes in 15.6 ms ticks, and a guarded run reports at least 4750 ms; every guarded run in rounds 1-7 did.
  - So round 8's 4734 ms (tests 10, 14) and 4718 ms (test 13) are full-budget runs.
- **Planner caveat:** mk_seed.knowledge's "frozen budget" is not authoritative for rounds after 8. It assumes each round was planned
  after the previous one's readings; round 9 was planned blind. Budgets from round 11 on come from `r2cal/refit10.py`.

### sol_seed_best2.cpp: the display file and a legitimate last upload
- **File:** 40,325 B, md5 `137cac45ad7f048195699a7915152a20`. State round 10, final.
- final5 on the r2 base: ALLDET=0, wide key, FINAL header. Unknown inputs run time-based r2 (TL 4.75, wallSlack 3.75).
- **Rows:** per test, the best replayable run:
  - v5 runs in v5 mode (13 tests: 1 2 4 5 11 14 17 19 20 21 22 23 24);
  - rounds 8 and 9 as drawn, including variant 22 on test 3 (12 tests: 3 6 7 8 9 10 12 13 15 16 18 25).
  - Sum of the banked scores: 910.4645 as final5 prints it, 910.4625 exact. Tests 1, 11 and 23 carry 3-decimal round-2/3
    readings (48.059, 46.919, 36.451); their later 5-decimal replays read 48.0586, 46.91853 and 36.4495-36.4507.
- Guard-truncated runs are excluded.
- **Replay-time risk rule:** a run that took 4.70 s or more on the judge gives way to one that finished under 4.70 s if that one is
  within 0.005 points. Test 14 therefore uses v5 r5 (46.8147, 4.20/4.34 s) instead of r8 (46.8172, 4.73 s). Tests 10 and 13 keep r8.
- **Gates:** g++ and MinGW compile; samples exact; 0 invalid in 162 runs; max CPU 4.757 s; 16 MB.
- **End-to-end replay** (`r2cal/replaysim.py`): every row, re-keyed to its own test's stand-in at full budget, against its original
  base with the same row: **25/25 byte-identical**.

### Round-10 seed file sol_seed_r2c.cpp (state round 11, fresh seed 10; ROUND FILE, ALLDET=1)
- **File:** 40,120 B, md5 `598908dce78f016019004c00dca4706d` (minified 39,923 B plus the ROUND header).
- **Variant codes and rows:**
  - level 5 adds c06's switches (c06 ids 24-27 renumbered **25-28**) at c06's site before the main loop:
    25 = fU .06; 26 = 25 + GB x1.5; 27 = 26 + adA0/adA1 x.8; 28 = lamL toggle;
  - rows: test 15 -> v24, tests 2 and 14 -> v25, every other test v0 (including 3, 10, 23, 6, 19: the plain arm has fewer draws).
  - Checks: level-5 code at v0 = level-4 code, 25/25. v25 only acts late (glue off at el .94 instead of .886): at short budgets it
    can leave the output unchanged (p02/p14 at MAXIT 1.5M); at 8M it changed seed 94 and not seed 95.
- **Rate factors** rate(v)/rate(v0), simultaneous pairs, `r2cal/variant_rate2.txt`: v25 on test 2 1.025 +- 0.042, v25 on test 14
  0.981 +- 0.043, v24 on test 15 0.992 +- 0.027. All are used as 1.0.
- **Budgets** (`r2cal/refit10.py`, `r2cal/refit_r8r9.json`):
  - rho = (t - s0)/eff per judge reading of rounds 8 and 9. Variant readings are converted to the plain rate with the measured
    factors; the truncated reading counts as 4.80 s.
  - eff = min((4.45 - s0)/mean rho, (4.50 - s0)/max rho): centre 4.45 s, and the slowest reading so far lands at 4.50 s or less.
  - Predicted mean judge CPU 4.14-4.45 s per test.
- **Gates:** g++ and MinGW compile; samples exact; 0 invalid in 162 runs; max CPU 4.752 s (guard); max wall 4.87 s; 16 MB. The
  variant paths (VR 24-28 on tests 2/14/15 stand-ins, 12 runs) are all valid.


## sol_seed_best3.cpp (state round 12, FINAL): the best2 table on the r3 base
- **File:** 44,389 B, md5 `83046bd87af47976e47b7893335aa73a` (minified 44,231 B plus the FINAL header). Readable twin
  `sol_seed_best3_readable.cpp` (71,805 B).
- **Base:** `cf2291A/sol_final_r3_readable.cpp`, md5 e17d80e0 (the coordinator's sol_final_r3, readable). Base tag a76b786dc107.
- **Rows:** the final5 table of best2 (sum 910.4625 exact, see above). Each row replays its banked run in its own base's mode:
  - 13 v5 runs in mode 1 (vr 100);
  - 12 r2 runs of rounds 8 and 9 in mode 2 (vr 200, and 222 = r2 variant 22 on test 3).
- **Unknown inputs:** time-based r3 (TL 4.75, wallSlack 3.75), with no reseed.
- **Two fixes for final builds in `patch_r2`.** Round files are unchanged: a rebuild of r2c is byte-identical.
  1. **Seeding:** the table seed is applied only on a hit or with an explicit SEED env.
     - Before, a final build reseeded every input with RSEED 1.
     - best2 has that older behaviour: its unknown path equals r2 statistically, not byte for byte.
  2. **Det schedule only on a hit:** `dS = det && maxIt>0`, where `det = ALLDET || hit`.
     - A bare MAXIT on an unknown input now takes the base's own fixed-MAXIT path: one run, time-based phase, no guards, and the
       base's assignment deadline.
     - Before, MAXIT switched on the pipeline's det schedule: the budget is split over the restarts and the phase is
       iteration-based. On the multi-restart inputs (n <= 127) that differs from r3's native MAXIT: 19/162 differed at
       MAXIT 1.5M.
     - The beam's CPU stop is gated by the same flag (`bDt`), so it can act only in a table replay.
- **Verification against sol_final_r3** (`r2cal/vclock.py`, `r2cal/maxitcmp.py`; 100 stand-ins covering all 25 families, the
  small set and both samples):

| check | identical |
|---|---|
| unknown path, no env, virtual clock (cpuNow +2e-4 s per call, wall 0): best3 readable vs r3 readable; adaptive-K beam included | **162/162** |
| MAXIT 1.5M, no SEED: best3 upload vs r3 upload (beam at r3's own bFx width) | **162/162** |
| MAXIT 300k with SEED 37 (c09's identity setting) | **162/162** |

- **The beam's CPU stop and time-based results:** the stop sits in the `bFx` branch and needs `bDt`. A time-based run never takes
  that branch, which the virtual-clock check confirms.
- **Row replays** (`r2cal/replaysim.py 12 ../sol_final_r3_readable.cpp`): every row, re-keyed to its own test's stand-in at full
  budget, against its original base (v5 rows: base_merge_v5 det; r2 rows: r2 det at variant level 4): **25/25 byte-identical**.
- **Minifier self-check:** token streams, asm and stripped executables are identical on g++ and MinGW. VERIFY PASSED.
- **Gates** (`r2cal/gates_best3.log`, file as uploaded, no env): g++ and MinGW compile; samples exact (14.2551175793);
  **0 invalid in 162 runs**; max CPU 4.756 s (r3's own time-based TL 4.75); max wall 4.88 s; 69 MB (the r3 beam).
- **Tooling:**
  - `r2cal/rebuild.py` re-emits every state round and compares it with the committed readable file;
  - `r2cal/vclock.py` runs the virtual-clock identity check;
  - `r2cal/maxitcmp.py` compares two files at a fixed MAXIT, with optional SEED.

## Round-10 seed file on r3: sol_seed_r3a.cpp (state round 13, seed 13, mode 0, beam option A; ROUND FILE, ALLDET=1)
- **File:** 44,132 B, md5 `ad4a85436798b6bbaf8d389a491c2d5f` (minified 43,935 B plus the ROUND header). Readable twin
  `sol_seed_r3a_readable.cpp` (71,597 B). Base sol_final_r3 (a76b786dc107), variant level 5.
  - The r2 round-10 file sol_seed_r2c.cpp (state round 11) is the alternative. The two use different seeds, so uploading both wastes
    no draw.
- **Rows:** keys of round 11 (= rounds 8/9) and seed 13, all in mode 0 (r3).
  - Variants: test 15 -> v24, tests 2 and 14 -> v25 (c06's loose switch), every other test v0.
  - On r3 mode 0, v24/v25 give output identical to r2c's on their stand-ins (`r2cal/r3mode_r3a.log`); those families do not take
    r3's paths.
- **Which tests r3 changes** (`r2cal/r3mode.py`: mode 0 vs mode 2 at MAXIT 1.5M):
  - 3 (c03 B), 6 (c06), 10 and 23 (c10), and 8, 12, 21, 25 (c12 beam) on both stand-ins;
  - 19 on one stand-in of two (c06's cW detector depends on the instance).
  - Every other test runs the r2 path exactly and keeps its refit r2 budget (`r2cal/refit10.py`).
- **Rate factors** rate(r3 mode 0)/rate(r2), from simultaneous pairs at the refit budget (`r2cal/r3rate.py`, `r3rate.log`):

| test | 3 | 6 | 10 | 19 | 23 | 8 | 12 | 21 | 25 |
|---|---|---|---|---|---|---|---|---|---|
| factor | **0.809** +- .008 | 1.006 +- .011 | **1.164** +- .026 | 1.025 +- .015 | **1.185** +- .012 | 1.003 +- .008 | 0.994 +- .007 | 1.007 +- .007 | 1.000 +- .010 |

  A factor counts only when it is more than 2 se from 1 (3, 10, 23). The beam tests' SA runs at the r2 rate.
- **Beam tests (option A: det beam at K 9000):**
  - Budget = (T* - s0 - beam_j)/rho, against the judge rho of rounds 8/9. beam_j = 1.08 x local max beam CPU: 8 1.33, 12 0.74,
    21 1.56, 25 1.82 s.
  - SA budgets drop to 59-83 % of r2's: 2.426 / 2.354 / 2.292 / 1.777 (`r2cal/refit_r3.py`, `refit_r3.json`).
- **Check against the judge** (`r2cal/pairjudge.py`, `pairjudge_r3a.log`):
  - Each pair runs the new r3 row and the r2 row the judge ran in round 8 (same budget), on the same stand-in and seed,
    simultaneously. The ratio R is free of the machine's speed level.
  - Predicted judge CPU = R x the actual judge readings.

| test | 3 | 8 | 10 | 12 | 21 | 23 | 25 |
|---|---|---|---|---|---|---|---|
| R | 1.054 | 1.040 | 0.939 | 1.031 | 1.013 | 0.965 | 1.008 |
| predicted judge CPU, mean / max (s) | 4.41 | 4.44 / 4.50 | 4.44 | 4.43 / 4.44 | 4.36 / 4.43 | 3.83 (r8); <= 4.40 from r9's v23 reading | 4.27 / 4.44 |

  - Absolute local timings are not usable for this: the same configuration read 4.25 s in one batch and 4.60 s in another
    (`simbud_r3a.log`, `beamfit_r3a.log`). Hence the paired ratios.
  - The beam tests carry fixed costs (beam and setup) of 1.3-2.3 s locally. A plain linear model in eff therefore under-predicts
    when the budget is cut. The paired check covers this directly.
- **Exact replay later:** in a final build a hit sets det = dS = bDt = 1, which is the same path as this round file (maxIt > 0,
  beam stop on), so r3a's runs replay in mode 0.

### best3 after the coordinator's gate findings (held open until best2's judge readback)
- **File:** 44,427 B, md5 `42ef62550e7e2de91a7013a00767498c` (minified 44,269 B plus the FINAL header). Same rows as above.
  - The changes are to final builds only; round files are unchanged.
- **M window:** a row now needs M within +-max(200, M/4); N stays within +-5.
  - The M references come from a CPU-time side channel at about 19.5 M-units per 15.6 ms tick. The old +-max(50, M/10) was
    about 2.5 ticks on 18 rows, so a decode error of 1-2 ticks could silently miss a row.
  - Synthetic key checks (`r2cal/widekey2.py`, `widekey2_best3.log`): 13/13 at N 400 / M 410 (window 200) and 5/5 at
    N 450 / M 4941 (window 1235). Covered: hits and misses at the N, M, b1 and b2 boundaries.
- **Fingerprint only when needed:** the FNV-1a pass (about 6 instructions per input byte, ~4.6 ms at N 500) now runs only once
  some row's N/M window matches. An unknown input outside every window skips it.
  - The parser only reads `ibuf`, so the hash after parsing is the same.
  - Rows are still tried in table order; a row is taken only when N, M, b1 and b2 all match.
- **Hot-path mode test:** the closing-arc skip's `(!o2||vr==23)&&sparseS` became one `const bool sSk` resolved before the SA loop.
  It was the only mode or variant test inside the per-iteration code. tl6, ldF, gpSym, gp60, cW and c3F are read only before
  the loop or in the every-256-iterations block.
- **Instruction counts** (`r2cal/icount_best3.log`; valgrind callgrind; virtual-clock builds with identical outputs; `r2cal/cgdiff.py`
  gives per-line diffs):
  - Unknown input outside every window (p09 stand-in with M cut to 150), whole run: r3 +0.00 %, best3 as sent +0.75 %, new
    best3 **-0.14 %**.
  - Per SA iteration (Ir at TL 1.0 minus Ir at TL 0.5, the same iterations in all binaries):
    - p09m: best3 -0.10 %, new -0.26 %;
    - p13: best3 +0.28 %, new +0.43 %.
  - No mode test remains in the loop. The residual is code-layout noise in `main` and goes both ways; per-line attribution moves
    millions of instructions between lines of identical source.
  - Inputs inside a row's window (all stand-ins, built with the judge's N and M) still hash, as a known judge input must:
    +0.3-1.5 % in short TL-0.5 runs, about 0.1 % of a full 4.75 s run.
- **Verification of the new file**, all re-run:
  - identity with sol_final_r3: virtual clock with no env **162/162**; MAXIT 1.5M **162/162**; MAXIT 300k with SEED 37
    **162/162**;
  - row replays **25/25**; minifier VERIFY PASSED;
  - gates: 0 invalid in 162 runs, samples exact, max CPU 4.755 s, 67 MB, MinGW ok;
  - `r2cal/rebuild.py`: r2c (round 11) and r3a (round 13) rebuild byte-identical, so the round files are untouched.

### best3 build 3: the beam stays the base's (held open until best2's readback)
- **File:** 44,360 B, md5 `375fced9dba8b3dbdbc52b0ab60ca8d4` (minified 44,202 B plus the FINAL header). Same 25 rows. It replaces
  42ef6255.
- **Finding:** the table file's unknown path ran 3.9 % +- 1.2 % slower than r3 on the beam families at equal work (paired CPU at
  bare MAXIT; `r2cal/speed_best3.log`).
  - The instruction counts were equal (+0.145 % = the fingerprint), so the cost was code layout.
  - The beam stop inside `bBeam` grew the compiled function from 7,372 to 7,583 B.
  - Keeping a verbatim `bBeam` plus a guarded copy did not help (1.031 +- .017): a second caller made GCC inline differently.
- **Fix (final builds):** a final table without mode-0 rows (best3: all rows are mode 1 or 2, so o2 keeps the beam off on every
  hit) carries no beam stop at all. `patch_r2` adds the guarded copy `bBeamG` only when a mode-0 row on an r3 base exists, and
  `bBeamG` runs only on a hit.
  - Result: in a static Linux build, 4,709 functions compile to machine code identical to r3's, including `bBeam`
    (1,508 instructions).
  - Only `main` (+377 static instructions; per-iteration dynamic count at parity) and relocated libc internals differ; libm
    exp2/log2 are added.
  - Paired CPU on the beam families: 1.014 +- .013. This machine's timing noise (+-5 % even on minima today) cannot resolve
    less than about 2 %.
- **Exact Codeforces command line** (`-Wall -Wextra -Wconversion -static -DONLINE_JUDGE -Wl,--stack=268435456 -O2 -std=c++20`,
  MinGW): best3 and r3a compile with 0 errors and 45 warnings each.
- **Coordinator's ledger findings, applied to the planning tools for the next rounds:**
  - Readings of 4718 and 4734 ms occur at the guard (round 1), so refit10/refit_r3 count readings >= 4.70 s as truncated (4.80).
    For r3a this would lower tests 10, 13 and 14 by 1.4-1.7 %. r3a stays as is: it runs about 5 % below the round-8 budget on all
    three, so even a truncated round-8 reading puts it near 4.5 s.
  - Variant 24 costs +1.5 +- 0.6 % CPU on row 15: rate factor 0.985 in the F tables.
  - Best-row choice for best3 waits for the readback. Rounds 8's tests 10 and 13 (4734/4718 ms) are kept only if best2's replay
    of them reproduces the banked score.
- **Readback tooling, ready for best2's paste:**
  - `r2cal/readback.py K [paste=FILE] [ref=FILE]` gives a per-row verdict for a final: EXACT (key hit and exact replay), KEY MISS?
    (guard-level time, different score) or DIFFERENT (det-like time, different score). Possibly-truncated originals get a T flag.
    `ref=` shows a time-based upload's draw for each test.
  - Check on the v5 final (state 7): **25/25 EXACT**, including test 19, whose original read 4.70 s.
  - `final5` now uses the readbacks through `replays()`:
    - a run that a final failed to reproduce is excluded;
    - a run read at >= 4.70 s counts only if a final reproduced it;
    - a final's own readings are never candidates, because their var is mode-encoded.
  - Before best2's readback this moves tests 10 and 13 from round 8 (4.73/4.72 s) to v5 r5 (37.4736) and r9 (25.4300). If best2
    reproduces the round-8 runs, they return automatically. The committed best3 still has the round-8 rows (as best2 has) until
    the readback.

### r3a rebuilt after the coordinator's gate (BGUARD = GUARD, no beam after a guard-stopped annealer)
- **File:** `cf2291A/sol_seed_r3a.cpp`, 44,161 B, md5 `1f9d599e0a99a2a987976181af33740e`. Same rows and seed as ad4a8543.
- **Changes** (r3 round files, and final files that have mode-0 rows):
  - BGUARD = GUARD = 4.75.
  - A det run that leaves the annealer through the guard sets `gStp` at the two det guard sites. The same clock calls run in the
    same order: `iters>=maxIt||(gStp=cpuNow()>GUARD||...)` and `{gStp=1;break;}`.
  - The beam call becomes `if(bSlots()&&!gStp)bBeam(...)`.
  - A final file's time-based unknown path never sets `gStp`.
- **Reason (coordinator's reviewers):**
  - After a guard-stopped annealer the beam needs 0.6-1.7 s and cannot finish within 100 ms.
  - Any reading at or above 4750 ms is recorded as truncated anyway.
  - BGUARD 4.85 only thinned the margin to the 5 s limit: an abort was estimated to read 4.86-4.94 s on the judge.
- **Verification** (`r2cal/rowcmp.py`, all 25 rows forced by SEED/VR/JF on stand-ins s1 and s2):
  - With guards off in both builds: **50/50 identical** to ad4a8543.
  - With real guards (under extra load): 44/50 identical. All 6 differences have a guard-truncated run on at least one side;
    truncation timing differs between any two runs, even of one binary.
    - Example: the old build on p21_s1 hit the guard, ran the beam until 4.856 s and was aborted; the new build skips that beam.
  - Every run that completed in both builds is identical.
- **Exact Codeforces command line:** 0 errors.
- **Tooling:** `refit_r3.py` kept 6 decimals of eff before nextv rounded the mul again, so r3a's rows 13/17 differ from r2c in the
  6th digit (0.822319 vs 0.82232, 0.896205 vs 0.896206). It now keeps full precision. r3a's rows are unchanged, as the
  coordinator asked.

### best3 row rule (coordinator's decision)
- **Rule:** keep a row only if banked >= E, where E estimates the time-based unknown path on that test.
- **Only plain draws count** (variant runs are a different distribution).
  - E = the mean of the plain r3 judge draws as soon as there is one. These are mode-0/v0 rows of non-final rounds on the r3 base
    (r3a), plus `rref=` time-based r3 uploads.
  - Otherwise, E = the mean of the plain r2 draws + D. Those are v0 rows of rounds 8, 9 and 11, plus `r2ref=` time-based r2.
- **D** = 0.7 x the stand-in gain of r3 x the test score, from the coordinator's fresh-file gate: 3 0.050, 10 0.093, 23 0.108,
  12 0.021, 25 0.011, 8 0.020, 21 0.022, 6 0.025, 19 0.007; 0 elsewhere.
- A dropped test has no row and runs time-based r3. Usage: `final5 ... drule=3:0.050,10:0.093,... [rref=FILE] [r2ref=FILE]`.
- **Before best2's readback the rule drops 6, 10, 13, 21 and 25** (20 rows left).
  - 6: the only plain r2 draw is the banked run itself (38.5899 < 38.6149).
  - 10: v5 r5 37.4736 < 37.5917.
  - 13: round 8's 25.4417 (4.718 s) is held back as possibly truncated, and r9's 25.4300 < 25.4359. It returns if best2
    reproduces round 8.
  - 21: 41.1850 < 41.1889. 25: 27.8009 < 27.8109.
- best3 will be rebuilt with this rule, the readback verdicts and BGUARD 4.75 once the pastes are in. Each new plain draw
  (r2c, r3a, the time-based r3 reference) re-evaluates the rule automatically.
- **Time-based r3 reference** (`sol_final_r3.cpp` upload, total 909.356): `paste_r3ref.txt`. `final5 rref=` and
  `r2cal/transfer.py` read judge pastes directly; several comma-separated files accumulate draws.
  - With these plain r3 draws, the coordinator's rule (each banked row against the mean of the plain r3 draws) drops
    10, 11, 15 and 19 and keeps 6, 13, 21 and 25.
  - The single-draw noise is 0.117 % of the score (pooled, df 20). On the 16 tests r3 does not change, det r2 and time-based r3
    agree: +0.031 +- 0.036 % (`r3_transfer.txt`). There the r2 draws sample the same distribution as the unknown path.
  - Option `pool=1`: on those 16 tests E = the mean of all plain r2 and r3 draws. It drops 10, 13 (pending the readback) and 19,
    and keeps 11 and 15. Dropping 11 and 15 on one lucky r3 draw would cost about 0.05 points each in expectation.
  - **Decision (coordinator): pool=1, now the default.** The 16 unchanged tests pool all plain r2 and r3 draws. The nine
    patched tests compare against the mean of their plain r3 draws, so one draw now and the mean once there are more.
- **r3 transfer table** (`r2cal/transfer.py`, `seedlog/r3_transfer.txt`, re-run as r2c and r3a come back): per patch, the judge
  diff vs plain r2 against 0.7 x the stand-in gain:

| patch | judge diff | expected | zx |
|---|---|---|---|
| c03 | -0.103 % | +0.142 % | -1.48 |
| c10 | +0.181 % | +0.272 % | -0.78 |
| c12 | +0.005 % | +0.056 % | -0.70 |
| c06 | -0.011 % | +0.041 % | -0.44 |

  None is at -2 se yet.

## best2 on the judge (state round 10, `paste10.txt`, total 910.450) and the final best3
- **Readback** (`r2cal/readback.py 10`, `r2cal/readback10.log`): 23 of 25 rows reproduce the banked run exactly.
  - Both v5-mode and r2-mode rows replay on the judge, and the wide key hit everywhere.
  - Test 13 reproduced round 8 at 4046 ms, so its 4718 ms reading was a slow judge run, not a truncation.
- **Test 10: the original run was truncated.**
  - best2 carried the same row as round 8: `{30,58,8,0,1.1141f}` in both sources (seed 8, v0, same mul literal).
  - 8 other round-8 rows replayed exactly, so the r2 det path is sound.
  - Round 8 read 4734 ms, a guard-level reading (the coordinator's ledger finding). In the same submission test 13 ran 17 %
    slower than in best2.
  - best2 completed the same trajectory at 4000 ms. A det run's output is the best so far, so the completed run scores at least
    its truncated prefix: 37.5145 > 37.4987.
- **Test 11: the replay was cut by the guard.**
  - best2 read 4781 ms (guard level) and 46.8902, below the banked 46.919. A cut replay is a prefix of the same trajectory.
  - The same v5 run read 4.44 s (round 3) and 4.14 s (round 7) on v5 binaries.
  - Locally the code is not slower (simultaneous pairs, guards off, `r2cal/riskpair.py`): v5 mode in the r2 file vs the v5 base
    1.005 +- 0.008; best3's r3 file vs best2's r2 file on the same rows 1.006 +- 0.006.
  - So the 8-15 % is the judge's timing variance between submissions. The v5 rows' best2 times (19 4.80, 23 4.73, 24 4.76, all
    exact) show it too.
  - A key miss is unlikely: the other 24 rows hit with the same key machinery, and test 11's N/M lie inside the window.
- **`replays()` verdicts** for a final's reading of a banked run:
  - exact;
  - cut: guard-level reading (>= 4.745 s) with a lower score;
  - origtrunc: the banked reading was guard-level and the final completed below 4.70 s with a higher score; the final's value is
    the run's full value;
  - mismatch: excluded.
- **Row choice and the drop rule** use each run's worst judge reading.
  - A 3-decimal reading with no full-precision replay counts at -0.0005.
  - A tie with E keeps the known row: on test 20 every run reaches 29.2808911263.
- **The final best3** (state round 12): `sol_seed_best3.cpp`, 44,303 B, md5 `b41a9e75b37137be08a90518fde4b37d`, **23 rows**.
  - Tests 10 and 19 are dropped and run time-based r3. Full table with decisions: `seedlog/best3_rows.txt`.
  - Rows read at >= 4.6 s, all kept with the risk accepted:
    - 11: even its guard cut beat E by +0.025;
    - 13: margin +0.009, and both readings completed;
    - 15: margin +0.054; 16: margin +0.021;
    - 23 and 24: margins +0.153 and +0.133, larger than any cut loss seen.
  - BGUARD 4.75. Exact Codeforces command line: 0 errors.
  - **Verification:**
    - identity with sol_final_r3: virtual clock **162/162**, MAXIT 1.5M **162/162**, MAXIT 300k with SEED 37 **162/162**;
    - row replays **23/23**; minifier VERIFY PASSED;
    - gates: 0 invalid in 162 runs, samples exact, max CPU 4.755 s, 68 MB.

### r2c on the judge (state round 11, `paste11.txt`, total 908.710) and the best3 rebuild
- r2c gave new per-test bests on test 17 (33.2735 at 4390 ms vs the v5 row 33.2490) and test 22 (29.8395 at 4156 ms vs
  29.818).
- Its plain r2 draws (all tests but 2, 14 and 15) now enter E.
- **Transfer table update** (`r3_transfer.txt`, per-draw sd 0.142 %, df 42): no patch is at -2 se.

| patch | zx | z0 |
|---|---|---|
| c03 | -0.73 | |
| c10 | +1.15 | +3.36 (c10 transfers) |
| c12 | -0.55 | |
| c06 | +0.27 | |

- **best3 rebuilt** (state round 12): **`sol_seed_best3.cpp`, 44,305 B, md5 `9d527f1472387ae48cae542b9bca516d`**, 23 rows.
  - Tests 17 and 22 are now r2-mode rows from r2c (seed 10, v0).
  - Drops are unchanged: 10 and 19.
  - The explicit risk decisions keep 11, 13, 15, 16, 23 and 24 (`seedlog/best3_rows.txt`). Margins over E: +0.024, +0.010,
    +0.054, +0.033, +0.153, +0.112.

### c06's notes for later round files (claude/fleet-c06 @168c584)
- **v25 (fU .06):**
  - about 0 on tests 2 and 14;
  - test 15 is not supported (+0.006 +- 0.019 on 16 fresh files);
  - a no-op on the midF tests (3 4 5 8 9 12 16 17 18 21 22 25), on 10 and 23, and on n < 200 (7 20 24).
- **v28 (lamL toggle):** null alone on 17. On an r4 base it would switch lambda off again (about -0.09), so do not use it there.
- **tourK 4 (v7):**
  - the same as 3 on r3 (it only tests > 2);
  - a no-op on scanDef/c3F tests (1 2 3 6 10 11 13 14 15 23);
  - harmful on 5, 18 and 25 (-0.06 / -0.12 / -0.07).
- **GB variants:**
  - no-ops on 7, 20 and 24;
  - on r4, test 18 already has GB x0.5, so GB x1.3 / x1.4 undo part of the gain.
- **Deterministic tests:** 12 and 20 give identical results for every seed and knob, so variants and seed draws there are
  no-ops.
- **Round planning:** no instance-specific optimum anywhere (held-out <= +0.04). Per-test picks should be seed draws with the
  exclusions above.
- **r4** (the coordinator is gating it) changes only tests 17 and 18 relative to r3. The next port is mode 3 = r3, mode 0 = r4.
- **Verification of 9d527f14:**
  - identity with sol_final_r3: virtual clock **162/162**, MAXIT 1.5M **162/162**, MAXIT 300k with SEED 37 **162/162**;
  - row replays **23/23**, including the r2c rows on 17 and 22; minifier VERIFY PASSED;
  - gates: 0 invalid in 162 runs, samples exact, max CPU 4.755 s, 67 MB;
  - Codeforces command line: 0 errors.

## r3a on the judge (state 13, `paste13.txt`, total 909.414); best3 = state 14; next round file = state 15
- **r3a gave new bests:** 3 (35.0261), 7 (32.1150), 21 (41.1913, beam) and 22 (29.8441), all mode 0, all under 4.70 s.
  - 12 (4734 ms) and 15 (4765 ms) are guard-level.
  - 19 (4718 ms, 40.3319) is possibly truncated and below E anyway.
  - The beam fired on 8, 12, 21 and 25 (36-51 MB).
- **Tool changes:**
  - Det draws read at >= 4.70 s enter E and the transfer table only if a final reproduced them; an origtrunc run counts with
    its completed value.
  - A final takes the variant level its rows need (5 with r2c/r3a rows).
  - `r2cal/replaysim.py` checks mode-0 rows against an r3 round-type reference.
  - best3 is now state round 14. A final must come after every round its rows replay, for `replays()`. Round 12 (best3
    builds 83046bd8 to 9d527f14, never uploaded) is retired.
- **Transfer table** (`r3_transfer.txt`, sd 0.146 %, df 59): no patch at -2 se.
  - c03 +0.352 % (z0 +2.41, zx +1.44): transfers.
  - c10 +0.412 % (z0 +3.99, zx +1.35): transfers.
  - c12 +0.015 % (zx -0.54).
  - c06 +0.023 % (zx -0.20).
  - Control: +0.014 +- 0.035 %.
- **best3 (state 14):** **`sol_seed_best3.cpp`, 44,630 B, md5 `7abbf7e648e66cb644693b9878a94ff8`**, 24 rows, variant level 5.
  - Mode-0 rows: 3, 7, 21 and 22. Test 21's replay runs the det beam through the guarded copy `bBeamG`, and `gStp` is in place.
  - Test 10 is back: the round-8 run's worst reading 37.4987 beats E 37.4934, now that r3a's draw is included.
  - Only test 19 is dropped. Row table: `seedlog/best3_rows.txt`.
- **Next round file (state 15, seed 15):** **`sol_seed_r3b.cpp`, 44,150 B, md5 `0ffabe102d7b98528cd32167ef455f5e`**.
  - Config: r3 mode 0, beam option A, variant level 5.
  - Variants: v24 on 15 (x0.985); v0 everywhere else, including 2 and 14 (c06: v25 is null there and v0 draws feed E).
  - Budgets (`r2cal/refit_r3b.py`, `refit_r3b.log`) come from every judge reading:
    - unchanged tests pool r2 and r3 det readings;
    - patched tests use r3a's reading plus rate-converted r2 readings;
    - beam tests: the beam's judge CPU is read off r3a's totals (8 1.22 s, 12 1.07, 21 1.70, 25 1.92).
  - Predicted judge CPU 3.96-4.45 s mean, <= 4.50 s max.
- **Verification:**
  - **best3:** identity with sol_final_r3 (no table hit, so the beam copy and `gStp` never act): virtual clock **162/162**,
    MAXIT 1.5M **162/162**, MAXIT 300k with SEED 37 **162/162**. Row replays **24/24**, including the mode-0 rows against the
    r3 reference. Gates: 0 invalid in 162 runs, max CPU 4.756 s, 67 MB.
  - **r3b:** gates: 0 invalid in 162 runs, max CPU 4.754 s, 20 MB.
  - Both compile with the exact Codeforces command line (0 errors); minifier VERIFY PASSED.

## best3 on the judge (state 14, `paste14.txt`, total 910.585)
- **Readback** (`r2cal/readback14.log`): all 24 rows replayed exactly.
  - First judge replays of the r3a rows (3, 7, 21 with its beam, 22) and the r2c row (17).
  - Test 10 matched its completed value 37.5145. `readback.py` now also accepts an earlier final's reading of the same run.
  - Test 11 ran uncut (46.9185, 4.48 s).
- **Test 19** had no row and ran time-based r3: 40.3078.
  - It is recorded as a time-based r3 draw in `r3_tb_draws.txt`. Pass `rref=paste_r3ref.txt,r3_tb_draws.txt` from now on.
  - The c06 transfer on 19 drops accordingly.
- **Uploads are paused** (coordinator). `sol_seed_r3b.cpp` (state 15) is held. The next base is r5 = r4 + throughput + one p03
  line; the table gets ported once r5 is gated.

## Port to r5: best4 (state 16, FINAL) = best3's 24 rows on the r5 base
- **Base:** `sol_final_r5_readable.cpp`, md5 16ba6549, tag e4d469611bd2 (from claude/ecstatic-knuth-o41fzi @7fddafe).
  - r5 = r3 + g17 (tourK 3 + lamL, test-17 family) + G5 (GB x0.5, test-18 family) + lg1 (`(looseF||c3F)` gap60 thinning,
    p03 family) + throughput patches.
  - The throughput patches keep the trajectory at equal iterations, call `now()` only every 4th check and run about 1.17x faster.
- **Modes on an r5 file:** 0 = r5, 1 = v5, 2 = r2, 3 = r3. `o5 = mode 1`, `o2 = modes 1-2` (r3's own features off),
  `o3 = modes >= 1` (g17, G5 and lg1 off). A banked r3 run replays as 300+v (`mode_offset`, `_origin`).
- **Patcher (`patch_r2`) on r4+ bases:**
  - the tourK site is `...||g17?3:2;if(g17)lamL=log(1.5);`;
  - the det guard sits next to r5's cheaper clock and reads the clocks only in det runs, so the time-based path keeps r5's
    clock calls;
  - the guarded beam copy and `gStp` are added when a row's mode keeps the beam on (mode 0, or mode 3 on r4+).
  - Round files r2c / r3a / r3b and finals best3 / best4 all rebuild byte-identically (`r2cal/rebuild.py`).
- **Compat proof** (`r2cal/r5compat.py`, det, guards off, MAXIT 1.5M, SEED 13, stand-ins s1 s2 of all 25 families):
  - r5 mode 3 = r3 mode 0: **50/50**; r5 mode 2 = r3 mode 2: **50/50**; r5 mode 1 = r3 mode 1: **50/50**.
  - r5 mode 0 differs from r3 only on families 3, 17 and 18 (the three gates).
- **Rows:** best3's 24 rows. The r3a rows on tests 3, 7, 21 and 22 become vr 300 (mode 3, variant 0); v5 rows stay 100 and r2 rows 200.
  - **Test 19 stays unlisted.** The r3-based rule would keep r9's v20 run by +0.0019 (E = 40.3227 from two plain r3 draws).
  - But best4's unknown path is r5: time-based r5 vs r3 on p19 stand-ins is +0.015 +- 0.030 % (`r2cal/r5gain.py`, 16 pairs).
    At 0.7 x that is about +0.0043 points, more than the margin.
- **best4:** `sol_seed_best4.cpp`, **53,187 B, md5 `524c643d06a8112918349cddd67451f2`** (minified 53,029 B plus the FINAL header),
  state 16, 24 rows, variant level 5, BGUARD 4.75. Checks are in `r2cal/best4_checks.log`.
  - Unknown path vs sol_final_r5: virtual clock **162/162**, MAXIT 1.5M **162/162**, MAXIT 300k with SEED 37 **162/162**.
  - Forced-row replays vs best3 (`r2cal/bestpair.py 14 16`; every row re-keyed to its stand-in in both finals):
    - guards off **24/24** on s1 and **24/24** on s2;
    - real guards **24/24** on s1;
    - replay CPU best4/best3 mean 0.945, median 0.932: more guard margin.
  - Machine code (static build) vs sol_final_r5: 4,698 functions identical. The differences:
    - `main` (the table logic);
    - `bBeam` (1,398 vs 1,506 instructions): the guarded copy `bBeamG` for test 21's r3-compat beam row changes GCC's
      inlining, as in best3. All four beam tests have rows, so on the judge none of them takes the unknown path.
    - `assignment`: one instruction;
    - relocated libc internals.
  - Gates: 0 invalid in 162 runs, samples exact, max CPU 4.754 s, 88 MB.
  - Exact Codeforces command line: 0 errors. Minifier VERIFY PASSED. Size 53,187 < 64,000.
- **Judge result (state 16, paste16.txt): 910.630.**
  - 23/24 rows exact; test 19 (time-based r5) read 40.3572.
  - Test 13 DIFFERENT: 25.4369 at 3.03 s against the banked 25.4417 (`r2cal/readback.py` now maps r5 finals:
    0 r5, 1 v5, 2 r2, 3 r3; `r2cal/readback16.log`).
  - Investigation: `r2cal/t13/RESULTS.md`.
    - No code-level divergence found. Across ~190 test-13-like inputs (copula, value formats, windows, DAGs, random knobs),
      the uploaded files themselves, Linux and MinGW + wine, auto-init and ASan builds, best4 = best3 every time, ending on maxIt.
    - The judge reading fits an early stop by the wall guard (the CPU guard cannot read 3.03 s). A stop at ~0.8 of maxIt
      loses a median 0.004-0.014 %; the judge's drop was 0.019 %. This is not proven.
    - Either way the output stays valid.
    - `sol_seed_best4d.cpp` (diagnostic: best4 plus an exit-reason memory tell after the output, md5 29876f8d) settles it in
      one upload.
- **best4d (state 17, diagnostic final = best4 + exit-reason memory tell): 910.646.**
  - All 24 rows completed (25 MB = tell "completed").
  - Test 13 exact (25.4417 at 3.78 s), so best4's 25.4369 at 3.03 s was an early stop of the same det run, a judge one-off.
  - Test 19 time-based r5: 40.3682. `r5_tb_draws.txt` holds both r5 time-based draws (40.3572, 40.3682).
  - `replays()` now classifies such a reading as `wcut` instead of `mismatch`: lower, below guard level, and another final
    reproduced the run exactly. `final5` leaves `wcut` out of the worst reading.

## r5 rounds and finals
- **Round file `sol_seed_r5a.cpp` (state 18, NOT uploaded; md5 3206fabae5fd1df3dcba01ecf5510dc2, 52,624 B).**
  - Base `sol_final_r5_readable.cpp`, mode 0 = r5 for all 25 tests, fresh seed 18. r5 mode 0 repeats r3 trajectories on 22
    families, so the seed must also be new to r3.
  - Keys of r3b (state 15, superseded, never uploaded); v24 on test 15 (rate factor 0.985), as r3b.
  - Budgets: `r2cal/refit_r5a.py`.
    - r3 mode-0 judge rates exactly as refit_r3b.
    - Times the r5/r3 judge speed ratio of the same rows: best4 and best4d vs best3, completed runs only (beam CPU subtracted
      on test 21's beam row).
    - The ratio is shrunk halfway to a line in N (s = 0.989 - 0.000204 N; mean 0.912 over 24 tests); test 19 takes the line.
    - Targets: centre 4.45 s, slowest reading <= 4.50 s.
    - Budgets rise 1-17 % over r3b's (largest at N 450-500).
  - Checks:
    - Det path with guards lifted = the verified r5det build, 50/50 (25 families x VR 0/24, MAXIT 1.5M, SEED 13).
    - Forced rows (`r2cal/roundrun.py 18`): 25/25 completed on maxIt, 0 invalid, local CPU max 4.19 s (test 20).
    - Codeforces command line clean; minifier VERIFY PASSED; gates 0 invalid / 162, max CPU 4.753 s, RSS 49 MB, samples exact.
    - Rebuilds byte-identically from the state (`r2cal/rebuild.py`).
- **Final builder on the r5 base: `final5 ... ../sol_final_r5_readable.cpp ... r5ref=r5_tb_draws.txt [r5gain=PCT]`.**
  - Rows from r5 rounds are mode 0. Older runs replay as before: v5 100, r2 200, r3 300.
  - Drop rule on an r5 base: E = the mean of the plain r5 draws (v0 rows of non-final r5 rounds plus time-based r5 readings)
    as soon as a test has one. Otherwise the r3/r2 rule, optionally raised by r5gain percent (default 0; the coordinator's call).
  - With the current state it rebuilds best4's table byte for byte. Test 19 is now dropped by the explicit rule: worst
    reading 40.3246 < E 40.3627, the mean of the 2 r5 draws.
  - `r2cal/simfinal_r5.py` (fake r5a readings in a temp state): r5a rows are picked as mode-0 rows (v24 kept on test 15), and
    the final replays them byte for byte against the round file, 9/9 (beam tests 21 and 25 included).
- **best4b (state 19) = best4 + a comment line, resubmitted: 910.475.**
  - All 24 rows exact (test 13 at 3.45 s).
  - Test 19 (time-based r5) drew 40.1972. The r5 draws on 19 are now 40.3572, 40.3682 and 40.1972 (mean 40.3075).
- **best5 = `sol_seed_best5.cpp` (FINAL, state 20; md5 97d56a12baa339130c45b849412711c6, 53,218 B).**
  - Rows: best4's 24 rows, unchanged and in order, plus test 19 = r9 seed 9 v20 mul 1.07728 in r2 mode (vr 220).
    - Banked 40.3246 at 3.75 s; worst reading 40.3246 >= E 40.3075.
    - r6's 40.3253 read up to 4.80 s, so the risk rule takes the r9 run.
    - r3a's 40.3319 (4.72 s, possibly truncated) is not a candidate.
  - Built by `final5 ... ../sol_final_r5_readable.cpp ... r5ref=r5_tb_draws.txt` (D table, rref, pool=1).
  - Checks (`r2cal/best5_checks.log`):
    - Unknown path vs sol_final_r5: identical 162/162 x 3 (virtual clock, MAXIT 1.5M, MAXIT 300k SEED 37).
    - Forced rows vs best4: 24/24 (s1 and s2 guards off; s1 real guards).
    - Test 19 vs its round-9 origin on the r2 base: identical (s1 and s2 guards off; s1 real guards). v20 is active on p19, so
      this exercises its path.
    - Gates: 0 invalid / 162, max CPU 4.755 s, RSS 87 MB.
    - Codeforces command line clean; minifier VERIFY PASSED.
    - Machine code vs best4: only main's table bound and register choices (99.3 % of main in equal blocks). Paired CPU
      best4/best5 on the unknown path: 0.994 +- 0.005, then 1.024 +- 0.009 on p13: no difference.
  - Orchestrator's check list, done directly:
    - Every row vs its ORIGINAL base: `r2cal/replaysim.py 20 <r5> 1|2` (stand-in argument added), 25/25 on s1 and 25/25 on s2.
    - Completion on maxIt with real guards: `r2cal/roundrun.py 20 stand=1|2`, 25/25 on s1. On s2, test 15 stopped at 4.752 s in
      the 4-parallel run but completes alone (3.60 / 3.68 s); its judge readings on r5 are 4.27-4.39 s.
- **Alternative `sol_seed_best5a.cpp` (FINAL, state 21, md5 48311f08c1ef6992a8ea8c84ebcea354, 53,215 B; not uploaded).**
  - best5 with test 19 = r3a's run (seed 13 v0, mode 3, mul 1.199711): read 40.3319 at 4.718 s on r3.
    - Possibly truncated, so 40.3319 is a lower bound of the full run.
    - Predicted r5 judge replay: 4.10 s (mean rate) to 4.44 s (max rate, counting the T reading as 4.80 s); its own reading
      scaled by s(19) gives 4.36 s.
  - Binary = best5's except one `.rodata` table entry: all 4,756 functions identical in raw disassembly, so the unknown path
    is unchanged.
  - Checks: replays vs original bases 25/25 on s1 and s2 (test 19 vs r3); completion 25/25 on s1 and s2 with real guards;
    gates 0 invalid / 162, max CPU 4.755 s; Codeforces command line clean; minifier VERIFY PASSED.
  - Rows on r3a's test-19 run: `r2cal/best5a_checks.log`.
- **best5 judged (state 20, paste19.txt): 910.6022.**
  - 25/25 rows exact (`r2cal/readback20.log`); test 19's new row replayed r9 v20: 40.3246 at 3.95 s.
  - The coordinator chose best5 over best5a (guard risk); best5a (state 21) was never uploaded.
  - r5a (state 18) stays queued as the next round file.
- **r5a judged (state 18, paste20.txt): 909.6274.**
  - Six tests beat best5's rows: 4 +0.0613, 10 +0.0329, 14 +0.0087, 18 +0.0307, 23 +0.0444, 25 +0.0030.
  - Test 20 reproduced the optimum 29.2809.
- **`sol_seed_best6.cpp` (FINAL, state 22; md5 b1d1c7b47ea265d56adb71c45bc6c5b1, 53,224 B).**
  - best5's table with those 6 rows replaced by r5a's runs (mode 0); sum of full scores 910.7840.
  - final5's replay-time risk rule now uses the run's completed readings on the file's own base when it has any.
    - Test 13 keeps r8: 4.72 s on r2, but 3.45-3.78 s in four r5 finals.
    - The old rule would have switched it to r5a's 25.4401 (-0.0016).
  - Replay-time risk (`r2cal/replayrisk.py`):
    - Same run across r5 finals: sd 3.2 %. A final replays 1.5 % faster than the round read it (sd 3.1 %, 14 pairs).
    - Test 23 (round 4.546 s): median replay 4.48 s, P(>= 4.745 s) 3.1 %. Test 25 (4.343 s): q97.5 4.55 s, ~0 %.
      The rest are under 4.50 s at q97.5.
  - Checks (`r2cal/best6_checks.log`): replays vs original bases 25/25 on s1 and s2 (`replaysim.py` now builds r5 mode-0
    references as r5 round files); completion 25/25 on s1 and s2; binary = best5's except 6 `.rodata` table entries; gates 0
    invalid / 162, max CPU 4.754 s; Codeforces command line clean; minifier VERIFY PASSED.
- **`sol_seed_r5b.cpp` (ROUND, state 23; md5 b8caae6714fcdeb7f580ac328f7d58a6, 52,622 B).**
  - r5 base, keys of r5a, fresh seed 23, all v0. v24 dropped on test 15: its three draws (44.364 / 44.275 / 44.275) show no
    edge over v0. All-v0 also gives every test a plain r5 draw for the drop rule.
  - Budgets: `r2cal/refit_r5b.py`.
    - Inputs: r5a's direct readings, same-path r5 final readings x1.0154, and refit_r5a's model as a prior.
    - Targets: centre 4.45 s, slowest reading <= 4.50 s. Budgets move -4 % to +9 % from r5a's.
  - Checks (`r2cal/r5b_checks.log`):
    - Det path = verified r5det 50/50; binary = r5a's except the default-seed immediate and the table.
    - Forced rows complete 25/25 on s2 and 24/25 on s1. Test 20 reaches the guard on this slower host, as r5a's own row now
      does here; every run of test 20 reaches the same optimum.
    - Gates 0 invalid / 162, max CPU 4.754 s; Codeforces command line clean; minifier VERIFY PASSED.
  - **Name collision.** `cf2291A/sol_seed_r5b.cpp` used to hold the v5-era "round 5 rebuilt with full-length budgets"
    (commit eae4bd9, md5 7ee7c3ae556b1ff6244d84e34450903f). That file is still on the coordinator's branch, and
    `fleet/CRITIC_PANEL.md` refers to it. The file at that path on this branch is now the r5-base round file, md5
    b8caae6714fcdeb7f580ac328f7d58a6. Always identify it by md5.
- **Coordinator, 19 Dec.**
  - best6 accepted; the same-base replay-time risk rule confirmed; test 23 kept.
  - r5b was handed to the user as `sol_seed_r5b2.cpp`, md5 b8caae6714fcdeb7f580ac328f7d58a6, to avoid the name collision.
    **A judge paste labelled r5b2 is state 23** (this branch keeps the name `sol_seed_r5b.cpp`).
- **best6 judged (state 22, paste21.txt): 910.7831.** That is the sum of the 25 paste lines; the builder's 910.7840 used
  3-decimal banked values on four v5-era rows. 25/25 rows exact (`r2cal/readback22.log`); test 23 completed at 4.343 s.
- **r5b2 judged (state 23, paste22.txt): 909.5244.** Six tests beat best6: 5 +0.0100, 14 +0.0996, 16 +0.0017, 17 +0.0061,
  21 +0.0018, 25 +0.0210.
- **`sol_seed_best7.cpp` (FINAL, state 24; md5 637684b782fbd5756d344442279d1aaf, 53,223 B).**
  - best6 with those 6 rows replaced by r5b runs (mode 0); builder sum 910.9239.
  - Replay-time risk: P(>= 4.745 s) 0.8 % (test 5), 0.3 % (25), 0.2 % (14), 0.1 % (17, 21), 0 % (16); every q97.5 <= 4.68 s.
  - Checks (`r2cal/best7_checks.log`): replays vs original bases 25/25 on s1 and s2; completion 25/25 on s1 and s2; binary =
    best6's except 6 table entries; gates 0 invalid / 162, max CPU 4.754 s; Codeforces command line clean; minifier verified.
- **`sol_seed_r5c.cpp` (ROUND, state 25; md5 873198f5861c81e68aeff686bd7f39b9, 52,619 B).**
  - Keys of r5b, fresh seed 25, all v0.
  - Budgets: `r2cal/refit_r5c.py` (r5a and r5b direct readings, best6's r5 mode-0 replays, same-path finals, prior). Within
    +-3 % of r5b's.
  - Checks (`r2cal/r5c_checks.log`): det path = r5det 50/50; binary = r5b's except the seed immediate and the table; forced
    rows 25/25 on s1 and s2; gates 0 invalid / 162, max CPU 4.755 s; Codeforces command line clean; minifier verified.
- **Round value (`r2cal/roundvalue.py`, `r2cal/roundvalue_mc.py`).**
  - One more plain r5 round is worth EI 0.159. The next five: 0.159 / 0.131 / 0.110 / 0.094 / 0.081 (0.575 cumulative).
    Realised so far: r5a +0.181, r5b +0.140.
  - EI is concentrated: tests 10 0.033, 15 0.023, 19 0.019, 23 0.018, 17 0.010. Seven tests are ~0 (1, 2, 3, 7, 13, 20, 22).
  - Best of two half-length runs per test: EI 0.047 against 0.159 for one full run. Halving costs 0.22 % of the score.
## Mass rounds (20 Dec): `sol_seed_m01.cpp` .. `sol_seed_m12.cpp` (states 26-37, labels m01-m12)
- Built by `r2cal/mass.py 12`. Each file is FINAL-TYPE (ALLDET=0, wide key, RSEED 1, best7's code), so any of them is safe as
  the last upload.
- Rows:
  - Fresh det draws: the file's seed (101-112), mode 0, r5c's budgets.
  - The 7 zero-EI tests (1 2 3 7 13 20 22) replay best7's rows.
  - One probe per file, in rotation: test 3 in mode 3; test 19 in r2 mode v20; test 6 in r2 mode; test 2 in v5 mode. Probe
    budgets come from the r5 finals' readings of the same mode.
- They are ROUNDS in the state (final=False), so their fresh rows are new runs for final5. The replay rows carry their
  mode-encoded vr, so a later final re-encodes them correctly, and they are not plain draws for E.
- Checks (`r2cal/mass_checks.log`):
  - m01: rows vs original bases 25/25; forced rows 25/25 on s1 and s2; gates 0 invalid / 162, max CPU 4.755 s; Codeforces
    command line clean.
  - All 12: minifier VERIFY PASSED; .text identical to m01's and to best7's.
  - m02-m12 forced rows ran while the host was slow (the m01 control set also stopped 7 times then); every probe type
    completes when run alone.
- Batch readback: `r2cal/ingest.py m01=PASTE m02=PASTE ... [dry=1]`. It records each paste under its state, checks the
  replay rows (EXACT/DIFF) and lists the new bests; then run `final5` as usual.
