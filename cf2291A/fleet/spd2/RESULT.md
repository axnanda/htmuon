# fleet/spd2 — more raw speed on top of sol_spd (result)

**Deliverable:** `cf2291A/sol_spd2.cpp` (61,838 bytes) = `sol_spd.cpp` + lever 4 below (whole file compiled for AVX2,
scan kernels always inlined). Bit-identical to sol_spd at fixed MAXIT (100/100 runs), so the sampling distribution is
unchanged. Gain over sol_spd: **+2.8% throughput on Linux, +4.0% with the Windows calling convention emulated**
(the judge build is MinGW).
At fixed time (TL 4.6, 150 paired runs) sol_spd2 runs **1.047x** the iterations of sol_spd (log se 0.0065).
Cumulative over sol_g4: 1.18 x 1.047 = **~1.24x** iterations at fixed time (Linux; more on Windows, see lever 4). The 1.5-2x target is not reachable with
distribution-preserving implementation work on this code: the levers below were each measured, and only lever 4 pays.

## Lever by lever (all exactness claims = byte-identical output at fixed MAXIT)

### 1. Cold rows (prefetch / smaller matrices) — negative
- Measured where a short scan's fixed cost goes (`instr_warm`, rdtsc around a 1-block call, p02): normal 123-129 cycles;
  with every cache line the call will touch loaded just before (rows at the gathered labels, eV, sl, POf, PPf):
  88-105; with the call run twice (warm data *and* trained branch predictor): 63. So cold data costs ~30 cycles per
  scan call and branch mispredictions (loop exit, candidate branch) another ~30. With ~2.9 scan calls per insertion
  move, a perfect prefetch is worth at most ~6% of time.
- Implemented the cheap exact form (`patches/q2.py`): right after the segment is fixed, prefetch the first 1-2 blocks
  of both rows for both orientations and the small position arrays (~150-250 cycles before the scans).
  2 blocks: +0.1% (se 1.0, 72 pairs); 1 block: +2.1% (se 1.7, 36 pairs). Not significant; not adopted.
  Earlier (spd) a pipelined variant that drew the next call's pickCut cuts from a separate stream and prefetched them
  gave +0.1% (n.s.). A full software pipeline of the next iteration cannot keep the RNG order: the next iteration's
  draws depend on whether this one samples (nc>0), and its segment depends on pickCut over the post-move state.
- Smaller matrices: not done. The scan sums three values, so int16 storage would still need 32-bit lanes and
  32-bit gathers (no 16-lane gain), only the footprint halves; and V = S*iv - 0.002*R with S, R given to 3 decimals and
  iv = 1/(Q+G) varying is not representable exactly in int16, so it changes the distribution. Cachegrind with a 2 MB
  LL model shows the hot loop already hits L2 here (~1 L2-level miss per iteration outside rebuildV); the remaining
  misses are L1. Dropping the 512 stride saves 2% of the footprint at N=500.

### 2. Wasted iterations (cheap pre-test) — negative
- Insertion moves (p02/p10/p03/p12): no candidate above the cut in 47/37/43/32%, "stay" sampled in 51/61/55/66%,
  a move in only 2.2/2.0/2.6/2.5%.
- A pre-test can only skip the scan exactly when it proves nc==0 (then no RNG draw happens either, so the stream stays
  identical). Even an optimistic bound — exact per-range maximum of -eV[q]-ct(q) (itself an O(range) loop) plus the
  global per-row maxima of VT[first] and V[last] — proves emptiness for only 1.8-4.6% of moves (5-14% of the empty
  ones). Row maxima (~+1.8e-3) are far above the cut (-14T ~ -2.3e-3 at T ~ 1.6e-4); any cheaper bound is looser.
  Predicting "stay" from u drawn first needs a bound on the total candidate weight, which needs the scan. Dead end.

### 3. Apply step — nothing to gain
- Every apply is O(distance moved): rotate/memmove of the span, prefix sums, slack arrays and neighbour slots only over
  [i,k). Accepted moves are ~1.2% of iterations, mean span 25-32 (loose) / 10-16 (constrained); apply ~1% of time.
- The only O(N) or O(N^2) work: copy of the best order on a new best (rare after the start) and rebuildV
  (~40-60 per run, ~1% at full time).

### 4. Compiler / Windows ABI — **adopted** (+2.8% Linux, +4.0% Windows ABI)
- wine cannot run here (it aborts even on a hello-world .exe in this VM), so the MinGW build was checked by assembly.
- Finding: in the MinGW build every out-of-line AVX2 kernel saves and restores all ten callee-saved xmm6-15 per call
  (Windows x64 ABI): filtInsR/L and scanSwR/L 10 each, sampleAvx 7, precBounds 2 — ~20 extra instructions per scan
  call that the Linux build does not have.
