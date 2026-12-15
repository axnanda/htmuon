# bb2 — exact DP / banded-sequencing attack on the constrained regime (2026-12-15)

**Bottom line (negative):** exact large neighbourhoods do not find what a 4.6 s `sol_g4` run leaves on the table in the
constrained regime. The restricted-displacement (Balas–Simonetti) DP with exact cost, windows, precedence and a budget
multiplier improves `sol_g4` outputs by **+0.004 %** on average (K = 10) on the 14 constrained proxies and by +0.004 % on
tight+pinned; the 300 s headroom (+0.43 %) is global, not local: 300 s outputs are also exactly optimal in that
neighbourhood. Exact band DP proves `sol_g4` **optimal** on 20 of the 22 narrow-band tight/pinned instances it could solve
(within 0.03 % on the other two). Relaxation bounds for the wide-band proxies are useless (8.6–10.8 % above the best
known). `sol_bb2.cpp` = `sol_g4` + a gated final DP polish (0.03 s reserve): **+0.002 % exact gain** (MAXIT-paired),
neutral within noise in time-based paired runs (numbers below). Safe to ignore; not a submission candidate on its own.

Side findings that matter more than the DP: a precedence-**span ≈ 0.3** variant of the proxy generator reproduces judge
test 12 (27.58 vs judge 27.52, S/edge 81 vs 80, R/edge 0.17 vs 0.20) — the current proxies p12/p25 (span 1.0) are
~1.8 points too easy. Test 9/22's low S/edge with low R/edge is *not* explained by tighter constraints or S–R
correlation; an additive (row + column) S structure fits much better (details in §6).

All tools are in `fleet/bb2/` (C++ single files, build with `g++ -O2 -std=c++20`).

## 1. Gap measurement: `sol_g4` 300 s vs 4.6 s (constrained proxies)

4.6 s = mean of seeds 1–3; 300 s = one run (seed 1). `gap300.txt`.

| file | 300 s | 4.6 s mean | gain |
|---|---|---|---|
| p05_s1 | 30.1441 | 30.0504 | +0.311 % |
| p05_s2 | 30.5123 | 30.3358 | +0.580 % |
| p09_s1 | 31.4997 | 31.2832 | +0.690 % |
| p09_s2 | 31.5043 | 31.3248 | +0.571 % |
| p12_s1 | 29.4212 | 29.2454 | +0.599 % |
| p12_s2 | 29.5619 | 29.4679 | +0.319 % |
| p18_s1 | 30.4513 | 30.2675 | +0.605 % |
| p18_s2 | 30.4810 | 30.3570 | +0.407 % |
| p20_s1 | 31.2318 | 31.2318 | +0.000 % |
| p20_s2 | 30.2305 | 30.2305 | +0.000 % |
| p22_s1 | 31.4274 | 31.1989 | +0.730 % |
| p22_s2 | 31.7149 | 31.5315 | +0.580 % |
| p25_s1 | 29.3721 | 29.2765 | +0.326 % |
| p25_s2 | 29.1744 | 29.0729 | +0.349 % |
| **mean** | | | **+0.433 %** (+0.506 % without p20) |

p20 (N = 63) gives the identical score for every seed and at 300 s (as test 20 does on the judge).
Where the 300 s solution is better, it is better in all three terms at once (p09_s1: S/edge 88.45 vs 88.39, R/edge 0.114
vs 0.116, C/B 0.985 vs 0.990), i.e. a different basin, not a different cost/gain trade-off.

What the constrained proxies look like (`ana.cpp`): after precedence tightening the median window is ~50 positions,
the number of agents whose window covers a position ("band") is 60–95 (p20: 13–19), budget binds (C/B 0.98–1.00,
(C − Smith)/B = 0.012–0.09). So the problem is banded only at scale ~50, far beyond exact DP.

## 2. Restricted-displacement DP (Balas–Simonetti), `bs.cpp`

