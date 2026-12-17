# fleet/vlsn — result: a clean negative

**Verdict.** Exact very large-scale neighbourhoods do not help this solver.

- At the annealer's end state they contain (almost) no improving move: 2 improvements in about 5.3 million exact
  neighbourhood evaluations over the 17 large families, +0.007% in total.
- As the main engine, inside an annealing-like or iterated scheme, they reach in 4.75 s less than the annealer reaches
  in 0.15 s: -6.1% to -9.1%.
- Given part of the annealer's CPU, at the annealer's own temperature, they are null to negative. On the referee every
  arm is between -0.018% and -0.135%, and none beats the "throw the CPU away" estimate from the annealer's own curve.
- No family shows a consistent gain, so there is no partial credit to claim. No ship candidate.

**Why.** The annealer's 9.5 s order is a rearrangement of 84-300 blocks of its own 4.75 s order (median about 210;
37-82% shared edges; mean position shift 1.5-49). Better basins are hundreds of coordinated block moves away and the
quality differences are spread over the whole sequence. An exactly searchable neighbourhood (≤ 13 blocks, a k-agent
cyclic exchange, or a set of independent local moves) cannot reach them in one step. At temperature these moves are
10-200 times more expensive per accepted move than the AVX2 heat-bath insertion they compete with.

## Measurement

- Referee: `ref.py` (q4 protocol, 4 arms at once, rotated cores, CPU-only clocks, TL 4.75 s, 0 invalid in every run).
- Instances: the 68 official stand-ins. I generated them with pv3 `gen6.py` / `specs_v3.txt`, seeds 1-4, and they are
  md5-identical, all 68, to `origin/claude/fleet-ref:cf2291A/fleet/ref/inst/`. The baseline is identical to
  `ref/base/sol_final.cpp` (sha1 9c4418ef).
- The runs used a local copy of the harness, so nothing else ran on the machine. The first four runs used the first
  commit of `ref.py`, which differs from the current one only in the busy-machine warning and small-mode display.
- The candidate is `vlsn_eng.cpp` (readable sol_final + `vlsn_mod.inc` + hooks, about 90 KB) with `CAND_ENV` switches.
  With `VMODE=0` it is the baseline. Candidate sha1 216dff52 for the first four runs, 18a9362c for the rest. The later
  version only adds the VTM/VEXTRA knobs and does not change the earlier modes.
- Raw tables and per-run TSVs are in `runs/`.

## Engines (`vlsn_mod.inc`)

All engines work on the annealer's linearised objective, v(a,b) = S/(Q+G) - 0.002 R, with cost weight 1/B. Inside the
annealer they use its invB, which includes mu and loo's lambda, and its budget Bw. Every applied move is re-evaluated
exactly with ln(Q+G) - C/B - 0.002 E, and no move is kept with C > budget.

| engine | neighbourhood (searched exactly) | exactness | at temperature |
|---|---|---|---|
| **A dynasearch** | every set of independent segment-forward / segment-backward (block 1..3, displacement ≤ 30) and swap (distance ≤ 30) moves; independent = intervals separated by ≥ 1 untouched position | gain, risk, cost changes exactly additive (an interval move only changes pairwise orders inside it); windows/precedence checked incrementally; one O(N·W·L) max-DP per sweep | forward filtering / backward sampling = exact Boltzmann sample over all sets of independent moves |
| **B assignment** | k ≤ N/3 random pairwise non-adjacent, pairwise incomparable agents; all k! reinsertions into the vacated slots; one Hungarian solve, O(k³) | gain, risk, windows, precedence exact (fixed neighbours, antichain); cost linearised at the current order (c(a,x) = pin_a PO[x] + O_a(PPtot − PP[x+1]) − [x≠x_a] O_a pin_a); each cycle applied and verified exactly on its own | perturb-and-MAP (Gumbel × T) + Metropolis on the exact delta of each cycle |
| **D block reordering** (added) | a random region (span 40..N) cut at K−1 random or weak-edge points into K ≤ 13 blocks; all K! block orders; Held-Karp DP over subsets, O(2^K K²) | everything exact except ln: block j after set S costs P_j·O(S), its start position is l+len(S) (windows), it needs its predecessor blocks in S (precedence), junction values exact | forward log-sum-exp + backward sampling = exact Boltzmann sample over all K! orders |
| **C cyclic exchange** | not built as a separate search | B already finds the optimal set of disjoint exchange cycles over random antichains of up to N/3 agents. Over the census each short cycle is covered hundreds of times, and no improving cycle exists at the annealer's optima. An ejection-chain search over the same improvement graph, under the same non-adjacency/antichain rules, has nothing to find there. | |
| **I / J iterated** | ILS: kick = one FFBS (A) sample at T_kick, then descent to a local optimum by A (max-DP until no move) or D (30 DPs), accept if not worse | | |

