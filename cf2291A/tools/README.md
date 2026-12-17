# tools/minify.py — semantics-preserving source minifier

`python3 tools/minify.py IN.cpp OUT.cpp [--map OUT.map]` (about 2 minutes, one core; needs g++ 13 and x86_64-w64-mingw32-g++).
It renames identifiers, shortens literals to the same value and type, strips whitespace and factors repeated token sequences
into macros. It writes OUT.cpp only if its own verification passes: identical preprocessed token streams and byte-identical
`-O2 -S` assembly on both compilers.

`sol_final_r2.cpp` 63,392 B -> `tools/sol_final_r2.min.cpp` 38,016 B (md5 ee876aed893f010b3cbace548e054fe2), independently
verified: identical -O2 objects and executables (g++ and MinGW), 151/151 identical fixed-budget outputs, samples correct.
So about 26 KB are free under the 64,000-byte judge limit. Write patches against the READABLE source and minify last.
Limits: refuses raw string literals; fails (rather than emit a wrong file) on assert/__LINE__/__FILE__, on identifiers
stringified or pasted by the file's own macros, and on a new header included after the first code line.
`tools/test_equiv.py`: fixed-budget output comparison of two sources over the local instance sets.
