# bsdp — Balas–Simonetti bounded-displacement DP (log)

**Status at fleet spin-down (2026-12-10): stopped early. Nothing is merge-ready; `sol.cpp` is unchanged.**
- Written, but **not yet compiled or run (untested)**: `cf2291A/bsdp/bsdp.h` — BS(K) DP on a window [L,R] of the current order (state = (first unplaced ref position, mask of placed among the next K−1) × last-item slot; exact cost via the placed set's token prefix; windows + precedence checked in the DP; Lagrange weight `lam` on cost; values renormalised against the reference path; AVX2 max-plus kernels with scalar fallback via `__builtin_cpu_supports`; byte back-pointers).
- Written, not yet run: `cf2291A/bsdp/test_bsdp.cpp` — brute-force validator (N ≤ 10, random windows/precedence/K/sub-window/lam, scalar and AVX2 paths).
- No experiment on BS(k) gain or cost per pass was run, so the charter questions are all still open.
- Baseline measured on this container (4 cores, P=4, TL=4.6, seeds 1 / 2, 0 invalid): main 1953.93 / 1953.83 · small 1661.97 / 1661.91 · tight 348.62 / 348.57 · pinned 742.75 / 742.64.
- Next steps if resumed: (1) `g++ -O2 -std=c++17 -o bsdp/test_bsdp bsdp/test_bsdp.cpp && bsdp/test_bsdp 5000` must report 0 mismatches; (2) a polish tool that applies BS(k) passes (k = 4…10) to 4.6 s SA outputs to measure gain and ms/pass at N=500; (3) only then integrate behind an env knob (final polish / periodic move / ILS) and report all five sets + stress.
