# r4 = sol_final_r3 + two gated changes (fleet/c06)

Full write-up, tables and raw rows: `../RESULT.md` (sections "r4 base patch ..." to "ONE final r4") and
`../knobs/r4data/`. This file is the self-contained summary of the delivered r4.

## Files (this directory)
| file | what | md5 |
|---|---|---|
| `mk_r4.py` | patches `sol_final_r3_readable.cpp` (md5 e17d80e0...) | |
| `sol_r4_readable.cpp` | patched readable, 69,035 B | 212312c923ad74d2b1859f74e2bcaad5 |
| `sol_r4.cpp` | `tools/minify.py` output (VERIFY PASSED), 42,025 B; on the coordinator's branch as `cf2291A/sol_final_r4.cpp` | 1fc7c17619aa60e611ad8d5a92a915ed |
| `r4.diff` | two lines | |
| `sol_r4_A.cpp` | first delivery, test 17 change only (reference) | c7c2f2fa1febf4d7b1c9c10e6b73e39d |
| `sol_r4_with_p05.cpp` | option: glue x0.5 on test 5 too (`mk_r4.py SRC OUT g5x=`) | 28f9857799d2be18085494954ae007e9 |

The same minify pipeline reproduces `sol_final_r3.cpp` byte for byte from its readable (md5 476875a7...).

## The change
```
688: bool g17=midF&&fullW*8>=3*n&&m<=2*n&&n>=390;bool G5=midF&&m>=4*n&&m<8*n&&n>=475;int tourK=scanDef||c3F||g17?3:2;if(g17)lamL=log(1.5);
701: ...;if(cW||G5)GB*=.5;...                                   (was: if(cW)GB*=.5;)
```
- **Test 17 (`g17`):**
  - A 3-way tournament for block-move starts (tourK 3) plus the looseF cost-weight schedule (lamL = ln 1.5 to el 0.4,
    tapering to 0 at el 0.8). Neither half helps alone; the pair does.
  - Gate: `midF&&fullW*8>=3*n&&m<=2*n` selects exactly the p04 and p17 stand-ins: 24/24 of theirs, 0/200 others (all 25
    families' stand-ins + 60 small files). `n>=390` then drops p04, where the pair is null.
- **Test 18 (`G5`):**
  - Glue (persistent-successor bonus) strength ×0.5.
  - Gate: `midF&&m>=4*n&&m<8*n` selects p05 + p18; `n>=475` keeps test 18 only.

## Evidence (100·ln(r4/r3) per job, mean ± se; fresh pv3 files; CPU clock, TL 4.75; simultaneous arms)
| test | selection | c06 fresh confirmations (2+2 arms) | coordinator's independent replication (12 new files × 3 seeds) | pooled, all fresh |
|---|---|---|---|---|
| 17 | g2: fresh p04/p17 s13–20 (λ + tourK 3: p17 +0.036 ± 0.047, p04 +0.062 ± 0.030) | g5 s21–28 ×4: +0.140 ± 0.036; g6 s29–36 ×4, shipped A binary: +0.059 ± 0.028 | **+0.017 ± 0.039** | +0.072 ± 0.019 (Q 5.8 on 2 dof, p 0.06) |
| 18 | stand-ins (mB1/mB2): ×0.5 +0.058 ± 0.030, ×1.5 −0.075 ± 0.031 | g11 s13–20 ×4: +0.060 ± 0.022; g14 s21–28 ×4, shipped final binary: +0.053 ± 0.018 | **+0.050 ± 0.029** | **+0.055 ± 0.013** (Q 0.1, consistent) |
| other 23 | none | byte-identical to r3 at MAXIT | 96 files identical | 0 |

**Test 18** replicates cleanly in all three fresh sets: about +0.055 %.

**Test 17** is positive in all three fresh sets but uneven. The independent replication (+0.017 ± 0.039) is well below my
two sets, so the size is uncertain:
- pooled +0.07 ± 0.02, with the sets more spread than their se;
- 0 to +0.1 is plausible;
- read the g5 value (+0.140) as the high end.

The c06 2+2 null columns in g1–g5 were over-dispersed by ×1.27 (see the protocol note). Correcting gives:
- test 17 (c06 sets only): +0.090 ± 0.028;
- test 18: +0.056 ± 0.018.

Test 5 (glue ×0.5) is +0.041 ± 0.013 (corrected) over 24 fresh files in 3 sets. That is real, but under the +0.05 bar,
hence optional.

## Checks
- **Identity, c06:** `../tools/ident.sh` (MAXIT 300000, SEED 37), r3 vs final r4: 168/176 identical.
  - Files: 68 reference, 16 r3-set (p07 p08 p16 p20), 60 small, 24 fresh p05, 8 fresh p04.
  - Only p17_s1–4 and p18_s1–4 differ. 0 invalid.
- **Same code as the validated binaries:**
  - the final binary equals the validated g6 binary on 28/28 p17 files;
  - it equals the validated g11 binary on 20/20 p18 files;
  - the patch equals the tested knob settings (ILT=1,ITK=4: 48/48; IGB=0.5: 15/15).
- **Judge build of `sol_r4.cpp`** at the default TL (`../knobs/r4data/val_r4fmin.txt`): 27/27 valid, max user CPU
  4.749 s. Minified = readable at MAXIT (8/8).
- **Coordinator's independent gate:** 104/104 valid; 96 identical to r3 at MAXIT (only p17/p18 differ); max CPU
  4.746 s; two-line diff confirmed; MinGW/wine fine.

## Not in r4 (rejected on fresh files)
- fU 0.06 on the loose/ldF families (01 02 06 11 13 14 15 19): +0.008 ± 0.007 over 240 jobs.
- tourK 4 on p06: a byte-identical no-op. tourK 4 ≡ 3 in r3, and scanDef/c3F tests already use 3.
- p19 type A, λ + tourK 3: −0.029 ± 0.016.
- p22 λ: +0.022 ± 0.017.
- p07 pHS 20: +0.006 ± 0.011.
- λ + tourK 3 on other midF families: null (c1/c2 screen).
- Round 3 over 19 families: no instance-specific knob optimum (pooled Q p 0.27 / 0.62 / 0.98 for sets A / B / C).
  The variant table should stay seed draws.

## Protocol note for harness users
- `arun.py` and `fleet/ref/ref.py` rotate arm → core as (i + k) % 4, with k = job index and seeds as the outer loop.
  When the file count is a multiple of 4 (e.g. ref.py's 68), each (file, arm) runs on the same core in every seed pass.
- Time-local core slowdowns then do not average within a file. The 2+2 null columns came out over-dispersed
  (Σz² 42.1 on 26 dof).
- Use core = (i + k + k // nfiles) % 4: `../tools/arun.py` does. The nulls after the fix: Σz² 4.7 on 6 dof.
