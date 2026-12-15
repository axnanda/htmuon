# bb2 — exact DP / banded-sequencing attack on the constrained regime (2026-12-15)

**Bottom line (negative):** exact large neighbourhoods do not find what a 4.6 s `sol_g4` run leaves on the table in the
constrained regime. The restricted-displacement (Balas–Simonetti) DP with exact cost, windows, precedence and a budget
multiplier improves `sol_g4` outputs by **+0.004 %** on average (K = 10) on the 14 constrained proxies and by +0.004 % on
tight+pinned; the 300 s headroom (+0.43 %) is global, not local: 300 s outputs are also exactly optimal in that
neighbourhood. Exact band DP proves `sol_g4` **optimal** on 20 of the 22 narrow-band tight/pinned instances it could solve
(within 0.03 % on the other two). Relaxation bounds for the wide-band proxies are useless (8.6–10.8 % above the best
known). `sol_bb2.cpp` = `sol_g4` + a gated final DP polish (0.03 s reserve): **+0.002 % exact gain** (MAXIT-paired),
neutral within noise in time-based paired runs (constrained +0.007 ± 0.020 %, all 50 proxies −0.020 ± 0.022 %, tight
−0.003 ± 0.002 %, pinned −0.010 ± 0.010 %). Valid everywhere (0 invalid), but not worth submitting over `sol_g4`.

Side finding that matters more than the DP: the proxy generator with precedence **span = 0.3** reproduces judge tests
**12 and 25 almost exactly** (p12-like 27.58 / 27.53 on two seeds vs judge 27.52; p25-like 27.78 vs judge 27.76; S/edge
80–81 vs 80; R/edge 0.15–0.17 vs 0.18–0.20). The current proxies p12/p25 (span 1.0) are ~1.6 points (≈ 6 %) too easy, so
tuning on them tunes the wrong regime for these two tests. Test 9/22's low S/edge with low R/edge is *not* explained by
tighter constraints or S–R correlation; an additive (row + column) S structure fits better (§5).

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
Validated: with K = n (all permutations) it returns the same optimum as the exact band DP on six n ≤ 10 instances
(s0/s1/s3/s5/s6_n10, t8_n8; on s6_n10 both improve a weak start 29.4165 → 29.4682).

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

Interpretation: the 4.6 s outputs are already Lagrangian-locally optimal for compound moves of displacement ≤ 9 (K = 10; ≤ 12 on three files) along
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
| t9_n500_1 (band ≤ 29, 26 s per DP) | exact-budget family (g4: C = B exactly, 14.94 pts; at μ = 1 the DP optimum is 26.53 pts but 0.14 % over budget). Even μ = 2^21 leaves the Lagrangian optimum a few cost units over B: with B ~ 1e12 one cost unit is worth less than any edge term, so a Lagrangian DP cannot handle exact budgets. A **lexicographic** BS-DP (integer cost first, then value; `LEX=1 ./bs`) confirms g4's orders are lexicographically optimal in N_8 on t7_n200/n500, t9_n300/n500 |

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

Gate on the 25 proxy tests: on for 03 04 05 07 08 09 12 16 17 18 20 21 22 25, off for the 11 loose ones.

**Exact polish gain** (deterministic: `MAXIT=15000000`, same seed, so the annealer part is identical and bb2 − g4 is
exactly what the polish adds): constrained proxies seed 1 **+0.002 %** (se 0.001, 3/14 improved), seed 2 **+0.002 %**
(1/14 improved). Polish time 13–30 ms at N 400–500; 0.1–0.15 s (cut by the deadline) on exact-budget tight instances.

**Time-based paired runs** (default TL 4.6 s, cores 1–3, `bench.sh`, pooled per-file log-score differences, `pool.py`):

| set | seeds | pairs | bb2 vs g4 | wins/losses | totals (seed 1) |
|---|---|---|---|---|---|
| constrained proxies (p05 p09 p12 p18 p20 p22 p25 × s1 s2) | 1–5 | 70 | **+0.007 % ± 0.020** | 31/29 | 424.599 → 424.875 |
| all 50 proxies | 1–3 | 150 | **−0.020 % ± 0.022** | 75/69 | 1855.388 → 1855.131 |
| — gated tests (14 × 2 files) | 1–3 | 84 | −0.009 % ± 0.021 | | |
| — ungated (identical code path, = noise floor) | 1–3 | 66 | −0.034 % ± 0.042 | | |
| tight (inst2) | 1–3 | 48 | −0.003 % ± 0.002 | 2/3 | 348.806 → 348.789 |
| pinned (inst3) | 1–3 | 72 | −0.010 % ± 0.010 | 14/11 | 743.747 → 743.740 |

