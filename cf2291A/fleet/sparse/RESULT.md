# sparse — bound, chains and constructive on the sparse-S tests 10 / 23 (proxy v2.1 = v2 instances s1, s2; 2026-12-16)

S has about 80 % zeros, Q = 0, 80 % of agents have full windows, there are about 500 precedence pairs (span 1.0), and n = 500.
Solver: sol_merge v3 (claude/fleet-mid 9cdcb3e). 8.8 s local ≈ judge 4.6 s.

## Bottom line

1. **Rigorous bounds cannot decide "a point or more"; empirically there is ~1 % (≈ 0.7 judge points over 10 + 23).**
   - The max-weight path cover of S (assignment with a dummy start/end node) gives G = 48.3k–49.1k, 96.9–98.5 S per edge.
     It is tight: Karp patching turns it into a Hamiltonian path within 0.02–0.04 %.
   - sol_merge's G is 42.7k–43.8k (85.5–87.8 per edge), **10.8–12 % below**. Long runs move G by at most +1.3 %
     (8.8 s → 1200 s) and mostly lower risk (E 98–105 → 91–100).
   - The separable F bound (tangent on ln, assignment on the objective's edge value v = S/G0 − 0.002R, Smith cost) is
     **16–20 % above** merge: 12–15.5 % from edges, 3.5–4.6 % from cost. The coupled inversion-charged bound (ubx) is
     12–14 % above. Both allow 5–7 points per test because the max-v cover has no low-cost order. They decide nothing.
   - Best-known (sol_merge 60/300/1200 s, re-annealed) is **+0.83 / +1.26 / +1.01 / +0.83 %** above the 8.8 s mean
     (8 seeds) on p10 s1/s2 and p23 s1/s2. That is ≈ 0.39 + 0.33 = **0.72 judge points**, a lower bound on the true headroom.
     Best-of-8 seeds at 8.8 s gives +0.24–0.54 %, and 8.8 s seeds spread by sd 0.17–0.44 %.
2. **Chains: merge's solutions are essentially one nonzero-S path** (1–5 chains, 0–4 zero-S edges), and the chain order
   is already the aggregate-ratio (Smith) order. The order sits a median 27–34 ranks (q90 89–100) from Smith. Its cost
   above Smith (+0.035–0.046 B) comes from inversions 33–128 ranks apart (2.4–2.9 % of B) and > 128 apart
   (0.6–0.8 %); within 8 ranks it is negligible (0.05 %). Cost is the price of reaching high-v edges; chain order has nothing left to give.
3. **The solutions are locally exact.** An exact window DP (every permutation of 12/16 consecutive positions) and exact
   BS(14) find nothing on merge's 8.8 s solutions (one gain of 0.002 % in 8) or on g4's. The 1 % is non-local, between
   basins.
4. **Path-cover constructives lose to the annealer.**
   - **Banded cover:** the assignment cover restricted to edges within W Smith ranks, patched into one path, has high S
     and low R. But its order snakes through Smith rank, so the cost explodes (C/B 0.87–1.17 for W ≥ 60). With narrow W,
     G collapses (25–77 zero-S edges). The best is 29.8 points against merge's 37.3.
   - **Forward-DAG cover:** chains monotone in Smith rank (max-weight bipartite matching on forward edges within W),
     concatenated by ratio, reach ≤ 25.4 points. After repair for windows/precedence they fall to 7–14 points.
   - **As annealer starts at equal time (8.8 s, msx = sol_merge + INIT/ELOFF):** from a hot start they are forgotten
     (−0.19…+0.27 %, mean +0.07 %, noise). From cooler starts (ELOFF 0.3/0.5) they end 0.1–1.4 % below plain merge.
   - Re-annealing the 1200 s order for 8.8 s keeps it and finds nothing better.
5. **Reading.** The sparse tests hold about 1 % that sol_merge reaches only by luck or long runs, consistent with the
   judge's 1.5 % spread over three 4.6 s runs on 10 and 23. The gain is in which basin the single long path settles. It
   is not in local order (exact window DP finds nothing), chain order (already Smith), or a better edge set from a
   cover (covers cannot be ordered cheaply). Moves that relink the path globally while keeping it nonzero-S are what
   could convert the 1 % (thin's block/chain moves; opt's small-instance traps). Restarts or best-of-k within 5 s are
   not: best-of-8 needs 8× the time and gains only +0.24–0.54 %.

## Tables

Bounds and slack per solution: `bound.txt` (`apb.cpp`). Chains, displacement and cost split: `chains.py` → `chains.txt` (merge
8.8 s and 1200 s solutions). Seeded and multi-seed runs: `seedtab.txt`. Local exact DP: `localdp.txt`.

| inst | merge 8.8 s, 8 seeds: mean (sd) | best of 8 | DAG-20 start, ELOFF 0 / 0.3 / 0.5 | DAG-40 start | 1200 s order re-annealed | best-known |
|---|---|---|---|---|---|---|
| p10_s1 | 37.349 (0.17 %) | +0.27 % | +0.27 / −0.28 / −0.70 % | −0.05 / −0.48 / −0.85 % | +0.84 % | 37.663 (+0.84 %) |
| p10_s2 | 36.882 (0.44 %) | +0.54 % | −0.19 / −0.96 / −1.44 % | +0.24 / −0.92 / −0.99 % | +1.26 % | 37.349 (+1.26 %) |
| p23_s1 | 35.985 (0.27 %) | +0.24 % | +0.18 / −0.30 / −0.50 % | +0.08 / −0.38 / −0.38 % | +0.70 % | 36.351 (+1.01 %) |
| p23_s2 | 36.192 (0.25 %) | +0.45 % | +0.16 / −0.12 / −0.54 % | −0.11 / −0.26 / −1.06 % | +0.64 % | 36.493 (+0.83 %) |

sol_merge single runs (s1 / s2): 10: 60 s 37.550 / 37.142, 300 s 37.419 / 37.284, 1200 s **37.663 / 37.349**;
23: 60 s 36.180 / **36.493**, 300 s **36.351** / 36.464, 1200 s 36.237 / 36.424. Long runs are not monotone in time.

## Files

`apb.cpp` (assignment path-cover bound, Karp patching, separable F bound; `BAND=W BACK=W' OUT=` banded constructive) ·
`dagc.cpp` (forward-DAG chain cover, chains by ratio) · `chains.py` · `wdp.cpp` (exact window DP polish) · `msx.cpp`
(sol_merge v3 + `INIT=` seed + `ELOFF=` schedule offset) · `run.sh` (seeded/multi-seed experiment) · outputs `*.txt`.
Uses `../basin/inst.py`, `../basin/seed.py` (repair) and `../bb2/bs` (BS DP). Run outputs are in `run/` (not committed).

Best-known orders (sol_merge single runs): `best/pNN_sK_best_<time>.ord` (instances: proxy v2.1 = v2 s1/s2).
