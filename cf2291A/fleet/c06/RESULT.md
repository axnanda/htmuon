# fleet/c06: family specialist for SYM (judge tests 6 and 19)

Status: in progress (first checkpoint 16:03 UTC). Baseline: `cf2291A/sol_final_r2.cpp` at TL 4.75 s, CPU clock
(`wallSlack=100`). All gains are 100·ln(cand/base), paired per job, mean ± se over jobs, 4 arms at once, one per core.

## Instances
- pv3 generator (`fleet/pv3/gen6.py`, `specs_v3.txt`): p06 (N 500) and p19 (N 319), seeds 1-12 each (s1-s4 = stand-ins,
  s5-s12 fresh). `p06_s1` is byte-identical to `fleet/ref/inst/p06_s1.txt.xz`.
- Structure (`tools/comm.py`): the top eigenvector of the double-centred S+S^T splits every instance into two communities
  with no ambiguity (|v_i| min 0.039-0.052 vs 1/sqrt(N) 0.045-0.056). Mean S within / between = 50.7 / 6.4 or the reverse.
  The sign of the 2x2 block matrix is random per instance: **half the stand-ins are assortative (type W: runs of one
  community), half anti-assortative (type A: the path alternates communities)**. `types.txt`: 1 = W, 2 = A.
  W: p06 s1 s2 s5 s7 s9 s11, p19 s1 s3 s5 s7 s8 s10. A: the other twelve.
- Within a community S_ij and S_ji are independent (the 0.63 symmetry is entirely the block structure), so reversal has
  nothing class-specific to offer.

## Step 0: headroom (sol_final_r2, CPU clock; 4.75 s = mean of 4 seeds; 60 s and 300 s one seed each)
| inst | type | 4.75 s pts (seed sd %) | 60 s gain [S E C] | 300 s gain [S E C] |
|---|---|---|---|---|
| p06_s1 | W | 38.443 (0.10) | +0.413 [-0.12 +0.66 -0.13] | +0.311 [+0.32 -0.11 +0.10] |
| p06_s2 | W | 38.471 (0.10) | +0.261 [+0.24 -0.07 +0.09] | +0.364 [-0.01 +0.46 -0.09] |
| p06_s3 | A | 37.738 (0.13) | +0.318 [+0.18 +0.17 -0.03] | +0.317 [+0.54 +0.08 -0.30] |
| p06_s4 | A | 38.552 (0.18) | +0.320 [+0.10 +0.36 -0.15] | +0.161 [+0.36 -0.24 +0.04] |
| p19_s1 | W | 40.208 (0.13) | +0.262 [+0.66 -0.27 -0.13] | +0.147 [+0.55 -0.19 -0.21] |
| p19_s2 | A | 39.838 (0.05) | +0.066 [+0.19 +0.08 -0.20] | +0.152 [-0.10 +0.20 +0.05] |
| p19_s3 | W | 40.208 (0.24) | +0.230 [+0.13 -0.07 +0.17] | +0.470 [+0.02 +0.12 +0.33] |
| p19_s4 | A | 40.198 (0.14) | +0.058 [-0.36 +0.42 -0.01] | +0.141 [-0.15 +0.18 +0.11] |
| **p06 mean** | | | **+0.33** | **+0.29** |
| **p19 mean** | | | **+0.15** | **+0.23** |

The class is close to converged on the stand-ins: 4.75 → 300 s is +0.29 % (p06) and +0.23 % (p19), no dominant term.

## Community structure is already solved by the annealer (stand-ins)
- Crossings over a 4.75 s run (`tools/mk_trace.py`, p06_s1, type W): 252 at the start, 17-19 by el = 0.05, then flat at
  16-18 to the end. 300 s: 15 (p06_s1), 16 (p06_s2). Type A at 4.75 s and at 300 s: same-community arcs = |nA - nB| - 1
  (33 on p06_s3, 27 on p06_s4), the structural minimum.
