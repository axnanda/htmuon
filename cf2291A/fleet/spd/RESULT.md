# fleet/spd — raw speed of sol_g4 (result)

**Deliverable:** `cf2291A/sol_spd.cpp` (61,800 bytes). Same algorithm and sampling distribution as `sol_g4.cpp`;
only throughput changed. All changes except one are bit-exact; the one rounding-level change still reproduces
sol_g4 bit-for-bit on 97% of fixed-MAXIT runs.

## Headline (fixed time, the judge's setting)
Paired runs at the default TL (4.6 s CPU), sol_g4 vs sol_spd back-to-back on the same core, all 50 proxies:

| seeds | pairs | iterations sol_spd / sol_g4 | score difference (mean of 100*ln(spd/g4)) | wins |
|---|---|---|---|---|
| 1,2,3 | 150 | **1.18x** (log se 0.012) | **+0.038% (se 0.023, 1.7 se)** | 77/150 |
| 4,5,6 (fresh) | 150 | 1.18x (log se 0.011) | +0.064% (se 0.020, 3.2 se) | 93/150 |
| **all** | **300** | **1.18x** (log se 0.008) | **+0.051% (se 0.015, 3.4 se)** | 170/300 |

- All 300 pairs: loose tests (80% full windows) +0.083% (se 0.030, n=132); constrained (M >= 3N or tight budget)
  +0.040% (se 0.021, n=72). No invalid output in any run.
- Score % per test (300 pairs): 01 -0.01, 02 +0.04, 03 -0.01, 04 -0.01, 05 +0.08, 06 +0.15, 07 +0.01, 08 +0.04, 09 +0.07,
  10 +0.17, 11 +0.06, 12 +0.04, 13 +0.11, 14 +0.04, 15 +0.12, 16 0.00, 17 +0.04, 18 +0.09, 19 +0.13, 20 0.00, 21 +0.01,
  22 +0.02, 23 +0.05, 24 +0.05, 25 -0.01.
- Iterations at fixed time per test: 01 1.31, 02 1.29, 03 1.18, 04 1.23, 05 1.13, 06 1.23, 07 1.05, 08 1.11, 09 1.20,
  10 1.19, 11 1.24, 12 1.10, 13 1.30, 14 1.27, 15 1.25, 16 1.18, 17 1.16, 18 1.19, 19 1.25, 20 0.96 (N=63, exact path,
  already solved: identical score), 21 1.18, 22 1.10, 23 1.33, 24 1.14, 25 1.24.
- The score gain matches the time-scaling rule from the brief (+0.15..0.2% per doubling): log2(1.18) x 0.17% = +0.04%;
  measured +0.05%. Over 25 tests that is about +0.45 points of the leaderboard total (36 points/test average).
  Real but small; it is pure throughput (same distribution), so it stacks with any search-side improvement:
  apply the same patches to a better solver (`python3 patches/p1.py ...` are checked string rewrites of g4 code).

## What was built (patches in `patches/`, applied in order to sol_g4.cpp: p1 p2 p4 p5 p6 p9 p11 p12)

