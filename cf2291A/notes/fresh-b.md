# fresh-b — independent non-annealing solver (log)

**Status at fleet spin-down (2026-12-10): stopped during design. No solver written, nothing merge-ready.** `cf2291A/fresh-b/sol.cpp` does not exist.

- Done: read PROBLEM.md, BRIEF §1/§2/§5, own charter, gen.cpp, local_scorer.cpp (not sol.cpp, not BRIEF §3–§4, no peer notes). Built with `./mkinst.sh`.
- Baseline `./sol` reproduced on this 4-core container (`./benchp.sh ./sol DIR SET`, P=4, default TL, one seed): main 1954.464 · big 965.665 · small 1662.084 · tight 348.561 · pinned 742.545, no invalid outputs.
- Baseline at N=500 (scorer output): G/(N−1) = 95.7–96.1 (fam 1), 87.6–89.0 (fam 0), 78.4 (fam 4); Cost/B 0.57–0.96; E/(N−1) 0.016–0.30.
- Design notes only — none of this is implemented or measured:
  1. Cost = const + Σ_{a before b} O_a·pin_b, so swapping adjacent blocks A,B costs O(B)·pin(A) − O(A)·pin(B) (O(1) with prefix sums), and a rearrangement inside a position range only changes in-range pairs.
  2. ln(1+x) ≤ x, so the linearised gain delta is an upper bound on the true delta (usable as a descent filter).
  3. Candidate engine: optimal re-interleaving DP of two order-preserving subsequences (O(|A|·|B|); windows via position i+j, precedence via a per-item "needed index", cost via prefix sums). Only useful with a sparse or block-shaped A: with a dense random split an item cannot pass its same-set neighbours.
  4. EDF with precedence-propagated deadlines for a window+precedence-feasible start.
