# fleet/c06: family specialist for SYM (judge tests 6 and 19)

Baseline `cf2291A/sol_final_r2.cpp`, TL 4.75 s, CPU clock (`wallSlack=100`). Gains are 100·ln(cand/base), paired per job,
mean ± se over jobs, all arms of a job at once (one per core). Runner `tools/arun.py` (ref.py protocol), analysis
`tools/ana.py`, `tools/ana4.py`, `tools/split.py`. Raw rows in `data/`.

## Bottom line
- **The class is nearly converged on the stand-ins.** 4.75 → 300 s: p06 +0.29 %, p19 +0.23 % (60 s: +0.33 / +0.15).
- **Structure.** Every stand-in splits exactly into two communities (top eigenvector of S+S^T). The sign of the block matrix
  is random per instance: half the instances are assortative (W: the path is runs of one community, 16-18 crossings),
  half anti-assortative (A: the path alternates, same-community arcs already at the minimum |nA-nB|-1 at 4.75 s). The
  annealer already solves this layout: an exact community merge DP finds 0 improvements on every output (0.1-4.75 s),
  softening or sharpening the community contrast early loses, whole runs are pinned by windows/precedence, crossing arcs
  sit at the 95-97th percentile of what is available. Within a community S_ij and S_ji are independent, so reversal and
  "symmetric" moves have nothing to exploit.
- **One resolved class-specific gain: halve the glue (persistent-successor) bonus on assortative instances.**
  Patch `sol_c06.cpp` = r2 + 520 bytes (63,912 B): detector inside r2's symmetric gate + `if(cW)GB*=.5;`.
  Validation on fresh seeds (4-arm protocol, 72 jobs, 24 fresh + 12 other type-W instances): **+0.066 ± 0.016 % (4.0 se),
  2+2 arms +0.073 ± 0.013**, floors -0.009 ± 0.019 / +0.005 ± 0.018, 0 invalid, max CPU 4.75 s. Also +0.112 ± 0.041 at
  TL 3.5 s and +0.097 ± 0.029 at TL 6.5 s, and +0.065 ± 0.023 (2+2) on assortative K3/K4/symmetric-noise variants.
  Clean confirmation on 26 never-used type-W instances (pv3 seeds 37-60, 52 jobs): cand-base +0.129 ± 0.023, **2+2 arms
  +0.094 ± 0.016 (5.9 se)** (the baseline-duplicate floor reads +0.063 ± 0.023 there, so quote the 2+2 number).
  Pooled 2+2 over both validations: **about +0.08 ± 0.01 % on assortative instances.**
  Type A: the patch does not fire (byte-identical); measured 2+2 -0.003 ± 0.034. Every other family byte-identical.
  **Class average: about +0.04 % if half the instances are assortative. Below the +0.15 % bar for the class; on
  assortative instances it is a resolved +0.08 %.** Ship only if the 520 bytes are cheap.
- **Nulls** (all with numbers below): type-A move mix, swap share, base scale, acceptance targets, cost weight λ (p06 and
  p19), contrast homotopy both signs, glue threshold/end/EMA/start, gap60 by type, pickCut/tournament, MG kernel, final
  quench, merge DP.
- **Test-6 ledger.** No code path explains v1/v3's 38.385: the only v3→v5 difference that acts on test 6 is gap60, and the
  judge's gap60-off draw (r6, variant 16) scored 38.265; px13 cannot fire (sprobe a = 0). v1/v3 vs gap60-off: 0.31 ± 0.17
  (1.8 sigma). On every stand-in and structure variant r2 beats v3 (by 0.17-0.25). The judge draw worth spending is r2
  itself with a fresh seed on test 6.
