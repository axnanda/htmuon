# fleet/v2 — decisive comparisons re-run on proxy v2 (work in progress; first table)

Proxy v2 is the version on `origin/claude/fleet-bb2` at the time of copying (see `pv2/SOURCE.txt`). Instances were built
with `OUT=… fleet/v2/pv2/mk.sh`, instance seeds 1–4.

Test set: the **loose** family (01 02 06 10 11 14 15 19 23) and the **mid** family (03 04 08 17 21), N ≥ 250. That is 14 tests ×
4 instance seeds = 56 files. `sol_g4` used run seed 1 throughout.

## Table 1 — where the solution sits (sol_g4, 4.6 s; means over the 4 instance seeds)

Column meanings:
- **v2 (C−Smith)/B** is sol_g4's own output on v2.
- **judge-implied** is computed by `pv2/implied.py` from the judge's score, S/edge and R/edge buckets for sol_g4; the range
  spans the buckets' extremes.
- **disp** is |position − Smith rank|.
- **top-8 / top-16** is the share of solution edges whose head or tail has the other endpoint among its 8 / 16 best partners.

| test | v2 (C−Smith)/B | judge-implied (C−Smith)/B, center [range] | S/e | R/e | disp mean | disp p90 | edges in top-8 / top-16 |
|---|---|---|---|---|---|---|---|
| 01 | 0.028 | +0.026 [+0.012..+0.039] | 91.5 | 0.098 | 23.4 | 48 | 0.76 / 0.91 |
| 02 | 0.023 | +0.008 [−0.007..+0.023] | 91.4 | 0.102 | 24.1 | 52 | 0.73 / 0.90 |
| 06 | 0.045 | +0.049 [+0.031..+0.066] | 79.8 | 0.087 | 42.6 | 90 | 0.75 / 0.91 |
| 10 | 0.061 | +0.042 [+0.020..+0.064] | 86.4 | 0.213 | 51.8 | 113 | 0.80 / 0.93 |
| 11 | 0.024 | +0.024 [+0.011..+0.036] | 91.7 | 0.162 | 17.2 | 38 | 0.77 / 0.92 |
| 14 | 0.023 | +0.010 [−0.005..+0.025] | 91.1 | 0.098 | 25.2 | 53 | 0.73 / 0.89 |
| 15 | 0.025 | −0.006 [−0.022..+0.011] | 91.2 | 0.099 | 31.0 | 65 | 0.74 / 0.89 |
| 19 | 0.036 | +0.033 [+0.019..+0.047] | 80.5 | 0.125 | 25.2 | 55 | 0.79 / 0.93 |
| 23 | 0.057 | +0.031 [+0.009..+0.053] | 83.9 | 0.209 | 49.7 | 108 | 0.80 / 0.93 |
| 03 | 0.015 | −0.001 [−0.018..+0.016] | 87.0 | 0.130 | 19.8 | 44 | 0.48 / 0.69 |
| 04 | 0.021 | +0.003 [−0.011..+0.017] | 90.1 | 0.123 | 17.1 | 37 | 0.65 / 0.83 |
| 08 | 0.009 | −0.007 [−0.021..+0.006] | 94.2 | 0.088 | 10.4 | 22 | 0.46 / 0.66 |
| 17 | 0.021 | −0.006 [−0.021..+0.010] | 89.4 | 0.091 | 19.6 | 42 | 0.64 / 0.82 |
| 21 | 0.009 | −0.009 [−0.024..+0.005] | 93.2 | 0.088 | 11.9 | 25 | 0.48 / 0.70 |

Reading:
- **"Cost within ~0.01 of Smith" holds only for part of the judge set.** It holds for 02, 14 and 15 and for all mid tests.
  It does **not** hold for 01, 06, 10, 11, 19 and 23, where the judge implies 0.024–0.049 above Smith; v2 reproduces those
  well.
- **v2 still puts the cost too high where the judge says it is low.** On 02/14/15 v2 is 0.023–0.025 above Smith against a
  judge range whose top is 0.011–0.025. On the mid tests v2 is 0.009–0.021 against judge centers ≤ 0.003; on 04, 17 and 21 v2
  is above the judge's whole range. The calibration owner should look at this.
- **The order is not banded at a small k.** Mean displacement from the Smith rank is 17–52 positions in the loose family
  (90th percentile 38–113) and 10–20 in the mid family (90th percentile 22–44). A K ≈ 10 restricted-displacement DP cannot
  reach these moves; only p08/p21 come close.

## Table 2 — time curve of sol_g4 on v2 (mean of 100·ln(score / score at 4.6 s))

These are sequential runs (machine drift is a few 0.1% per file, small against these effects). 1.15 s and 18.4 s use 4
instance seeds; 60 s uses instance seed 1 only.

| family | 1.15 s | 18.4 s | 60 s |
|---|---|---|---|
| loose (36 files; 60 s: 9) | −0.93% (se 0.08) | **+0.42% (se 0.06)** | **+0.57% (se 0.17)** |
| mid (20 files; 60 s: 5) | −0.64% (se 0.10) | **+0.33% (se 0.06)** | **+0.45% (se 0.17)** |

Per test (18.4 s / 60 s):

| test | 18.4 s | 60 s |
|---|---|---|
| p10 | +1.05% | +1.72% |
| p23 | +0.78% | +0.94% |
| p03 | +0.79% | +1.04% |
| p06 | +0.52% | +0.56% |
| p17 | +0.41% | +0.61% |
| p15 | +0.39% | +0.61% |
| p04 | +0.31% | +0.33% |
| p14 | +0.30% | +0.30% |
| p01 | +0.26% | +0.19% |
| p19 | +0.22% | −0.02% |
| p02 | +0.20% | +0.49% |
| p11 | +0.07% | +0.32% |
| p08 | +0.07% | +0.20% |
| p21 | +0.06% | +0.07% |

Headroom on v2 is about the same size as on the old proxies (4× time ≈ +0.3–0.4%). It is concentrated in the sparse-S tests
10 and 23, the pinned mid test 03, and 06/15/17. Tests 08 and 21 (M ≈ 3N, narrow R band) are nearly converged.

(Sections 3–5, the solver comparisons on v2, follow.)