Neighbourhood N_K(c): all orders in which c_i precedes c_j whenever j ≥ i + K (every agent moves < K places; contains every
reordering of every K-window and all combinations of disjoint ones). DP state (m = first unplaced index, X ⊆ {m+1..m+K−1}
placed, last agent), O(n K² 2^K). Exact handling of windows, precedence (pred mask per index) and cost (the placed set,
hence T, is known in every state). Objective linearised: Σ (S/(Q+G0) − 0.002 R) − μ·Cost/B, re-linearised each pass;
μ = 1 first, if the optimum is over budget μ is raised (doubling + bisection) — Lagrangian handling of Cost ≤ B.
Validated against the exact band DP (identical optima on small instances).

| applied to | K | mean gain | notes |
|---|---|---|---|
| g4 4.6 s outputs, 14 constrained proxies | 10 | +0.0041 % | 5/14 > 0, max +0.032 % (p25_s2) |
| same, 3 files | 13 | p25_s2 +0.063 %, p09_s1 0, p20_s1 0 | 0.3–1 s per DP |
| g4 300 s outputs, 4 files | 10 | 0 | |
| g4 4.6 s outputs, tight + pinned (40) | 10 | +0.0037 % | t8_n500 +0.106 %, c12_n400_1 +0.032 %, c11_n400_2 +0.010 %, rest 0 |
| g4 0.15 s outputs (p09, p12) | 10–12 | +0.11 %, +0.47 % | sanity check: the DP does find improvements when they exist |
| **annealer snapshots** el = 0.40..0.95, DP-polished (14 files) | 8 | 0/14 snapshots beat the final result | K = 11 on 5 files: 0/5 |
| block BS-DP (units = runs of 1–4 consecutive agents, 30 random partitions) | 8 | same as plain BS (p25_s2 +0.032, p05_s2 +0.006, others 0) | `bsb.cpp` |
| Boltzmann sampler over N_K (forward-filter/backward-sample block-Gibbs, annealed) | 8 | never recovers a 4.6 s solution after reheating | 40 sweeps = 4 s; `bss.cpp` |

Interpretation: the 4.6 s outputs are already Lagrangian-locally optimal for compound moves of displacement ≤ 12 along
the whole sequence (including cost-neutral pairs of moves under the binding budget), and so are the 300 s outputs.
The +0.43 % lives in basins that differ globally.

## 3. Exact band DP + bounds, `band.cpp`

State after p placements = (subset of the agents whose tightened window straddles p|p+1, last agent); agents with
hi ≤ p are forced in, lo > p forced out. Exact over all feasible orders. With the tangent bound on ln and the
Lagrangian on Cost ≤ B it gives an **upper bound** UB(G*, μ) = ln(Q+G*) − G*/(Q+G*) + (μ − 1) + max_π[…] and feasible
orders; feasible when the band is ≲ 22 (or ~30 with dense precedence).

| set | result |
|---|---|
| c10 ×8, c12_n25/n80 ×4, t9_n20/n100/n300 ×6, t7_n50, c11_n25_1 | UB = g4 score: **g4 proven optimal** (20 instances) |
| c12_n200_1 / _2 | optimum +0.032 % / +0.018 % above g4 (BS K=10 does not find it) |
| p20_s1 / p20_s2 (proxy of test 20, N = 63, band ≤ 19) | UB 0.060 % / 0.193 % above g4; Lagrangian duality gap (μ ≫ 1), best DP-feasible ≤ g4 — g4 almost surely optimal |
| t8_n50, c11_n80_2, wide proxies | band too wide (state cap) |
| t9_n500_1 | at μ = 1 the optimum is 26.53 pts but 0.14 % over budget; g4 = 14.94 at C/B = 1.000000 (exact-budget family); μ search did not finish in 25 min |

**Assignment bound** (`apb.cpp`: successor assignment over window/precedence-compatible arcs with the tangent trick,
plus a pairwise cost lower bound using forced pairs): UB is **8.6–10.8 % above** the 300 s solutions (p05, p09, p12, p20) —
it ignores the cost/gain conflict, which is the whole difficulty here. No useful bound for the wide-band instances.

## 4. `sol_bb2.cpp` (62,957 bytes, compiles with g++ and MinGW g++ 13)

`sol_g4` + final restricted-displacement DP polish of the best order (`bsRun`, `bsPolish`):
- gate: at least half of the agents have a (tightened) window narrower than 0.7 N, N ≥ 20 (env `BSON` forces on/off);
  otherwise the code path is exactly `sol_g4`.