- **Stand-in fidelity.** The judge's test 6 is steeper from 0.2 to 4.6 s (+5.28 %) than any stand-in (type A +4.30, W
  +3.61, K3/K4/sym-noise +4.2-4.6), while the iid control at the same N matches the judge. Test 19 (+1.06) is flatter than
  every stand-in. Expect the stand-in numbers to transfer at about x0.7 (pv3's time-transfer factor for 6/19), and only on
  assortative instances.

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
| s12 misc (seeds 1003-4) | all x 2 | acceptance targets x0.8 | p06 A -0.090 ± 0.049, W -0.026 ± 0.069; p19 A -0.034 ± 0.042, W +0.047 ± 0.038 |
| | | MG kernel off (targets /1.24) | p06 A -0.082 ± 0.043, W +0.013 ± 0.040; p19 A -0.078 ± 0.039, W +0.075 ± 0.047 |
| | | final quench 6 pct (qF 0.06) | p06 A -0.044 ± 0.060, W -0.013 ± 0.022; p19 A -0.054 ± 0.033, W +0.097 ± 0.028 |
| s15 structural glue filter (no glue on crossing edges in W / on same-community edges in A) | fresh 48 x 1 | filter | p06 A -0.125 ± 0.059, W +0.043 ± 0.037; p19 A +0.016 ± 0.049, W +0.010 ± 0.060 |
| | | filter + GB x0.5 (both types) | p06 A -0.245 ± 0.057, W +0.050 ± 0.078; p19 A -0.021 ± 0.046, W +0.142 ± 0.040 |
| | | gThr 0.45 (both types) | p06 A -0.156 ± 0.052, W +0.056 ± 0.039; p19 A +0.065 ± 0.049, W +0.043 ± 0.045 |
(s12 and s15 cells: n = 12 per family x type.)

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

### Validation of the patched file (ref protocol: base, cand, base2, cand2 at once, one per core; CPU clock; TL 4.75)
Type-W instances: 24 fresh (pv3 seeds 13-36) + 12 stand-in/fresh (seeds 1-12), r2 seeds 1005-1006, 72 jobs (`v1_final`):
| set | n | gain cand-base | 2+2 arms | floor base2-base | floor cand2-cand |
|---|---|---|---|---|---|
| p06 W | 36 | +0.070 ± 0.025 | +0.091 ± 0.020 | -0.027 ± 0.031 | +0.015 ± 0.028 |
| p19 W | 36 | +0.063 ± 0.022 | +0.055 ± 0.016 | +0.010 ± 0.024 | -0.006 ± 0.022 |
| **total** | 72 | **+0.066 ± 0.016 (4.0 se)** | **+0.073 ± 0.013** | -0.009 ± 0.019 | +0.005 ± 0.018 |
44/72 wins, 0 invalid, max user CPU 4.75 s (all arms).
Type-A instances (patch inactive, only the detector runs), seed 1005, 12 jobs (`v2_finalA`): cand-base -0.049 ± 0.057,
2+2 arms -0.003 ± 0.034 (null, as expected).
The validated type-W gain is about half of the best screen cell (+0.13 to +0.17): the screens selected the best of three
strengths, so their numbers carry selection bias. The 24 fresh instances above were also the ones on which x0.5 was picked
(s13, other seeds), so a clean run on 26 instances never used before (pv3 seeds 37-60, r2 seeds 1021-1022, `v3_new`):
| set | n | gain cand-base | 2+2 arms | floor base2-base | floor cand2-cand |
|---|---|---|---|---|---|
| p06 W | 32 | +0.121 ± 0.028 | +0.085 ± 0.022 | +0.048 ± 0.029 | -0.024 ± 0.033 |
| p19 W | 20 | +0.143 ± 0.039 | +0.108 ± 0.024 | +0.087 ± 0.037 | +0.018 ± 0.027 |
| **total** | 52 | +0.129 ± 0.023 | **+0.094 ± 0.016** | +0.063 ± 0.023 | -0.008 ± 0.023 |
38/52 wins, 0 invalid, max user CPU 4.75 s. The baseline floor is 2.7 se off zero in this run, so the 2+2 estimate is the
one to use. Pooled 2+2: +0.08 ± 0.01 % on assortative instances, 0 on alternating ones.

Follow-ups (type W fresh instances, 1 seed, 24 jobs each; n = 12 per cell):
| screen | reference | arm | p06 W | p19 W |
|---|---|---|---|---|
| s16 | r2 | GB x0.5 | +0.129 ± 0.057 | +0.131 ± 0.038 |
| | r2 | GB x0.5 + gThr 0.45 | +0.074 ± 0.057 | +0.181 ± 0.028 |
| | r2 | GB x0.5 + glue end 0.8 (fU 0.2) | +0.078 ± 0.061 | +0.081 ± 0.038 |
| s17 | patch | glue EMA 0.85 | -0.044 ± 0.043 | +0.034 ± 0.057 |
| | patch | glue EMA 0.95 | -0.149 ± 0.046 | +0.027 ± 0.055 |
| | patch | glue start el 0.2 | -0.069 ± 0.046 | -0.015 ± 0.075 |
| s18 | patch | acceptance targets x1.2 | -0.015 ± 0.033 | +0.023 ± 0.032 |
| | patch | acceptance targets x0.85 | -0.027 ± 0.056 | +0.050 ± 0.048 |
| | patch | base x0.9 | -0.068 ± 0.041 | -0.001 ± 0.059 |
Nothing adds to GB x0.5.

Robustness on the structure variants where the detector fires (p06/p19 K3 s2 s3, K4 s2 / s3, sym-noise s1 s2 / s1 s3;
10 instances x 2 seeds, 4-arm protocol, `s19_variants`): cand-base +0.075 ± 0.038, 2+2 arms +0.065 ± 0.023, floors
+0.038 ± 0.046 / +0.019 ± 0.042, 0 invalid. The weaker glue also helps assortative structures other than the pv3 model.

gap60 by type (p06 only: gap60 needs looseF; 12 stand-in + 24 fresh p06 instances x seed 1009, `s20_gap60`):
re-enable on type A -0.015 ± 0.047 (n 18), re-enable on type W -0.024 ± 0.038 (n 18): the gapsym gate in r2 is right for
both types. The patch arm in the same run: p06 W +0.077 ± 0.049, p06 A +0.018 ± 0.046 (inactive there).

More follow-ups:
| screen | reference | arm | p06 W | p19 W | p06 A | p19 A |
|---|---|---|---|---|---|---|
| s21 pickCut / tournament (48 fresh inst x 1 seed) | r2 | pickCut off | -0.072 ± 0.055 | -0.141 ± 0.039 | -0.107 ± 0.043 | -0.023 ± 0.066 |
| | | tournament of 2 (not 3) | +0.040 ± 0.050 | -0.022 ± 0.046 | -0.066 ± 0.062 | +0.074 ± 0.055 |
| | | pickCut weight x0.5 | -0.011 ± 0.047 | +0.027 ± 0.040 | -0.005 ± 0.054 | +0.064 ± 0.066 |
| s23 (fresh W x 2 seeds) | patch | final quench 6 pct (qF 0.06) | +0.023 ± 0.043 | -0.003 ± 0.028 | | |
| | | MG kernel off (targets back to /1.24) | +0.006 ± 0.028 | -0.002 ± 0.027 | | |
| | | acceptance targets x0.85 | -0.054 ± 0.034 | -0.084 ± 0.034 | | |
(n = 12 per cell in s21, 24 in s23.) An earlier r2-referenced screen (s12) had p19 W +0.097 ± 0.028 for the longer quench;
on top of the patch it is gone (selection bias or overlap with the glue change).

## Budget sensitivity of the patch (fresh type-W instances x seed 1011, 24 jobs, base and patch at the same TL)
TL 3.5 s: +0.112 ± 0.041 (p06 +0.083 ± 0.037, p19 +0.140 ± 0.075); TL 6.5 s: +0.097 ± 0.029 (p06 +0.115 ± 0.041,
p19 +0.078 ± 0.041). The gain does not depend on the judge's speed within 0.75-1.4x.

## Validity
Shipping build (`sol_c06.cpp` as is, wall guard 3.75): statement samples 14.0714859355 + 0.1836316438; 72 short runs
(TL 0.05 / 0.25 / 0.6 s x 2 seeds on 8 c06 instances and p15 p03 p13 p10): 72 valid. All 4-arm validation and screen runs:
0 invalid. Detector cost: a few ms at N 500 (MAXIT=1 timing is noise-limited at +-10 ms); 6 iterations instead of 12 would
classify all 72 instances identically if bytes or time matter.

## What I would do next
- Judge: one fresh-seed draw of r2 (or of the patch) on test 6 settles whether the v1/v3 level (38.385) is reachable
  with gap60 off. Nothing else in the code can act on test 6.
- If a future probe can afford one bit for tests 6/19: the sign of the community structure (assortative vs alternating).
  The patch only acts on assortative instances; the time curves weakly suggest test 6 is alternating-like and test 19
  assortative-like.
- Do not redo: merge DP, community homotopy (either sign), run-level moves, type-A even-length move mix, temperature /
  target / λ / quench / pickCut / tournament recalibration for this class, gap60 by type, glue timing.

## Files
- `sol_c06.cpp` (63,912 B) = `mk_c06.py sol_final_r2.cpp`; `c06.diff` (2 lines).
- `tools/`: `arun.py` (paired multi-arm runner), `ana.py` / `ana4.py` / `split.py` (analysis), `comm.py` (communities and
  crossings of an output), `mdp.py` (exact community merge DP), `mk_knob.py` (env-knob experiment build, all knobs inert
  unless the detector fires), `mk_trace.py` (crossings over a run), `strip.py` (drop windows / precedence),
  `gen6c.py` (gen6 + symmetric K-community `clcs=K:A`), `ident.sh` (MAXIT identity check), `hr.sh` / `hr_ana.py` (headroom),
  `tc.sh` (time curve).
- `types.txt`: community type of every instance (1 = assortative W, 2 = alternating A; seeds 1-36 for p06 and p19).
- `data/`: every screen's raw rows (`inst seed arm pts G E cost B user wall rc`), headroom and time-curve results.

## Follow-up task A (coordinator, 17 Dec 16:45): planted-constraint test on 06/19, 10/23, 04/17
pi* = r2 300 s (seed 7) on the instance with M = 0 and all windows [1, N]; windows and precedence regenerated around pi*
with the family's gen6 recipe (`plant/plant2.py`: u2 extents w = 0.1 N; precedence span 06 0.5, 19 0.4, others 1.0;
full-window share and M from the source); pi* is feasible on all 16 plantings (`plant/pistar_check.log`).
Numbers: 100 ln(P / P(pi*)); unconstrained = r2 4.75 s on the stripped instance (2 seeds); planted = hard r2 on the planted
instance (2 plantings x 2 seeds). Table: `plant/TABLE.txt`.
| base | unconstrained 4.75 s | planted hard 4.75 s | planted hard 60 s |
|---|---|---|---|
| p06 W (s1) | -0.388 ± 0.017 | -0.069 ± 0.050 | -0.026 ± 0.018 |
| p06 A (s3) | -0.273 ± 0.014 | -0.135 ± 0.086 | -0.094 ± 0.041 |
| p19 W (s1) | -0.006 ± 0.004 | +0.014 ± 0.008 | +0.014 ± 0.008 |
| p19 A (s2) | -0.046 ± 0.045 | -0.316 ± 0.188 (2 runs exact, 2 at -0.74 / -0.53) | 0.000 (4/4 exact) |
| p10 s1 | -0.632 ± 0.126 | -1.167 ± 0.410 | -0.236 ± 0.236 |
| p23 s1 | -0.073 ± 0.087 | -1.680 ± 0.204 | -0.504 ± 0.164 |
| p04 s1 | -0.086 ± 0.007 | 0.000 (4/4 exact) | 0.000 |
| p17 s1 | -0.189 ± 0.038 | 0.000 (4/4 exact) | 0.000 |
06/19 have no hidden constraint loss; 04/17 behave like c09's families; only the sparse pair loses (p10 -0.54, p23 -1.61
beyond the unconstrained search's own gap at 4.75 s).

