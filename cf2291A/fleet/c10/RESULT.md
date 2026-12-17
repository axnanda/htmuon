# c10 SPARSE (judge tests 10, 23): family specialist, round 3 (final, 17 Dec 17:20 UTC)

Owner of class c10: N 500, Q = 0, 80 % of S entries exactly 0 (non-zero part uniform), R uniform band, OP correlated,
80 % full windows, M about N. Stand-ins p10_s*, p23_s* (pv3). Baseline `sol_final_r2.cpp` (63,392 B, sha1 ae104cf5), TL 4.75.

## Bottom line

- **Win, resolved on fresh instances:** three changes inside the existing `sparseS&&tl6` gate, +88 bytes
  (`mkcand.py`, defaults = shipped values; result file `sol_c10.cpp`, 63,480 B, md5 f394d318972cdee88349102599454409):
  1. heat-bath share `pHB` 66 -> 84 and heat-bath swap share `pHS` 12 -> 6 (Metropolis moves drop from 22 % to 10 % of
     iterations; on this class they accept 0.03 % of proposals);
  2. glue-off fraction `fU` 0.128558 -> 0.06 (the persistence bonus stays on until el 0.94 instead of 0.87);
  3. one new line in the fast segment heat-bath: skip the proposal (before `precBounds` and both scans) when the
     closing-arc value `V[prev][next]-eV[a-1]-eV[a+len-1]` is below `-12 T` (sparse only).
- **Fresh pv3 instances** (p10_s9..s24, p23_s9..s24 = 32 instances never used for selection, 4 seeds = 128 jobs, 4 arms
  per job, CPU clock, TL 4.75): **+0.213 ± 0.036 % (cand-base), 2+2 arms +0.190 ± 0.025 %**, 92/128 wins, floors
  +0.028 ± 0.038 / -0.017 ± 0.034, 0 invalid. Per family (2+2): p10 +0.127 ± 0.032, p23 +0.252 ± 0.037.
  Terms (2+2): lnG +0.080, risk +0.085, cost +0.025.
- Changes 1+2 alone (2 bytes, `mkcand.py SRC OUT 84 6 0.06 0`), fresh instances, 64 jobs: +0.059 ± 0.053, 2+2
  +0.120 ± 0.037 %, 47/64 wins, 0 invalid.
- Other families: byte-identical. `MAXIT=300000 SEED=37` on all 130 stand-in files (68 large pv3, 60 small/tight/pinned,
  both samples): 122 identical, the 8 differing files are exactly p10_s1..4 and p23_s1..4; 130/130 valid.
  Samples 14.0714859355 + 0.1836316438 = 14.2551175793. Short runs TL 0.25 and 0.6 x 3 seeds on all 48 sparse
  instances: 288/288 valid.
- Referee harness default run (`ref_default.log`, per-run rows `ref_default_results.tsv`, 68 jobs, 1 seed, wall-clock build as shipped): family 10 +0.097 ± 0.162
  (2+2 +0.092 ± 0.072), family 23 +0.279 ± 0.271 (2+2 +0.360 ± 0.203); the other 15 families run identical code, their
  rows are noise (largest |gain| 0.23); TOTAL +0.037 ± 0.027; 0 invalid; max user CPU 4.75 s; max RSS 15.8 MB.
- Expected transfer: the class is unconstrained (80 % full windows), so the 1.3-3x over-response seen on constrained
  families should not apply; I expect most of the +0.19 % on judge tests 10 and 23 (about +0.07 points per test, +0.14
  on the preliminary set, +0.6 on the final 100 with eight siblings).

## Step 0: headroom (CPU clock, one seed each)

| stand-in | pts 4.75 s | 60 s | 300 s | gain 60 s | gain 300 s | 300 s: lnG | risk | cost |
|---|---|---|---|---|---|---|---|---|
| p10_s1 | 37.875 | 38.011 | 37.990 | +0.36 | +0.31 | -0.40 | +0.58 | +0.13 |
| p10_s2 | 37.440 | 37.538 | 37.643 | +0.26 | +0.54 | +0.00 | +0.82 | -0.29 |
| p10_s3 | 37.412 | 37.791 | 37.884 | +1.01 | +1.26 | +0.14 | +1.21 | -0.09 |
| p10_s4 | 38.007 | 38.245 | 38.338 | +0.62 | +0.87 | -0.02 | +0.64 | +0.25 |
| p23_s1 | 36.822 | 36.924 | 37.039 | +0.28 | +0.59 | -0.60 | +1.18 | +0.01 |
| p23_s2 | 36.349 | 36.679 | 36.673 | +0.90 | +0.89 | +0.07 | +0.63 | +0.18 |
| p23_s3 | 36.606 | 36.891 | 36.857 | +0.78 | +0.68 | +0.12 | +0.50 | +0.06 |
| p23_s4 | 37.104 | 37.259 | 37.186 | +0.41 | +0.22 | -0.37 | +0.01 | +0.58 |
| mean | | | | +0.58 | +0.67 | -0.13 | +0.70 | +0.10 |

