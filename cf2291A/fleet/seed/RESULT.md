# seed — best-of-k seed / variant selection on the preliminary tests (support for pxb's sol_seed)

Setup: proxy v2.1 stand-ins (pxb `specs_v21.txt`), all 25 families × instance seeds 1, 2. sol_merge v3
(claude/fleet-mid 9cdcb3e) at **fixed MAXIT = its own iteration count at local TL 8.8 s** (≈ judge 4.6 s), measured per
instance with 4 processes on 4 cores (`maxit88.txt`). One process per core. Judge points use the judge's per-test score
of the 22:45 sprobe run (merge v1, TL 4.40).

## (1) Across-seed spread and expected best-of-k gain (10 seeds × 2 instances per family; `bestk_seedA.txt`)

Same seed and same MAXIT give bit-identical output (checked on v05_s1 and v10_s1): seed is a deterministic key locally.

| test | seed sd % | best-of-k gain, judge points: k = 5 / 10 / 20 / 40 / 80 |
|---|---|---|
| 1 | 0.103 | 0.057 / 0.076 / 0.092 / 0.106 / 0.119 |
| 2 | 0.098 | 0.049 / 0.065 / 0.079 / 0.092 / 0.103 |
| 3 | 0.201 | 0.081 / 0.107 / 0.130 / 0.150 / 0.169 |
| 4 | 0.112 | 0.043 / 0.057 / 0.069 / 0.080 / 0.089 |
| 5 | 0.122 | 0.042 / 0.056 / 0.068 / 0.079 / 0.088 |
| 6 | 0.214 | 0.096 / 0.127 / 0.154 / 0.178 / 0.200 |
| 7 | 0.041 | 0.015 / 0.020 / 0.024 / 0.028 / 0.032 |
| 8 | 0.048 | 0.022 / 0.029 / 0.036 / 0.041 / 0.046 |
| 9 | 0.090 | 0.031 / 0.041 / 0.049 / 0.057 / 0.064 |
| 10 | 0.269 | 0.117 / 0.155 / 0.189 / 0.218 / 0.245 |
| 11 | 0.077 | 0.042 / 0.056 / 0.068 / 0.078 / 0.088 |
| 12 | 0.056 | 0.018 / 0.024 / 0.029 / 0.033 / 0.037 |
| 13 | 0.062 | 0.018 / 0.024 / 0.029 / 0.034 / 0.038 |
| 14 | 0.117 | 0.064 / 0.084 / 0.103 / 0.119 / 0.133 |
| 15 | 0.222 | 0.114 / 0.151 / 0.184 / 0.212 / 0.239 |
| 16 | 0.073 | 0.031 / 0.041 / 0.049 / 0.057 / 0.064 |
| 17 | 0.186 | 0.072 / 0.095 / 0.115 / 0.134 / 0.150 |
| 18 | 0.105 | 0.037 / 0.049 / 0.059 / 0.068 / 0.077 |
| 19 | 0.103 | 0.048 / 0.064 / 0.078 / 0.090 / 0.101 |
| 20 | 0.000 | 0.000 / 0.000 / 0.000 / 0.000 / 0.000 |
| 21 | 0.044 | 0.021 / 0.028 / 0.034 / 0.040 / 0.044 |
| 22 | 0.091 | 0.031 / 0.041 / 0.050 / 0.058 / 0.065 |
| 23 | 0.257 | 0.107 / 0.142 / 0.172 / 0.199 / 0.224 |
| 24 | 0.077 | 0.043 / 0.056 / 0.068 / 0.079 / 0.089 |
| 25 | 0.111 | 0.036 / 0.047 / 0.057 / 0.067 / 0.075 |

**Total over the 25 tests: 1.24 / 1.64 / 1.98 / 2.30 / 2.58 judge points for k = 5 / 10 / 20 / 40 / 80** (normal
approximation from the pooled within-instance sd; the nonparametric order-statistic estimate from the 10 seeds gives
1.23 at k = 5 and 1.67 at k = 10). The spread is largest on 10, 23, 15, 6, 3, 17 (sd 0.19–0.27 %), smallest on 7, 8, 21
(≈ 0.04 %) and zero on 20 (converged, every seed identical).

Caveats:
* This counts only the preliminary 25. On fresh final siblings a seed chosen on the preliminary instance is just
  another random seed: expected gain 0, unless the final set contains the preliminary instances themselves.
* sd from 10 seeds has about ±22 % relative error; the 20-seed extension is running.
* Assumes the judge runs the identical iteration count; see (3).
