# sa2 working notes (checkpoint)
Independent replication of a plain O(1)-delta annealer, written from PROBLEM.md + local_scorer.cpp only.
Research solver: fleet/sa2/sa.cpp (env knobs). Results so far (loose proxies, 18 files, seed 1, TL 4.6, paired vs sol_g4):
- random local transpositions + distance swaps, T 30->0.5: -1.89% (se .24), 0/18 wins
- + neighbour-list guided transpositions (create edge x->y, 3 realisations): ~-1.83%
- + cost-weight schedule lambda (cost weight x4..8 early, decays to 1 by 70-95% of run): -1.33..-1.44%
- + heat-bath scan insertion (Gumbel-max over +-100 positions): -1.46% (no gain)
Diagnostics (p01_s1): final states of both solvers are exact local optima for ALL 5.4M transpositions and for
Balas-Simonetti window DP up to k=14; my annealer barely improves with time (47.52@1s, 47.55@4.6s, 47.81@18s; g4 48.06@4.6s).