- Change (`patches/q1.py`): `#pragma GCC target("avx2")` after the includes (before them GCC 13 stops with
  "inlining failed ... always_inline ... target specific option mismatch" in std::allocator) and the kernels declared
  `always_inline` instead of `noinline`. No FMA (it would contract mul+add and change rounding), no AVX-512.
- Exactness: 100/100 runs byte-identical to sol_spd (50 proxies x seeds 1,2, MAXIT 1M).
- Throughput (paired, fixed MAXIT 0.5M, 72 pairs): Linux **+2.8% (se 1.1)**. Windows ABI emulated on Linux by marking
  the out-of-line kernels `ms_abi` (they then save xmm6-15 like MinGW): that build is 3.3% slower than the plain one,
  and the inlined build is **+4.0% (se 1.1, 3.5 se)** faster than it — the expected gain on the judge.
- MinGW check (`chkw.sh`): 0 aligned ymm stack moves (the known crash); 114 unaligned ymm spills (vmovdqu, safe).
- Risk accepted per the brief: the whole program now needs AVX2 (no scalar fallback on a non-AVX2 CPU).
- Letting GCC decide inlining (target pragma, no `noinline`) keeps the kernels out of line: -0.7% (n.s.).

### 5. Fused orientation scans — negative (exact)
- When the reversed orientation is scanned too (43% of insertion moves on loose, more on constrained), one pass per
  direction scanned both orientations (shared index/eV/window/cost loads, 4 gathers per block, one loop exit),
  emitting candidates in exactly the original order ([R0][L0] | in-place | [R1][L1]); `patches/q4.py`, FUSE env.
  Byte-identical (18/18), but **-2.9% (se 0.5)** net. The restructured move code alone (FUSE=0) is -5.4%, so the fusion
  itself is worth about +2.6% — not enough to pay for restructuring the 1100-line main loop. Not adopted.

### Other (exact, not adopted)
- Metropolis threshold computed as `(float)log((i+0.5)/65536)` instead of the 256 KB table (same value): +1.0%
  (se 0.6) on Linux; the judge's msvcrt/ucrt `log` speed is unknown, so not taken.

## Verification of sol_spd2
- Fixed MAXIT: identical to sol_spd on 100/100 runs (so all of sol_spd's equality/equivalence evidence carries over:
  97/100 byte-identical to sol_g4 at 1M, 199/200 at 3M, differences from the rounding-level skip-stretch change only).
- tight/pinned/small: zero_or_invalid = 0 (348.76 / 743.51 / 1662.30); samples 14.0714859355 + 0.1836316438.
- MinGW g++ 13 compiles; 0 aligned ymm stack moves; 61,838 bytes.

## Fixed-time benchmark sol_spd (A) vs sol_spd2 (B)
50 proxies x seeds 1,2,3, TL 4.6 s, A and B back-to-back on the same core (`runs/ft_spd_vs_spd2_s123.tsv`):
- iterations B/A **1.047** (log se 0.0065); per test 0.96-1.14 (01: 0.96, 11: 1.14, most 1.02-1.09).
- score +0.0006% (se 0.019), 73/150 wins: as expected, a 4.7% throughput gain is worth ~+0.01% of score
  (0.15-0.2% per doubling), far below what 150 pairs can resolve. The gain is pure throughput (byte-identical
  decisions at fixed MAXIT), so it is real even though the score test cannot see it.

## Where the remaining time goes (p02, inlined build, perf by innermost source line)
insertion kernels 29%, swap kernels 15%, pickCut 10%, precedence bounds 5%, sampling 4%, the rest of the move code
(setup, apply, Metropolis moves, dispatch) 30%. Per insertion move: ~3 scan calls at ~60 cycles of stalls each
(half cache, half mispredicts), pickCut ~150-200 cycles (instruction- and RNG-chain-bound), precedence bounds ~100.
The profile is flat: no single exact change is worth more than a few percent. A 1.5x-2x gain needs fewer or cheaper
moves per unit of progress, i.e. a change of the algorithm (distribution), which is outside this task.

## Files
`patches/q1.py` (adopted), `q2.py` prefetch, `q3.py` log threshold, `q4.py` fused orientations;
`instr_bound.cpp`/`instr_warm.cpp` are the instrumented builds used for levers 2 and 1; `profi.py` perf by innermost
inlined frame; `runs/` raw results. Scripts shared with fleet/spd (`spd2.py`, `exact_all.sh`, `bench_ft.py`, ...).
