# fleet/spk: half K (scan kernels), throughput round 4

Worker `spk`, branch `claude/fleet-spk`. Base: `sol_final_r3_readable.cpp` (minified twin `sol_final_r3.cpp`).

## Result

The patch is tier 1: output is byte-identical to the base.

- **1.054x** whole-run CPU at fixed MAXIT (geomean over all 68 stand-ins).
- **1.070x** loop-only iterations per second.
- By family: windowed families 1.10–1.13x, beam families p12/p21/p25 1.07–1.12x inside the annealer, loose/sparse families 1.00–1.04x.
- Time-based check at TL=4.75 against r3, 2 seeds × 68 stand-ins: **+0.020 ± 0.015 %** (1.3 se). The expected value is +0.22 % × log2(1.054) ≈ +0.017 %, so the run agrees with expectation but cannot resolve a gain this small.
- 0 invalid outputs. Max user CPU 4.75 s, max RSS 89.4 MB.

| file | bytes | md5 |
|---|---|---|
| `sol_spk_readable.cpp` = `python3 mkspk.py sol_final_r3_readable.cpp OUT` (default steps `ins,lay,dns`) | 77,135 | 93429c9cb10aa58843862271f88641a2 |
| `sol_spk.cpp` = `python3 tools/minify.py sol_spk_readable.cpp sol_spk.cpp` (minifier VERIFY PASSED: g++ and MinGW executables byte-identical) | **44,290** | ed9efe3bde6ad58f77c881b134d7b2e4 |

`mkspk.py SRC OUT [steps]` applies named steps. The steps are independent text patches on top of `ins`:
- `lay` needs nothing else.
- `dns` needs `ins`.
- `fus` needs `ins` and `dns`.
- `swp` and `smp` need `ins`.

Every step anchors on exact text and aborts if an anchor is missing, so it is merge-friendly. The kernels keep their signatures and the call sites are unchanged; only `fus` (not adopted) touches a call site.

## Identity (tier-1 check)

- `idcheck.sh BIN TAG` runs the binary at MAXIT=300000 SEED=37 and at MAXIT=3000000 SEED=5 on:
  - all 68 stand-ins (17 families × 4);
  - `s1.txt` and `s2.txt`;
  - the 60 small/tight/pinned instances of the ref harness's `small` mode (N = 8…500: `s0–s6`, `t7–t9`, `c10–c12`).
- **260/260 outputs byte-identical** to the base, for every adopted step and for every variant listed below except where marked.
- MinGW-w64 g++ 13 with the exact Codeforces command line (`-Wall -Wextra -Wconversion -static -DONLINE_JUDGE -Wl,--stack=268435456 -O2 -std=c++20`): 0 errors and the same 37 warnings as the base.
- Under wine64, base.exe and spk.exe give 32/32 identical outputs (16 instances × 2 settings). With CR stripped, these are also identical to the Linux outputs.
- Samples in time mode: 14.0714859355 + 0.1836316438 = 14.2551175793.
- The base itself is deterministic under MAXIT (two base runs gave 260/260 identical).

## Profile of the base (N ≈ 450–500, MAXIT=3M SEED=5)

No PMU in these VMs (`perf_event_open` returns ENOENT), so the profile combines two sources:
- rdtsc counters (`mkprof.py`), with about 25 cycles of overhead per timed call;
- callgrind instruction counts on a noinline build.

Share of SA-loop cycles (rdtsc):

| | p03 windowed | p06 symmetric | p10 sparse | p12 tight | p13 copula | p18 Q25 |
|---|---|---|---|---|---|---|
| insertion scans filtInsR/L | 21 % | 27 % | 32 % | 22 % | 26 % | 24 % |
| swap scans scanSwR/L | 16 % | 11 % | 6 % | 5 % | 10 % | 7 % |
| heat-bath sampling | 8 % | 4 % | 3 % | 9 % | 4 % | 10 % |
| precBounds (half P) | 6 % | 8 % | 9 % | 9 % | 8 % | 8 % |
| periodic block, iters&255 (half P) | 10 % | 9 % | 9 % | 10 % | 10 % | 9 % |

Measured facts that shaped the work:

- **Gather cost.** A gather costs about 2.6 cycles per 8 lanes on this CPU, regardless of index pattern (microbenchmark). The 2 gathers per insertion vector are therefore only about a quarter of `filtIns` time. Per-call overhead dominates: a set-up chain (margin M, conversions, broadcasts), loop-exit mispredicts and candidate-branch mispredicts, about 70–90 cycles per call.
- **Scan length.** Insertion scans cover 1.9 vectors per side on windowed families and 4.4–4.8 on loose ones, where the range ends at the nearest precedence successor.
- **Candidate density.**

  | families | insertion: share of vectors with a candidate | insertion: candidates per vector | swap: share of vectors with a candidate |
  |---|---|---|---|
  | loose, sparse, symmetric, copula | 9–16 % | 0.15–0.30 | 1–2 % |
  | middle: p04, p09, p17, p22 | 32–38 % | 0.8–1.0 | — |
  | windowed, Q25, tight | 50–60 % | 1.4–1.7 | 20–33 % |