Cost per exact neighbourhood evaluation, against one annealer iteration (0.2-0.3 µs; 15-24 M iterations per run):

| engine | per evaluation | per scored candidate |
|---|---|---|
| A, W = 30, L = 3, N = 400-500 | 200-550 µs per sweep (about 25K-55K moves) | 7-11 ns per move |
| B, k = 20 local / 60 / 100 / 166 | 2-5 / 22-28 / ~50 / 140 µs per Hungarian solve | 14-31 ns per (agent, slot) pair |
| D, K = 8 span 40 / K = 10 span 60 / K = 12 span 80 / K = 13 span N | 26-38 / 180-190 / 490-640 / 324-487 µs per DP | 11-120 ns per DP transition |

Accepted moves per CPU-second at the annealer's own temperature (p15 slices): annealer about 42,000; A about 5,800;
B about 190.

## 1. Polish: what is left at the annealer's end state?

Setup: `VMODE=1 VFRAC=1.0 VEXTRA=1.0 VGREEDY=1`. A full 4.75 s annealer run, then 1.0 s of exact VLSN descent at
T = 0 from its best order. Instances: 17 families × s1.

| engine | exact neighbourhood evaluations | improving | total gain over 17 |
|---|---|---|---|
| A dynasearch, W = 30, L ≤ 3 | 109,736 sweeps | **0** | 0 |
| B assignment, k = 166 (= N/3 at N = 500) | 642,335 solves | **0** | 0 |
| B assignment, k = 20 within a 60-position span (dense local) | 4,407,140 solves | **0** | 0 |
| D block DP, K = 12, span 80, random cuts | 49,263 DPs (12! orders each) | 1 (p09) | +0.0015% |
| D block DP, K = 12, span 80, weak-edge cuts | 48,272 | 1 (p03) | +0.0055% |
| D block DP, K = 13, span = N (whole order), weak-edge cuts | 39,568 DPs (13! ≈ 6.2e9 orders each) | **0** | 0 |

Earlier single-instance runs on p02/p03/p15, with the last 20% of TL given to the engine, also found 0 improvements
for A, B with k = 60/166, and D with K = 8/12 and spans 40/80/300. This agrees with the known +0.004% of the
width-12-16 window DP.

## 2. VLSN as the main engine (annealing-like or iterated, from the solver's startup order)

Census on 17 families × s1, TL 4.75, against the annealer's own curve on the same files (single runs, seed 7):

| run | vs annealer at 4.75 s |
|---|---|
| annealer 0.15 s | −2.87% ± 0.63 |
| annealer 0.3 s | −1.76% ± 0.29 |
| annealer 0.6 s | −1.11% ± 0.21 |
| annealer 1.2 s | −0.70% ± 0.11 |
| annealer 2.4 s | −0.22% ± 0.05 |
| annealer 9.5 s | +0.15% ± 0.05 |
| **A** dynasearch FFBS, T = 0.3 → 0.01 base, 4.75 s | **−6.05% ± 1.42** |
| **B** assignment k = 166, perturb-and-MAP, T = 0.3 → 0.01 base, 4.75 s | **−9.12% ± 1.14** |
| **D** block DP K = 10 / span 60, Boltzmann, T = 0.3 → 0.01 base, 4.75 s | **−8.13% ± 1.48** |

- Annealer-equivalent time: on every one of the 17 instances, every VLSN main engine is below the annealer at 0.15 s.
  The VLSN engines are more than 30 times slower to the same quality.
- Referee, quick mode (17 jobs): A as main engine is **−6.26 ± 1.44%**, 0/17 jobs better, −18% on 06, 10 and 23.
- p15 variants (annealer: 43.27 at 0.15 s, 44.09 at 1.2 s, 44.58 at 4.75 s):

| variant | points |
|---|---|
| A greedy (stuck after 21 sweeps) | 39.04 |
| A FFBS | 41.98 |
| A FFBS hot (0.6 → 0.02, W = 15, L = 2) | 41.00 |
| iterated dynasearch (I, kick T 0.3 or 1.0 → 0.1) | 41.72 / 41.74 |
| B k = 60 greedy | 40.92 |
| B k = 166 | 41.35 |
| D greedy | 41.39 |
| D Boltzmann | 41.25 / 41.05 |
| iterated block DP (J) | 40.71 |

