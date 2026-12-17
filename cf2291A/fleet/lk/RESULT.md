# fleet/lk: Lin-Kernighan / ejection-chain deep moves (engine tournament, 17 Dec)

## Bottom line

- **Clean negative for this family.** Deep moves cannot close the gap. The 4.75 s orders and the 5 min orders are
  both local optima for every deep neighbourhood I could enumerate. The two differ globally (one region covering the
  whole order, at least 51-103 segment moves apart, every relink path 2.5-11% below the start). The long run's
  advantage is a different basin, not compound moves that the short run misses.
- Best wrapper: the LK chain as a move type inside the annealer (`sol_lk_final.cpp`, 58,578 bytes). It is
  **exactly neutral**: official full run (204 jobs) -0.005 ± 0.017%, 2+2 arms -0.003 ± 0.012, 0 invalid. The polish
  wrapper loses (-0.040 ± 0.017), and a pure LK-ILS engine loses -2.59 ± 0.55%.
- Partial credit: none resolved. Families 15 and 03 looked positive (about +0.1%) in four single-seed runs. The 3-seed
  official run (204 jobs) puts them at -0.04 and -0.02, so that was noise. The sparse families 10 and 23 lean
  positive (+0.16 ± 0.09 and +0.10 ± 0.09), under 2 se.
- Official full run of the deliverable: **-0.005 ± 0.017% (2+2 arms -0.003 ± 0.012), 106/204 wins, 0 invalid**, max
  4.75 s CPU, 15.8 MB.

Referee = `fleet/ref/ref.py` (claude/fleet-ref 2a85fb6; q4 protocol, TL 4.75, baseline sol_final 9c4418ef). Its 68
instances and baseline are byte-identical (sha1) to the copy I used before the data landed, so the "local q4" rows use
the same protocol and data. Gains are in % of points (100 ln ratio), mean ± se over jobs.

## 1. What the 5 min run finds that the 4.75 s run misses (`difftool.py`, `relink.py`)

A = sol_final TL 4.75 (seed 1); B = sol_final TL 300 (seed 7). Instances are the pv3 stand-ins p03_s1, p06_s1 and p14_s1.

| inst | B-A | common edges | blocks K | LIS | regions | segment moves lb / ub | greedy relink A->B with B-directed block moves |
|---|---|---|---|---|---|---|---|
| p03 (N 500) | +0.864% (S +0.28, risk +0.67, cost -0.09) | 192/499 | 308 | 91 | 1 (475 agents) | 103 / 217 | 264 moves; one compound move, barrier -11.1% |
| p06 (N 500) | +0.564% (S +0.19, risk +0.37, cost 0.00) | 246/499 | 254 | 66 | 1 (498 agents) | 85 / 188 | 213 moves, barrier -5.7%; the last move (a 22-agent block) gives +0.29%, but only once everything else is in place |
| p14 (N 383) | +0.299% (S +0.12, risk +0.24, cost -0.06) | 229/382 | 154 | 49 | 1 (368 agents) | 51 / 105 | 117 moves; one compound move, barrier -2.5% |
| p14, two 4.75 s seeds | 0.065% | 188/382 | 195 | 53 | 1 (382 agents) | 65 / 142 | 156 moves, barrier -4.0% |

- Blocks are maximal runs of edges that A and B share; B is a permutation of A's blocks.
- A region is a minimal position interval that holds the same blocks in both orders. Inside a region the cost delta is
  local, because the prefix sums at both ends are equal.
- lb = ceil(breakpoints/3) moves; ub = K - LIS single-block insertions.
- relink.py applies, at each step, the best-scoring move that inserts a block next to its B-neighbour. A compound move
  is the stretch between two successive record states.
- Reading: there is no decomposition into small independent compound moves. The difference is one global
  rearrangement. Most of the gain is in the edge terms (risk first, then S), with cost flat.

## 2. Are the orders local optima for deep moves? (`lkprobe.cpp`)