- **The float gate is conservative.** Its float-pass count equals the exact-pass count to 3 digits.
- **IPC is about 3.6** (callgrind instructions vs CPU time), so instruction count in the hot loops matters.
- **Inlining.** The kernels are inlined into the 1,300-line `main`. Before `lay`, the base pointers of `pl, eV, sl, POf, PPf` were spilled and reloaded inside every vector iteration.

## Adopted steps

1. **`ins`: insertion kernels (hybrid).**
   - The float gate is kept as the cheap filter.
   - The old code re-tested each float survivor in scalar double inside a ctz loop, with two data-dependent branches per candidate. Now, when a vector has survivors, all 8 lanes are re-tested at once in AVX double.
   - The re-test uses the same IEEE operations in the same order: `tt = PO*aP - PP*bO`, `dd = (c0+g) - tt`. No FMA is enabled (only `target("avx2")`), so there is no contraction.
   - Passing lanes are appended with branch-free LUT left-packing (`vpermps`/`vpermd`, 1.5 KB of tables) in the original order: ascending for R, descending for L.
   - The range end (qmax/qmin) is folded into the break mask as synthetic break lanes, which removes the per-vector tail-mask arithmetic. The first-break position returned to the skip path is unchanged, because synthetic lanes lie outside the range.
   - **Why it is exact.** The float gate's error bound is more than 16× below its margin M, so every lane that passes the double test also passes the gate. The candidate list, its order and its double values are therefore unchanged.
2. **`lay`: hot per-position arrays in one 64-byte-aligned struct.**
   - `p, sl, sr, pl, eV, POf, PPf, POd, PPd` become members of one struct, so `main` reaches all of them through one base register.
   - About −3 % instructions overall. This also speeds up half-P code that uses these arrays.
   - **Merge note for spp:** keep these arrays in the struct (or keep a single base) if you restructure them.
3. **`dns`: dense-mode kernels.**
   - A second, fully branch-free pair of insertion kernels with no float gate: every lane is tested in double, then left-packed.
   - Selected per run by a static gate, `fullW*20 < 13*n`, i.e. fewer than 65 % of agents have a full window. This picks windowed, Q25 and tight families (0.8–1.7 candidates per vector). Loose families have ≥ 78 % full windows.
   - Both pairs produce identical candidate lists, so the gate only affects speed.
   - Adds about 0.5–3 % on the dense families.

Per-family table: interleaved A/B, 5 reps per arm, median of adjacent pairs. Loop-only rates are computed from the 3M and 300k runs as 2.7M / (T3M − T300k).

| family | base it/s (whole run, 3M) | spk it/s | speed-up whole (median pair) | base it/s (loop only) | spk it/s (loop only) | speed-up loop only |
|---|---|---|---|---|---|---|
| p02 | 3.84M | 3.95M | 1.030 | 4.19M | 4.31M | 1.029 |
| p03 | 3.36M | 3.72M | 1.106 | 3.79M | 4.24M | 1.118 |
| p04 | 3.97M | 4.29M | 1.071 | 4.35M | 4.70M | 1.081 |
| p05 | 5.01M | 5.58M | 1.115 | 5.55M | 6.26M | 1.129 |
| p06 | 3.64M | 3.73M | 1.024 | 4.05M | 4.14M | 1.022 |
| p09 | 4.65M | 5.18M | 1.104 | 5.08M | 5.69M | 1.121 |
| p10 | 3.97M | 4.07M | 1.022 | 4.44M | 4.58M | 1.032 |
| p12 | 2.93M | 3.03M | 1.037 | 5.68M | 6.06M | 1.067 |
| p13 | 3.41M | 3.53M | 1.036 | 3.68M | 3.82M | 1.037 |
| p14 | 4.04M | 4.18M | 1.034 | 4.40M | 4.56M | 1.035 |
| p15 | 3.32M | 3.41M | 1.024 | 3.66M | 3.76M | 1.026 |
| p17 | 3.64M | 3.88M | 1.060 | 4.08M | 4.32M | 1.059 |
| p18 | 4.69M | 5.18M | 1.114 | 5.37M | 5.98M | 1.113 |
| p21 | 1.87M | 1.92M | 1.029 | 6.06M | 6.71M | 1.107 |
| p22 | 4.25M | 4.68M | 1.096 | 4.68M | 5.15M | 1.100 |
| p23 | 3.98M | 3.98M | 1.012 | 4.46M | 4.44M | 0.996 |
| p25 | 1.62M | 1.65M | 1.016 | 5.71M | 6.42M | 1.124 |
| **all 68** | | | **1.054** | | | **1.070** |

