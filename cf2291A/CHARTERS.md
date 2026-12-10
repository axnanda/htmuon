# Agent charters (one section per topic). Read `BRIEF.md` first.

Every charter ends the same way: a log in `notes/<topic>.md`, pushed work on `claude/cf2291a-<topic>`, and a final report
to the coordinator with numbers on all five instance sets for anything proposed for merging. Negative results are results:
log them with numbers. Reading the other charters helps you see who needs what from you.

---

## simd — raw throughput

The solver is wall-clock limited; a 60 s run beats the 4.6 s run by 1–2 % at N=500. Make the hot loops ≥ 2× faster at N=500
**without changing search behaviour**, and convert the speed into points.

* Profile first (callgrind works: `valgrind --tool=callgrind`; ≈80 % of instructions are in the heat-bath scan loops).
  Hot spots: the linearised contiguous insertion scan (right/left loops × 2 orientations), the hop-insertion scan, the swap
  heat-bath scan, candidate sampling (exp table), move application (rotate + array refresh), `rebuildV`.
* Ideas: AVX2 gathers for `rowT[p[q]] + row[p[q+1]]`; 16-bit ids / float prefix arrays / structure-of-arrays so gathers hit
  L1; branch-free candidate filtering with compaction; two-pass (max first, then threshold); a *provable* scan cut-off
  (stop in a direction once the cost term alone exceeds the largest possible edge gain plus the sampling cut); fixed-point
  arithmetic; cheaper time checks; avoiding int→double conversions; batching `memmove`s in the apply step.
* Safety: use function-level `__attribute__((target("avx2,fma")))` + a runtime `__builtin_cpu_supports("avx2")` dispatch with
  the existing scalar code as fallback — if the judge CPU lacked AVX2 a global pragma would turn every test into a crash.
  Must compile with MinGW-w64 GCC 13 (`immintrin.h` only).
* Proof of equivalence: with `MAXIT` fixed and the same seed, the fast path must give the same (or statistically
  indistinguishable) quality per iteration; then show moves/s and the points gain at `TL=4.6` on `big`, and no regression on
  the other sets.
* Talk to `moves` early (agree on data layout so that their new scans are fast too) and to `tune`.

## bsdp — Balas–Simonetti bounded-displacement dynamic program

Implement the Balas–Simonetti DP ("Linear time dynamic-programming algorithms for new classes of restricted TSPs", INFORMS
J. on Computing 2001): with the current order as reference, find the **optimal** order among all orders in which reference
index `i` precedes `j` whenever `i + k ≤ j`. It is a layered DP over positions with (k+1)·2^(k−2) states per layer, i.e.
linear in N for fixed k — an exponential neighbourhood that contains every reordering inside every window of k consecutive
positions simultaneously.

* Our objective fits unusually well: the layer *is* the position (windows are a direct check), the state knows exactly which
  agents are already placed (so `T_k = L0 + ΣO(placed)` and hence the cost term `pin_j·T_k` is exact, and precedence between
  agents inside the window can be checked), the last placed agent gives the gain/risk edge. `ln(Q+G)` must be linearised at
  the current G (matrix `V`), then re-evaluated exactly and iterated. The budget is a side constraint: use a Lagrangian
  weight on cost and/or accept only feasible results.
* Questions to answer with numbers: how much does one BS(k) pass improve a *converged 4.6 s SA solution* for k = 4…10
  (this also measures how locally optimal SA results are)? cost per pass vs. k at N=500? best use: final polish, periodic
  large move inside SA, or ILS (BS-DP + perturbation) replacing part of SA? result at equal total time on all sets.
* Validate the DP on small N against brute force (`exact` builds an exact solver; with k ≥ N your DP must return the optimum
  of the linearised objective).
* Share intermediate findings with `lns` and `bounds`.

## lns — late-phase intensification without DP

* Or-opt with variable depth / ejection chains (Lin–Kernighan style for an asymmetric path with a position-dependent cost
  term); ruin-and-recreate (remove m agents from a contiguous window or from a band, reinsert greedily / by regret using the
  O(1)-per-gap evaluation, accept by SA criterion); exact re-optimisation of ≤ 10–12 agents in a window by bitmask DP
  (windows, precedence, cost exact); ILS (perturb + descend) vs SA at equal time; "focus": spend moves where the solution is
  bad (edges far below the best alternative of their endpoints).
* Evaluate each idea first in isolation (improvement over a converged SA solution per second), then inside the full solver
  at 4.6 s on all sets. Share with `bsdp` (overlapping goal, different tool) and `midn`.

## anneal — annealing dynamics at a fixed move set

