# basin — what a 300 s sol_g4 solution has that a 4.6 s one lacks (proxy v2, instance s1; 2026-12-15)

Split with gap60: this directory covers the per-term decomposition (all 12 non-converged tests) and coarse-order
seeding (tests 3, 14, 15, 2, 17, 19). gap60 covers restriction experiments and the fix. Solutions used:
`../ub/longsol/` (4.6/7.8 s × 2 seeds, 18.4/60/300 s for all 25 tests; two more 300 s seeds on the six). Judge time:
local 300 s ≈ 160 judge-seconds (`../ub/RESULT.md` §5).

## Bottom line

1. **The 300 s advantage is spread over all three terms, and the largest share is risk.** On the six tests with three
   300 s runs, ΔF = +0.88 % on average. It splits into **R saving 0.41, S gain 0.33 and cost saving 0.14** (F units × 100).
   Over all 12 non-converged tests (single 300 s run on the other six) the split is R 0.36, S 0.20, cost 0.17 of +0.72 %.
   R leads on loose tests with non-uniform S or correlated O/pin (6, 10, 15, 19, 23), on loose-uniform 2 and 11, and on
   the pinned test 3. S leads on the mid tests (4, 17) and on loose 1 and 14. Cost saving is a steady 0.03–0.39 % (largest
   on S=pow tests 6/19 and sparse 23). Long runs agree on the total to 0.01–0.15 %, so these are plateau values.
2. **No coarse skeleton carries it.** Seeding g4 with only the coarse order of the 300 s solution recovers **none** of
   the gain at any block size (K = 2, 4, 8, 16, 32, 64) and any schedule start (0, 0.3, 0.5, 0.7, 0.85). From a hot start
   the seed is forgotten (= plain g4, mean −0.01…−0.07 %). From cooler starts runs end 0.2–1.3 % below plain g4. The
   same seeds built from an ordinary 4.6 s solution do exactly as well: K=32 at starts 0/0.3/0.5/0.7 give
   −0.07/−0.23/−0.57/−0.89 % (300 s) vs +0.03/−0.25/−0.59/−0.83 % (4.6 s). Only the exact 300 s order keeps its quality;
   g4 cannot improve it in 4.6 s from any start.
3. **The gain is diffuse fine structure, in a "big valley".** A 300 s solution changes the successor of 45–68 % of agents
   relative to a 4.6 s one. That is as much as two independent 4.6 s runs differ, and most new edges join agents that were
   more than 16 positions apart. The net S+R gain is 5–30× smaller than the gross churn, with 52–60 % of changed edges
   gaining. No small set of agents carries it. Yet long runs converge: three independent 300 s solutions share
   **47–62 %** of their edges, against **29–44 %** among 4.6/7.8 s runs.
4. **Consensus predicts long-run edges, but covers few of them.** Edges present in all four short runs (4.6 s ×2,
   7.8 s ×2) are kept by the 300 s runs **84–94 %** of the time. Edges in 2–3 short runs are kept 40–56 %, edges in one
   short run 13–15 %. But only 51–78 edges per test (10–16 % of n) are in all four, and **18–36 % of the 300 s edges occur
   in no short run**. Fixing consensus edges would shrink the search a little. It cannot supply the missing structure.
5. **Reading.** There is no better coarse basin that g4 misses because of coarse-order mistakes. g4 at 4.6 s stops at a
   random member of a wide plateau of local optima. Long runs drift into a narrower region with better fine structure
   everywhere along the sequence, mostly lower risk at similar gain plus some higher-S and cheaper adjacencies. What
   could help: more effective fine-structure optimisation per CPU second (moves and acceptance aimed at edge quality,
   especially R among similar-S alternatives), or edge recombination across runs (big-valley structure). What will not
   help: coarse restarts, block-level seeding, or large-scale reordering.

## 1. Per-term decomposition (`dec.py` → `dec.txt`, `valley.py` → `valley.txt`)

ΔF = F(long run) − F(4.6 s), 4.6 s = mean of solver seeds 1, 2. S = Δln(Q+G), C = −ΔC/B, R = −0.002·ΔE, all × 100.

| test | class | 300 s runs | ΔF | S | C | R |
|---|---|---|---|---|---|---|
| 3 | constrained 25 % full + 3 % pins | 3 | +1.42 | +0.54 | +0.20 | +0.68 |
| 14 | loose, uniform S | 3 | +0.74 | +0.42 | +0.14 | +0.19 |
| 15 | loose, OP=corr | 3 | +0.84 | +0.29 | +0.04 | +0.52 |
| 2 | loose, OP=logu | 3 | +0.73 | +0.10 | +0.03 | +0.59 |
| 17 | mid 50 % full | 3 | +0.86 | +0.53 | +0.18 | +0.15 |
| 19 | loose, S=pow | 3 | +0.66 | +0.11 | +0.25 | +0.31 |
| 1 | loose, uniform | 1 | +0.46 | +0.24 | +0.18 | +0.05 |
| 4 | mid 50 % full | 1 | +0.54 | +0.32 | +0.14 | +0.08 |
| 6 | loose, S=pow | 1 | +0.63 | −0.30 | +0.39 | +0.54 |
| 10 | loose, sparse S | 1 | +0.77 | +0.09 | +0.13 | +0.56 |
| 11 | loose, uniform | 1 | +0.24 | −0.09 | +0.06 | +0.27 |
| 23 | loose, sparse S | 1 | +0.76 | +0.11 | +0.28 | +0.37 |
| **mean** | | | **+0.72** | **+0.20** | **+0.17** | **+0.36** |

