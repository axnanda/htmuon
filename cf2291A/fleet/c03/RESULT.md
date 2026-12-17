# c03 (WIN: judge tests 3, 16; small 7, 20) — result

Baseline `cf2291A/sol_final_r2.cpp` (63,392 B), TL 4.75 s, CPU clock (`wallSlack=100` for the baseline arm).
Gain = 100 ln(cand/base), paired by (instance, seed). Stand-ins: `p03_s1..4` (fleet/ref) and fresh `p03_s5..24`, `p16_s1..16`,
`p07_s1..8`, `p20_s1..8` from pv3 `gen6.py` + `specs_v3.txt` lines 03/16/07/20 (p03_s1 is reproduced byte for byte).

## Summary
Two class patches for judge test 3 (N = 500; its 4 final siblings), both behind one detector, nothing else changes:
| file | bytes over r2 | fresh p03 gain vs r2 (48 jobs, referee protocol) | TL 3.2 / 6.4 (24 pairs) |
|---|---|---|---|
| A `sol_c03.cpp` (fits today) | +132 (63,524 B) | +0.159 ± 0.040 (both copies +0.143 ± 0.024) | +0.264 ± 0.071 / +0.108 ± 0.047 |
| B `sol_c03b.cpp` (= A + segment-exchange heat-bath) | +1,736 (65,128 B: needs the minifier) | **+0.280 ± 0.035** (both copies +0.273 ± 0.029) | +0.280 ± 0.058 / +0.170 ± 0.052 |

0 invalid outputs anywhere; max user CPU 4.75 s. Test 16, 7, 20 untouched (no knob or move helped them; byte-identical).
Expected on judge test 3: A about +0.1 %, B about +0.2 % (stand-ins over-respond on constrained families; I would budget 2/3
of the stand-in number), i.e. B ~ +0.07 points per test-3 instance, ~+0.35 points over the 5 test-3 instances of the final 100.

## Deliverable A
`fleet/c03/sol_c03.cpp` = `sol_final_r2.cpp` + patch (`fleet/c03/mkc03.py`, diff `fleet/c03/sol_c03.diff`): **63,524 B (+132 B)**,
md5 74c0b43cb395ac5e905b0b85c57abc07. Env knobs unchanged (SEED / TL / MAXIT).

```
int c3F=0;{int t=0;for(int i=0;i<n;i++)t+=lo[i]==hi[i];c3F=midF&&n>=350&&t*40>=n&&m<=2*n;}   // raw windows, right after midF
int tourK=scanDef||c3F?3:2;                       // 3-way tournament for segment / swap start (was 2-way on midF)
if(midF){...;if(c3F)pHB=72,pHS=28;}               // swap heat-bath share 18 % -> 28 %
MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}if(c3F)adA1*=2;   // final acceptance target x2
```
Detector: midF (25 % full windows, mean window 0.1 N, M >= 0.5 N) and n >= 350 and >= 2.5 % pinned agents (l == r in the input)
and M <= 2N. Judge-decoded pinned fractions: tests 3, 16: 3.3 %; 9, 18, 22: 0.4 %; all other tests 0 (or small N). On the
stand-ins it fires on p03 only (all 20 p03 files) and on no file of the other 16 large families, p16, p07, p20 or the small set.

### Identity (MAXIT=300000 SEED=37, `tools/` + ident.sh): 158 files byte-identical to r2
64 large stand-ins of the 16 other families (fleet/ref inst), 60 small/tight/pinned files (fleet/ref small set), p07_s1..8,
p20_s1..8, p16_s1..16, statement samples s1/s2. Only p03 files differ. Test 16 is deliberately left identical (see below).

### Measured gain on test-3 stand-ins (TL 4.75, referee protocol: base, cand, base2, cand2 at once, one per core)
| run | instances | jobs | gain cand-base | both copies | floor b2-b | floor c2-c | invalid | max CPU |
|---|---|---|---|---|---|---|---|---|
| val1 (gate n>=200 build, same p03 code path) | fresh p03_s9..16 | 24 | +0.174 ± 0.052 | +0.183 ± 0.026 | -0.011 ± 0.058 | +0.006 ± 0.053 | 0 | 4.74 |
| val2 (final file) | fresh p03_s9..24, new seeds | 48 | **+0.159 ± 0.040** | **+0.143 ± 0.024** | +0.056 ± 0.038 | +0.025 ± 0.041 | 0 | 4.74 |

