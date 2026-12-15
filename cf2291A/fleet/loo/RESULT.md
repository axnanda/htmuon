# fleet/loo: loose family (tests 1 2 6 10 11 14 15 19 23 24)

## Bottom line
- **Every requested candidate is negative.** ILS (Or-opt with neighbour lists, don't-look bits and segment double-bridge
  kicks) loses to the annealer at equal time, and so does every hybrid split. LK/KL-style ejection chains and rank-band
  window decomposition also fail. Numbers are below.
- **What works instead is a schedule on the cost weight (`sol_loo.cpp`).** During annealing the cost term Cost/B gets a
  weight λ = 1.5 up to 40% of the schedule, which then decays exponentially to 1 at 80%. It is gated to the loose family
  at n ≥ 350 and switches itself off whenever the budget multiplier μ is active.
  **Fresh seeds 301-303, gated proxy files: +0.163% ± 0.046 (3.5 se), 41/63 wins.** Every gated test type is positive:
  p02 +0.10, p06 +0.28, p10 +0.33, p13 +0.02, p14 +0.14, p15 +0.11, p23 +0.16.
  Earlier confirmation on seeds 201-204, with the gate still at n ≥ 200: +0.104 ± 0.034 over all 30 loose files
  (120 pairs, 72 wins). In that run the N ≥ 383 files gained about +0.20% and N = 254-319 about 0.
- **The gain is small.** In judge terms it is about +0.4 points: 6-7 tests × ~41 points × ~0.16%. That is far from the
  +1% we need.

## Mechanism (measured, not assumed)
- The 60 s solutions beat 4.6 s ones by having **lower cost at equal or better edge quality**. Examples:
  - p02: edge part equal, cost excess over Smith 0.0301 vs 0.0332.
  - p15: |pos − Smith rank| 35.3 vs 37.3.
  - p06: cost excess 0.0924 vs 0.0977 and edges +0.007.
- The cost force is weak: about 5e-6 per position per agent, while one edge choice is worth about 5e-4. During the
  formative phase (T ≈ 0.15·base) each agent can drift ±20 positions for free. When the edges freeze, that positional
  disorder freezes with them. No later single move can remove it, because 4.6 s outputs are local optima for every move
  type tested.
- With λ > 1, the final solutions have −0.0076·B lower cost and −0.0060 lower edge part (63 pairs), a net gain.
  Stronger λ (2.5) or a later decay are not better: head-to-head, λ=2 with plateau 0.55 and end 0.85 vs the chosen
  setting is −0.074 ± 0.049.

## sol_loo.cpp (59,831 bytes) = sol_g4 + 9 lines
- Gate `looseF` requires all of:
  - n ≥ 350;
  - ≥ 60% of agents with window [1, n] (raw input windows);
  - M ≤ 2n;
  - unconstrained Smith cost ≤ 0.75·B;
  - S/R correlation ≤ 0.15. This uses a deterministic sample of 8n pairs and no RNG. It excludes hidden test 13, whose
    judge data show corr ≈ +0.3 and a time-independent score.
- Which proxies are gated in: p02 p06 p10 p13 p14 p15 p23. Every other proxy, and all of inst/, insts/, inst2/ and
  inst3/, is byte-identical to sol_g4 at fixed MAXIT. That includes p01, p11 and p19 (N ≤ 319), where λ measured ≈ 0,
  and p24 (N = 127).
- Change in the annealer: `invB = invB0*mu*(lamL>0 && mu<=1 && el<lamE ? exp(el<lamP ? lamL : lamL*(lamE-el)/(lamE-lamP)) : 1)`.
  Feasibility logic is untouched: budget checks use integer `B`/`Bw`, and the wall slack is scaled consistently.
  Env overrides for experiments: `LAMG` (force the gate), `LAM0`, `LAMP`, `LAME`.
- Gates passed:
  - `g++ -O2 -std=c++20` and `x86_64-w64-mingw32-g++ -O2 -std=c++20` (13.2) both compile;
  - samples 14.0714859355 + 0.1836316438 = 14.2551175793;
  - CPU 4.60-4.61 s (user+sys) on p10_s1, p15_s2, p06_s3;
  - zero invalid outputs in about 1,500 benchmark runs;
  - tight/pinned/small sets are gated off, so they are identical to g4.
  - `stress.sh 300 14 0.03` and `stress.sh 80 130 0.15`: 0 bad. `mkdir stress` first: the directory is git-ignored, and
    without it every case reports "bad".
  - With the gate forced on (`LAMG=1`), budget-bound proxies p05, p09, p12, p22 and p25 all give valid outputs.