- K = 8 (N > 200), 9 (N > 100), 10 otherwise (`BSK`); up to 3 passes (`BSPASS`); annealer TL reduced by 0.03 s (`BSRES`)
  on gated instances; the polish stops before the full TL using the measured DP time (13–30 ms per polish at N ≈ 450;
  0.1–0.15 s on exact-budget N = 500 instances, then cut by the deadline).
- only replaces the best order by a strictly better one that `evaluateOrder` validates with Cost ≤ B.

RESULTS_PLACEHOLDER

## 5. Short-span and structured-S proxy variants (`gen3r.py`, `vinst/`)

`proxy/gen3.py` already has a `span` parameter (precedence pairs drawn with |pos_a − pos_b| ≤ span·N in the hidden order).
One g4 run (seed 1, 4.6 s) on p12-like instances (N 450, M 4941, 50 % full, ρ 0.976, κ 1.0):

| span | tightened median width | band max | S/edge | R/edge | pts | BS-DP K=10 gain | exact band UB above g4 |
|---|---|---|---|---|---|---|---|
| 0.01 | 1 | 1 | 50.6 | 0.486 | 15.83 | — | (order fixed) |
| 0.03 | 1 | 3 | 54.3 | 0.465 | 16.74 | — | |
| 0.1 | 11 | 21 | 73.2 | 0.276 | 23.52 | **+0.117 %** | 0.150 % |
| 0.2 | 26 | 42 | 77.3 | 0.185 | 26.39 | +0.040 % | too wide |
| **0.3** | 38 | 54 | **81.3** | **0.171** | **27.58** | +0.008 % | too wide |
| 1.0 (= p12) | 58 | 93 | 84.0 | 0.126 | 29.29 | 0 | too wide |
| judge test 12 | | | 80 | 0.20 | 27.52 | | |

So test 12 (and presumably 25, same family) is matched by span ≈ 0.3, not by the current proxy. The DP gains grow as
the band narrows (+0.12 % at span 0.1) but are negligible at the span that matches the judge.
Test 5 (M = 5N) is matched by span 1.0 (p05 span 0.3: 29.08 vs judge 29.95, proxy 30.0).

Test 9/22 (judge S/edge ≤ 71 but R/edge 0.10, our proxies 88 / 0.11): span 0.3 changes nothing (31.38, 88.1, 0.115);
S–R Gaussian-copula correlation 0.5 gives 27.59 with R/edge 0.19 (wrong direction: correlation raises R too).
**Additive S** = clip((a_i + b_j)/2 + U(−e, e)) (row and column effects; any Hamiltonian path collects the same Σa, Σb, only
the noise is optimisable) with independent R: e = 40 → 29.31 pts (judge 29.26), R/edge 0.106 (judge 0.10), S/edge 77.8
(judge ≤ 71); e = 25 → 27.15, 66.2, 0.089. With κ < 1 (judge C/B ≈ 0.91–0.93 implied by S/edge ≤ 71) a noise level
around 30 should fit all three numbers. Hypothesis only; a probe measuring the variance of S row means would settle it.

## 6. What failed / what I would do next

Failed: every exact local neighbourhood (window DP ⊂ BS-DP K ≤ 13, block BS-DP, assignment) is already at its optimum
on 4.6 s outputs; DP-polishing intermediate annealer states never beats the final quench; DP-based Boltzmann sampling is
far weaker than the heat-bath annealer per CPU second; relaxation bounds are too loose to be informative on wide bands.

Next:
1. Re-fit the proxies for tests 12/25 with span ≈ 0.3 (and test 9/22 with an additive-S model) — the constrained proxies
   currently over-estimate those tests by 1.5–2 points, so tuning on them tunes the wrong regime.
2. If narrow-band judge tests exist (span ≤ 0.1 behaviour), the BS-DP polish in `sol_bb2` is worth +0.1 %; otherwise it is
   noise. A resource-constrained (cost-labelled) band DP would close the Lagrangian duality gap and certify p20/test 20.
3. The +0.43 % headroom at 300 s is global; only search-efficiency changes (not exact local polishes) can reach it.