| patch | change | class | measured throughput (paired, fixed MAXIT) |
|---|---|---|---|
| p1 | Hasse successor/predecessor *positions* kept in int16 slots per agent (updated in `setPos` on every position change); one AVX2 kernel `precBounds` gives succMin/predMax/window minima of a segment without the variable-length `succ[]/pred[]` loops (were 11% of time, mostly mispredicts). Float prefilter in the insertion scan kernels with an exact double re-test of survivors. Metropolis threshold `T*logtab[]` computed only for Metropolis moves. | exact | +2.9% (1.4 se) |
| p2 | reverse-orientation precedence test O(1) from the same slots (was O(len²) `reach` bitset tests); cached 1/T; prefetch of the logtab entry; branch-free argmax in pickCut; swap delta read from W instead of WT. | exact | cumulative +4.1% (2 se), loose +9..12% |
| p4 | skip-insertion move (scalar, ~9 cycles/position over ~200 positions, 10-13% of time): the standard stretches between immovable agents now go through the SIMD insertion kernel; the scalar skip logic runs only around immovable agents. Identical in exact arithmetic. | rounding-level | +2.3% (1.5 se), loose +6..10% |
| p5 | float prefilter + exact double re-test in the swap kernels | exact | +0.2% (n.s.) |
| p6 | branch-free tournament choice of the segment start | exact | (in cumulative) |
| p9 | 8 int16 slots per agent instead of 16 when every Hasse degree is <= 8 (all loose proxies): halves the slot footprint in L1 | exact | +2.1% (1.4 se) |
| p11 | branch-free long-segment length draw (RNG step computed, committed by select) | exact | +2.4% (1.1 se) |
| p12 | size: one right and one left kernel serve both the segment scans and the skip stretches; unused tables and constexpr-dead soft-penalty branches removed (67.2 KB -> 61.8 KB) | exact | — |

Cumulative throughput (p1..p6, 90 paired runs, fixed MAXIT 0.5M, 9 profile proxies): **+9.3% (5.5 se)**;
p02 +19%, p06 +20%, p15 +14%, p10 +12%, p12 +11%, p18 +6%, p03 +3%, p17 +3%, p05 -2%.
At the real (time-based) schedule the final file runs 1.18x the iterations of sol_g4 (fixed-time benchmark above):
the fixed-MAXIT A/B pairs above used short runs (0.5M iterations) where fixed costs (startup, ~25-50 rebuilds) weigh more.

## Verification
- **Equality at fixed MAXIT:** sol_spd vs sol_g4 on all 50 proxies x seeds {1,2}, MAXIT=1M: 97/100 outputs byte-identical.
  The 3 differences were bisected to p4 (rounding of the stretch sums); every other patch is bit-exact on them.
  MAXIT=3M, seeds {11..14}, 200 pairs: 199 identical, mean log-score difference +0.0002% (se 0.0002); the divergent
  pair +0.04%. The divergent 1M runs: -0.01%, -0.27%, +0.47% (noise both ways).
- **High-degree precedence (overflow path, Hasse degree 30-40 > 16 slots) and 16-slot instances:** 4 synthetic instances
  (`patches/../runs` notes), byte-identical to sol_g4 at MAXIT=0.8M, valid.
- **Validity gates:** tight 16/16, pinned 24/24, small 49/49 valid (zero_or_invalid=0; totals 348.77 / 743.56 / 1662.40);
  samples s1+s2 = 14.0714859355 + 0.1836316438 = 14.2551175793; all 150 fixed-time proxy runs valid.
- **Windows/MinGW:** compiles with `x86_64-w64-mingw32-g++ -O2 -std=c++20` (g++ 13.2); `chkw.sh` checks the MinGW
  assembly for 32-byte-aligned ymm stack moves (the known MinGW stack-alignment crash): 0. MinGW does spill ymm
  registers in the swap kernels, but with `vmovdqu` (unaligned, safe). Timing/clock code unchanged.

## Profile of sol_g4 (perf task-clock + rdtsc sections + cachegrind)
- Time per class (p02 loose / p03 mid / p12 constrained): insertion setup outside kernels 27/23/39%, insertion kernels
  22/24/20%, swap kernels 12/12/6%, scalar skip insertion 11/13/8%, pickCut 8/0.3/0.5%, Metropolis 7/8/8%,
  per-iteration RNG/dispatch 6/10/6%, rebuildV 1-3%, startup < 1%.
- **Scans are short:** a segment-insertion scan covers ~45 positions per direction on p02 (~30 on p03), because windows,
  precedence and long segments (mean len 7 after pickCut on loose instances) stop it. A 1-block scan costs ~110 cycles,
  each further block ~22: the fixed per-call cost (first-touch misses on the two V/VT rows, loop-exit and candidate
  mispredicts, call/setup) dominates, not the ~0.7 ns/position throughput. With warm caches the same call costs ~35.