Per-seed totals: constrained g4 424.599 / 424.882 / 424.768 / 424.615 / 424.664 vs bb2 424.875 / 424.525 / 424.485 /
424.899 / 424.907; all-50 g4 1855.388 / 1854.358 / 1855.769 vs bb2 1855.131 / 1855.077 / 1854.359.
Neutral everywhere (|effect| < 1 se, except tight −0.003 % = 1.6 se, driven by t8_n500 whose seed-to-seed spread is 0.3 %).

Validity: zero_or_invalid = 0 on constrained (5 seeds), all 50 proxies (3 seeds), tight and pinned (3 seeds), small (seed 1);
samples s1 + s2 = 14.2551175793; CPU ≤ 4.597 s, wall ≤ 4.633 s, 16 MB on N = 500 gated instances (p18, p25, t7/t8/t9_n500);
compiles with `x86_64-w64-mingw32-g++ (GCC) 13-win32 -O2 -std=c++20`; 62,957 bytes.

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

Confirmation on fresh instances (one g4 run each, seed 1):

| instance | S/edge | R/edge | C/B | pts | judge |
|---|---|---|---|---|---|
| p12-like span 0.3, gen seed 2 | 81.0 | 0.172 | 0.99999 | **27.53** | test 12: 27.52 (S 80, R 0.20) |
| p25-like span 0.3, gen seed 1 | 80.4 | 0.149 | 0.99977 | **27.78** | test 25: 27.76 (S 80, R 0.18) |

So tests 12 and 25 are matched by span ≈ 0.3, not by the current proxies (span 1.0 gives 29.3 on both).
Regenerate with e.g. `python3 proxy/gen3.py OUT.txt 450 4941 0.50 0.976 1.000 S=unif R=unif Q0=0 span=0.3 seed=S` and
`python3 proxy/gen3.py OUT.txt 479 4960 0.50 0.988 1.000 S=unif R=unif Q0=0 span=0.3 seed=S`.
On these the BS-DP K=10 polish gains +0.010 % on average (3 files × 3 seeds, max +0.067 %), slightly more than on the
span-1.0 proxies but still negligible. The 300 s headroom there is smaller than on the current proxies:
p12-like s1 27.641 vs 27.558 (4.6 s mean of 3 seeds) **+0.300 %**, p12-like s2 +0.246 %, p25-like +0.299 % — i.e. tests
12/25 are both harder and closer to converged than their proxies suggest.
The DP gains grow as the band narrows (+0.12 % at span 0.1) but are negligible at the span that matches the judge.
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
1. Replace p12/p25 in the proxy set by span ≈ 0.3 versions (commands in §5), and try an additive-S model for 9/22 — the
   current constrained proxies over-estimate those tests by 1.5–2 points, so tuning on them tunes the wrong regime.
2. If narrow-band judge tests exist (span ≤ 0.1 behaviour), the BS-DP polish in `sol_bb2` is worth +0.1 %; otherwise it is
   noise. A resource-constrained (cost-labelled) band DP would close the Lagrangian duality gap and certify p20/test 20.
3. The +0.43 % headroom at 300 s is global; only search-efficiency changes (not exact local polishes) can reach it.

## Files

`ana.cpp` instance/solution statistics (tightened windows, band, S/R per edge, C/B) · `bs.cpp` BS-DP polisher
(`./bs INST ORDER K passes`, `LEX=1` lexicographic cost-first mode) · `bsb.cpp` block BS-DP · `bss.cpp` BS Boltzmann sampler ·
`band.cpp` exact band DP + Lagrangian/tangent upper bound (`./band INST [ORDER] [stateCap]`) · `apb.cpp` assignment +
pairwise-cost bound · `snap.sh` snapshot-polish experiment (needs `tmp/g4dump`, a g4 build that dumps states at el ≥ 0.4) ·
`gen3r.py` = `proxy/gen3.py` + `rsr=` (S–R Gaussian-copula correlation) and `sadd=` (additive S with noise ±e) ·
`bench.sh` / `pool.py` paired benchmark and pooled statistics · `gap300.txt` 300 s table · `../../sol_bb2.cpp` the solver.