## Negative results (all % in log score vs sol_g4 at 4.6 s unless stated)
| idea | how | result |
|---|---|---|
| hybrid SA 70% + ILS 30% | `fleet/loo/sol_loo_exp.cpp` ILSF=0.3 ILST=0.05 | **-0.164 ± 0.047** (60 vs 120 runs); ILS adds +0.02 ± 0.06 over g4 compressed to 3.22 s (-0.157 ± 0.048) |
| ILS dominant (SA 10%, ILS 90%) | ILSF=0.9 | **-1.91 ± 0.30**, 0/30 wins |
| ILS polish 10% | ILSF=0.1 | -0.093 ± 0.045 |
| ILS from fixed 70% starts (6 files, 1.4 s) | K=10, L=3, kicks 1..10/1..30, ILST 0..0.15 | +0.08..+0.15% over the start, mostly p06/p10/p23, 0.00 on p14/p15. That is less than the SA's last 30% (+0.16). About 22 µs per kick vs 0.42 µs per SA iteration; ~10 strict improvements per 60k kicks |
| KL/LK variable-depth ejection chains (depth 6, tabu, exact cost) | ILSV=6 | **0 improving chains** in 65k (p15) and 50k (p10) from 70% starts. Also 0 in 64k from a 0.4 s start, where plain ILS finds +0.23%. Each repair step digs deeper |
| rank-band / window decomposition | `tools/win.py`: re-anneal windows as sub-instances with exact boundary edges, cost offset and windows | 50-wide windows: the 4.6 s solution is already optimal (1 s of SA per window finds nothing). 100-wide: +0.05% once with 2 s per window, otherwise worse. The deficit is global |
| neighbour-list or-3opt heat-bath move | NL3=50 (5% of iterations), K=8, 2K² candidates | +0.04 ± 0.06; costs 1.6 µs per move (4× a heat-bath insertion) |
| chain re-sorting (cut k weakest edges, Smith-sort chains) | tools/chains.py | k=10: -0.3%, k=80: -9% |
| long-segment share / length | PLQ=256, LENMAX=60, both | -0.09, -0.13, -0.15 |
| no reversal / hop moves / pickCut | REVMAX=1, SKIPRATE=0/8, TRY=0/18, TFREQ=100 | +0.07 ± 0.07, -0.04, -0.12, -0.25, -0.26, -0.13 (TRY 18 + TFREQ 100: -0.56) |
| cost weight < 1 early | LAM0=0.5 | -0.41 |
| compiler pragmas (O3, target avx2/fma/bmi2) | identical output | no reliable speedup (VM timing noise ±5-10%) |

## Diagnostics worth keeping
- g4 on p15 (N=479):
  - each agent sits 37 positions from its Smith rank on average;
  - consecutive agents are 52 Smith ranks apart;
  - the chosen successor is the 4th best by edge value (median), 3rd on sparse p10/p23;
  - cost excess over Smith is 0.037-0.039.
- 60 s vs 4.6 s solutions share 41-45% of edges, with a mean displacement of 24-31 positions between them.
- Accepted heat-bath insertion distances stay broad until the end: 23% at 20-40 positions, 15% at 40-80, 5% at 80-160.
  So the scan cannot be limited.
- Average scan is 114 candidates per heat-bath move, 29% of them for the reversed orientation.
- Callgrind instruction counts:
  - AVX2 insertion scans ~14%;
  - swap scans ~10%;
  - the scalar hop scan ~17%;
  - pickCut ~7%.
  Every one of these knobs is at its local optimum (see the table above).
- Assignment bound on the edge part: 0.643 with no cost term vs 0.572 in the solution. With the band
  |pos_u − pos_v| ≤ 40 it is 0.583, with 11 cycles. Cycles have zero drift, so this is not usable slack.
- **Benchmark method:** this VM's CPU speed drifts ±5-10% (occasionally 2×), so sequential A-then-B runs are confounded.
  `fleet/loo/pair.sh` runs A and B on the same file at the same time on neighbouring cores. An A/A test gives
  -0.030 ± 0.045, so the design has no core bias. It found +0.18 where the sequential screen had shown +0.05 ± 0.03.

## What I would do next
1. **Instance-adaptive λ.** The gain is largest on sparse and low-S instances (p06 +0.28, p10 +0.33) and ≈ 0 at
   N ≤ 319. Make λ depend on how much positional disorder the instance freezes in. That disorder can be measured from
   the current state during the run: cost excess over the Smith cost, relative to the edge spread.
2. **The same lever on constrained families with N ≥ 350 and non-binding budgets.** A 2-file check showed p03 +0.21 and
   p04 +0.29, but p25 -0.38 and p09 -0.12, so it needs its own gate study. The μ ≤ 1 condition already protects
   budget-bound phases.
3. Moves that reduce disorder without breaking good edges, i.e. moving whole chains of persistent edges. The g4
   persistence memory could tell chain boundaries.
4. Do not spend more time on ILS, LK/ejection chains, window decomposition, or move-mix knobs for this family.

## Files
- `sol_loo.cpp`: final solver.
- `fleet/loo/sol_loo_exp.cpp`: all experiment code, default-off: ILS (`ILSF`, `ILSK`, `ILSL`, `ILSKL`, `ILST`), VDS
  (`ILSV`), NL3 move (`NL3`, `L3MAX`), `START=file`, `TRACE`, and the λ knobs.
- `fleet/loo/bench.sh`, `cmp.py`, `cmpm.py`: sequential benchmarks.
- `fleet/loo/pair.sh`: concurrent paired benchmarks.
- `fleet/loo/tools/`:
  - `inst.py`: instance loader and scorer;
  - `disp.py`, `cmp2.py`, `sparse.py`, `mech.py`: solution diagnostics;
  - `apb.py`, `apband.py`: assignment bounds;
  - `chains.py`: chain re-sort test;
  - `win.py`: window re-annealing;
  - `ilst.sh`: ILS from fixed starts.
- Raw run directories (`fleet/loo/r/`) are not committed.