- Gathers cost ~2.4x plain loads per position on this CPU (Granite Rapids, no GDS microcode slowdown). On a judge with
  the Downfall/GDS mitigation (Skylake..Ice Lake with 2023+ microcode) gathers would be several times slower; nothing
  here adds gathers on the hot path except p4, whose scalar alternative was ~9 cycles/position anyway.
- pickCut (24 random tries per segment on loose instances): ~150-200 cycles, bounded by the serial xorshift chain
  (24 x 4 cycles) rather than by its random V reads (they hit L2).
- Only ~3-5 of the ~N positions per scan survive the `dF > -14T` cut, but no cheap provable bound exists: with
  T ~ 1.6e-4 and per-edge values spanning ~4e-3, a row-max bound never prunes, and on loose instances the cost term
  changes too little with distance (Smith-order exchange ~5e-6 per position) to localise the scan.

## Negative / neutral (measured, not kept)
- Merged right+left scan kernel with interleaved blocks and branch-free compaction: **-3.3% (2.5 se)** (serial dependency
  through the compaction counters, register spills).
- Exact relabel-only permutation of V/VT to keep labels contiguous (gathers touch fewer lines): every 8K iterations
  -13%, every 32K -2% (relabel costs ~0.5 ms).
- Software prefetch of the scan rows right after the segment is fixed: ~-10 cycles per scan only (noise level in the end).
- pickCut candidates drawn one call ahead from a separate RNG stream and prefetched (not exact): +0.1% (n.s.).
- Tree maximum instead of the sequential argmax chain in pickCut (exact): -1.1% (n.s.).
- Branch-free compaction inside the single-direction kernels (exact): +0.9% (n.s.).
- `#pragma GCC optimize("O3")` / `unroll-loops`: no measurable change.
- No FMA, no AVX-512, no float V/VT quantisation were used (would change rounding or assume an ISA the judge may lack).

## Measurement notes
This container's 4 vCPUs share hosts with other tenants: the same deterministic run varies by up to 2x in CPU time.
Throughput was therefore measured with A/B runs back-to-back on the same core at fixed MAXIT (`spd2.py`, log ratio
mean +- se over 48-90 pairs), cross-checked with cachegrind instruction/mispredict counts (`vg.sh`), and confirmed by
the iteration counts of the fixed-time benchmark below.

## What I would do next
- The remaining per-move cost is mostly fixed latency (first-touch row misses + 2-4 mispredicts per scan call). The
  structural fix is to evaluate the next move speculatively while the current one finishes (rejections are 98.8% of
  moves), which keeps the decision sequence exact if the RNG draws are pre-assigned per move; large refactor.
- If the judge CPU turns out to have slow gathers (GDS), a gather-free layout (position-indexed V/VT columns,
  updated on the 1.2% accepted moves) becomes attractive; on this CPU it would cost about what it saves.
- A 2x throughput gain is not available from implementation alone: at most ~1.3-1.5x more, worth ~+0.07% of score.

## Files
- Reproduce the deliverable from sol_g4 (byte-identical result, checked):
  `for p in 1 2 4 5 6 9 11 12; do python3 patches/p$p.py IN OUT; done` (each patch asserts every pattern it rewrites).
  Experiments not in the chain: `p3` merged R+L kernel (-3%), `p7` pickCut own RNG + prefetch (0), `p8` tree max (0),
  `p10` branch-free compaction (0).
- `spd2.py` paired throughput at fixed MAXIT; `exact_all.sh` / `equiv.sh` fixed-MAXIT equality and equivalence;
  `bench_ft.py` + `ft_report.py` fixed-time paired score + iteration counts; `vg.sh` cachegrind counts;
  `prof*.py` / `profl.py` perf attribution by section/line; `chkw.sh` MinGW ymm-stack check.
- `runs/`: `ft_s123.tsv`, `ft_s456.tsv` (+ reports), `equivalence.txt`, `validity_sets.txt`, `genovf.py`
  (high-degree precedence test instances).