`ref.sh fleet/c03/sol_c03.cpp` (default, 68 large stand-ins x 1 seed, baseline = r2): family 03 +0.330 ± 0.207 (both copies
+0.233 ± 0.162, n = 4); TOTAL +0.041 ± 0.032 (both copies +0.006 ± 0.021); 0 invalid; max user CPU 4.75 s. The other 16
families run the identical code path (byte-identical at fixed MAXIT), so their per-family numbers (04 -0.152 ± 0.062,
18 +0.178 ± 0.087, ...) are timing noise (`res/ref_default.log`).

Speed robustness (CPU clock, p03_s1..8 x 3 seeds, 24 pairs, final file): TL 3.2 s +0.264 ± 0.071; TL 6.4 s +0.108 ± 0.047.
The gain is a relaxation speed-up: it shrinks with more time (TL 4.75 -> 60 s on p03 is worth +0.72 %).
Expected transfer to judge test 3: +0.1 to +0.2 % (about +0.03 to +0.07 points per test-3 instance; 5 such instances in the
final 100). Test 3 is one of the most time-sensitive judge tests, so the transfer should be at least as good as on p03, but
stand-ins over-respond on constrained families; I would budget +0.1 %.

## Larger variant B: + heat-bath exchange of equal-length segments (`sol_c03b.cpp`, `mkc03b.py`)
`sol_c03b.cpp` = A + in the swap branch, when c3F: 20 % of swap moves become a heat-bath exchange of two equal-length segments
(L = 2 or 3, non-adjacent, anywhere in the order subject to windows and precedence; nobody else shifts), swap share 34 %.
**+1,736 B over r2 (65,128 B: over the 64,000 limit on the unminified r2; needs ~1.2 KB of the minifier's savings)**,
md5 099e19a7c33b89893a2ac4effa131f7b. Segment exchange was never active at n >= 200 before (pBx = 0 there, Metropolis only).
- Screen vs A (p03_s1..8 x 4 seeds, 32 pairs): 20 % of swap moves at swap share 28 % +0.046 ± 0.042; 40 % +0.065 ± 0.039;
  20 % at swap share 34 % +0.110 ± 0.044 (chosen). Swap share 34 % alone: -0.022 ± 0.034.
- Fresh validation vs A (referee protocol, p03_s9..24 x 3 new seeds, 48 jobs): **+0.094 ± 0.040**, both copies
  **+0.106 ± 0.024**, floors -0.016 ± 0.035 / +0.008 ± 0.037, 0 invalid, max CPU 4.75 s.
- Fresh validation vs r2 directly (referee protocol, p03_s9..24 x 3 new seeds, 48 jobs): **+0.280 ± 0.035**, both copies
  **+0.273 ± 0.029**, floors -0.039 ± 0.037 / -0.053 ± 0.031, 0 invalid, max CPU 4.75 s.
- Speed robustness vs r2 (CPU clock, p03_s1..8 x 3 seeds, 24 pairs): TL 3.2 s +0.280 ± 0.058; TL 6.4 s +0.170 ± 0.052.
- Correctness: full state recomputation after each of ~1,700 exchanges per run (p03_s1, p03_s9, 3M iterations): 0 mismatches.
- Identity: the same 158 non-class files byte-identical to r2 (the extra `rnk` draw sits behind c3F).
- Validity: 152 short runs (all 24 p03 files, TL 0.25 / 0.6 s, 2-3 seeds) 0 invalid; both files compile with
  `g++ -O2 -std=c++20` and `-std=gnu++20`; statement samples 14.0714859355 + 0.1836316438 = 14.2551175793.
- Neighbours of B (vs B, p03_s1..8 x 4 seeds, 28 pairs): L in {2,3,4} +0.028 ± 0.040; L = 2 only -0.060 ± 0.044; 10 % of swap
  moves +0.049 ± 0.039; 30 % -0.011 ± 0.040. Plateau; B kept.
- B's settings on p16 (gate forced, p16_s1..8 x 4 seeds, 32 pairs): +0.040 ± 0.030 -> test 16 stays excluded.
- Time curve (p03_s1..4 x seeds 1001/1002, CPU clock): B@60 s vs B@4.75 +0.478 ± 0.120; B@4.75 vs r2@4.75 +0.312 ± 0.132;
  r2@60 vs r2@4.75 +0.791 ± 0.083; B@60 vs r2@60 +0.060 ± 0.071. B is a pure speed-up: both reach the same level at 60 s, and
  B covers about 40 % of the 4.75 -> 60 s gap (`res/tcurveB.tsv`).
- What the larger version buys: B - A = +0.094 ± 0.040 (both copies +0.106 ± 0.024) for +1,604 B. The block could be golfed
  by ~300 B (shared V-lookup macro, merged loops) if bytes are tight.

## Step 0: headroom (1 seed, CPU clock), gain over TL 4.75 with (S, risk, cost) terms
| inst | TL 60 | TL 300 |
|---|---|---|
| p03_s1 | +0.879 (+0.287 +0.604 -0.013) | +0.922 (-0.122 +0.876 +0.167) |
| p03_s2 | +0.723 (+0.132 +0.512 +0.078) | +0.778 (+0.319 +0.421 +0.039) |
| p03_s3 | +0.484 (+0.197 +0.320 -0.033) | +0.971 (+1.061 -0.186 +0.096) |
| p03_s4 | +0.778 (+0.248 +0.718 -0.189) | +1.150 (+0.425 +0.730 -0.005) |
| p16_s1..4 | +0.356 +0.240 +0.081 +0.173 | +0.356 (identical order) +0.269 +0.049 +0.108 |
| p07_s1..4 | +0.004 +0.330 +0.202 +0.058 | - |
| p20_s1..4 | 0 0 0 0 (identical orders) | - |

Test 3: +0.72 % at 60 s, +0.96 % at 300 s. Test 16: converged by 60 s (+0.2 %). Test 20: converged. Test 7: +0.15 % at 60 s,
but no knob moves it at 4.75 s (sweep 8 below).

## Class facts found
- Move statistics, p03 at 4.75 s: 24.4M iterations, 587k accepted (2.4 %); heat-bath insertion 20M calls, 525k accepted,
  3.3 candidates above the cut per call; swaps 4.4M calls, 62k accepted. Sampling profile: 67 % insertion kernel, 28 % swap
  kernel, ~1 % bookkeeping (glue, harvest, rebuilds) -> no overhead to cut.
- The adaptive controller holds T almost constant (2.3e-4 -> 1.8e-4 on p03) while the acceptance rate falls from 7.6 % to
  0.6 %: the run is an aging glass at fixed T plus a 3 % quench. T stays inside the clamps (never at thi).
- Only 19-21 of 366 non-pinned windowed agents sit on a window wall in finished orders (5 %); the short insertion reach comes
  from those plus the 17 pinned agents (~5 % blockers per position).
- 4.75 s vs 300 s orders share 46 % of arcs. Full-window agents move 47 positions on average, windowed ones 8.7. The 300 s gain
  sits in arcs touching full-window agents on 2 of 4 instances (+1.0, +1.2 %) and is mixed on the other two.
- Finished 4.75 s and 300 s orders are exactly optimal for: Hungarian reshuffle of all isolated full-window slots, 10 random
  n/3 non-adjacent position sets, and an LP/min-cost-flow re-insertion of ALL full-window chains into any backbone gap under
  the window prefix-count constraints (gain 0.000 % in every case). The remaining gap is joint (backbone + free agents), not a
  polishable sub-problem.
- Bounds (p03_s1, 300 s order): arc part 0.5138; window-compatible assignment bound 0.5855 (+7.2 %); unconstrained +11.1 %;
  cost 0.75 % above the Smith minimum. The relaxations are too weak to say how far the optimum is.
- Glue (arc-persistence bonus) is worth 0.72 % on p03 (`noglue` -0.716 ± 0.077) but only 0.05 % on p16.

## Screens (paired, 4 p03 + 4 p16 stand-ins x 3 seeds unless noted; columns p03 | p16; knob build `tools/knob.diff`)
Null comparisons: SKIP=128 on p16 and SKIP=0 on p03 change nothing (already the default there): +0.063 ± 0.039 and
-0.022 ± 0.115, i.e. the floor of a 12-pair cell is about ±0.1 (shared baseline runs).

Sweep 1: skip-insertion on p03 -0.219 ± 0.096 | (skip off on p16 +0.023 ± 0.044); skip 26 +0.026 ± 0.104 | +0.056 ± 0.061;
final acceptance x1.6 +0.120 ± 0.087 | +0.111 ± 0.053; x0.6 -0.088 ± 0.105 | +0.002 ± 0.053; initial acceptance x1.4
-0.047 ± 0.076 | +0.089 ± 0.038; x0.7 -0.004 ± 0.086 | +0.040 ± 0.046; glue off -0.716 ± 0.077 | -0.047 ± 0.039; glue x2
-0.054 ± 0.071 | -0.060 ± 0.057; swaps 28 % +0.064 ± 0.105 | -0.004 ± 0.053; swaps 10 % -0.141 ± 0.066 | -0.005 ± 0.043;
quench 8 % -0.027 ± 0.103 | +0.064 ± 0.037; 4 % Metropolis moves (3-cycles, block exchange...) +0.016 ± 0.070 | +0.077 ± 0.036;
lenMax 15 -0.022 ± 0.106 | -0.017 ± 0.045; lenMax 50 -0.031 ± 0.088 | -0.008 ± 0.036; base x0.8 -0.017 ± 0.087 | +0.059 ± 0.055.

Sweep 2 (glue): GB x0.5 -0.164 ± 0.069 | +0.081 ± 0.034; x0.75 +0.026 ± 0.115 | +0.067 ± 0.055; x1.4 -0.073 ± 0.082 |
-0.021 ± 0.044; off-fraction 0.03 +0.077 ± 0.072 | +0.112 ± 0.054; 0.12 +0.096 ± 0.062 | +0.022 ± 0.051; 0 +0.076 ± 0.095 |
-0.029 ± 0.044; threshold 0.3 +0.109 ± 0.074 | -0.049 ± 0.043; 0.55 -0.078 ± 0.085 | -0.031 ± 0.049; ema decay 0.95
-0.274 ± 0.098 | +0.040 ± 0.040; 0.8 -0.019 ± 0.073 | -0.047 ± 0.033; samples 100 -0.163 ± 0.115 | -0.005 ± 0.043;
400 +0.047 ± 0.100 | +0.005 ± 0.044; start 0.05 +0.050 ± 0.101 | -0.019 ± 0.053; start 0.2 -0.132 ± 0.115 | +0.058 ± 0.057;
update step 0.025 +0.061 ± 0.077 | +0.027 ± 0.045; 0.1 -0.055 ± 0.099 | +0.058 ± 0.053.

Sweep 3 (selection): 3-way tournament +0.073 ± 0.079 and +0.130 ± 0.058 (two cells, same setting) | -0.020 ± 0.032,
-0.020 ± 0.040; tournament on half the moves -0.085 ± 0.058 | +0.052 ± 0.040; bad-arc segment picking (pickCut) 9 tries
-0.133 ± 0.076 | +0.027 ± 0.048; 24 tries -0.191 ± 0.067 | -0.070 ± 0.047; 9 tries at 90 % -0.151 ± 0.078 | +0.090 ± 0.037;
swaps 24 % -0.001 ± 0.078 | +0.027 ± 0.029; final acceptance x1.3 +0.026 ± 0.050 | +0.045 ± 0.033; x2 +0.080 ± 0.059 |
+0.101 ± 0.036.

Sweep 4: 3-way +0.011 ± 0.091 | +0.047 ± 0.029; 4-way -0.067 ± 0.095 | -0.049 ± 0.052; 6-way -0.141 ± 0.052 | -0.071 ± 0.042;
8-way -0.206 ± 0.083 | -0.160 ± 0.051; swaps started from a full-window agent 30 % -0.016 ± 0.089 | -0.061 ± 0.038, 60 %
-0.351 ± 0.078 | -0.004 ± 0.041; length-1 insertions started from a full-window agent 20 % +0.061 ± 0.092 | -0.029 ± 0.031,
50 % -0.066 ± 0.119 | -0.051 ± 0.058; combo 3-way + accept x2 + swaps 28 % (`t4a2s`) +0.167 ± 0.058 | +0.028 ± 0.036.

Sweep 5 (p03_s1..8 x 3 seeds = 24 pairs): t4a2s +0.202 ± 0.060; accept x2 + swaps 28 % +0.107 ± 0.053; 3-way + swaps 28 %
+0.038 ± 0.058; swaps 28 % alone +0.007 ± 0.061; t4a2s with swaps 32 % +0.180 ± 0.049.
Sweep 6 (24 pairs): t4a2s (= c0) +0.257 ± 0.054; with accept x3 +0.183 ± 0.053; x2.5 +0.238 ± 0.065; initial accept x1.2
+0.220 ± 0.059; glue off-fraction 0.12 +0.147 ± 0.052; glue threshold 0.3 +0.176 ± 0.068; quench at 0.35 T +0.265 ± 0.040.

## Structural moves tried (all against c0 on p03_s1..8 x 3 seeds, 24 pairs)
- Swap-then-relax (after each accepted swap, the next two moves are heat-bath re-insertions of the two swapped agents):
  -0.056 ± 0.055 vs c0 (alone on the baseline: +0.087 vs base).
- Double insertion (exchange x, y, then each agent lands in the best gap near the other's old place; heat-bath over the whole
  family with weight e^{F_swap/T} Z_x Z_y, exact incremental state checked against full recomputation): accepted 0.5 % per
  attempt with a random partner (swap heat-bath: 3.1 %). 20 % of swap moves: +0.008 ± 0.055; 50 %: -0.097 ± 0.052.
- Free-agent targeting (above): negative. Quench length 6 % -0.049 ± 0.062, 1.5 % -0.010 ± 0.045; lenMax 20 +0.034 ± 0.051,
  40 -0.028 ± 0.051; glue x1.2 -0.005 ± 0.051.
- Swap distance cap: 40 positions -0.277 ± 0.045, 100 positions -0.112 ± 0.053: long-range swaps (full-window agents across
  the whole order) carry real value on this class.
- Swap starters: redraw a full-window starter 50 % -0.102 ± 0.063, 100 % -0.002 ± 0.055; starter = worst of 3 random
  full-window agents for 25 % / 50 % of swaps -0.137 ± 0.056 / -0.146 ± 0.053 (worst of 5: -0.083 ± 0.064; with swaps 34 %:
  -0.197 ± 0.040). The 3-way tournament over all agents is the best selection found.
- Swap share on top of c0 (32 pairs, p03_s1..8 x 4 seeds): 34 % -0.022 ± 0.034, 40 % -0.049 ± 0.040, 46 % -0.037 ± 0.044
  (an earlier 24-pair cell had 34 % at +0.122 ± 0.062: noise). Controller window 4096 -0.038 ± 0.042.

## Test 16 and the small tests
- p16: every knob within noise (sweeps 1-4); with the combo on fresh p16_s5..12 x 3 seeds (referee protocol) +0.003 ± 0.026,
  both copies +0.015 ± 0.017. Test 16 converges by 60 s with +0.2 % headroom. Gate therefore excludes it (n >= 350).
- p07 (test 7, N = 127), 8 instances x 3 seeds, 24 pairs each: runs 1 +0.008 ± 0.017; runs 3 -0.008 ± 0.021; adaptive
  controller on -0.021 ± 0.028 (with 1 run -0.008 ± 0.029); glue on -0.009..+0.005; midF move mix +0.032 ± 0.019;
  swaps 18 % +0.013 ± 0.019; 3-way tournament -0.027 ± 0.022. Nothing; tests 7 and 20 are untouched (byte-identical).

## Planted test (coordinator steer: is confinement to the feasible set costing the search?)
S/R/O/pin/L0/B of p03_s1, s2, s5 kept; windows (25 % full, u2 extents w = 0.1N), 17 pins and 469 precedence pairs (span N)
regenerated around pi* = the best of 2-4 unconstrained 60 s runs (`tools/plant/mkplant.py`, seeds 99/98/97). pi* is feasible
and scores 37.744 / 37.357 / 37.409. Gap to pi* at TL 4.75 s, 100 ln(pts/pi*), 4 seeds per instance (12 runs per solver):
| solver | mean gap | runs that reach pi* exactly | worst |
|---|---|---|---|
| r2 (hard windows) | -0.483 % | 3/12 | -1.815 % |
| A | -0.145 % | 7/12 | -0.442 % |
| B | -0.048 % | 9/12 | -0.243 % |
| r2 at TL 60 (planted s1 only) | 0 | 4/4 | 0 |

On this class the confinement cost is about 0.5 % for r2 at 4.75 s, is not persistent (60 s recovers it) and B recovers ~90 %
of it; a soft-window sampler has at most ~0.05 % left on planted instances. The natural-instance headroom at 300 s is not a
funnel around the optimum and is not probed by this test.

Soft-window proxy on natural p03 (relax-then-repair, `tools/relax.diff` on the CPU-clock B): non-full windows widened by k
positions (pins become width 2k+1; precedence stays hard; no record kept while relaxed) for the first fraction f of the run,
then the true windows are restored and the order repaired by an order-preserving EDD greedy (fallback: record), then hard
mode as today. Against B (p03_s1..8 x 3 seeds, 24 pairs): k3 f0.15 +0.046 ± 0.046; k3 f0.3 -0.069 ± 0.050; k8 f0.15
-0.015 ± 0.050; k8 f0.3 -0.221 ± 0.038; k20 f0.15 -0.084 ± 0.038; k20 f0.3 -0.224 ± 0.041. The loss grows with the amount of
relaxation; the repair (back to about the start-of-run quality) costs more than the freedom buys. A penalty-annealed sampler
was not built for this class on this evidence plus the planted result.

## Segment exchange outside the gate (coordinator request after B was taken into r3)
Arms (`mkseg.py`): seg20 / seg10 = r2 + the segment-exchange heat-bath on 20 % / 10 % of swap moves in every family, nothing
else changed; B everywhere = B with c3F = 1 (3-way tournament, final acceptance x2 for n >= 200, swap share 34 % on midF
families, segment exchange 20 %). `ref.sh` default against r2 (68 jobs, 1 seed, both-copies gain per family, n = 4 each):

| family | seg20 (move alone, 20 %) | seg10 (move alone, 10 %) | B everywhere |
|---|---|---|---|
| 03 | -0.051 ± 0.122 | +0.067 ± 0.096 | +0.337 ± 0.103 |
| 17 | -0.028 ± 0.020 | +0.031 ± 0.060 | +0.176 ± 0.134 |
| 09 | -0.032 ± 0.053 | +0.000 ± 0.034 | +0.091 ± 0.035 |
| 04 | +0.084 ± 0.034 | -0.050 ± 0.035 | +0.072 ± 0.022 |
| 18 | -0.018 ± 0.068 | +0.001 ± 0.059 | +0.041 ± 0.053 |
| 05 | +0.000 ± 0.057 | -0.027 ± 0.032 | +0.033 ± 0.122 |
| 21 | -0.030 ± 0.024 | -0.010 ± 0.018 | +0.023 ± 0.006 |
| 13 | +0.023 ± 0.014 | -0.003 ± 0.009 | +0.010 ± 0.005 |
| 22 | -0.003 ± 0.066 | +0.049 ± 0.069 | -0.016 ± 0.056 |
| 14 | +0.039 ± 0.027 | -0.050 ± 0.045 | -0.042 ± 0.034 |
| 12 | +0.023 ± 0.010 | -0.020 ± 0.024 | -0.062 ± 0.023 |
| 25 | +0.074 ± 0.038 | -0.057 ± 0.040 | -0.073 ± 0.078 |
| 06 | -0.083 ± 0.030 | -0.015 ± 0.064 | -0.096 ± 0.071 |
| 02 | -0.020 ± 0.039 | +0.055 ± 0.082 | -0.137 ± 0.096 |
| 15 | -0.041 ± 0.087 | -0.009 ± 0.101 | -0.383 ± 0.043 |
| 23 | +0.036 ± 0.171 | -0.026 ± 0.245 | -0.434 ± 0.190 |
| 10 | +0.030 ± 0.098 | -0.089 ± 0.087 | -0.531 ± 0.098 |
| TOTAL | +0.000 ± 0.016 | -0.009 ± 0.018 | -0.058 ± 0.031 |

(seg10 run: its duplicate floor cand2-cand was -0.064 ± 0.022, more than 2 se, so treat it as noisy.) Validity: 0 invalid in all
three runs and in 166 short runs on the small/tight/pinned set, p07, p20, samples and five large families; max CPU 4.75 s.

Families outside the referee set (CPU clock, 8 instances x 3 seeds, 24 pairs, vs r2): p16 seg20 -0.019 ± 0.030, seg10
+0.002 ± 0.026, B everywhere +0.054 ± 0.028; p07 +0.009 ± 0.029, +0.026 ± 0.025, +0.025 ± 0.022; p20 -0.003 ± 0.003, 0.000,
-0.003 ± 0.003.

Fresh files (p04/p17/p09/p22 s5..8 x 3 seeds, 12 pairs, base2 = second baseline arm as floor):
p04 B everywhere -0.082 ± 0.038, seg20 -0.138 ± 0.039 (floor -0.059 ± 0.049): the referee-run signal on 04 reverses.
p09 B +0.066 ± 0.038, seg20 -0.063 ± 0.033 (floor -0.048 ± 0.051). p17 B +0.099 ± 0.060, seg20 +0.061 ± 0.061 (floor
+0.055 ± 0.063). p22 B +0.059 ± 0.029, seg20 +0.059 ± 0.045 (floor +0.007 ± 0.044).
Verdict: no family outside test 3 reaches +0.08 % resolved on fresh files; the move alone is neutral everywhere (TOTAL
+0.000 ± 0.016), and B's mobility settings cost the loose families 10/15/23 0.4-0.5 %. Closest: 9/22 with B settings (pooled
about +0.06 ± 0.025, below the line); I would not gate anything new on this.