- **Exact community merge DP** (`tools/mdp.py`): keep each community's subsequence, re-interleave the two optimally
  (DP over (i, j, last community), exact cost, windows and cross-community precedence, objective S/(Q+G) - 0.002 R - C/B).
  It returns the input order unchanged on every output tried (0.1 s, 0.3 s, 0.5 s, 4.75 s; types W and A). Sanity check:
  with S = R = 0 it finds a feasible interleaving with lower cost (C/B 0.71345 -> 0.71119), so the DP works; the
  interleaving and the within-community orders are simply co-adapted.
- What forces the crossings (type W, r2 4.75 s, p06_s1 / p06_s2): with windows and precedence 17 / 18; no windows 10 / 13;
  no precedence 13 / 15; neither 9 / 8. Cost alone forces about 8.
- Whole runs cannot move (windowed members and precedence): median mobility 1-2 positions, 0-1 runs per instance can
  jump the neighbouring run. Run-level moves or larger segment caps cannot help.

## Screens (paired vs r2, 4 arms per job, TL 4.75 CPU; env-knob build `tools/mk_knob.py`, active only when the detector fires)
| screen | instances x seeds | arm | gain % |
|---|---|---|---|
| s1 type-A move mix | A x 2 | odd lengths -> even (KLEN=1) | -0.067 ± 0.031 |
| | | 3 -> 2, long odd -> even (KLEN=2) | +0.060 ± 0.029 |
| | | 3 -> 2 only (KLEN=3) | +0.023 ± 0.041 |
| s5 replication (seeds 1003-4) | A x 2 | KLEN=2 | -0.029 ± 0.037 |
| | | KLEN=2 + HB swap share 20 | -0.018 ± 0.043 |
| | | HB swap share 20 | +0.005 ± 0.038 |
| s2 contrast homotopy (soften communities early, V -= h(blockmean - mean)/den) | W x 2 | h 0.5 -> 0 by el 0.3 | -0.003 ± 0.041 |
| | | h 1.0 -> 0 by 0.3 | -0.095 ± 0.040 |
| | | h 0.5 -> 0 by 0.6 | -0.045 ± 0.031 |
| s4 extra contrast (h < 0) | W x 2 | h -0.3 -> 0 by 0.5 | -0.025 ± 0.048 |
| | | h -0.8 -> 0 by 0.5 | -0.034 ± 0.039 |
| | | h -0.3 -> 0 by 0.9 | -0.015 ± 0.032 |
| s3 calibration | all x 1 | base x0.75 | +0.006 ± 0.029 |
| | | base x1.33 | -0.086 ± 0.038 |
| | | acceptance targets x1.5 | -0.052 ± 0.047 |
| s7 cost weight on p19 (n < 350: no λ today) | p19 x 2 | λ = 0.405 (looseF value) | -0.005 ± 0.032 |
| | | λ = 0.25 | +0.040 ± 0.033 |
| | | λ = 0.6 | -0.136 ± 0.033 |
| s8 cost weight on p06 (looseF, λ = 0.405 today) | p06 x 2 | λ off | -0.073 ± 0.050 |
| | | λ = 0.25 | -0.039 ± 0.040 |
| | | λ = 0.6 | -0.115 ± 0.035 |

## Bisect of the test-6 judge ledger
Judge (seedlog): v1 (sprobe, time-based TL 4.40) 38.387; r1 (merge v3, det) 38.382; rounds 2-6 all ran ONE v5-family base on
test 6 (fingerprint row b1 26, b2 13): r2 38.112 (seed 2, mul 0.943, 3.9 s), r3 38.167 (seed 3, mul 1.069, 4.75 s),
r4 38.171 (seed 4, mul 0.846, 3.6 s), r5 38.250 (seed 5, mul 1.069, 4.75 s), r6 38.265 (seed 6, **variant 16 = gap60 off**,
mul 1.069, 4.56 s).
- Code paths that differ between v3 and v5 on test 6: px13 (`dcb`, dropped in v4) and gap60 (added in v5). gls and the
  mid gate need < 60 % full windows (test 6 has 80 %). px13 replaces `base` only when the double-centred spread is < 0.9 of
  the raw one, i.e. with additive (row/column) structure; the judge's sprobe1 read a = 0 (additive share < 1.5x iid) on
  every test, so px13 cannot fire on test 6. gap60 is off in r6 and off in r2 (gapsym gate).