Not converged at 4.75 s; most of the 60-300 s gain is the risk term. Most of it is already there at 60 s.

Structure of the 4.75 s orders (p10_s1, p23_s1): 0-4 zero-S arcs of 499; mean S 87-88, mean R 0.19; with R priced in
S units (0.002 (Q+G) = 87), mean arc value S - 87 R is 70-71, while the assignment bound on the same value is 80-82
(AP solution: S 92.6, R 0.12, 6-8 cycles). Median out-rank of a used arc among its node's arcs: 2 (90th pct 12).
The order is far from Smith (median |pos - Smith rank| 34-37, median Smith step between neighbours 52-58) at only
3.3-4.1 % cost excess: the cost landscape is flat here (corr(O, pin) 0.42-0.57).

## Where the 12 % gap to the assignment bound comes from (what-if instances, baseline, TL 4.75, one seed)

Mean arc value S - 87 R over the 499 arcs (R priced in S units). Variants: precedence removed, all windows [1, N],
both, budget x1000 (cost term ~0), and both + budget x1000 (pure asymmetric TSP on S and R). AP = assignment bound.

| instance | real | no prec | full windows | no constraints | no cost | no constraints, no cost | AP bound |
|---|---|---|---|---|---|---|---|
| p10_s1 | 71.73 | 73.30 | 73.48 | 76.14 | 73.91 | 82.18 | 82.30 |
| p10_s2 | 69.96 | 72.67 | 72.98 | 75.44 | 71.67 | 81.83 | 81.92 |
| p23_s1 | 69.63 | 71.46 | 72.59 | 75.28 | 71.27 | 80.18 | 80.30 |
| p23_s2 | 68.89 | 71.80 | 72.10 | 74.74 | 71.18 | 79.85 | 79.93 |

In points (same runs): precedence alone costs 0.8-2.4 %, windows alone 1.6-3.5 %, both 3.7-5.0 %. Without constraints
and cost the annealer lands within 0.1 S unit per arc of the assignment bound, so the gap is the price of cost +
windows + precedence (they interact: each alone costs 2-4 units, together 10-11), not a search failure. The search
residual at 4.75 s is what the 60-300 s runs recover (+0.6-0.7 %).

## Dynamics of the baseline on this class (instrumented copy, p10_s5)

- Temperature in S units (T (Q+G)) is about 15 from el 0.05 to 0.85 (the acceptance controller holds it); the cooling
  is done by the glue. Glued nodes: 183 at el 0.1, 465 at el 0.85; glued arcs in the path 96 -> 442 of 499.
  At el 0.87 (glue off) the state melts partly (glued arcs in path 442 -> 403 at el 0.9) at T about 9-10, then the
  quench restarts from the record at el 0.97. Change 2 shortens that melt.
- Accepted moves per run: segment heat-bath 96 %, heat-bath swap 3.5 %, all Metropolis moves 0.3 % (about 900 of 3.3M).
- Segment heat-bath proposal cost (rdtsc): selection 250 cycles, scans 490, sampling 45; 73 % of proposals end with
  no candidate above the cut; mean segment length 6.4. Histogram of the closing-arc value / T: proposals below -12 T are
  26 % of all proposals and give 0.3 % of acceptances. Change 3 skips them (iterations +20-27 %).
- Accepted move distance |q - a|: < 10: 22 %, 10-25: 29 %, 25-50: 21 %, 50-100: 18 %, 100-200: 9 %, >= 200: 1 %.
- Reversed insertions (ori = 1): 1.8 % of accepted segment moves.
- Glue (persistence bonus) is worth +1.77 ± 0.07 % on this class (GB = 0), by far the largest single mechanism.

## Screens (p10/p23 s1..s8 x 2 seeds = 32 jobs; 4 arms per job = reference + 3 variants; CPU clock, TL 4.75)