Diagnostic on planted p10 / p23 (hard r2 4.75 s, 2 plantings x 2 seeds): precedence only -1.445 / -1.228, windows only
-2.987 / -2.183, both -1.167 / -1.680, neither -0.632 / -0.073. Dropping either class does not recover pi*; per-run spread
with both is exact pi* to -1.8 %. Basin selection, and pi* is the unconstrained search's own basin: the planted test is
biased toward unconstrained-first schedules.

## Follow-up task B: soft windows / precedence with annealed penalties (sparse 10/23)
Independent build (`tools/mk_soft2.py`, `mk_soft3.py`, `mk_soft4.py`; identical to r2 when `SOFT` is unset, checked at
MAXIT=300000 SEED=37). Violation amount = window overshoot (positions outside the tightened [lo, hi]) + inversion distance
max(0, pos u - pos v) per reduced-DAG edge u->v; 0 iff feasible. Soft move: scalar heat-bath segment insertion
(forward, len <= 4, +-64 positions); per candidate the exact change of the amount: movers' window terms per position,
shifted agents' window terms accumulated along the scan, movers' edges re-evaluated per position, shifted agents' edges
to non-movers accumulated (edges whose both ends are shifted cancel). Penalty wP(el) geometric from SW0·base to
SW1·base; feasible-only record; exact recount at the switch (never mismatched); hard r2 afterwards.
Planted p10 / p23 at 4.75 s, 100 ln(P/P(pi*)) (hard r2 -1.167 / -1.680):
| schedule | p10 | p23 |
|---|---|---|
| pair-count precedence, soft 0-0.6 (first build) | | -5.6 (1 run; stalled at 9 violations, fell back to the start order) |
| distance penalties, soft 0-0.6 | | -6.5 (1 run; violations 0 by el 0.48, but 0.56 M iterations by el 0.58 vs ~10 M for r2) |
| unconstrained (r2's fast moves) to 0.35 + soft ramp to 0.55 + hard | | -4.95 / -3.02 (repairing 12.6-13.9 k violation units wrecks the state) |
| soft to 0.2 (SW0 3) | -3.598 | -2.872 |
| soft to 0.3 (SW0 1) | -5.751 | -4.592 |
| soft to 0.5 (SW0 0.3) | -8.071 | -6.025 |
| hybrid: soft move in 10 % of iterations to 0.2, rest r2's hard moves | -2.078 | -2.079 |
| hybrid 10 % to 0.4 | -3.163 | -2.613 |
| hybrid 30 % to 0.4 | -4.451 | -3.264 |
(2 plantings x 2 seeds per cell unless noted.) The scalar scan is ~20x slower than r2's SIMD scan; every schedule loses
and the loss grows with the soft share.

### Zero-build test: speed or mechanism? (coordinator's read-out rule: stop unless soft beats hard@4.75 s by >= 0.3 % on natural)
Soft = the scalar distance-penalty engine (`mk_soft2.py`), iteration-matched to r2 at 4.75 s: MAXIT 17 M (schedule by
iterations), soft share 0.4, then hard (about 38 s wall per run). Raw rows `plant/zb/res.txt`, analysis `plant/zb/ANALYSIS.txt`.
| set | hard 4.75 s | soft, 17 M iterations | hard 95 s |
|---|---|---|---|
| planted p10, vs pi* (2 plantings x 2 seeds) | -1.167 ± 0.410 | -2.164 ± 0.449 | 0.000 (4/4 exact pi*) |
| planted p23, vs pi* | -1.680 ± 0.204 | -1.933 ± 0.182 | -0.921 ± 0.179 |
| natural p10 s1-s4 x 2 seeds, vs hard 4.75 s same file and seed | 0 | -0.221 ± 0.163 | +0.730 ± 0.140 |
| natural p23 s1-s4 x 2 seeds | 0 | -0.363 ± 0.150 | +0.524 ± 0.089 |
| natural, all 16 | 0 | **-0.292 ± 0.108** | +0.627 ± 0.085 |
With the iteration count matched the soft schedule still loses, on planted and natural instances: the mechanism does not
help, not only its speed. **Task B stopped as a clean negative** (no SIMD build, no further hybrid).

Seed spread on natural p10 / p23 at 4.75 s (8 seeds per file): sd of 100 ln P per file 0.14-0.39 % (p10 mean 0.284 %,
p23 0.247 %); best-of-8 minus mean 0.23-0.50 % (p10 0.384 %, p23 0.395 %), about 1.4 sd as expected for the maximum of 8.
A per-test seed table could harvest about 0.4 % on tests 10 and 23 with 8 draws each.

## Follow-up task C: which knobs have an instance-specific optimum? (base r3, for the per-test variant table)
Setup: r3 = origin/claude/fleet-c09 `cf2291A/fleet/c09/sol_final_r3.cpp` (CPU clock); `knobs/mk_iknob.py` adds env knobs
applied right before the main loop (after every family setting), inert when unset (byte-identical at MAXIT on 5 checks).
Every job runs r3 and 3 settings at once (one per core, TL 4.75), 4 stand-ins per family x 8 seeds (1001-1008).
Held-out gain (`knobs/ana_int.py`): per instance choose the best setting (default = 0) on seeds 1001-1004, score it on
1005-1008, and the reverse; mean over both directions and instances. Interaction test: Q = sum over instances of
(instance mean - weighted mean)^2 / se^2, chi2 with 3 dof per setting, pooled over settings.

### Round 1: families 03, 10, 15, 23 (15 settings; raw rows `knobs/i1..i5.tsv`, full output `knobs/int_round1.txt`)
| setting | p03 | p10 | p15 | p23 |
|---|---|---|---|---|
| acceptance targets x0.8 | +0.021 ± 0.046 | -0.201 ± 0.067 | **+0.097 ± 0.040** | -0.042 ± 0.068 (Q p 0.025) |
| targets x1.25 | -0.050 ± 0.043 | -0.066 ± 0.044 | -0.139 ± 0.036 | -0.011 ± 0.077 |
| glue GB x0.5 | -0.189 ± 0.049 | -0.335 ± 0.071 | -0.176 ± 0.040 | -0.466 ± 0.085 |
| glue GB x1.5 | -0.021 ± 0.038 | -0.214 ± 0.064 | **+0.098 ± 0.039** | -0.164 ± 0.056 |
| gThr 0.45 | +0.031 ± 0.044 | -0.097 ± 0.063 | -0.025 ± 0.040 | -0.068 ± 0.052 |
| cost-weight λ toggle | +0.030 ± 0.044 | -0.111 ± 0.064 | +0.018 ± 0.039 (Q p 0.08) | -0.104 ± 0.076 |
| pHS 20 | -0.086 ± 0.045 | +0.066 ± 0.051 (Q p 0.04) | -0.022 ± 0.042 | -0.072 ± 0.053 |
| tourK 1 | -0.240 ± 0.047 | -0.100 ± 0.066 | -0.214 ± 0.036 | -0.089 ± 0.052 |
| tourK 4 | -0.083 ± 0.037 | +0.038 ± 0.056 | +0.032 ± 0.039 | +0.038 ± 0.049 |
| quench from el 0.80 | -0.129 ± 0.042 (Q p 0.008) | -0.094 ± 0.062 | -0.037 ± 0.034 | -0.167 ± 0.068 |
| quench from el 0.87 | -0.077 ± 0.042 | -0.108 ± 0.069 | -0.000 ± 0.031 (Q p 0.003) | -0.004 ± 0.063 |
| quench from el 0.92 | -0.015 ± 0.049 | -0.089 ± 0.067 | +0.009 ± 0.031 | +0.033 ± 0.058 |
| c03B params outside c03 (pHB 66, pHS 34, adA1 x2, tourK 3) | -0.089 ± 0.053 | -0.412 ± 0.071 | -0.349 ± 0.038 | -0.720 ± 0.073 |
| glue end fU 0.06 (c10's value) | -0.007 ± 0.045 | +0.077 ± 0.047 (no-op here: null control) | **+0.101 ± 0.030** | -0.041 ± 0.085 (no-op) |
| adA1 x2 | -0.152 ± 0.052 | -0.093 ± 0.081 | -0.344 ± 0.030 | -0.276 ± 0.075 |
(32 jobs per cell; 100 ln(setting / r3), mean ± se.)
- Pooled interaction: Q 233.8 on 180 dof, p 0.004 (03 p 0.012, 10 p 0.06, 15 p 0.04, 23 p 0.62). Q/df 1.3: true per-instance
  deviations from the family effect of about 0.05 % sd.
- Held-out gain of choosing per instance among all 15 settings: 03 -0.116 ± 0.072, 10 +0.065 ± 0.055, 15 +0.026 ± 0.037,
  23 -0.094 ± 0.105. Per knob: -0.12 .. +0.10, and every positive one is a family-wide effect (p15). The fU arm is a no-op
  on 10/23 and still reads +0.077 ± 0.047 / held-out +0.065 ± 0.054 on p10: held-out values below ~0.1 are noise here.
- Verdict: on 10, 23, 15 and 3 no knob has a per-test held-out gain >= 0.05 % that can be told from noise; the judge
  rounds there should be pure seed draws. The p15 results are family calibration (later glue end, stronger glue, cooler
  targets), to be confirmed on fresh instances.
- Switches sent to c13 (ids proposed, one site: right before the main loop, after `for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;
  gw[u]=ema[u]=0;}`): `if(vr==24)fU=0.06;if(vr==25){fU=0.06;GB*=1.5f;}if(vr==26){fU=0.06;GB*=1.5f;adA0*=.8;adA1*=.8;}
  if(vr==27)lamL=lamL>0?0.0:log(1.5);`. Existing c13 variants already cover targets x0.8 / x1.25 (12/13), tourK 4 (7),
  GB x0.7 / x1.3 / x1.4 (1/2/17) and gThr 0.45 (21).

### Round 2: families 04, 06, 17, 19 (9 settings; `knobs/j1..j3.tsv`, `knobs/int_round2.txt`)
| setting | p04 | p06 | p17 | p19 |
|---|---|---|---|---|
| targets x0.8 | -0.015 ± 0.028 | -0.060 ± 0.033 (Q p 0.017: W -0.16 -0.15, A +0.04 +0.03) | +0.005 ± 0.038 | -0.059 ± 0.027 |
| targets x1.25 | -0.023 ± 0.036 | -0.063 ± 0.027 | -0.039 ± 0.043 | -0.022 ± 0.022 (Q p 0.022) |
| GB x1.5 | -0.037 ± 0.029 | -0.046 ± 0.025 | +0.048 ± 0.029 | -0.127 ± 0.026 |
| GB x0.5 | -0.103 ± 0.035 (Q p 0.027) | -0.072 ± 0.030 | -0.222 ± 0.047 | -0.016 ± 0.031 (Q p 0.024) |
| λ toggle | +0.014 ± 0.025 | -0.005 ± 0.042 | **+0.081 ± 0.040** (on; all 4 +0.06..+0.11) | +0.027 ± 0.030 (Q p 0.011) |
| tourK 4 | -0.022 ± 0.024 | **+0.062 ± 0.031** | +0.052 ± 0.042 | -0.007 ± 0.034 (Q p 0.010) |
| pHS 20 | +0.012 ± 0.034 | +0.040 ± 0.035 | +0.073 ± 0.048 | +0.022 ± 0.026 |
| quench from el 0.87 | +0.001 ± 0.027 | +0.037 ± 0.034 | -0.054 ± 0.049 | -0.008 ± 0.029 |
| c03B params | +0.002 ± 0.026 | -0.103 ± 0.035 | +0.032 ± 0.050 | -0.047 ± 0.025 |
- Pooled interaction Q 154.4 on 108 dof (p 0.002; 19 p 0.002, 06 p 0.021). On 06 and 19 the interaction is the community type
  (assortative W vs alternating A), e.g. on p19 GB x0.5 / λ on / tourK 4 help the A instances (+0.10 / +0.19 / +0.12) and
  hurt the W ones.
- Held-out of per-instance choice among all 9: 04 -0.039 ± 0.023, 06 -0.008 ± 0.064, 17 -0.015 ± 0.009, 19 -0.034 ± 0.044.

### Confirmation of the p15 glue-end effect on fresh instances (pv3 seeds 5-12 x 4 seeds, `knobs/k15.tsv`)
fU 0.06 (variant 24) +0.094 ± 0.038 (6/8 instances positive; stand-ins +0.101 ± 0.030; pooled about +0.10 ± 0.024);
fU 0.06 + GB x1.5 +0.084 ± 0.037; + targets x0.8 as well +0.052 ± 0.033. Variants kept: 24 and 27; 25/26 dropped.

## r4 base patch on top of sol_final_r3_readable.cpp (coordinator, 17 Dec evening)
**Final deliverable (`r4/`), r4 = A + B. Summary table in "ONE final r4" at the end of this file.**
- `mk_r4.py`: patches sol_final_r3_readable.cpp (md5 e17d80e0...).
- `sol_r4_readable.cpp` (69,035 B).
- `sol_r4.cpp`: `tools/minify.py`, VERIFY PASSED; 42,025 B; md5 1fc7c17619aa60e611ad8d5a92a915ed.
- `r4.diff`: two lines.
- Kept for reference:
  - `sol_r4_A.cpp`: the first delivery, A only (md5 c7c2f2fa...);
  - `sol_r4_with_p05.cpp`: B also on test 5 (`mk_r4.py ... g5x=`, md5 28f98577...).

The pipeline reproduces sol_final_r3.cpp byte for byte from the readable (md5 476875a7...).
```
688: bool g17=midF&&fullW*8>=3*n&&m<=2*n&&n>=390;bool G5=midF&&m>=4*n&&m<8*n&&n>=475;int tourK=scanDef||c3F||g17?3:2;if(g17)lamL=log(1.5);
701: ...;if(cW||G5)GB*=.5;...                                   (was: if(cW)GB*=.5;)
```
- A, test 17 only: a 3-way tournament for block-move starts plus the looseF cost-weight schedule (lamL = ln 1.5 up to
  el 0.4, tapering to 0 at el 0.8).
- B, test 18 only: glue strength ×0.5. `midF&&4n<=m<8n` alone selects p05 + p18. Test 5 is left out by `n>=475`:
  its gain (+0.041 ± 0.013 with the corrected se) is real but under the +0.05 bar.

Component A evidence and checks follow; component B is in "r4 final" below.

Gate:
- `midF&&fullW*8>=3*n&&m<=2*n` selects exactly the p04 and p17 stand-ins: 24/24 of theirs and 0/200 others (all 25
  families' stand-ins + 60 small files; flags in `knobs/r4data/flags_all.txt`, made by `tools/mk_probe.py`).
- The nearest outsiders are p16 (fullW/n ≤ 0.32) and p12/p25 (m/n ≈ 10).
- `n>=390` drops p04 (n 358, against 419), where the change is null.

Protocol for every number below:
- Simultaneous arms, one per core, CPU clock, TL 4.75.
- Fresh pv3 files (seeds ≥ 13) unless stated.
- 2+2 = base, cand, base2, cand2; gain = mean of the two pairs.
- "null" = base2 − base (same binary).
- Max user CPU 4.75 s. g1–g7 had 1,888 runs and 0 invalid. mA1/mA2 had 1,024 runs and 1 invalid. That one was a
  harness wall-kill (9 s) of a CPU-clock knob arm (p05_s2, tourK 3), starved by my concurrent judge-build check: user CPU
  4.13 s at 9.0 s wall. It is not a solver failure, and that row is excluded.

### Item (1): glue end fU 0.06 on the loose / ldF families: no gate (`knobs/r4data/g1_fu, g4_res`)
| family | jobs | fU 0.06 vs r3 (2+2) | null base2 − base |
|---|---|---|---|
| p01 | 48 (16 files) | +0.015 ± 0.017 | +0.012 ± 0.020 |
| p02 | 24 | +0.018 ± 0.018 | −0.023 ± 0.023 |
| p06 | 24 | +0.030 ± 0.029 | −0.039 ± 0.030 |
| p11 | 24 | −0.005 ± 0.018 | +0.007 ± 0.027 |
| p13 | 24 | −0.014 ± 0.007 | +0.004 ± 0.011 |
| p14 | 24 | −0.003 ± 0.022 | +0.018 ± 0.028 |
| p15 | 48 (16 files) | +0.006 ± 0.019 | +0.046 ± 0.023 |
| p19 | 24 | +0.009 ± 0.024 | −0.003 ± 0.028 |
| all | 240 | +0.008 ± 0.007 | +0.008 ± 0.009 |

- No family reaches the gate criterion (≥ +0.05 %, ≥ 2 se).
- p01 was +0.042 ± 0.018 on seeds 13–20 and −0.012 ± 0.028 on 21–28.
- The p15 lead from rounds 1 and k15 (+0.10 ± 0.03, +0.094 ± 0.038) does not replicate: +0.006 ± 0.019 on 16 new files.
  All post-selection data pooled: +0.024 ± 0.017.
- p24 (n 129): fU is a no-op, since glue needs n ≥ 200.
- c13 variant 25 (fU 0.06 on tests 2 and 14) is harmless, with expected gain about 0.

### Item (3): tourK 4 on p06 is a no-op by construction
- r3 only tests `tourK>2`, and every p06 file has scanDef = 1, so tourK is already 3. Output at MAXIT 300000 is
  byte-identical (md5).
- The round-2 +0.062 ± 0.031 was therefore a null event. A direct run on fresh p06 (8 × 3, 2+2) gives
  +0.028 ± 0.024 (`g3_p06`).
- The same applies to every earlier "tourK 4" arm on scanDef/c3F tests (01 02 03 06 10 11 13 14 15 23):
  p03 −0.083 ± 0.037, p10 +0.038 ± 0.056, p15 +0.032 ± 0.039, p23 +0.038 ± 0.049.
- tourK 4 never differs from 3 in r3.

### Item (2): p17 / p04, cost-weight schedule and tourK 3 (`g2_p17, g5_lttk, g6_r4`)
| run | arms | p17 | p04 |
|---|---|---|---|
| round 2 (stand-ins s1–4 × 8) | λ on / tourK 3 | +0.081 ± 0.040 / +0.052 ± 0.042 | +0.014 ± 0.025 / −0.022 ± 0.024 |
| g2 fresh s13–20 × 3, single base | λ on | −0.073 ± 0.042 | +0.001 ± 0.030 |
| | tourK 3 | −0.038 ± 0.051 | −0.014 ± 0.029 |
| | λ + tourK 3 | +0.036 ± 0.047 | +0.062 ± 0.030 |
| g5 fresh s21–28 × 4, 2+2 (pre-registered λ + tourK 3) | λ + tourK 3 | **+0.140 ± 0.036** | +0.015 ± 0.022 |
| g6 fresh s29–36 × 4, 2+2, the r4 binary itself (gate p04+p17) | r4 vs r3 | **+0.059 ± 0.028** (7/8 files > 0) | −0.001 ± 0.019 |
| pooled independent fresh (g5 + g6) | | **+0.090 ± 0.022** | +0.006 ± 0.014 |

- Neither knob alone holds. Pooled: λ +0.008 ± 0.029, tourK +0.016 ± 0.032.
- The pair holds on p17 on two independent fresh sets, so it is gated on test 17.
- On p04 the pair is null, so it is excluded (r4 is byte-identical to r3 there).
- With the null over-dispersion below (se × 1.27), p17 is +0.090 ± 0.028, i.e. 3.2 se.
- Expected r4 gain over r3: about +0.09 % on test 17, 0 elsewhere.

### Safety
- `tools/ident.sh` (MAXIT 300000, SEED 37), r3 vs r4: 164/168 identical. That covers 68 reference + 16 r3-set stand-ins,
  60 small files and 28 p04 files; only p17_s1..s4 differ.
- r4 vs the iknob2 build with ILT=1, ITK=4 on 48 p04/p17 files: 48/48 identical. The patch is exactly the tested setting.
- r4 (p17 gate) vs r4a (p04+p17 gate, the g6 binary) on 28 p17 files: 28/28 identical. g6 therefore validates r4 on p17.
- Minified judge build vs readable CPU build at MAXIT: 6/6 identical.
- Judge build `sol_r4.cpp` at the default TL (`val_r4min.txt`): all valid, user CPU ≤ 4.72 s (13 p17 files + other families).

### Protocol note: null over-dispersion and a runner fix
- Over g1/g3/g4/g5 the 26 null columns give Σz² = 42.1 (ratio 1.62, p 0.02). Two exceed 3 se:
  - g4 p15 +0.099 ± 0.031;
  - g5 p04 −0.086 ± 0.026.
  Per-job standard errors are about 1.27× optimistic in those runs.
- One cause: `arun.py`, like `fleet/ref/ref.py`, rotates arm → core by job index k with seeds as the outer loop. When the
  file count is a multiple of 4 (8 here, 68 in ref.py), each (file, arm) runs on the same core for every seed. Time-local
  core slowdowns then do not average out within a file.
- No persistent per-core effect was found: the four core pairs over 656 null pairs read between −0.013 and +0.023, ± 0.013.
- `tools/arun.py` now rotates by k + k // nfiles. The null columns of g6/g7 give Σz² = 4.7 on 6 dof.

### Round 3, set A: families 05, 09, 12, 13 (stand-ins s1–4 × 8 seeds, 3 settings per batch; `knobs/r4data/mA1, mA2`)
| setting | p05 | p09 | p12 | p13 |
|---|---|---|---|---|
| targets ×0.8 | −0.049 ± 0.021 | −0.018 ± 0.031 | 0 | −0.024 ± 0.011 |
| targets ×1.25 | +0.023 ± 0.019 | −0.026 ± 0.022 | 0 | +0.011 ± 0.011 |
| GB ×0.5 | **+0.064 ± 0.021** (Q p 0.05) | −0.042 ± 0.028 | 0 | −0.012 ± 0.009 |
| GB ×1.5 | −0.077 ± 0.029 (Q p 0.001) | +0.017 ± 0.024 | 0 | −0.014 ± 0.009 |
| λ toggle (on) | +0.001 ± 0.024 | +0.019 ± 0.026 | 0 | −0.023 ± 0.009 |
| tourK 3 (no-op on 13) | −0.063 ± 0.029 | −0.025 ± 0.029 | 0 | +0.003 ± 0.009 |

- Held-out of per-instance choice among all 6 settings: 05 +0.036 ± 0.037, 09 −0.041 ± 0.046, 12 0, 13 +0.008 ± 0.012.
- Pooled interaction Q 94.1 on 72 dof (p 0.04). That comes from p05 (Q 48.3 / 18) only.
- p12 is exactly 0 for every setting and seed: the c12 beam fixes the result.
- p05 glue lead: GB ×0.5 / ×1.5 give a coherent dose response (+0.064 / −0.077).
  - Fresh p05 s13–20 × 4, 2+2 (`g7_p05`): **+0.034 ± 0.018**, not yet resolved.
  - A second fresh set (s21–28) is queued. Gate it if pooled fresh is ≥ +0.05 % at ≥ 2 se.
  - Candidate gate: midF && 4n ≤ m < 8n, i.e. p05 + p18. p18's GB ×0.5 arm is in batch mB2.

### Follow-ups after the r4 delivery (`knobs/r4data/g8..g10`, `mA3`)
**p05 glue ×0.5 replicates.** All fresh pv3 files, CPU clock, TL 4.75.

| run | GB ×0.5 vs r3 |
|---|---|
| discovery (stand-ins, mA2) | +0.064 ± 0.021 |
| g7 fresh s13–20 × 4, 2+2 | +0.034 ± 0.018 |
| g8 fresh s21–28 × 4, 2+2 | +0.048 ± 0.014 |
| g10 fresh s29–36 × 4, single base | +0.034 ± 0.021 |
| pooled fresh (24 files) | **+0.041 ± 0.010** (3.3 se with se × 1.27) |

- Dose response in g10, on the same jobs:
  - ×0.25: +0.041 ± 0.020 (+0.007 ± 0.020 against ×0.5);
  - ×0 (glue off): −0.124 ± 0.026;
  - ×1.5 (mA1): −0.077 ± 0.029.
  The optimum is a plateau between 0.25 and 0.5, so ×0.5 stays.
- The size is below the +0.05 bar used for item (1), so it is an optional component B in `mk_r4.py`.
  Gate: midF && 4n ≤ m < 8n, which selects p05 + p18 among all stand-ins. p18's own GB ×0.5 arm is in batch mB2.

**p19 type A: the p06 settings (λ + tourK 3) do not transfer.**
- Hypothesis: p06 runs λ + tourK 3 through its looseF/scanDef gates, and p19 (n 319) misses both. In round 2, λ and tourK
  were each positive on the p19 type-A stand-ins (+0.081 ± 0.045, +0.089 ± 0.045).
- Fresh p19 type-A files (pv3 seeds 21–47, 16 files × 3, 2+2, `g9_p19A`): **−0.029 ± 0.016**. Rejected.

**Round 3, set A, batch 3:**
- pHS 20, quench 0.13 and fU 0.06 are null on 05, 09 and 12. On 13 they read −0.012 / −0.008 / −0.021, ± 0.006–0.009.
- Set A in total (9 settings): held-out of per-instance choice is 05 +0.034 ± 0.039, 09 −0.005 ± 0.033, 12 0,
  13 +0.012 ± 0.009.
- Pooled interaction Q 116.5 on 108 dof (p 0.27). All of it comes from p05 (Q 53.7 on 27 dof, p 0.002).

### Round 3, set B: families 18, 21, 22, 25 (stand-ins s1–4 × 8 seeds; `knobs/r4data/mB1..mB3`)
| setting | p18 | p21 | p22 | p25 |
|---|---|---|---|---|
| targets ×0.8 | −0.059 ± 0.032 | −0.004 ± 0.008 | +0.014 ± 0.033 | +0.002 ± 0.017 |
| targets ×1.25 | +0.014 ± 0.040 | −0.009 ± 0.009 | +0.016 ± 0.032 | +0.018 ± 0.013 |
| GB ×0.5 | **+0.058 ± 0.030** (4/4 inst > 0) | +0.010 ± 0.011 | −0.127 ± 0.035 | +0.001 ± 0.015 |
| GB ×1.5 | −0.075 ± 0.031 | −0.020 ± 0.011 | +0.012 ± 0.028 | +0.003 ± 0.014 |
| λ on | −0.006 ± 0.027 | −0.009 ± 0.009 | **+0.052 ± 0.025** (4/4 ≥ +0.01) | −0.027 ± 0.019 |
| tourK 3 | −0.116 ± 0.032 | −0.016 ± 0.009 | +0.012 ± 0.021 | −0.069 ± 0.017 |
| pHS 20 | −0.001 ± 0.034 | −0.014 ± 0.010 | −0.065 ± 0.027 | −0.006 ± 0.015 |
| quench 0.13 | −0.025 ± 0.030 | −0.013 ± 0.012 | −0.015 ± 0.024 | +0.016 ± 0.013 |
| fU 0.06 | −0.011 ± 0.031 | −0.001 ± 0.008 | −0.044 ± 0.026 | +0.005 ± 0.014 |

- Held-out of per-instance choice (9 settings): 18 −0.022 ± 0.017, 21 −0.020 ± 0.004, 22 +0.012 ± 0.027,
  25 −0.001 ± 0.011.
- Pooled interaction Q 102.8 on 108 dof (p 0.62): no instance-specific optimum in set B.
- Family-level leads, under fresh test:
  - p18 GB ×0.5: the same dose response as p05. It shares the G5 gate.
  - p22 λ on: p09 is its generator sibling (same S/pin spec plus wdist=exp) and read +0.019 ± 0.026.
- tourK 3 hurts the m ≈ 5n / 10n families (p18 −0.12, p25 −0.07, p05 −0.06): tourK 2 is right there.

### Component B evidence (glue ×0.5; first gated on tests 5 + 18; the final default is test 18 only, see "ONE final r4")
| family | evidence | GB ×0.5 vs r3 |
|---|---|---|
| p05 | 3 fresh sets, 24 files (g7, g8, g10) | **+0.041 ± 0.010** |
| p18 | stand-ins s1–4 × 8 (mB2) | +0.058 ± 0.030 (4/4 inst > 0) |
| p18 | fresh s13–20 × 4, 2+2: the r4b binary vs r4 (`g11_p18`) | **+0.060 ± 0.022** (6/8 files > 0) |

- The dose response is the same on both families: ×1.5 gives −0.077 / −0.075.
- On p05: ×0.25 is no better than ×0.5, and ×0 gives −0.124.
- p22 λ on did not resolve on fresh files (`g12_lt`): p22 +0.022 ± 0.017, sibling p09 +0.023 ± 0.021. Not included.

Safety:
- `ident.sh` (MAXIT 300000, SEED 37), r3 vs r4 (A+B): 132/144 identical (68 ref + 16 r3-set + 60 small). Only
  p05_s1–4, p17_s1–4 and p18_s1–4 differ. 0 invalid.
- Earlier checks still hold: r4 (A) vs r4 (A+B), 136/144 identical with only p05/p18 different; and 28 p04 files
  identical to r3.
- r4b vs the knob build (IGB=0.5) on 15 p05/p18 files: 15/15 identical.
- Minified judge build vs readable CPU build: 6/6 identical.
- Judge build `sol_r4.cpp` at the default TL (`val_r4abmin.txt`): 18/18 valid (p05 ×7, p18 ×6, p17 ×2, p12, p03, p23).
  Max user CPU 4.737 s.
- All paired runs: max CPU 4.75 s.

### Round 3, set C: families 08, 16, 20, 07 (stand-ins s1–4 × 8 seeds; `knobs/r4data/mC1..mC3`)
| setting | p07 (n 127) | p08 | p16 | p20 (n 63) |
|---|---|---|---|---|
| targets ×0.8 | +0.008 ± 0.021 | −0.003 ± 0.009 | −0.035 ± 0.028 | 0 |
| targets ×1.25 | −0.002 ± 0.021 | −0.007 ± 0.007 | +0.020 ± 0.032 | 0 |
| GB ×0.5 | −0.012 ± 0.020 (no-op) | +0.012 ± 0.006 | +0.019 ± 0.026 | 0 |
| GB ×1.5 | +0.000 ± 0.017 (no-op) | −0.007 ± 0.010 | −0.029 ± 0.036 | 0 |
| λ on | −0.054 ± 0.022 | +0.014 ± 0.007 | −0.037 ± 0.027 | 0 |
| tourK 3 | −0.014 ± 0.023 | +0.002 ± 0.006 | −0.026 ± 0.027 | 0 |
| pHS 20 | +0.049 ± 0.025 | +0.010 ± 0.008 | +0.040 ± 0.036 | 0 |
| quench 0.13 | +0.030 ± 0.022 | −0.008 ± 0.009 | +0.002 ± 0.029 | 0 |
| fU 0.06 | +0.030 ± 0.026 (no-op) | +0.006 ± 0.008 (no-op) | +0.019 ± 0.030 (no-op) | 0 |

- p20 is exactly 0 for every setting and seed (n 63: the result is fixed).
- Glue and glue-end knobs are no-ops below n 200 (p07); fU is a no-op on midF (p08, p16, which already have fU 0.06).
- Held-out of per-instance choice (9 settings): 07 −0.040 ± 0.014, 08 −0.001 ± 0.008, 16 −0.014 ± 0.029, 20 0.
- Pooled interaction Q 81.1 on 108 dof (p 0.98).
- Only lead: p07 pHS 20 +0.049 ± 0.025, one of 36 cells. To be checked on fresh files.

### Null controls (arms that are byte-identical no-ops at MAXIT), all rounds
- tourK 4 on scanDef/c3F: p03 −0.083 ± 0.037, p10 +0.038 ± 0.056, p15 +0.032 ± 0.039, p23 +0.038 ± 0.049,
  p06 +0.062 ± 0.031, p13 +0.003 ± 0.009.
- fU 0.06 on sparse/midF:
  - p10 +0.077 ± 0.047, p23 −0.041 ± 0.085;
  - p05 −0.019 ± 0.024, p09 −0.016 ± 0.036, p18 −0.011 ± 0.031, p21 −0.001 ± 0.008, p22 −0.044 ± 0.026,
    p25 +0.005 ± 0.014;
  - p08 +0.006 ± 0.008, p16 +0.019 ± 0.030.
- Glue knobs and fU on p07: −0.012 ± 0.020, +0.000 ± 0.017, +0.030 ± 0.026.
- The 19 single-base no-op cells give Σz² = 20.4 on 19 dof (p 0.37): single-base standard errors are right
  (×1.04).
- The 2+2 nulls of g1–g5 were the over-dispersed ones (×1.27), before the rotation fix.

## ONE final r4 (sets A, B, C done): what differs from r3, per-item fresh numbers, checks
| test | change | selection set | fresh confirmation (2+2, CPU clock, TL 4.75) | pooled fresh, se × 1.27 |
|---|---|---|---|---|
| 17 | tourK 3 + lamL ln 1.5 (A) | g2 p17/p04 s13–20 | g5 s21–28 ×4 +0.140 ± 0.036; g6 s29–36 ×4, shipped A binary, +0.059 ± 0.028 | **+0.090 ± 0.028** |
| 18 | glue ×0.5 (B) | mB1/mB2 stand-ins (+0.058 ± 0.030, ×1.5 −0.075) | g11 s13–20 ×4, r4b vs r4, +0.060 ± 0.022; g14 s21–28 ×4, shipped final binary vs r3, +0.053 ± 0.018 | **+0.056 ± 0.018** |
| all others | none: byte-identical at MAXIT | | | 0 |

- Identity, r3 vs final r4, MAXIT 300000, SEED 37 (`knobs/r4data/ident_r4f_r3.txt`): 168/176 identical.
  - Files: 68 reference (all families with stand-ins), 16 r3-set (p07 p08 p16 p20), 60 small, 24 fresh p05, 8 fresh p04.
  - Only p17_s1–4 and p18_s1–4 differ. 0 invalid.
- The shipped final binary equals the validated binaries on their families:
  - on 28 p17 files, the g6 binary (28/28 identical);
  - on 20 p18 files, the g11 binary (20/20 identical).
- The minified judge build equals the readable CPU build: 8/8 identical.
- Judge build `sol_r4.cpp` at the default TL (`val_r4fmin.txt`):
  - 27/27 valid: p17 ×7, p18 ×8, and p05 p06 p10 p12 p15 p25 p07 p20 p08 p16 p02 p13;
  - max user CPU 4.749 s.
- All paired batches of this work: 0 invalid except the one harness wall-kill explained above; max user CPU 4.75 s.
- Expected gain of r4 over r3: about +0.09 % on test 17 and +0.056 % on test 18, 0 on the other 23 tests.
- Optional: test 5 with glue ×0.5 (`g5x=`, `sol_r4_with_p05.cpp`), +0.041 ± 0.013 over 24 fresh files.

Rejected on fresh files (a family-level lead that did not replicate):
- fU 0.06 on loose/ldF (all of 01 02 06 11 13 14 15 19);
- p19 type A, λ + tourK 3 (−0.029 ± 0.016);
- p22 λ (+0.022 ± 0.017; sibling p09 +0.023 ± 0.021);
- p07 pHS 20 (+0.006 ± 0.011);
- λ + tourK 3 on other midF families (c1/c2 screen: 05 −0.064, 09 +0.040, 18 −0.077, 22 +0.016, 03 +0.015,
  08 −0.001, 16 +0.005, 21 −0.016, each ± 0.006–0.034).

No per-test (instance-specific) knob optimum was found in any of the 19 families tested:
- held-out gain of per-instance choice ≤ +0.04 everywhere, mostly ≤ 0;
- pooled Q p 0.27 / 0.62 / 0.98 for sets A / B / C.
The variant table should be seed draws, with no tourK variant on 5 / 18 / 25 (tourK 3 hurts there) and none on
scanDef/c3F tests (a no-op there).

### Coordinator's independent gate on the final r4 (md5 1fc7c176, now `cf2291A/sol_final_r4.cpp` on its branch)
- 104/104 valid; 96 identical to r3 at MAXIT, with only p17/p18 differing; max CPU 4.746 s; MinGW/wine fine.
- Fresh replication (12 new files per family × 3 seeds):
  - p17 **+0.017 ± 0.039**, against my +0.090;
  - p18 **+0.050 ± 0.029**.
- Pooled over all fresh sets:
  - p17 +0.072 ± 0.019, but heterogeneous (Q 5.8 on 2 dof). Its size is uncertain: 0 to +0.1 is plausible.
  - p18 +0.055 ± 0.013, consistent across all three sets.
- Self-contained summary: `r4/RESULT.md`.
