# fleet/vlsn — very large-scale neighbourhoods searched exactly (working notes)

Engine family: dynasearch, assignment neighbourhood, cyclic exchange, plus block reordering by Held-Karp DP.
Code: `vlsn_mod.inc` (the engines), `mkeng.py` (builds `vlsn_eng.cpp` = readable sol_final + module + hooks).
Build: `python3 mkeng.py && g++ -O2 -std=c++20 -o veng vlsn_eng.cpp` (bench build: CPU-only clock, wallSlack 100).

Modes (env): `VMODE=0` baseline (identical to sol_final_full), `VMODE=1` annealer for VFRAC of TL then VLSN
(polish), `VMODE=2` VLSN as the only engine from the startup solution, `VMODE=3` hybrid: at every 1/VNB of the
annealer schedule the chain is handed to the VLSN engine for VSL of that slice at the annealer's own temperature T and
cost weight invB (mu, loo lambda included) and budget Bw, then handed back (full rebuild). `VENG=A|B|D`.

## Engines (all on the annealer's linearised objective v(a,b) = S/(Q+G) - 0.002 R, cost weight 1/B; exact re-evaluation
## of every applied move with log(Q+G) - C/B - 0.002 E; never accepts C > budget)

- **A dynasearch.** Moves: segment-forward / segment-backward (block length 1..VL, displacement up to VW) and swaps
  (distance up to VW). Independence = intervals separated by >= 1 untouched position (then gain, risk and cost
  changes are exactly additive: an interval move only changes pairwise orders inside the interval). One max-DP per
  sweep at T = 0; at T > 0 forward filtering / backward sampling = an exact Boltzmann sample over all sets of
  independent moves. Windows and precedence checked incrementally (break rules).
- **B assignment.** k random pairwise non-adjacent, pairwise incomparable (antichain) agents; reinsertion into the
  vacated slots by one Hungarian solve (O(k^3)). Gain/risk exact (neighbours fixed), windows and precedence exact
  (bounds from fixed Hasse neighbours), cost linearised at the current order (c(a,x) = pin_a PO[x] + O_a (PPtot -
  PP[x+1]) - [x != x_a] O_a pin_a). Perturb-and-MAP (Gumbel x T) at temperature. Every cycle of the assignment is
  applied and verified exactly on its own and kept only if it improves (T = 0) or passes Metropolis on the exact
  delta (T > 0).
- **D block reordering (Held-Karp).** A random region of VSB positions cut at VKB-1 random points into VKB blocks;
  the best (T = 0) or a Boltzmann-sampled (T > 0, forward log-sum-exp, backward sampling) order of the blocks over
  all VKB! orders, by DP over subsets: cost exact (block j after set S costs P_j * O(S)), windows exact (start
  position = l + len(S)), precedence exact (block j needs its predecessor blocks in S), junctions exact.
- **C cyclic exchange (ejection chains on the improvement graph).** Not built: B already searches the optimal set of
  disjoint cycles over a random antichain of up to N/3 agents exactly, and B finds zero improving cycles at the
  annealer's optima (below), so C (a heuristic search over the same cycles with the same non-adjacency/antichain
  restrictions) cannot find more there.
- **I / J iterated (ILS).** `VENG=I`: kick = one FFBS sample of A at T (schedule VT0 -> VT1), descent = A max-DP until
  no improving set remains; `VENG=J`: same kick, descent = 30 block DPs at T = 0; accept if not worse.

Census / polish knobs: `VMODE=1 VFRAC=1.0 VEXTRA=1.0 VGREEDY=1` = full annealer run, then 1 s of exact descent.
Hybrid knobs: `VMODE=3 VNB=50 VSL=0.1 VTM=1.0 VEND=0.97` (slices per run, share of each slice, temperature multiplier,
last schedule fraction with slices). Results: RESULT.md.
