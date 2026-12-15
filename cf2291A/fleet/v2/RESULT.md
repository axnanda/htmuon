# fleet/v2 — decisive comparisons re-run on proxy v2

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


## Table 3 — interleaved A/B on v2 (B vs sol_g4; A and B of each pair run at the same time; run seeds 11 and 12; 56 files)

| B | all | loose (gated or not) | mid | per test (mean %) |
|---|---|---|---|---|
| **sol_s8** (g4 without persistence bonus) | **−0.600% ± 0.045** (t −13) | −0.750% ± 0.060 | −0.329% ± 0.040 | all negative: p10 −1.50, p23 −1.52, p14 −0.71, p06 −0.65, p19 −0.66, p17 −0.55 … p08 −0.08 |
| **scr_core** (my O(1)-proposal annealer, run seed 11 only) | **−2.667% ± 0.386** | −2.973% ± 0.472 | −1.747% ± 0.555 | p10 −8.6, p23 −7.5, p03 −4.3; **invalid on p04/p17 (all 8 files)** |
| **sol_spd** (speed) | +0.065% ± 0.029 (t 2.2) | +0.067% ± 0.039 | +0.061% ± 0.043 | p01 +0.20, p06 +0.21, p17 +0.13, p03 +0.12 |
| **sol_mid** (gated: mid) | +0.085% ± 0.034 | +0.030% ± 0.045 (ungated, noise) | **+0.184% ± 0.044 (t 4.2)** | p03 +0.47, p04 +0.15, p17 +0.11, p21 +0.11, p08 +0.08 |
| **sol_loo** (gated: loose n ≥ 350) | +0.114% ± 0.041 | **+0.191% ± 0.059 (t 3.3)** | −0.026% ± 0.035 (ungated, noise) | p23 +0.98, p15 +0.33, p06 +0.28, p02 +0.11 |
| **sol_scan** (gated: loose n ≥ 200) | +0.039% ± 0.031 | +0.069% ± 0.045 (t 1.5) | −0.015% ± 0.027 (ungated, noise) | p23 +0.56, others within ±0.1 |

On the ungated side, sol_mid, sol_loo and sol_scan run byte-identical g4 code paths. Those rows (±0.03%) show the noise floor
of the interleaved method.

Answers:
- **(4) The persistence bonus is worth +0.6% on v2**, more than on the old proxies (+0.43%). It holds in every test, most on
  the sparse-S tests 10/23 (+1.5%). Keep it in any integration.
- **(2) The O(1)-proposal verdict holds when cost is nearly free.** −2.7% (loose −3.0%, mid −1.7%) against −3.9% on the old
  proxies. The scr prototype also outputs over-budget orders on the tight-budget mid tests 04/17 (it has no budget repair) —
  one more reason it is not a candidate.
- **(3) Gains that survive on v2:**
  - sol_mid on mid: +0.18%, t 4.2 (old proxies: +0.14%).
  - sol_loo on loose: +0.19%, t 3.3 (old: +0.16%).
  - sol_spd: +0.07%, t 2.2 (old: +0.04%).
  - sol_scan on loose: +0.07%, t 1.5, carried by p23 alone (old: +0.08%). Not confirmed on v2.

  All four have the same sign as on the old proxies. The two family-gated ones are the solid ones; they gate on disjoint
  families and could be combined.

## Section 4 — (5) banded structure and exact local polish on v2

- **Displacement from the Smith order is not small** (Table 1). Mean |pos − Smith rank| is 17–52 in the loose family and 10–20
  in the mid family; the 90th percentile is 22–113. Solution edges are not short-range either: 25–35% of them (mid: 35–55%)
  lie outside both endpoints' top-8 partner lists.
- **Restricted-displacement DP polish adds almost nothing.** bb2's `bs.cpp` (Balas–Simonetti, K = 10, exact cost, windows,
  precedence) on sol_g4's 4.6 s outputs gave:
  - p03_s1 +0.044%, p03_s2 +0.014%, p08_s1 +0.014%;
  - exactly 0 on p04, p08_s2, p17, p21 (s1, s2) and on loose p01, p06, p15 (s1, s2).

  So on v2 too, sol_g4's outputs are locally optimal for every compound move of displacement < 10, except a few hundredths of
  a percent on the pinned mid test 03. The headroom in Table 2 (+0.3–0.6% at 4–13× time) lies in different basins, not in
  local reordering.
- **Smith start and rank-limited scans: not built, for measured reasons.**
  - g4's start is already the deadline-first order with a Smith tie-break, which is close to Smith on these windows.
  - The insertion scans are already short (about 46 gaps per direction, stopped by window-blocked agents; fleet/scan profile).
  - A rank-distance cap below the observed 90th-percentile displacement (38–113) would forbid moves the solutions use. A cap
    above it saves under 25% of only the scan time.

## Bottom line for the fleet

1. **Trust on v2:** the time headroom (Table 2), the persistence bonus (+0.6%), and the family-gated sol_mid and sol_loo
   gains. sol_spd is small but positive.
2. **Do not trust:** O(1)/cheap-proposal engines (−2.7%), banded or small-K DP ideas, and sol_scan's loose gain (p23 only).
3. **For the v2 calibrator:** on judge tests 02/14/15 and 04/17/21, v2 still puts sol_g4's cost 0.01–0.03 above what the
   judge implies (Table 1). On 01/06/10/11/19/23 it matches.

Files: `abi.sh` (interleaved A/B), `run_ab.sh`, `timecurve.sh`, `tc_table.py`, raw results `ab_v2.log`, `abi_*_results.txt`,
`timecurve_v2.txt`, `bs_polish_v2.txt`, `edgerank_g4_46.txt`, and the pv2 copy used (`pv2/`, see `pv2/SOURCE.txt`).
Binaries of the other workers were built from their branches at the time of the run: fleet-spd 15a0408, fleet-mid b4c9d1d,
fleet-loo 4751e66, fleet-bb2 cb8fc3a.