- So no code path explains 38.385: v1/v3 (2 draws) vs the gap60-off draw = 0.31 ± 0.17 % (1.8 sigma, per-draw sd about
  0.14 % from the v5-family spread). gap60 on vs off on the judge: 4 draws 38.11-38.25 vs 38.265, consistent with the
  stand-in sign (gapsym +0.031 ± 0.008).
- Stand-ins (24 jobs, seed 1001, all 24 instances): r2 beats ld by 0.090 ± 0.025, v5 by 0.180 ± 0.037, v3 by
  0.172 ± 0.045 (p06 0.236 ± 0.044). Same on the structure variants below (12 jobs): v3 -0.247 ± 0.041, v5 -0.307 ± 0.051,
  ld -0.127 ± 0.052. No stand-in reproduces "v3 beats later builds on test 6".
- The judge draw worth spending: **r2 itself with a fresh seed on test 6** (it already has gap60 off; if it lands near
  38.38 the old gap was gap60 plus luck, if near 38.2 something the stand-ins miss is real). An old variant would only
  re-test a code path that cannot act on test 6.

## Time curve: is the stand-in as hard as the judge's test 6? (g4, CPU clock, 0.2 s x 4 seeds vs 4.6 s x 2 seeds)
| set | gain 0.2 -> 4.6 s % | judge |
|---|---|---|
| p06 type A (6 inst) | +4.30 ± 0.14 | test 6: +5.28 |
| p06 type W (6) | +3.61 ± 0.13 | |
| p06 symmetric K=3 communities `clcs=3:0.7` (4) | +4.19 ± 0.26 | |
| p06 symmetric K=4 `clcs=4:0.7` (4) | +4.58 ± 0.48 (one instance +5.76) | |
| p06 2 communities + symmetric noise `clc=2:0.55 sym=0.15` (4) | +4.46 ± 0.08 | |
| p15 control (iid, N 481) | +3.31 ± 0.14 | test 15: +3.11 |
| p19 type A / W (6 each) | +2.01 ± 0.10 / +1.82 ± 0.04 | test 19: +1.06 |
| p19 K3 / K4 / sym-noise (4 each) | +2.14 / +2.41 / +1.86 | |
| p01 control (iid, N 321) | +2.00 ± 0.09 | test 1: +1.21 |

The judge's test 6 is steeper than any stand-in (the iid control at the same N matches the judge within 0.2), weakly
closer to type A or K = 4. Test 19 is flatter than every stand-in, like its iid control test 1. The 0.2 s judge reading
is a single timing-sensitive draw, so this is a hint, not a fit. Generator copy with the symmetric K-community option:
`tools/gen6c.py` (`clcs=K:A`).