Gain = 100 ln(variant / reference), mean ± se over jobs. Per-job sd of a paired gain on this class is about 0.36 %
(reference against its own copy: -0.070 ± 0.067). Reference = r2 unless marked "on c2" (= the shipped settings).

| knob (r2 value) | variant | gain % |
|---|---|---|
| base multiplier (1.25) | 1.0 / 1.6 | -0.137 ± 0.060 / +0.017 ± 0.059 |
| T1 (x1) | x0.5 / x2 | -0.083 ± 0.079 / -0.086 ± 0.081 |
| t0Big (0.6) | 1.0 | -0.099 ± 0.066 |
| adA1 (0.00456) | x0.5 / x2 | -0.070 ± 0.083 / **-0.431 ± 0.078** |
| adA0 (0.0437) | x2 / x0.5 | -0.157 ± 0.065 / -0.240 ± 0.077 |
| adHi (2.78) / adHi1 (25.6) | 1.5 / 51.2 | -0.160 ± 0.071 / -0.004 ± 0.082 |
| glue GB (0.36 base) | 0 / x2 | **-1.774 ± 0.069** / -0.368 ± 0.062 |
| glue-off fU (0.1286) | 0.25 / 0.09 / 0.06 / 0.045 / 0.03 / 0.015 / 0 | -0.342 ± 0.065 / +0.121 ± 0.075 / **+0.267 ± 0.059** / +0.013 ± 0.067 / +0.200 ± 0.069 / +0.135 ± 0.072 / +0.014 ± 0.072 |
| lamL (log 1.408) | off / log 2 / lamE 0.5 | -0.098 ± 0.082 / +0.082 ± 0.090 / +0.033 ± 0.083 |
| KN (8) / pNb (25) | 16 / 4 / pNb 10 | -0.109 ± 0.062 / -0.074 ± 0.053 / +0.029 ± 0.078 |
| lenMax (32) | 16 / 64 | -0.013 ± 0.076 / -0.025 ± 0.064 |
| pHB (66) | 80 / 80 (repeat) / 84 / 88 | +0.211 ± 0.070 / +0.058 ± 0.060 / +0.120 ± 0.078 / +0.067 ± 0.064 |
| pHS (12), at pHB 80 | 6 / 18 | +0.111 ± 0.076 / -0.011 ± 0.065 |
| qF (0.03) / qM (0.2) | 0.06 / 0.01 / qM 0.5 | -0.056 ± 0.059 / -0.081 ± 0.058 / -0.014 ± 0.069 |
| cutK (8.19) | 6 / 12 | +0.048 ± 0.076 / -0.067 ± 0.076 |
| tournament size (3) | 2 / 5 / 8 / 12 | -0.214 ± 0.078 / +0.032 ± 0.083 / -0.165 ± 0.086 / -0.520 ± 0.087 |
| closing-arc skip (off) | 8 T / 10 T / 12 T | -0.040 ± 0.072 / +0.025 ± 0.079 / +0.110 ± 0.066 |
| combination (r2 reference) | fU 0.06 / + pHB 84 pHS 6 / + skip 12 T | +0.121 ± 0.087 / +0.173 ± 0.060 / **+0.313 ± 0.071** |
| skip threshold, on c2 (12 T) | 9 / 16 / 20 | -0.078 ± 0.067 / -0.004 ± 0.066 / -0.055 ± 0.062 |
| reversed scans, on c2 | skip below 12 T / 8 T / revMax 1 | +0.016 ± 0.066 / +0.071 ± 0.055 / -0.003 ± 0.056 |
| glue strength / threshold, on c2 | GB 0.27 / 0.45 / gThr 0.25 | +0.117 ± 0.074 / -0.020 ± 0.062 / +0.047 ± 0.075 |
| glue shape, on c2 | gw^2 / predecessor-consistent glue / record arcs glued (w 0.5) | -0.161 ± 0.059 / -0.008 ± 0.062 / -0.039 ± 0.051 |
| glue weighted by arc value, on c2 | ref = 25th pct / median / median, floor 0.5 | -0.048 ± 0.065 / +0.037 ± 0.058 / +0.010 ± 0.054 |
| glue ramps, on c2 | 0.5 -> 1.5 / 1.5 -> 0.5 / 0.7 -> 1.3 | -0.139 ± 0.064 / -0.110 ± 0.076 / -0.096 ± 0.063 |
| glue refresh / start, on c2 | every 0.025 / 0.0125 el; start el 0.05 | +0.028 ± 0.075 / +0.009 ± 0.071 / +0.071 ± 0.068 |
| move shares, on c2 | pHS 3 / pHS 0 / pHB 90 | +0.053 ± 0.051 / -0.014 ± 0.057 / +0.044 ± 0.060 |
| controller targets, on c2 | adA1 x0.7 / x1.4 / adA0 x0.8 | -0.108 ± 0.062 / -0.002 ± 0.064 / -0.154 ± 0.065 |
| misc, on c2 | lamL log 2 / base x1.12 / gSamp 150 | -0.072 ± 0.069 / -0.054 ± 0.065 / -0.100 ± 0.062 |
| quench, on c2 | qF 0.05 / qF 0.02 / qM 0.35 | +0.030 ± 0.074 / +0.119 ± 0.071 / +0.112 ± 0.075 |
| quench qM 0.35, increment over c2 on FRESH instances (64 jobs, 2+2) | | +0.027 ± 0.035 (cand-base -0.002 ± 0.051): null, not shipped |
| pickCut, on c2 | tries 10 / 20 / weight x1.55 | -0.075 ± 0.078 / **-0.360 ± 0.087** / -0.018 ± 0.073 |
| wall-crossing single insertions (the existing skip kernel, off for this class), on c2 | on, rate 26 / 64 / 128 of 128 | -0.103 ± 0.056 / -0.149 ± 0.057 / **-0.554 ± 0.071** |
| chain-aligned segments (new move: segment = run of glued arcs), r2 | 10 % / 30 % / 60 % of segment proposals | +0.026 ± 0.067 / -0.099 ± 0.069 / **-0.562 ± 0.072** |