| order | single segment moves (len ≤ 200, every destination = orientation-preserving 3-opt) | linked depth 2, exhaustive (len ≤ 3, any destination; the 2nd move ejects a segment at an endpoint of an edge the 1st created) | beam depth 3-6 (width 64-128, tabu, floor -3 base) |
|---|---|---|---|
| p14_s1 4.75 s | 0 improving of 21.8M | 4 improving pairs, best +0.0204% (exact check agrees) | nothing above +0.0204% |
| p06_s1 4.75 s | 0 of 40.1M | 0 of 42.2M | 0 |
| p03_s1 4.75 s | 0 of 40.1M | 0 of 16.2M | 0 |
| p03/p06/p14 300 s | not run | 0 / 0 / 0 (12.6M / 33.7M / 19.0M) | 0 (depth 4) |
| p06_s1 4.75 s, segments len ≤ 8 at depth 2 | 0 of 2.0M | 0 of 31.0M | 0 (depth 3) |
| referee base outputs (4.75 s, official runs): p10_s1 / p25_s1 / p05_s2 | 0 / 0 / 0 | 0 / 2 (+0.004%) / 0 | 0 / 0 / 0 (depth 5) |
| referee base outputs: p13_s2 / p18_s3 / p23_s4 | 0 / 0 / 0 | 2 (+0.0001%) / 0 / 0 | 2 (+0.0001%) / 0 / **4 at depth 3, best +0.048%** |

These numbers agree with loo's greedy KL chains, which found 0 improving chains from 70% starts.

## 3. The LK engine and its wrappers (`sol_lk.cpp`: all variants behind env switches; `sol_lk_final.cpp`: deliverable)

The LK step (shared by all wrappers):
- **First move:** a segment of length 1-3 with the chosen agent at one end. Destinations come from 8 good-predecessor
  and 8 good-successor candidate lists (S/(Q+G) - 0.002 R, precedence-compatible). Moves are capped at 64 positions.
- **Next move:** eject a segment of length 1-3 that starts or ends at an endpoint of one of the three edges the
  previous move created. Agents that already moved in the chain are tabu.
- **Gain:**
  - edges are linearised at the current Q+G;
  - the cost delta is exact and O(1) from the prefix sums of O and p_in;
  - windows, precedence and the hard budget are checked at every step;
  - the partial-gain floor is -tau (tau = 2 base).
- **Search shape:** breadth (4,2,1,1,1), depth 5. The best prefix is kept.

The wrappers:
- **A (`LKF=f`):** the annealer runs on (1-f)·TL. Then LK-ILS runs from its best order until TL: a don't-look queue
  for the local search, kicks of 1-2 random segment moves within 30 positions, and a kick is kept only if the order
  improves.
- **B (`LKIN=1`):** a greedy chain (best candidate per step, depth 5) is a move type every 1024 iterations once
  el ≥ 0.5 (`LKEL`, `LKM` and `LKDA` change the start, rate and depth). The best prefix is accepted by Metropolis at
  the annealer's temperature. Accepted chains are mostly depth 2-5 (p14: depth 1/2/3/4/5 = 117/1400/328/222/128).
  About 100-130 per run are strictly improving in the el ≥ 0.75 tail; the rest are accepted by Metropolis.

| candidate | run | jobs | cand-base | 2+2 arms | floors b2-b / c2-c | invalid |
|---|---|---|---|---|---|---|
| A, f = 0.10 | local q4 | 68 | -0.051 ± 0.030 | **-0.040 ± 0.017** | +0.003 / +0.026 | 0 |
| B (el ≥ 0.5, 1/1024, depth 5) | local q4 | 68 | +0.035 ± 0.024 | +0.015 ± 0.019 | -0.013 / -0.051 | 0 |
| B | **official** | 68 | +0.008 ± 0.020 | +0.023 ± 0.017 | -0.032 / -0.003 | 0 |
| B at 4x rate (1/256) | local q4 | 68 | +0.012 ± 0.026 | -0.005 ± 0.019 | -0.028 / -0.063 | 0 |
| B from el ≥ 0.15, 1/512, depth 4 | **official** | 68 | +0.030 ± 0.031 | +0.021 ± 0.023 | +0.015 / -0.003 | 0 |
| pure LK-ILS (annealer 1% = quench) | **official quick** | 17 | **-2.59 ± 0.55** | -2.59 ± 0.56 | | 0, 0/17 wins |
| `sol_lk_final.cpp` (= B, constants fixed) | **official full** | 204 | **-0.005 ± 0.017** | **-0.003 ± 0.012** | +0.018 / +0.021 | 0 |
| `sol_lk_final.cpp` | official small (validity) | 60 | -0.002 ± 0.005 | -0.001 ± 0.005 | -0.004 / -0.001 | 0 |

