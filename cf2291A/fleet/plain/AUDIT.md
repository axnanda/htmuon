# fleet/plain — local-optimality audit of sol_merge v3 final orders (all 25 families)

**Verdict: no fixed neighbourhood finds anything worth building.** sol_merge's judge-equivalent final orders are exact
local optima of every neighbourhood in the catalogue below on all 50 orders (25 tests × 2 seeds). The only exception is the
two-step lookahead, which finds one improving move on 4 of 50 orders, worth at most +0.033% (p03_s2). No neighbourhood reaches
the 0.1% bar on any family, so nothing was built into the end phase.

Setup:
- sol_merge v3 (claude/fleet-mid 9cdcb3e) at local TL 8.8 (≈ judge 4.6 s) on proxy v2.1 (bb2's `specs_v21.txt`), seeds 1 and 2.
- `audit/audit.cpp` uses the exact objective ln(Q+G) − C/B − 0.002E with full feasibility (precedence, windows, budget).
  Every candidate whose O(1)/O(L) delta is > 1e-10 is rebuilt and evaluated exactly in long double.
- `SELFTEST=1` checks the fast deltas against exact evaluation: max error 4.4e-15 over 25k random moves.
- Descent is deterministic best-improvement, run per neighbourhood and over the union of 0–5, until no improving move is left.

Neighbourhoods:
- 0: single relocation, all destinations (merge's own move; sanity check).
- 1: Or-opt block relocation, length 2..12, every destination, with and without reversal.
- 2: every 2-opt segment reversal (i, j).
- 3: block-block exchange, lengths 1..4 each, every pair (adjacent or not, so pair↔pair is included).
- 4: 3-opt segment rotation [i,j)[j,k), exhaustive for |j−i|, |k−j| ≤ 40.
- 5: double-bridge, 2M random samples: rotations and non-adjacent exchanges of any length.
- 6: two simultaneous single relocations. The first worsens F by at most δ = 2e-3 (up to 4,000 first moves, best first);
  the second moves any agent that shares a nonzero S edge with the first, to every destination.
  δ = 3e-4 yields only 0–4 first moves; 6e-3 was also tried on p10/p23.

## Result (`audit/summary.txt`, per-order logs in `audit/results/`)
The seven numbers per cell are for neighbourhoods 0 / 1 / 2 / 3 / 4 / 5 / 6. Every mean gain for neighbourhoods 0–5 was 0.0000%.

| family (tests) | orders | not locally optimal, nbh 0–6 | mean gain, nbh 6 | union 0–5 gain |
|---|---|---|---|---|
| loose uniform (01 02 11 14 15 24) | 12 | 0 / 0 / 0 / 0 / 0 / 0 / 1 | 0.0022% | 0 |
| low-S (06 19) | 4 | 0 / 0 / 0 / 0 / 0 / 0 / 0 | 0 | 0 |
| sparse, Q=0 (10 23) | 4 | 0 / 0 / 0 / 0 / 0 / 0 / 1 | 0.0001% | 0 |
| coupled S/R (13) | 2 | all 0 | 0 | 0 |
| cost-tight, half windows (04 17) | 4 | all 0 | 0 | 0 |
| dense, M≈10N (12 25) | 4 | all 0 | 0 | 0 |
| pinned (03 16 07 20) | 8 | 0 / 0 / 0 / 0 / 0 / 0 / 2 | 0.0066% | 0 |
| S band (09 22) | 4 | all 0 | 0 | 0 |
| M≈5N (05 18) | 4 | all 0 | 0 | 0 |
| low R, M≈3N (08 21) | 4 | all 0 | 0 | 0 |

The improvable orders under neighbourhood 6 (one improving pair each):

| order | gain |
|---|---|
| p03_s2 | +0.0334% |
| p14_s1 | +0.0263% |
| p07_s2 | +0.0193% |
| p23_s1 | +0.0002% |

## Reading
- The end-phase quench already leaves exact local optima of large compound neighbourhoods:
  - Or-opt up to 12 with reversal;
  - every 2-opt;
  - pair↔pair exchange;
  - rotations up to 40+40;
  - long-range double-bridges.
- The known 300 s headroom (+0.4–1.7%) therefore lies in basins more than one compound move away. An end-phase polish
  cannot collect it; only better mobility during the anneal can.
- Opt's small-N sparse traps (pair↔pair, far relocation plus a 6-shift) do not appear at N = 500 as missed local moves:
  neighbourhood 3 contains pair↔pair, and neighbourhood 6 (one far relocation plus a second, partner relocation) finds
  nothing on p10, and +0.0002% on p23.
