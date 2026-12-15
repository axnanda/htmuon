# cand — candidate-restricted heat-bath insertion (2026-12-15)

**Bottom line (negative, clear):** the premise does not hold on the loose proxies. The heat-bath insertion in `sol_g4`
does not scan all N positions. It stops at the first agent that cannot shift (a narrow window) or at precedence/window
bounds, so it covers **~30–60 positions on average** (p03 29, p17 49, p02/p06/p10/p15 55–60) and costs only
**~310–520 cycles** of a ~1,040–1,730-cycle move. That cost is branch-free AVX2, ~8 cycles per position.

Top-K candidate lists capture far too little of the Boltzmann mass: top-16 pred/succ plus ±2 positions holds **54–63 %**
of the move mass and **66–81 %** of accepted moves; top-32 holds 72–83 % / 83–94 % (98 % was the bar). Evaluating
candidates by random access costs **~45 cycles each** and needs a block search for legality, so the restricted move is
**slower** than the full scan for every K (K = 4: +16 %, K = 8: +40 %, K = 16: +79 % cycles per insertion including
preparation). Rebuilding the lists with the bonus matrices costs another 2.5–4.5 % of the run. At equal time it loses
**−0.17 % to −0.21 % (≈ 3 se)**. Nothing to integrate. `sol_cand.cpp` is kept only as the measurement vehicle; its default
(no env vars) is exactly `sol_g4`.

## 1. How much of the full-scan Boltzmann mass do candidates capture? (`g4i.cpp`, `STAT=1`)

Instrumented the existing AVX2 insertion (`fast` block). For every proposal, computed the Boltzmann weights
exp((dF − max)/T) of all candidates the full scan produced (after its −14T cut), and the null move. Measured which share
falls on positions where (a) the agent before the gap is among the top-K predecessors of the segment head by V (bonus
matrix included, lists rebuilt with V), or (b) the agent after the gap is among the top-K successors of the tail, or
(c) the gap is within 2 positions of the current one. Also recorded whether the move actually sampled lies in the set.
Seed 1, one run per proxy (`stat/*.txt` per schedule decile). Averages over deciles 1–8:

| proxy | avg legal positions scanned | candidates above cut | move mass K4 | K8 | K16 | K32 | ±8 only | top-16 without near | accepted moves in set K16 | K32 |
|---|---|---|---|---|---|---|---|---|---|---|
| p02 | 58.6 | 6.1 | 0.35 | 0.47 | 0.63 | 0.83 | 0.55 | 0.49 | 0.81 | 0.94 |
| p06 | 55.2 | 8.2 | 0.35 | 0.45 | 0.60 | 0.77 | 0.56 | 0.43 | 0.73 | 0.89 |
| p10 | 60.0 | 9.2 | 0.36 | 0.46 | 0.61 | 0.78 | 0.55 | 0.46 | 0.77 | 0.90 |
| p15 | 60.0 | 6.4 | 0.32 | 0.41 | 0.57 | 0.77 | 0.54 | 0.43 | 0.72 | 0.90 |
| p03 | 29.2 | 5.2 | 0.36 | 0.42 | 0.54 | 0.72 | 0.64 | 0.36 | 0.66 | 0.83 |
| p17 | 49.1 | 6.8 | 0.31 | 0.41 | 0.57 | 0.77 | 0.53 | 0.44 | 0.67 | 0.85 |

- Including the null move (which dominates: a move happens in only 2–10 % of proposals) the captured share looks high
  (0.97–0.999). That is meaningless: what matters is the distribution among moves.
- The capture barely depends on the schedule stage. Accepted-in-K16 rises from ~0.72 (decile 1) to ~0.80 (decile 9),
  never near 0.98.
- By scan length (p02, p10, p15): 32 % of proposals scan < 16 positions, 41 % 16–63, 13 % 64–127, 10 % 128–255, 3–5 % ≥ 256.
  Scans of ≥ 128 positions hold ~50 % of the scanned positions. Even for scans ≥ 256 positions, K16 captures only
  0.69–0.76 of the move mass and K32 0.91–0.92 (accepted moves in set 0.91–0.95).
- Why: the weight of a gap is new(u→head) + new(tail→v) − old(u→v) − cost change. A sum of two moderate edges plus a
  removed bad edge, shaped by the Smith-order cost term, is frequently not in either top-K list. In addition, most of an
  agent's global top-K partners lie outside the short legal range anyway (16 × 60 / 450 ≈ 2 per list are reachable).

## 2. Where the time goes (`g4p.cpp`, rdtsc, `PROF=1`)

Cycles per AVX2 insertion proposal (`fastIns`), seed 1:

| proxy | total / proposal | preparation | of which pickCut | scan (both sides, 1–2 orientations) | sampling | apply + rest |
|---|---|---|---|---|---|---|
| p02 | 1310 | 611 | 196 | 341 | 54 | ~300 |
| p06 | 1524 | 686 | 220 | 432 | 69 | ~340 |
| p10 | 1729 | 769 | 247 | 515 | 82 | ~360 |
| p15 | 1555 | 708 | 231 | 411 | 63 | ~370 |
| p03 | 1043 | 347 | 47 | 312 | 62 | ~320 |
| p17 | 1140 | 365 | 47 | 360 | 64 | ~350 |

Other move types (p02): skip-insertion 3,200 cycles per event (0.3 M events), heat-bath swap 1,700 (0.7 M),
Metropolis moves 450 (1.0 M), periodic block ~100 per iteration. g4 runs 8–10 M iterations in 4.6 s on p02.
The full scan is a quarter to a third of an insertion. Preparation (tournament, `pickCut` with 24 tries on open
instances, segment window/precedence bounds) is larger.