* Temperature schedule: geometric (current) vs adaptive (target acceptance, constant thermodynamic speed, energy-variance),
  phase-dependent move mix, reheating, restarts vs single run as a function of N, a final T→0 deterministic sweep to a local
  optimum, returning to the best-so-far when drifting.
* Per-instance calibration of the temperature unit (`base` ignores the cost term and constraints) — find instance features
  under which the current `T0/T1` are clearly wrong.
* Parallel tempering / replica exchange and population annealing in one thread at equal time.
* Better initial orders (constructive heuristics inside the Smith band that respect windows/precedence/budget) combined with
  a lower `T0`. Known fact needing an explanation: `T0×0.3` from the current start loses 0.75 % on *every* size including
  N=30 — find the mechanism (constraints? budget boundary? linearisation?), it matters more than the number.
* Use `MAXIT` (deterministic, machine independent) for quality-vs-iterations curves, confirm with wall-clock runs.

## moves — move-set engineering inside the heat-bath SA

* Heat-bath over the swap of two adjacent blocks with variable lengths; hop logic for segments of length ≥ 2; heat-bath
  3-cycles; non-uniform segment selection (poor or recently changed edges, don't-look bits, priorities); exploiting that
  ≥ 97 % of late heat-bath evaluations end in "stay" (per-position staleness cache invalidated locally); provable scan
  pruning.
* Instrument acceptance and score contribution by move type and annealing phase; remove dead weight (the 18 % Metropolis
  moves cost ≈0.05 % on `big` and exist only for robustness on constrained instances — find a cheaper way to keep that).
* Coordinate with `simd` (data layout), `constraints` (they tell you which moves are missing), `anneal`.

## constraints — constraint-connectivity red team

History: adding swap moves gave +8…+35 % on instances with pinned agents. Under hard windows / precedence the move set may
simply not connect good orders, and nobody knows the hidden constraint structure. Find every such hole before the judge does.

* Adversarial generator families (extend `gen.cpp` with ids 20–39; never change existing ids): pinned mixes; windows of width
  1–3; "role" windows (planners in the first 10 %, judges in the last 10 %); precedence chains, layered DAGs, in/out-trees,
  dense random DAGs up to M=5000, bipartite before/after; combinations with tight budgets. Derive constraints from a hidden
  order so feasibility is guaranteed.
* References: brute force for N ≤ 10 (the `exact` agent is building a real exact solver — use it when available), very long
  multi-seed runs and alternative formulations (e.g. soft-constraint SA with repair) for larger N.
* For every family where baseline@4.6 s is ≥ 0.3 % below the reference: diagnose which rearrangement is unreachable or too
  expensive (moving an agent *with* its successors — "drag" moves; chain shifts; swapping two blocks; rotations among the
  movable agents…), implement the missing move behind a knob, show the gain and no regression on unconstrained sets.
* Re-verify by fuzzing against brute force (N ≤ 9, thousands of cases) that the EDF start is always feasible w.r.t. windows
  and precedence whenever a feasible order exists, and that phase 0 reaches the budget whenever possible. An infeasible
  final order is a zero.

## exact — exact solver and ground-truth campaign

* Exact solver for small N with the exact points formula: branch-and-bound over permutations with window/precedence pruning,
  and/or DP over (subset, last) with Pareto fronts of (G, Cost/B + 0.002·E) — points ∝ (Q+G)·exp(−A), so a partial state is
  dominated iff it has lower G and higher A. Target N ≈ 12–14 by search and as far as the Pareto DP goes (18–22?).
* Campaign: thousands of random small instances over all generator families (plus the new families from `constraints` and
  `families` when they exist): baseline at short `TL` vs the exact optimum. Every miss gets a minimised reproducer and a
  diagnosis (missing move? linearisation? restarts? hard budget?). Report miss rate and mean gap by N and family.
* Publish the tool early in `cf2291A/exact/` with a README and tell `constraints`, `bsdp`, `midn`, `fresh-a`, `fresh-b`.
* Cheap extra: cross-check the solver's own bookkeeping (G, E, Cost) against the official scorer on random instances.

## bounds — upper bounds for mid/large N

How far from optimal are 4.6 s and 60 s solutions, and in which term (gain, risk, cost)?

* Gain/risk part: assignment relaxation and Held–Karp-style Lagrangian (1-arborescence) bounds for the asymmetric path;
  `ln` is concave so tangents give valid upper bounds. Cost part: Smith bound, improved with precedence (Sidney / LP) and
  windows. Then couple them (Lagrangian decomposition; position-indexed assignment LP with subgradient) — the separate
  bounds add up to a valid but loose bound, the interesting question is how much the coupling costs.
* Report, per instance of `main`: bound, baseline@4.6 s, 60 s run, and per-term slack. Also the "price of the band": pure
  gain/risk optimum ignoring cost vs what we achieve.
* If a credible bound shows we are within ≈0.2 % of optimal at N=500, tell the coordinator immediately — then the
  leaderboard is decided elsewhere (mid N consistency, constraint families, time limit).

## families — what do the hidden tests look like?

* Evidence to exploit: the statement wording (controlled families where each of gain / risk / cost matters; the remark that
  the risk factor can be as small as e^−1 at N=500, i.e. R≈1 on most used edges in some family), the two samples (a pinned
  agent; a budget exactly 1 above the minimum cost), limits (N ≤ 500, M ≤ 5000), 25 preliminary tests "preserving scenario
  weights and size distribution", the leaderboard (36.56 points/test at the top, top-20 within 0.3 %, 3022 participants).
* Think like the setter (an LLM-agent-platform team writing a parametrised generator with named scenario families). Write
  down candidate generator designs; for each, generate instances and compute what the baseline scores. Which mixtures give
  ≈36.56 on average *and* such a small spread at the top (a tiny spread suggests most tests are solved identically by all
  good solutions and only a few are hard)? Rank hypotheses, say what observation would discriminate them.
* Sensitivity map: for each candidate family × N, the gap 4.6 s vs 30 s vs 120 s and baseline vs plain insertion SA — where
  are points still recoverable? Send the ranked list to the coordinator, `anneal`, `moves`, `constraints`.
* Extend `gen.cpp` (ids ≥ 40; never change existing ids), add `mkinst2.sh` producing a broad suite (≈150 instances) and
  announce it: other agents should validate on it.
* Tell the coordinator which facts about the hidden tests would be most valuable to probe with deliberately modified
  submissions (the coordinator's local team builds the probe kit).

## midn — the N = 40…250 regime

Run-to-run variance shows non-convergence here (one N=60 instance gives 47.16–47.23 across seeds; N=120–200 vary by ±0.1).
If the hidden tests are mostly mid-sized, the ranking is decided here.

* Best-known solutions by very long multi-seed runs for all instances with 40 ≤ N ≤ 250 (generate ≈40 more across
  families); gap distribution of the baseline at 4.6 s.
* Close the gap: restart policy (currently 8/5/3/2 runs for N ≤ 40/70/110/160) vs one long run, time allocation, a final
  exhaustive exact local search over all move types, exact window re-optimisation, tempering, backbone restarts (keep edges
  common to elite solutions, re-optimise the rest), path relinking.
* Deliver gap-vs-N curves before/after and a patch with no regression for N ≥ 300.

## tune — rigorous hyper-parameter optimisation

* Knobs: move mix (`PHB PHS PCY PSW PRV PNB PLONG DS KN LENMAX SKIPRATE`), temperatures (`T0M T1M`, possibly as functions of
  measurable instance features: constraint density, budget tightness, gain/risk/cost scales), `REBTH`, `FASTN`, restarts as
  a function of N, `TL` (quantify 4.6 → 4.75; the safety margin itself is the coordinator's decision).
* Method: racing (successive halving / F-race) with enough seeds for significance, all five sets (plus the broad suite from
  `families` when it exists). Guard against over-fitting to synthetic families: prefer settings that are non-worse on every
  family; feature-conditional rules only with a large, mechanistically explained effect.
* Deliver recommended defaults with effect sizes and confidence intervals. Your harness is the fleet's regression test:
  offer to evaluate other agents' branches, and re-run when the coordinator announces a new baseline.

## fresh-a — independent clean-room solver, free choice of method

The fleet is otherwise polishing one design; you provide an independent one. Read `PROBLEM.md` and `BRIEF.md` §1, §2, §5
only. **Do not read `sol.cpp` or BRIEF §3–§4 until your own solver works.** Design from first principles the best algorithm
you can for this objective (asymmetric path TSP + rank-2 linear ordering + windows + precedence + budget + log coupling),
implement `cf2291A/fresh-a/sol.cpp` under the same hard requirements, benchmark with `benchp.sh` against `./sol` on all sets.
Afterwards read the baseline and write the comparison: which of your ideas beat it where, and what should be ported.

## fresh-b — independent clean-room solver, anything except single-trajectory simulated annealing

Same rules as `fresh-a`, but the method must differ: population-based, constructive + deterministic local search with large
neighbourhoods, beam search / GRASP in Smith-band order, memetic algorithms with order crossovers, iterated dynamic
programming — your choice, as long as it is not one annealing trajectory. `cf2291A/fresh-b/sol.cpp`.
