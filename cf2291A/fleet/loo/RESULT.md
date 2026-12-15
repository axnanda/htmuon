# fleet/loo — loose family (tests 1 2 6 10 11 14 15 19 23 24): ILS / Or-opt / ejection chains / rank bands

Status: **work in progress (checkpoint)**. No winner yet. `sol_loo.cpp` = sol_g4 + default-off experiment knobs;
with defaults it is byte-identical to sol_g4 at fixed MAXIT (checked p15_s1, p10_s2, p03_s1).

## Measurement setup
- Files: loose proxies p01 p02 p06 p10 p11 p14 p15 p19 p23 p24, instance seeds 1-3 (30 files), `SEEDS="1 2 3" proxy/mk.sh`.
- `fleet/loo/bench.sh BIN OUTDIR SEED "ENV"` (3 processes on cores 1-3, 4 cores total), `cmpm.py BASE NEW` compares the
  per-file mean log score over all available seeds (baseline g4: 4 seeds = 120 runs). Paired-by-seed comparison is
  meaningless here because trajectories diverge immediately; the noise is per file.

## Results so far (all % in log score vs sol_g4 at 4.6 s)

| variant | knobs | result |
|---|---|---|
| g4 compressed to 3.22 s (= SA part of the 70/30 hybrid) | TL=3.22 | -0.157 +/- 0.048 (60 pairs) |
| **hybrid SA 70% + ILS 30%** | ILSF=0.3 ILST=0.05 | **-0.164 +/- 0.047** (60 runs vs 120); ILS adds +0.02 +/- 0.06 over g4@3.22 |
| ILS alone from fixed 70% starts (6 files, 1.4 s) | ILST=0..0.15, kick 1..10/30 | +0.08..+0.15% over the start, mostly on p06/p10/p23; 0.00 on p14/p15 |
| variable-depth ejection chains (KL style, depth 6) | ILSV=6 | 0 improving chains out of 65k (p15) / 50k (p10) from 70% starts, and 0/64k even from a 0.4 s start where plain ILS finds +0.23% |
| window re-annealing (rank-band decomposition) | tools/win.py | windows of 50: 4.6 s solution already optimal (1 s SA per window finds nothing); windows of 100: +0.05% once with 2 s per window, otherwise worse |
| cost-weight schedule (cost x2 early, relax to 1 at 0.6) | LAM0=2 LAME=0.6 | +0.037 +/- 0.042 (noise); x4: -0.24; x0.5: -0.41 |
| neighbour-list or-3opt heat-bath move (5% of iterations) | NL3=50 | +0.041 +/- 0.061 (noise); move costs ~1.6 us (3x a heat-bath insertion) |
| no segment reversal in heat-bath insertion | REVMAX=1 | +0.071 +/- 0.070 (noise) |

## Diagnostics
- g4 solution (p15, N=479): agents sit 37 positions from their Smith rank on average; consecutive agents differ by 52
  Smith ranks; chosen successor is the 4th best by edge value (median). Cost excess over Smith 0.037-0.039.
- 60 s vs 4.6 s (p02, p15, p06): 41-45% shared edges, mean displacement 24-31 positions between the two; the 60 s
  solution has equal or better edges AND lower cost (p02: edge sum 0.5752 vs 0.5751, cost excess 0.0301 vs 0.0332).
- Accepted heat-bath insertion distances stay broad to the end (20-40: 23%, 40-80: 15%, 80-160: 5%): limiting the scan
  is not an option. Average scan 114 candidates per heat-bath move, 29% of them for the reversed orientation.
- Re-sorting chains (cut at the k weakest edges, Smith-sort chains): always worse (k=10: -0.3%, k=80: -9%).
- Assignment bound on the edge part (no cost): 0.643 vs 0.572 in the solution; with band |pos_u-pos_v|<=40 (solution
  positions) 0.583 with 11 cycles. The gap is the zero-drift property of cycles, not a usable slack.
