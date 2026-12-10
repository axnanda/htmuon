# exact — log (checkpoint at fleet spin-down, 2026-12-10)

Status: stopped by the coordinator's spin-down order during setup. **No solver code written, nothing merge-ready, no campaign run.**

* Done: read BRIEF/PROBLEM/CHARTERS and all of `sol.cpp`; `./mkinst.sh` builds and generates all sets (56/49/16/24) in ~9 s here (4 cores, 15 GB).
* Only measurement: one default-TL baseline run, `inst/f0_n30.txt` → 39.2453473114 points (valid). No set totals measured.
* Design chosen but NOT implemented or tested (for whoever resumes):
  * Layered DP over (prefix set S, last agent), states restricted to window/precedence-feasible sets, on the tangent-linearised
    objective `L = λG − Cost/B − 0.002E`; then DFS enumeration with the DP values as completion bounds, exact `F` at leaves.
  * Exactness argument: with `λ = 1/(Q+G0)`, concavity of ln gives `F(x) − F(x0) ≤ L(x) − L(x0)`, so only orders with `L > L(x0)` need enumerating.
  * Budget: prune prefixes with `C_prefix + minCompletionCost(S) > B` (subset DP); Lagrangian multiplier on cost if that is too weak.
  * Expected reach (estimate only): N ≈ 24 unconstrained; much larger N when windows are narrow or precedence is dense (families 4, 9, 10, 12).