## The one lead: the glue (persistent-successor) bonus is too strong on assortative instances
Glue = `GB·gw[u]` added to V[u][cand[u]] for agents whose successor has been stable (EMA >= gThr 0.343), on from el 0.1
to 1 - fU (0.886), GB = 0.3·base. Screens on the stand-ins (paired vs r2, by type; n = jobs):
| screen | arm | p06 W | p19 W | p06 A | p19 A | all |
|---|---|---|---|---|---|---|
| s10 (24 inst x 2 seeds) | glue off | -0.410 ± 0.059 | -0.187 ± 0.035 | -0.894 ± 0.062 | -0.552 ± 0.072 | -0.511 ± 0.047 (48) |
| | GB x0.5 | **+0.186 ± 0.049** | **+0.119 ± 0.037** | -0.106 ± 0.042 | -0.110 ± 0.087 | +0.022 ± 0.034 |
| | GB x1.5 | -0.147 ± 0.054 | -0.107 ± 0.049 | -0.029 ± 0.075 | -0.159 ± 0.051 | -0.111 ± 0.029 |
| s11 (24 x 2, seeds 1003-4) | gThr 0.45 (fewer glued edges) | +0.082 ± 0.041 | +0.019 ± 0.038 | -0.041 ± 0.051 | -0.058 ± 0.031 | |
| | gThr 0.25 | -0.006 ± 0.052 | -0.028 ± 0.039 | +0.003 ± 0.063 | -0.113 ± 0.042 | |
| | fU 0.05 (glue until el 0.95) | -0.024 ± 0.075 | -0.007 ± 0.042 | -0.007 ± 0.065 | +0.019 ± 0.063 | |
(n = 12 per cell.) Glue is worth 0.2-0.9 % here, more on type A; on type W a weaker glue is better, on type A the
current strength is best.

Fresh instances (pv3 seeds 13-36; 24 type W, 24 type A), r2 seeds 1001-1002:
| screen | arm | p06 W | p19 W | p06 A | p19 A |
|---|---|---|---|---|---|
| s13 fresh W (24 x 2) | GB x0.3 | +0.026 ± 0.037 | +0.113 ± 0.029 | | |
| | **GB x0.5** | **+0.062 ± 0.036** | **+0.172 ± 0.027** | | |
| | GB x0.7 | +0.032 ± 0.036 | +0.085 ± 0.024 | | |
| s14 fresh A (24 x 1) | GB x0.5 | | | -0.176 ± 0.051 | -0.059 ± 0.056 |
| | GB x0.7 | | | -0.053 ± 0.054 | +0.015 ± 0.030 |
| | GB x1.25 | | | +0.024 ± 0.039 | -0.083 ± 0.046 |
(n = 24 per W cell, 12 per A cell.) Pooled GB x0.5 on type W, stand-ins + fresh: p19 W +0.154 ± 0.022 (36 jobs),
p06 W +0.103 ± 0.030 (36 jobs). Type A keeps GB x1.

## Patch: `sol_c06.cpp` = sol_final_r2 + 520 bytes (`mk_c06.py`, `c06.diff`)
- Detector, inside the existing symmetric gate (`!gpSym`, i.e. corr(S_ij, S_ji) > 0.3; the judge reads this only on 6 and
  19): 12 power iterations on S+S^T centred by its grand mean (deterministic start `i*7919%13-6`, no RNG draw, no
  normalisation needed: values stay below 1e60), split agents by the sign of the vector, and set `cW` when
  mean S within - mean S between > sd(S) (assortative two-community S). Cost about 3M multiply-adds (a few ms at N 500).
- Change: `if(cW)GB*=.5;` (glue bonus halved on assortative instances). Nothing else.
- 63,912 bytes (limit 64,000; r2 is 63,392). md5 ef08e81ba1a5c5565a570260d61bc9ca. wallSlack 3.75, TL 4.75 as r2.
- The golfed detector classifies all 72 c06 instances exactly like the reference detector (double-centred, normalised,
  `tools/mk_knob.py`): 36 W, 36 A, 0 mismatches. On the structure variants it fires on the assortative-looking ones
  (K3 s2/s3, K4 s2, sym-noise s1/s2 on p06; K3 s2/s3, K4 s3, sym-noise s1/s3 on p19) and not on the others.

### Safety (CPU-clock builds, `MAXIT=300000 SEED=37`, `tools/ident.sh`)
- 68 ref instances (all 17 large families, `fleet/ref/inst`): 66 byte-identical; the 2 that differ are p06_s1 and p06_s2
  (type W stand-ins, where the patch fires).
- 60 small / tight / pinned instances (ref.py `small` set): 60 identical.
- 36 c06 type-A instances: 36 identical. 36 c06 type-W instances: 36 differ (intended). 0 invalid outputs anywhere.

(continued below as results come in)