## 3. The restricted move (`sol_cand.cpp`)

Inside the AVX2 insertion block, with probability p (env `CANDP0` at el = 0 rising linearly to `CANDP1` at el = 1), the two
full scans of an orientation are replaced by:
- the legal range on each side, found by vectorised block searches `blockR`/`blockL` (unit-tested against the scalar
  rule: 0 mismatches in 400 k random cases) under the same precedence/window/`qstart` rules as the full scan;
- candidates = gaps after each of the top-`CANDK` predecessors of the head, before each of the top-`CANDK` successors of
  the tail (sentinel = front/end), plus the first `CANDD` (2) gaps on each side, deduplicated by a stamp array;
- the exact same dF as the full scan (V/VT with persistence bonus, cost term, budget slack, −14T cut). The in-place
  reversal and the null move are unchanged, and sampling uses the same `sampleHB`.
Top-K lists (by label) are rebuilt in `rebuildV`, i.e. whenever V/VT or the bonus change (`nth_element`, 8–12 M cycles
per rebuild, 43–49 rebuilds per run ≈ 0.36–0.61 G cycles ≈ 2.5–4.5 % of the run).

Cost per insertion proposal, preparation + scan or candidates (`candp.cpp`, mixture p = 0.5 so both paths are timed in the
same run):

| proxy | full scan | K = 4 | K = 8 | K = 16 |
|---|---|---|---|---|
| p02 | 1,113–1,141 | 1,324 | 1,565 | 1,990 |
| p15 | 1,212 | | 1,609 | |
| p03 | 744 | | 1,238 | |

Iterations in 4.6 s on p02 (always restricted): full 8.29 M, K8 6.22 M, K16 5.07 M, K32 4.16 M.

## 4. Equal-time score (paired, default TL)

p02 p03 p06 p10 p15 p17 × instance seeds s1, s2 × solver seeds 1–3 = 36 pairs per config, 4 cores, `eq.sh`:

| config | mean vs g4 | se | wins | totals per seed (g4 → config) |
|---|---|---|---|---|
| K = 8, p rising 0 → 1 over the schedule | **−0.207 %** | 0.064 | 10/36 | 456.57→455.98, 456.31→455.76, 457.00→455.40 |
| K = 4, p = 0.5 | **−0.171 %** | 0.056 | 11/36 | 456.57→456.01, 456.31→455.58, 457.00→455.90 |

Adaptive K cannot rescue this, because even K = 4 is slower than the full scan and captures only 31–36 % of the move mass.
A variant using candidates only when the legal range is long (≥ 128) would touch about half of the scan work (≈ 6–7 % of
total time) and lose 10–30 % of the mass in exactly those moves. At most a few percent of speed, so I did not pursue it.

## 5. What I would look at instead

The scan is already cheap. Per insertion, the larger items are preparation (a third to a half: `pickCut` 24 random tries ≈ 200–250
cycles on open instances, plus the per-segment window/precedence bound loop) and applying the move. The skip-insertion
costs 3,200 cycles per event. Both are tuning or micro-optimisation territory, the other worker's lane. Earlier
rounds found that more accepted local moves per second does not translate into score (n1, y1), so a pure speed-up of
the same move set is likely worth ≤ 0.1–0.2 % (4× time = +0.44 %).

## Files

`g4i.cpp` mass-capture instrumentation (`STAT=1`), `stat/*.txt` its per-decile output · `g4p.cpp` rdtsc profile by move type
and insertion phase (`PROF=1`) · `candp.cpp` profile of full vs restricted path · `../../sol_cand.cpp` restricted move
(`CANDK`, `CANDP0`, `CANDP1`, `CANDD`; default off = sol_g4) · `eq.sh`, `l6.txt` paired equal-time runs.

## Validity / scope note

`sol_cand.cpp` (61,890 bytes, MinGW g++ 13 compiles) with no env vars produces byte-identical output to `sol_g4` at fixed
`MAXIT` (checked on p02, p12, t7_n50, s1; samples sum 14.2551175793). I did not run the restricted configurations on all
50 proxies or on fresh seeds: they are significantly negative (≈ 3 se) on exactly the loose tests they were meant to
speed up, and they are slower per move by construction, so a wider run could only confirm the loss.

## Upper bound for any scan-reduction scheme (answers the "importance-sampled partial scan" follow-up)

From the rdtsc profile on p02 (8–10 M iterations, measured buckets ≈ 9.3 G ticks + ~0.5 G pre-branch), the AVX2
insertion proposals take ≈ 60 % of the run, and the scan inside them is 341/1310 (p02) to 515/1729 (p10) of each
proposal, so **the insertion scan is ≈ 15–18 % of total run time** (the heat-bath swap scan is another ≈ 12 % in all).
Even a scan that costs nothing and keeps the move distribution exact would give ≤ 1/(1 − 0.17) ≈ 1.2× more iterations.
With the measured time curve (4× time = +0.44 %, i.e. ≈ +0.22 % per doubling) that is **≤ +0.06 %**, before the
Metropolis–Hastings correction overhead and any loss of move quality. Partial or importance-sampled scans were therefore
not implemented. The mixture form that is mostly restricted late in the schedule was tested: K8 with the restricted
share rising 0 → 1 gave −0.207 % ± 0.064 (§4).
