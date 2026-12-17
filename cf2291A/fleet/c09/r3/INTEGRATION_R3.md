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
(b), (c), (d) and the fresh 8/21 check: see below (filled in when the harness runs finish).