Reading: the existing sparse tuning (tl6 set) is at a local optimum for every scale it contains. What was off is the
time split: too many Metropolis iterations that never accept on a sparse graph, the glue switched off too early, and
scans spent on proposals whose closing arc already rules them out. Screens over-estimate by roughly 1.5x (selection
among noisy variants): screen +0.313 vs fresh +0.213 / +0.190.

## Leads from the brief, answered
1. `base` for zero-inflated S: x0.8 -0.14 ± 0.06, x1.28 +0.02 ± 0.06. The spread estimator over-states the S part
   (den uses 0.5 x row-max bound 24,900 instead of G 43,900) but the tl6 multiplier 1.25 already absorbs it. No gain.
2. Zero-S arcs as defects: there are 0-4 at the end; the useful "defect" signal is the closing arc of a proposed
   segment (change 3). Larger tournaments (activity-weighted selection) lose (-0.17 at 8, -0.52 at 12).
3. Segment heat-bath already exists (lenMax 32, adaptive long-segment rate). Chain-aligned segments lose.
4. `sparseS` gates: read and swept; see the table.

## What I would do next (not done)
- Nothing cheap is left on this class: every scale in the sparse gate, the glue design (strength, threshold, shape,
  ramps, refresh, record or value weighting), the move mix, the selection (tournament, pickCut) and the quench sit at a
  local optimum within +-0.1 % (32-job screens) after the three changes above.
- The remaining headroom is the 4.75 s search residual (+0.6-0.7 % at 60-300 s, mostly risk). The scan kernel is
  already about 1.2 cycles per position (SIMD gathers); a sparse candidate-list kernel would need about 10 cycles per
  candidate over about 100 candidates, i.e. it is slower, so throughput is not the lever. A real gain would need a
  different way to handle windows + precedence (together 3.7-5.0 % of points on these instances, mostly forced).

## Files
- `mkcand.py`: the patch (applies to `sol_final_r2.cpp`; arguments pHB pHS fU skipK, defaults = shipped).
- `sol_c10.cpp`: the patched file (63,480 B).
- `tools/`: runner (`c10run.py`, 2-4 arms per job, one per core, rotated), reports (`rep.py`, `rep22.py`), scorer with
  term breakdown (`sc.cpp`), structure stats (`st.cpp`, `ap.cpp`), knob-exposed solver (`kn12_knobs.cpp`; env knobs
  listed in `mkkn.py`, `mkkn2.py`), what-if instance builder (`whatif.py`, not run).
- Fresh instances: `gen6.py` + `specs_v3.txt` lines 10 and 23 with `seed=5..24` (byte-identical reproduction of
  p10_s1 and p23_s1 checked).
