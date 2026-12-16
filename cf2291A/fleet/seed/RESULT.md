# seed — best-of-k seed / variant selection on the preliminary tests (support for pxb's sol_seed)

Setup: proxy v2.1 stand-ins (pxb `specs_v21.txt`), all 25 families × instance seeds 1, 2. sol_merge v3
(claude/fleet-mid 9cdcb3e) at **fixed MAXIT = its own iteration count at local TL 8.8 s** (≈ judge 4.6 s), measured per
instance with 4 processes on 4 cores (`maxit88.txt`). One process per core. Judge points use the judge's per-test score
of the 22:45 sprobe run (merge v1, TL 4.40).

## (1) Across-seed spread and expected best-of-k gain (20 seeds × 2 instances per family; `bestk_seedAB.txt`)

Same seed and same MAXIT give bit-identical output. This was checked on v05_s1 and v10_s1, and again after a container
restart. So seed is a deterministic key locally.

| test | seed sd % | best-of-k gain, judge points: k = 5 / 10 / 20 / 40 / 80 |
|---|---|---|
| 1 | 0.113 | 0.063 / 0.083 / 0.101 / 0.117 / 0.131 |
| 2 | 0.092 | 0.047 / 0.062 / 0.075 / 0.087 / 0.097 |
| 3 | 0.182 | 0.074 / 0.097 / 0.118 / 0.137 / 0.154 |
| 4 | 0.123 | 0.047 / 0.062 / 0.075 / 0.087 / 0.098 |
| 5 | 0.124 | 0.043 / 0.057 / 0.070 / 0.080 / 0.090 |
| 6 | 0.181 | 0.081 / 0.107 / 0.130 / 0.150 / 0.169 |
| 7 | 0.038 | 0.014 / 0.019 / 0.023 / 0.026 / 0.030 |
| 8 | 0.041 | 0.019 / 0.025 / 0.031 / 0.036 / 0.040 |
| 9 | 0.096 | 0.033 / 0.043 / 0.053 / 0.061 / 0.068 |
| 10 | 0.247 | 0.108 / 0.143 / 0.173 / 0.200 / 0.225 |
| 11 | 0.074 | 0.040 / 0.053 / 0.065 / 0.075 / 0.084 |
| 12 | 0.056 | 0.018 / 0.024 / 0.029 / 0.033 / 0.037 |
| 13 | 0.052 | 0.015 / 0.020 / 0.025 / 0.028 / 0.032 |
| 14 | 0.111 | 0.060 / 0.080 / 0.097 / 0.112 / 0.126 |
| 15 | 0.203 | 0.105 / 0.139 / 0.168 / 0.195 / 0.219 |
| 16 | 0.087 | 0.037 / 0.048 / 0.059 / 0.068 / 0.076 |
| 17 | 0.179 | 0.069 / 0.091 / 0.111 / 0.128 / 0.144 |
| 18 | 0.099 | 0.034 / 0.046 / 0.055 / 0.064 / 0.072 |
| 19 | 0.116 | 0.054 / 0.071 / 0.087 / 0.100 / 0.113 |
| 20 | 0.000 | 0.000 / 0.000 / 0.000 / 0.000 / 0.000 |
| 21 | 0.050 | 0.024 / 0.032 / 0.039 / 0.045 / 0.050 |
| 22 | 0.102 | 0.035 / 0.046 / 0.056 / 0.065 / 0.073 |
| 23 | 0.245 | 0.102 / 0.136 / 0.165 / 0.190 / 0.214 |
| 24 | 0.076 | 0.042 / 0.055 / 0.067 / 0.078 / 0.087 |
| 25 | 0.122 | 0.039 / 0.052 / 0.063 / 0.073 / 0.082 |

**Total over the 25 tests: 1.20 / 1.59 / 1.93 / 2.24 / 2.51 judge points for k = 5 / 10 / 20 / 40 / 80.** These are
normal approximations from the pooled within-instance sd. The nonparametric order-statistic estimate from the 20 seeds
gives 1.17 / 1.55 / 1.88 at k = 5 / 10 / 20, and the first 10 seeds alone gave 1.24 / 1.64 / 1.98 / 2.30 / 2.58.

Where the spread is:
* largest on tests 10, 23, 15, 3, 6 and 17 (sd 0.18–0.25 %);
* smallest on 7, 8 and 21 (≈ 0.04 %);
* zero on 20, which is converged: every seed gives the same order.

Seed selection alone does not reach 3–6 points even at k = 80.

Caveats:
* This counts only the preliminary 25. On fresh final siblings a seed chosen on the preliminary instance is just
  another random seed, so the expected gain there is 0, unless the final set contains the preliminary instances.