## Reproduce
```
cd cf2291A
python3 fleet/c03/mkc03.py  sol_final_r2.cpp sol_c03.cpp    # A, md5 74c0b43cb395ac5e905b0b85c57abc07
python3 fleet/c03/mkc03b.py sol_final_r2.cpp sol_c03b.cpp   # B, md5 099e19a7c33b89893a2ac4effa131f7b
```
Selection used only p03_s1..8 (and p16_s1..8); every claimed number for A and B comes from p03_s9..24, which were not used to
choose anything. Instances: `fleet/pv3/gen6.py OUT 500 469 0.25 0.848 0.850 pin=0.0333 OP=logu R=band:0.02:0.98 qmean=54.2 seed=S`
(p03_sS), `... 200 234 0.25 0.836 0.842 pin=0.0333 qmean=49.2 seed=S` (p16_sS). Tools in `tools/`: `pool.py` (one job per core,
pinned), `pair.py` (referee protocol on any instance list), `cmp.py`, `mkjobs.py`, knob builds as diffs against the CPU-clock r2
(`knob.diff`, then `knob3_di.diff`, `knob4.diff`, `knob5_ss.diff`, `knob6.diff`; `prof.diff` = sampling profiler), probes
`lap.py`, `freeflow2.py`, `bound.py`, `anal.py`, `headroom.py`. Raw per-run rows in `res/`.

## Not done / next
- The judge has never seen either variant; one judge draw of B (or A if bytes forbid) is the real test. Test 3's judge score
  moved +4.3 % from 0.2 to 4.6 s, so a relaxation speed-up should transfer.
- Larger moves aimed at the slow variable (where full-window agents sit) did not pay: double insertion and free-agent-targeted
  starts were null or negative; LP/Hungarian polish finds nothing on finished orders. A 3-cycle heat-bath was not built.
- Test 16 and test 7 have 0.15-0.2 % headroom at 60 s, but nothing at 4.75 s moved them.