The terms of a single run trade against each other. One 60 s run on test 17 has S +0.62 and R −0.54. The per-term values
of the six single-run tests are therefore ±0.2–0.3 each, while their ΔF is ±0.15. By class (single + 3-run):
loose-uniform (1, 2, 11, 14) S 0.17 / C 0.10 / R 0.28; S=pow (6, 19) −0.10 / 0.32 / 0.43; sparse (10, 23)
0.10 / 0.21 / 0.47; corrOP (15) 0.29 / 0.04 / 0.52; mid (4, 17) 0.43 / 0.16 / 0.12; pinned (3) 0.54 / 0.20 / 0.68.

Where the cost change sits: split by the distance of the inverted pairs, the cost saving comes from pairs more than 64
positions apart, while pairs 1–16 apart lose cost (the long run trades local cost for S/R). Two independent 4.6 s runs
show the same split, so this describes how solutions differ in general, not what long runs add.

## 2. Coarse-order seeding (`g4s.cpp`, `seed.py`, `run.sh`, `tab.py` → `seed_tab.txt`)

`g4s.cpp` = sol_g4 + `INIT=<order>` (forced start if window/precedence-valid; best-tracking restarts from it) +
`ELOFF=x` (the schedule starts at progress x: temperature/acceptance targets, glue, quench all shifted; the full 4.6 s
is spent on the remaining 1−x). Seeds: block index = position // K in the reference order, Smith order (O/pin) inside
blocks, repaired by an EDF-safe list scheduler (all 0 rejected; edge overlap with the reference 0.40 at K=2, 0.06 at
K=16, 0.02 at K=64). Six tests × 2 solver seeds per cell; values are % vs plain g4 4.6 s.

Mean over the six tests:

| seed | start 0 | 0.3 | 0.5 | 0.7 | 0.85 |
|---|---|---|---|---|---|
| 300 s order itself | = 300 s (+0.90) | = 300 s | = 300 s | = 300 s | |
| 300 s coarse K=2 | | | −0.46 | −0.69 | −0.60 |
| 300 s coarse K=4 / 4.6 s coarse K=4 | | | −0.57 / −0.40 | −0.67 / −0.78 | −0.86 / −0.78 |
| 300 s coarse K=8 / 4.6 s coarse K=8 | | | −0.41 / −0.50 | −0.69 / −0.78 | −0.83 / −1.01 |
| 300 s coarse K=16 | −0.03 | −0.20 | −0.58 | −0.94 | |
| 300 s coarse K=32 / 4.6 s coarse K=32 | −0.07 / +0.03 | −0.23 / −0.25 | −0.57 / −0.59 | −0.89 / −0.83 | |
| 300 s coarse K=64 | −0.01 | −0.23 | −0.48 | −0.84 | |
| 4.6 s order itself | +0.09 | +0.05 | +0.03 | +0.03 | |
| no seed | 0 | | −0.44 | | |

Per-test tables are in `seed_tab.txt`. No test shows a coarse-seed gain beyond its noise (±0.3 %). The best single
cell is +0.31 % (test 15, K=32, start 0.3), next to −0.30 % for K=64 at the same start. Segment-shuffle seeds (keep the
300 s fine segments, shuffle their order) could not be built cleanly: the window/precedence repair breaks most segments
(edge overlap 0.17) and the seeds exceed the budget. That variant was dropped.

## 3. Churn and big valley (`churn.py` → `churn.txt`, `valley.py` → `valley.txt`)

| test | successors changed 300 vs 4.6 (4.6 vs 4.6) | net S+R / gross churn, % | changed edges that gain | edge overlap 300–300 / short–short / 300–short | consensus edges (in all 4 short runs) kept by 300 s | 300 s edges in no short run |
|---|---|---|---|---|---|---|
| 3 | 0.55 (0.60) | +1.33 / 6.52 | 0.52 | 0.50 / 0.36 / 0.42 | 78 → 0.87 | 0.28 |
| 14 | 0.56 (0.64) | +0.73 / 4.14 | 0.60 | 0.59 / 0.41 / 0.46 | 71 → 0.94 | 0.25 |
| 15 | 0.68 (0.73) | +0.79 / 5.14 | 0.52 | 0.47 / 0.29 / 0.33 | 51 → 0.87 | 0.36 |
| 2 | 0.56 (0.62) | +0.77 / 5.09 | 0.55 | 0.59 / 0.42 / 0.46 | 75 → 0.87 | 0.24 |
| 17 | 0.65 (0.66) | +0.49 / 6.03 | 0.57 | 0.62 / 0.35 / 0.38 | 56 → 0.84 | 0.31 |
| 19 | 0.45 (0.57) | +0.22 / 5.15 | 0.49 | 0.62 / 0.44 / 0.52 | 71 → 0.94 | 0.18 |

## Files

`inst.py` (instance/order utilities, scorer-exact) · `dec.py` · `churn.py` · `valley.py` · `seed.py` · `g4s.cpp` (seeded
g4; build `g++ -O2 -std=c++20 -o g4s g4s.cpp`) · `run.sh` (seeding experiment; `W=workdir`) · `tab.py` · outputs `*.txt`.
Run outputs are not committed; `run.sh` regenerates them in ~6 min on 4 cores.