- **Whole-run rates on p12/p21/p25** include the end beam. Under MAXIT it runs at fixed K=9000; in time mode it takes 45–60 % of TL.
- **Noise.** Run-to-run noise on these VMs is ±1–2 % per run, coming from the host (nothing else runs in the VM). Every comparison is interleaved A/B on the same core, reporting the median of adjacent-pair ratios. Single-instance differences under 1 % are not resolvable.

Raw data is in `data/`:
- `ab_base_spk_3M.txt`, `ab_base_spk_300k.txt`;
- `timebased_TL475_2seeds.txt` (harness report; the r3 baseline is built with `wallSlack=100` as the harness does, and the core rotation fixed to `(i + k + k//68) % 4`);
- `timebased_results.tsv`;
- `itps_table.md`.

## Nulls and negatives (all exact, 260/260 identical, measured)

- **Pure-double kernels everywhere** (no float gate). +12–25 % CPU on loose families (+33 instructions per vector; there are few candidates per vector) and −5…−8 % on windowed ones. This led to the hybrid design plus `dns`.
- **Swap scans, `swp` step** (same hybrid conversion plus tail folding). −1.3 % instructions, 0 % time. The swap loop is bound by gathers (4 per vector, 10.8 cycles).
- **Dense swap scans** on `kDense` families: +3.0 % geomean (+5–7 % on p04/p09/p17/p22). Rejected.
- **Exact row-max bound to skip gathers.** g is bounded by `rowmax + colmax − eV`, which is exact by monotone float rounding (0 violations in the probe). It skips only 8–27 % of insertion vectors and 2–28 % of swap vectors. Not built.
- **`smp`: vectorized heat-bath sampling for nc < 8.** Max, weights and sum computed in AVX. Exact, because every weight is a multiple of 2^-46 and below 1, so any sum of at most 63 weights is exact in double. Measured +0.3 % (noise). Not adopted.
- **Exact vectorized MG selection.** Analysed but not built. While the running value `u` stays ≥ 0, each subtraction `u -= w` is exact, so the first index with exact prefix sum `P_c > u0` is the sequential answer for nc ≤ 63. Estimated gain < 0.5 %.
- **Per-call adaptive dense/hybrid selector** (global counters): −1 % on dense families, +1–3 % on loose ones. Replaced by the static gate.
- **Dense flag inside the hybrid** (`if(mk|kD)`: float gate kept, always re-test): +1.4 % on dense families.
- **`fus`: fused R+L segment scan in one loop**, with L candidates in a side buffer so the order is exact. +5.5 % (lockstep loop), +6.2 % (joint loop then single-side tail), +4.8 % (noinline fused kernel). Closed.
- **noinline swap kernels** +1.8 %; **noinline insertion kernels** +1.4 %.
- **Extending the struct layout** to cq/cF (+0.1 %) and to P's PO/PP/eS/eR/pos (+0.6 %): neutral.
- **`#pragma GCC optimize("O3")`**: −0.4 % (noise). **`unroll-loops`**: +2 %.

## Found in half P (not patched; for spp and the coordinator)

- **Periodic block** (every 256 iterations): 8.6–10 % of loop cycles at MAXIT=3M. It includes:
  - record harvest `hI` + `evaluateOrder`, 2,000 calls per run (7–11 % of instructions at 3M; a fixed cost, so a smaller share at 20M iterations);
  - `rebuildV` (N² work, about 20+ calls);
  - a `CLOCK_PROCESS_CPUTIME_ID` call (a real syscall) every 256 iterations, even under MAXIT.
- **`pickCut`**: 8–10 % of instructions on loose/sparse families (24 tries at 81 %).
- **`precBounds`**: 6–9 %. **Swap precedence post-filter**: 1–4 %.
- **Beam reserve on p12/p25.** `tBm = 0.6·TL` (0.45 on b8 families), so the annealer gets only 40–55 % of the run there.

## What I would do next

- **Prefetch on small-L2 judges.** On a judge with a small L2 (≤ 1.25 MB per core), V/VT (2 MB) row reads miss to L3. Prefetching the scanned row segments as soon as the move's rows are known (before `precBounds`) could matter there. This cannot be measured here (2 MB L2 per core), so nothing was added.
- **Remaining per-call overhead in K.** This is the set-up chain plus one exit mispredict per call. Every structural attempt at merging calls lost, so further tier-1 gains in K look ≤ 1 % each.
- **Tier 2 is not attractive.** A tier-2 change needs ≥ 1.2–1.3x to be demonstrable at the +0.05 % / 3 se line, and nothing in K offers that.