- In wrapper A, the LK phase itself adds +0.004 to +0.031% in 0.47 s on p03/p06/p14. It accepts 0-2 of
  1,000-14,000 kicks (34-420 µs per kick). Giving up 10% of the annealer's time costs more than that.
- Family pattern of B over its four single-seed runs:
  - 15: +0.13 / +0.11 / +0.10 / +0.10;
  - 03: +0.22 / -0.01 / +0.12 / +0.14;
  - 06: -0.09 / -0.32 / +0.08 / +0.17.
- The 3-seed official run does not confirm any of them: 15 -0.04 ± 0.07, 03 -0.02 ± 0.07, 06 -0.04 ± 0.06 (2+2 arms).
  The only rows above 1 se are the sparse families 10 (+0.16 ± 0.09) and 23 (+0.10 ± 0.09), and neither is
  resolved. **No family is a resolved win.**

## 4. Deliverable and gates

`sol_lk_final.cpp` (58,578 bytes) is sol_final (9c4418ef) plus wrapper B with fixed constants. It was produced from the
readable `sol_lk_read.cpp` (64,984 bytes) by `minify.py`, which only adds keyword/intrinsic aliases and joins lines.
- Identity: readable == minified on 8/8 instances at MAXIT=3,000,000.
- Samples: 14.0714859355 + 0.1836316438 = 14.2551175793.
- Compiled with g++ 13.3 at -O2 -std=c++20. No MinGW in this container. The added code uses no platform-specific
  calls; the clock code is the baseline's own.
- The chain move only runs for n ≥ 200 in the fast path. Smaller instances run exactly the baseline code.

- Official full (204 jobs) and small (60 small, tight and pinned files): 0 invalid outputs; max user CPU 4.75 s.

## 5. What I would (not) do next
- Do not spend more time on LK, ejection chains or ILS for this problem. Exhaustive depth 2 finds nothing on 9 of 11
  orders tested (4.75 s and 300 s). The rare finds are worth 0.0001-0.05%, and 3-opt with segments up to 200 finds
  nothing at all.
- The deficit is basin-level: a single global region, 50-100+ segment moves deep, with the long run's gain in risk and
  S. Closing it needs either more sweeps at the formative temperatures (kernel throughput) or a better macro
  structure before freezing, not stronger end-game local search.
- Sparse-S instances (10, 23) are the only place where depth-3 improving chains exist at the end (p23: +0.048%). A
  targeted end-game depth-3 search there is worth at most a few hundredths of a percent.

## Files
- `difftool.py INST A B [maxk]`: shared edges, blocks, independent regions, block-move bounds, and per-region exact BFS of
  the minimum number of segment moves with barrier and feasibility along the shortest paths (regions ≤ maxk blocks).
- `relink.py INST A B [free|feas]`: greedy B-directed relinking, records, compound-move depths, gains and barriers.
- `lkprobe.cpp INST ORDER [Lmax tau depth width]`: exhaustive level 1 and linked level 2, then a tabu beam to depth 6;
  exact re-check of the best chain.
- `sol_lk.cpp`: experiment build (env: `LKF`, `LKIN`, `LKEL`, `LKM`, `LKDA`, `LKD`, `LKB0`, `LKB1`, `LKTAU`, `LKDQ`,
  `LKDK`, `LKDBG`).
- `sol_lk_read.cpp` / `sol_lk_final.cpp` / `minify.py`: the deliverable.