## 3. Hybrid: VLSN moves at the annealer's own temperature (the brief's question)

`VMODE=3`: at every 2% of the annealer schedule the current chain (not the best) goes to the VLSN engine for a share
VSL of that slice. The engine runs at the annealer's current T × VTM, with invB and Bw, and the chain is then rebuilt and
handed back. CPU is equal: the VLSN time comes out of the annealer's time.

The annealer's own curve says 10% of CPU is worth about 0.023% and 30% about 0.077%. So "VLSN CPU is as good as
annealer CPU" predicts 0, and "VLSN CPU is worthless" predicts about −0.023 at 10% and −0.077 at 30%.

Referee, 68 jobs each:

| arm | gain% cand − base | both copies | floor base2−base / cand2−cand | wins |
|---|---|---|---|---|
| D block DP K = 10 span 60, VSL 10% | −0.024 ± 0.026 (−0.9 se) | −0.004 ± 0.019 | −0.058 / −0.018 | 32/68 |
| D, VSL 30% | **−0.114 ± 0.029 (−4.0 se)** | **−0.135 ± 0.021** | +0.009 / −0.033 | 21/68 |
| D at 2T (local reheat), 10% | −0.031 ± 0.022 (−1.4 se) | −0.045 ± 0.017 | −0.002 / −0.031 | 34/68 |
| D at 0.5T (local quench), 10% | −0.018 ± 0.029 (−0.6 se) | −0.020 ± 0.019 | +0.000 / −0.004 | 30/68 |
| A dynasearch FFBS W = 30 L = 3, 10% | −0.045 ± 0.027 (−1.7 se) | −0.052 ± 0.021 | +0.014 / +0.001 | 30/68 |
| B assignment perturb-and-MAP k = 100, 10% | −0.032 ± 0.026 (−1.3 se) | −0.032 ± 0.022 | +0.008 / +0.008 | 27/68 |

- Every arm is at or below the worthless-CPU line.
- The 30% arm separates the hypotheses: −0.114 ± 0.029 against −0.077 for discarding the CPU. The exact block
  reorderings slightly disturb the chain (they ignore the annealer's edge bonuses and cut-off), and the annealer then
  pays to re-cool.
- Per family, across the six arms (`runs/`): no family is positive in more than 4 of 6 by the first-arm estimate (02, 17,
  25), and none in more than 3 of 6 by the both-copies estimate. 03, 04 and 14 are negative in all six. There is no
  partial credit to claim.

## 4. The structure that defeats exact neighbourhoods

The annealer at 4.75 s against itself at 9.5 s, same seed, 17 families (`runs/curve_s1.txt`; computed from the output
orders):

| family | N | shared edges | 9.5 s order = blocks of the 4.75 s order | mean position shift |
|---|---|---|---|---|
| 02 | 400 | 53% | 187 | 20.7 |
| 03 | 500 | 45% | 276 | 16.4 |
| 05 | 450 | 67% | 151 | 3.8 |
| 06 | 500 | 41% | 293 | 27.8 |
| 10 | 500 | 52% | 243 | 38.7 |
| 12 | 450 | 82% | 84 | 1.5 |
| 15 | 479 | 37% | 300 | 49.2 |
| 17 | 419 | 38% | 259 | 31.7 |
| 25 | 479 | 69% | 149 | 3.4 |
| (all 17) | | 37-82% | 84-300 | 1.5-49 |

The near-equal optima of this landscape lie hundreds of block moves apart, and the score difference is spread over the
whole order. Exact search over ≤ 13 blocks, k-agent cycles, or independent local moves is complete only in a tiny ball
around the current order. The annealer's end state is already a local optimum of that ball.

## What I would not do next

- Do not use more exact-neighbourhood polish. Every variant here, and the window DP before, finds ≤ 0.006% at the end
  state.
- Do not use VLSN moves at temperature. They lose to the heat-bath per CPU-second by 7 to 200 times in accepted moves,
  and on the referee they are ≤ the worthless-CPU line.
- If an exact method is ever to help, it has to act at the 100-300 block scale. That means recombination of
  independent runs, which the brief lists as exhausted inside the budget.

Files:
- `vlsn_mod.inc`: engines.
- `mkeng.py`: builds `vlsn_eng.cpp`.
- `vlsn_eng.cpp`: the research candidate (about 90 KB). It is not compacted, because there is nothing to ship.
- `runs/`: referee tables, per-run TSVs and census data.
- `NOTES.md`: method notes.
