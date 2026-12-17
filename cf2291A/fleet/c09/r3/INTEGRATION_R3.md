# Round-3 integration: sol_final_r3.cpp (integrator: c09)

Files (branch claude/fleet-c09):
- `cf2291A/fleet/c09/sol_final_r3.cpp` — readable, 67,210 B, md5 4b9a57400d3ec60ce61ef0c2c506f2db.
- `cf2291A/fleet/c09/r3/sol_final_r3.min.cpp` — **the upload file**, 40,911 B, md5 7a2159ac652fdc8fd365ff42ca0ef8a8
  (`tools/minify.py` from claude/ecstatic-knuth-o41fzi @17f960c, VERIFY PASSED: identical token streams, byte-identical
  -O2 assembly and stripped executables on g++ 13.3 and x86_64-w64-mingw32-g++ 13-posix).
- Build script: `r3/mk_r3.py R2 OUT [only=c03,c06,c12]` (applied to `cf2291A/sol_final_r2.cpp`, md5 d863ec50...).
  `only=c03` / `only=c06` reproduce the specialists' single-patch files byte for byte (sol_c03.cpp md5 74c0b43c...,
  sol_c06.cpp md5 ef08e81b...). `only=c12` = r2 + the c12 part below (`sol_c12i.cpp`, 66,558 B).

## What is in it
1. c03 (claude/fleet-c03 mkc03.py, +132 B): gate `c3F = midF && n>=350 && >=2.5 % pinned (l==r) && m<=2n`; swap share
   28 %, final acceptance target x2, tournament of 3.
2. c06 (claude/fleet-c06 mk_c06.py, +520 B): only when symC>0.3 (r2's symmetric gate): top eigenvector of the double-centred
   S+S^T, assortative two-community S -> glue bonus GB x0.5.
3. c12 (claude/fleet-c12 cand_c12.cpp @d736f95, the compact hash-dedupe beam, +2,836 B block + gate line + call line),
   with three integration changes:
   - gate widened to judge tests 8/21: `n>=200 && (m>=4n && 37.5%<=full<65%  ||  2.5n<=m<4n && 12.5%<=full<37.5%)`
     (c09 measured +0.060 ± 0.008 % on fresh 8/21, 2+2, with the earlier c12 build);
   - beam deadline `TL-0.06 s` instead of `TL-0.03 s` (CPU margin);
   - when MAXIT is set the beam keeps its start width 9000 (no time-adaptive width), so fixed-MAXIT runs are
     reproducible (checked: two runs on p12_s1 give the same md5). No effect without MAXIT.
   The three patches touch disjoint lines; no merge conflict.

## Checks
(a) Fixed MAXIT=300000 SEED=37, CPU-clock builds (`r3/ident.sh`, `r3/ident.log`): **138/138 byte-identical** to the
reference: r2 on 110 files (48 large stand-ins of families 02 04 05 09 10 13 14 15 17 18 22 23, the 60 small-mode files of
fleet/ref, both statement samples); sol_c03 on p03_s1..4; sol_c06 on p06_s1..4 and p19_s1..4 (pv3 gen6); sol_c12i on
p12_s1..4, p25_s1..4, p08_s1..4, p21_s1..4. The patches fire where intended (r3 != r2): p03 4/4; p06 s1 s2 and p19 s1 s3
(the assortative ones; s3/s4 resp. s2/s4 are type A and stay identical); p12, p25, p08, p21 4/4 each.
(e) Both compilers on both files: g++ -O2 -std=gnu++20 and x86_64-w64-mingw32-g++ -O2 -std=gnu++20 -static, readable
and minified: 0 errors (MinGW executables not run: no Wine here; the minifier proved byte-identical MinGW assembly).
(f) Minified vs readable, g++ builds, MAXIT=300000 SEED=37: **40/40 identical** (`r3/f40.log`, every third file of the
138-file set).

(b) `ref.sh` default on the MINIFIED file, baseline r2 (fleet/ref/base = sol_final_r2.cpp, md5 d863ec50), 68 large
stand-ins x 1 seed, referee protocol (`r3/ref_default.log`, rows `r3/ref_default_results.tsv`):

| family | gain cand-base | gain 2+2 arms | floor b2-b | floor c2-c |
|---|---|---|---|---|
| 03 (c03) | -0.005 ± 0.107 | +0.074 ± 0.097 | +0.025 ± 0.147 | +0.182 ± 0.133 |
| 06 (c06; fires on s1 s2 only) | +0.087 ± 0.214 | +0.013 ± 0.117 | +0.008 ± 0.099 | -0.140 ± 0.122 |
| 12 (beam) | +0.076 ± 0.021 | +0.082 ± 0.024 | -0.012 ± 0.018 | +0.000 ± 0.000 |
| 21 (beam, widened gate) | +0.048 ± 0.012 | +0.054 ± 0.007 | +0.023 ± 0.036 | +0.035 ± 0.011 |
| 25 (beam) | +0.131 ± 0.052 | +0.143 ± 0.035 | -0.064 ± 0.158 | -0.041 ± 0.025 |
| **TOTAL (68)** | **+0.046 ± 0.033** (1.4 se, 39/68 better) | **+0.021 ± 0.023** | +0.020 ± 0.028 | -0.030 ± 0.029 |

Test 08 is not in the 68-file set (see the fresh 8/21 check below). The other 12 families run code that is byte-identical
to r2 at fixed MAXIT, so their rows are timing noise (02 -0.047, 05 -0.095, 09 -0.140, 23 +0.391 ...). n = 4 per family
cannot resolve the c03/c06 gains; use the specialists' validations (c03 +0.159 ± 0.040 on 48 fresh p03 jobs; c06 2+2
+0.094 ± 0.016 on 26 fresh assortative instances).

(d) Resources, default run: invalid 0/0/0/0; max user CPU base 4.75 / **cand 4.74 s** / base2 4.75 / cand2 4.74 (no run
above 4.9 s); max RSS base 15.8 MB, **cand 82.6 MB** (beam; limit 256 MB).

(c) `ref.sh small` on the MINIFIED file (60 files: 20 small N<=90, 16 tight-budget t7/t8/t9, 24 pinned/narrow c10-c12;
`r3/ref_small.log`): **invalid 0/0/0/0**; TOTAL -0.005 ± 0.005 (code identical to r2 on all 60 at fixed MAXIT, so
timing noise); max user CPU cand 4.75 s; max RSS cand 15.7 MB.

Fresh 8/21 (widened beam gate, the integrated beam code): minified r3 (judge clock) vs r2 (CPU clock), referee 2+2
protocol, 16 fresh instances (pv3 seeds 11-18 of tests 08 and 21) x 2 seeds (`r3/fresh_8_21_r3.tsv`):
p08 +0.068 ± 0.013 (2+2 +0.072 ± 0.014), p21 +0.053 ± 0.020 (2+2 +0.031 ± 0.019),
**TOTAL +0.060 ± 0.012 (2+2 +0.052 ± 0.012)**, floors +0.009 ± 0.009 / -0.008 ± 0.008, invalid 0, max user 4.745 s.

Summary: no merge conflicts; identity 138/138 and 40/40; 0 invalid in 68 + 60 + 32 harness jobs; max user CPU 4.75 s
(cand 4.74-4.75), max RSS 82.6 MB; upload file 40,911 B. Not done here: running the MinGW executables (no Wine).
