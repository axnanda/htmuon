# Round-3 integration v2 (final inputs): sol_final_r3.cpp (integrator: c09)

Files (branch claude/fleet-c09; `sol_*` is in `cf2291A/.gitignore`, so the two solver files are force-added):
- `cf2291A/fleet/c09/sol_final_r3.cpp` — readable, 68,925 B, md5 e17d80e084e08c0c961f0aa26f6435a1.
- `cf2291A/fleet/c09/r3/sol_final_r3.min.cpp` — **the upload file**, 41,934 B, md5 476875a7c04b24d9d83fa20842e9ebe6
  (`tools/minify.py` from claude/ecstatic-knuth-o41fzi @17f960c: VERIFY PASSED, identical token streams, byte-identical
  -O2 assembly and stripped executables on g++ 13.3 and x86_64-w64-mingw32-g++ 13-posix).
- Build: `r3/mk_r3.sh sol_final_r2.cpp OUT` runs the specialists' own scripts in sequence, then the integration edits:
  `mkc03b.py` (calls `mkc03.py`) -> `mk_c06.py` -> `mkc10.py` (= c10's `mkcand.py`, defaults) -> `mk_c12.py` -> `c12_edits.py`.
- v1 (c03 A + c06 + c12 @d736f95, checked at 17:13) is kept in `r3/v1/` (sol_final_r3_v1.cpp md5 4b9a5740...,
  sol_final_r3_v1.min.cpp md5 7a2159ac...). NOTE: the v1 solver files were missing from commit 9c779c3 (ignored by
  `sol_*`); they are in this commit.

## Inputs (each script reproduces the specialist's file byte for byte when applied to r2 alone)
| patch | source commit | script | single-patch md5 | gate |
|---|---|---|---|---|
| c03 B | claude/fleet-c03 @715d29b | mkc03b.py | 099e19a7c33b89893a2ac4effa131f7b (= their sol_c03b.cpp) | c3F: midF, n>=350, >=2.5 % pinned, m<=2n |
| c06 | claude/fleet-c06 (mk_c06.py unchanged since @dd724b3; branch head @18ae7b8) | mk_c06.py | ef08e81ba1a5c5565a570260d61bc9ca | symC>0.3 and assortative 2-community S |
| c10 | claude/fleet-c10 @c84665f (patch from @c150833, unchanged) | mkcand.py | f394d318972cdee88349102599454409 | sparseS&&tl6 |
| c12 | claude/fleet-c12 @cd858d0 | mk_c12.py | cb854a24508e1acd32045df63d87a9db (= their cand_c12.cpp) | n>=200, m>=4n, 37.5-65 % full |

Integration edits on the c12 part (`c12_edits.py`):
1. gate widened to judge tests 8/21: `b8 = n>=200 && 2.5n<=m<4n && 12.5%<=full<37.5%`, beam share **0.45** there
   (best measured by c09 on fresh 8/21: 0.15 +0.039 ± 0.010, 0.30 +0.064 ± 0.012, 0.45 +0.071 ± 0.013); 12/25 keep 0.6.
   Off on 5/18 (m=5n) and 9/22 (m=n).
2. beam deadline TL-0.06 s (c12: TL-0.03 s).
3. with MAXIT set the beam keeps its start width 9000 (fixed-MAXIT runs reproducible; no effect without MAXIT).
No merge conflicts: every script asserts a unique match and all applied in sequence.

## Checks
(a) MAXIT=300000 SEED=37, CPU-clock builds (`r3/ident.sh`, `r3/ident.log`): **138/138 byte-identical** to the reference:
r2 on 102 files (40 large stand-ins of 02 04 05 09 13 14 15 17 18 22, the 60 small-mode files, both samples);
sol_c03b on p03_s1..4; sol_c06 on p06_s1..4, p19_s1..4; sol_c10 on p10_s1..4, p23_s1..4; r2+c12+edits on p12, p25,
p08, p21 (x4). r3 differs from r2 exactly on: p03 4/4, p06 s1 s2, p19 s1 s3 (assortative), p10 4/4, p23 4/4,
p12/p25/p08/p21 4/4; identical to r2 on every other file.
(e) g++ -O2 -std=gnu++20 and x86_64-w64-mingw32-g++ -O2 -std=gnu++20 -static on readable and minified: 0 errors
(MinGW executables not run: no Wine).
(f) minified vs readable (g++, MAXIT=300000 SEED=37): **40/40 identical** (`r3/f40.log`; 11 of the 40 are patched
families); the judge-clock readable build also equals the CPU-clock build at MAXIT on p03/p10/p12/p21 samples.
(b) `ref.sh` default on the MINIFIED file, baseline r2 (fleet/ref/base = sol_final_r2.cpp md5 d863ec50), 68 large
stand-ins x 1 seed, referee protocol (`r3/ref_default.log`, rows `r3/ref_default_results.tsv`):

```
family     n  base pts  cand pts  gain% cand-base   gain% 2+2 arms    floor base2-base  floor cand2-cand 
---------------------------------------------------------------------------------------------------------
02         4    43.762    43.813  +0.204 ± 0.042    +0.116 ± 0.027    +0.121 ± 0.056    -0.054 ± 0.085   
03         4    34.717    34.857  +0.382 ± 0.093    +0.403 ± 0.102    -0.090 ± 0.070    -0.048 ± 0.075   
04         4    32.764    32.745  -0.077 ± 0.086    -0.060 ± 0.072    -0.044 ± 0.089    -0.011 ± 0.032   
05         4    30.073    30.086  +0.076 ± 0.057    +0.043 ± 0.033    +0.101 ± 0.037    +0.036 ± 0.066   
06         4    38.317    38.340  +0.071 ± 0.081    +0.060 ± 0.073    +0.067 ± 0.039    +0.045 ± 0.054   
09         4    29.343    29.362  +0.058 ± 0.070    +0.062 ± 0.077    +0.005 ± 0.075    +0.013 ± 0.085   
10         4    37.646    37.637  -0.007 ± 0.230    -0.027 ± 0.169    -0.024 ± 0.229    -0.064 ± 0.181   
12         4    27.492    27.515  +0.062 ± 0.018    +0.084 ± 0.023    -0.038 ± 0.013    +0.005 ± 0.005   
13         4    25.531    25.528  +0.012 ± 0.012    -0.013 ± 0.014    +0.026 ± 0.018    -0.022 ± 0.037   
14         4    46.969    46.959  -0.063 ± 0.075    -0.023 ± 0.043    -0.083 ± 0.058    -0.002 ± 0.058   
15         4    44.643    44.637  +0.050 ± 0.085    -0.013 ± 0.042    -0.026 ± 0.193    -0.152 ± 0.112   
17         4    33.172    33.196  +0.184 ± 0.101    +0.071 ± 0.062    +0.255 ± 0.091    +0.029 ± 0.113   
18         4    30.019    30.021  -0.037 ± 0.100    +0.007 ± 0.074    -0.045 ± 0.087    +0.042 ± 0.113   
21         4    41.085    41.101  +0.044 ± 0.027    +0.040 ± 0.030    -0.006 ± 0.020    -0.013 ± 0.022   
22         4    29.913    29.918  -0.121 ± 0.041    +0.016 ± 0.051    -0.221 ± 0.097    +0.052 ± 0.080   
23         4    36.665    36.796  +0.270 ± 0.246    +0.357 ± 0.119    -0.256 ± 0.321    -0.082 ± 0.097   
25         4    27.587    27.598  +0.033 ± 0.015    +0.039 ± 0.037    -0.001 ± 0.044    +0.011 ± 0.038   
---------------------------------------------------------------------------------------------------------
TOTAL     68    34.688    34.712  +0.067 ± 0.027    +0.068 ± 0.021    -0.015 ± 0.029    -0.013 ± 0.019   
total gain (cand vs base) = +0.067% = 2.5 se;  both-copies estimate +0.068 ± 0.021
jobs where cand > base: 42/68
invalid outputs (points = 0, crash, or killed at 9 s wall): base 0, cand 0, base2 0, cand2 0   OK
max user CPU s: base 4.75 cand 4.75 base2 4.75 cand2 4.74   max RSS MB: base 15.8 cand 87.0
no run above 4.9 s CPU
per-run data: /home/user/htmuon/cf2291A/fleet/ref/.cache/runs/1217_171902_5799899e_default/results.tsv
```
Patched families: 03 +0.382 ± 0.093 (2+2 +0.403 ± 0.102); 06 +0.071 ± 0.081 (only s1, s2 are assortative); 10 -0.007 ± 0.230
and 23 +0.270 ± 0.246 (2+2 +0.357 ± 0.119; the sparse families are the noisiest); 12 +0.062 ± 0.018; 21 +0.044 ± 0.027;
25 +0.033 ± 0.015. The other ten families run code that is byte-identical to r2 at fixed MAXIT (timing noise only).
**TOTAL +0.067 ± 0.027 (2.5 se), 2+2 +0.068 ± 0.021 (3.2 se)**, floors -0.015 ± 0.029 / -0.013 ± 0.019, 42/68 better.

(c) `ref.sh small` on the MINIFIED file (60 files: small N<=90, tight t7/t8/t9, pinned c10-c12; `r3/ref_small.log`):
**invalid 0/0/0/0**; TOTAL -0.009 ± 0.006 (identical code to r2 on all 60 at fixed MAXIT; the baseline duplicate
floor reads -0.013 ± 0.011); max user CPU cand 4.74 s; max RSS 15.7 MB.

(d) Resources over all v2 harness runs: invalid 0 in 68 + 60 + 32 jobs (all four arms); max user CPU of the candidate
4.75 s (default), 4.74 s (small), 4.746 s (fresh 8/21); max RSS 87.0 MB (beam families; limit 256 MB).

Fresh 8/21 inside the combined file (minified r3 v2, judge clock, vs r2 CPU clock; 2+2; 16 fresh instances = pv3 seeds
11-18 of tests 08 and 21, x 2 seeds; `r3/fresh_8_21_r3.tsv`): p08 +0.070 ± 0.012 (2+2 +0.071 ± 0.009), p21 +0.036 ± 0.015
(2+2 +0.039 ± 0.011), **TOTAL +0.053 ± 0.010, 2+2 +0.055 ± 0.008**, floors -0.002 ± 0.008 / +0.001 ± 0.008, invalid 0,
max user 4.746 s.

Not done here: running the MinGW executables (no Wine); per-family confirmation of c03 B / c06 / c10 beyond the n=4
harness rows (use the specialists' fresh validations: c03 B +0.280 ± 0.035, c06 2+2 +0.094 ± 0.016 on assortative
instances, c10 +0.213 ± 0.036).
