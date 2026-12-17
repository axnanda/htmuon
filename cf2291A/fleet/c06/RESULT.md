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

(continued below as results come in)