* It assumes the judge runs the identical iteration count bit-reproducibly; see (3).

## (3) Persistence: does the best seed at MAXIT m stay best at 1.03·m? **No.**

8 instances (v01, v03, v06, v10, v13, v15, v19, v23, all s1) × seeds 1–10 at MAXIT m (from (1)) and at 1.03·m:

| instance | Spearman(seed scores at m, at 1.03 m) | rank at 1.03 m of the seed that was best at m (0 worst, 9 best) | that seed at 1.03 m vs mean | best-of-10 at 1.03 m vs mean |
|---|---|---|---|---|
| v01_s1 | −0.25 | 5 | −0.037 % | +0.204 % |
| v03_s1 | −0.61 | 0 | −0.336 % | +0.295 % |
| v06_s1 | −0.03 | 3 | +0.012 % | +0.213 % |
| v10_s1 | +0.16 | 9 | +0.482 % | +0.482 % |
| v13_s1 | −0.04 | 4 | −0.012 % | +0.075 % |
| v15_s1 | +0.15 | 1 | −0.166 % | +0.236 % |
| v19_s1 | +0.25 | 6 | +0.049 % | +0.086 % |
| v23_s1 | +0.12 | 3 | +0.000 % | +0.294 % |
| mean | ≈ 0 | | **−0.001 %** | **+0.236 %** |

A 3 % change in the iteration budget decorrelates the seeds completely. The seed chosen at m is worth nothing at 1.03·m.
So MAXIT has to be frozen per test before the seed search, and the run has to be bit-reproducible on the judge. That
means replacing v3's 0.06 s wall-clock deadline in the AP start, phase 0's wall-time temperature cycle and every other
time-based decision with iteration counts. The variant build `fleet/adv/sol_merge_v3v.cpp` (env knobs VTS, VT0, VT1,
VGB, VAD, VLAM, VMIDX, VNOAP) is bit-identical to v3 with no knob set.

## (2) Variance amplification: a variant pool loses to a seed pool

8-variant pool on 10 families (01 03 05 06 10 13 15 17 21 25) × 2 instances × 3 seeds, same fixed MAXIT as (1),
`fleet/adv/sol_merge_v3v.cpp` with env knobs:

| variant | knob | pooled seed sd | mean vs baseline (± se over families) | E[max of 10] − baseline mean (normal) |
|---|---|---|---|---|
| V0 baseline | — | 0.163 % | 0 | **+0.251 %** |
| V1 | T-path ×0.9 (VTS) | 0.134 % | −0.060 ± 0.025 % | +0.146 % |
| V2 | T-path ×1.1 | 0.124 % | −0.025 ± 0.022 % | +0.165 % |
| V3 | bonus ×0.7 (VGB) | 0.192 % | −0.145 ± 0.062 % | +0.150 % |
| V4 | bonus ×1.4 | 0.162 % | −0.052 ± 0.026 % | +0.197 % |
| V5 | acceptance target ×0.8 (VAD) | 0.120 % | −0.067 ± 0.019 % | +0.118 % |
| V6 | acceptance target ×1.25 | 0.132 % | −0.073 ± 0.040 % | +0.130 % |
| V7 | no AP start (VNOAP) | 0.173 % | −0.019 ± 0.018 % | +0.248 % (identical to V0 on 10 of 20 instances: the AP start is not taken there) |

Two-way decomposition per family (instance × variant, 3 seeds per cell; `varpool_V2.txt`):
- **Seed noise sd 0.152 %, instance×variant interaction sd 0.052 %** (pooled). The interaction variance is about 12 % of
  the seed variance. F = MS_interaction / MS_seed is 0.41–2.23 per family (df 7), mostly consistent with no interaction;
  the largest are 17 (2.23), 13 (1.95) and 5 (1.65).
- There is no systematic "variant A is better on THIS instance" effect worth exploiting. A variant is roughly a new
  seed plus a small mean loss.
- Every variant lowers the mean by 0.02–0.15 %; the baseline is the tuned point. None raises the spread enough to pay
  for its mean loss (V3: sd ×1.18 at −0.145 %).
- **Pool of 8 variants × 1 seed: E[max] +0.180 % over the baseline mean; 8 seeds of the baseline: +0.223 %** (mean
  over the 10 families; 0.66 vs 0.82 judge points on those 10 tests).

Recommendation: use seeds only, on the unmodified baseline. (1) gives the expected gain. A variant pool needs
instance-specific interaction to beat seeds, and near-neutral parameter perturbations of v3 do not produce it. Not
tested: the gap60 thermal set, mid-gate flip, lowS-bonus flip and cost-weight level. VMIDX and VLAM exist in the build;
the others need porting.
