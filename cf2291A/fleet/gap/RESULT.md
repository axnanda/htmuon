# fleet/gap — where could +8 judge points be?

**Bottom line.**
- **Total.** Brute compute finds **+6.1 judge points** of headroom over sol_g4's 4.6 s mean across the 25 tests
  (+0.68%). That is 300 s per test, plus up to two chained 300 s continuations on the tests that kept improving.
  It is a lower bound: the best-known is still rising on the sparse-gain tests 10 and 23.
- **Where.** Six tests hold **+3.3** of it: 10 (+0.95), 23 (+0.64), 6 (+0.53), 13 (+0.43, proxy unfaithful), 15 (+0.41)
  and 3 (+0.34). The other 19 hold +2.85, mostly 0.1–0.3 each. Test 20 holds 0.
- **Can perfect search reach +8?** Matching our best-known everywhere gives +6.1, not +8. The leaders must beat our
  ~5–15 min solutions on some tests. The most likely place is the loose and sparse-S half: 10, 23, 6, 13, 15, 3.
  There, 4× more time already captures 50–75% of the measured headroom, so the search is far from converged.
- **Which term.** Judge-weighted: risk +2.89, cost +1.74, gain +1.46. Better solutions mainly use lower-risk edges
  (R/edge −0.003…−0.009) and more top-5 successors. On 10, 13 and 6 they also cost less. They share only 33–51% of
  edges with any 4.6 s solution: different basins, not refinements.
- **Mechanism tested.** Over-weighting or under-weighting cost during the main phase (`sol_gap.cpp`, knob `CW`):
  negative. CW=0.7: −0.46% ± 0.12. CW=1.5: +0.04% ± 0.08.

## Setup

- **Instances** (`inst/`, not committed): proxy/inst/pNN_s1 for tests 1–8, 10, 11, 13–19, 21, 23 and 24. For 9, 12, 20,
  22 and 25: fleet/pxb stand-ins from `gen4.py`, seed 1, with the commands in pxb's COMMANDS.md; they reproduce the
  judge scores and per-edge S/R.
- **Baseline** `base46.csv`: sol_g4, TL 4.6, seeds 1–4, exclusive cores.
- **Round 1** `long300_r1.csv`: sol_g4 TL=300, seed 1.
- **Round 2** `long300_r2.csv`: warm start from the best-known order. It uses sol_pxb (g4 plus the `INIT` hook, built
  from branch claude/fleet-pxb), T0M=0.3, TL=300, seed 2.
- **Round 3** `long300_r3.csv`: a second chained step for 10, 23, 13 and 15.
- **Time curve** `tcurve.csv`: TL 18.4 and 73.6 s on the top 6.
- **Scoring.** The judge score per test is submit7's (probes/decoded.json col 12). Headroom % = best-known /
  mean(4.6 s) − 1. Judge points = headroom % × judge score.
- **Scripts.** `table.py` builds the table, `decomp.py` the decomposition, `charstats.py` / `charsum.py` /
  `invdist.py` the solution statistics, `multi2.py` the runner with a per-instance INIT template, and `round2.sh`,
  `round3.sh`, `tcurve.sh`, `cwexp.sh` the experiments.

## 1. Headroom per test (best-known vs g4 @ 4.6 s mean of 4 seeds)

| test | g4@4.6 mean (4) | best of 4 | best long | best known | headroom % | judge pts | judge score | from |
|---|---|---|---|---|---|---|---|---|
| 01 | 48.056 | 48.098 | 48.242 | 48.242 | +0.39 | +0.184 | 47.66 | long300_r1.csv |
| 02 | 43.515 | 43.569 | 43.837 | 43.837 | +0.74 | +0.320 | 43.32 | long300_r2.csv |
| 03 | 33.756 | 33.824 | 34.084 | 34.084 | +0.97 | +0.335 | 34.47 | long300_r2.csv |
| 04 | 32.656 | 32.681 | 32.824 | 32.824 | +0.51 | +0.168 | 32.67 | long300_r2.csv |
| 05 | 29.970 | 30.002 | 30.202 | 30.202 | +0.77 | +0.232 | 29.95 | long300_r1.csv |
| 06 | 37.942 | 38.076 | 38.464 | 38.464 | +1.38 | +0.527 | 38.30 | tcurve.csv |
| 07 | 32.249 | 32.258 | 32.258 | 32.258 | +0.03 | +0.010 | 32.09 | long300_r1.csv |
| 08 | 39.524 | 39.552 | 39.657 | 39.657 | +0.34 | +0.134 | 39.74 | long300_r2.csv |
| 09 | 29.112 | 29.120 | 29.234 | 29.234 | +0.42 | +0.122 | 29.22 | long300_r1.csv |
| 10 | 36.145 | 36.301 | 37.081 | 37.081 | +2.59 | +0.946 | 36.52 | long300_r3.csv |
| 11 | 47.056 | 47.098 | 47.186 | 47.186 | +0.28 | +0.130 | 46.65 | long300_r1.csv |
| 12 | 27.215 | 27.252 | 27.287 | 27.287 | +0.26 | +0.072 | 27.54 | long300_r1.csv |
| 13 | 39.066 | 39.206 | 39.719 | 39.719 | +1.67 | +0.425 | 25.42 | long300_r2.csv |
| 14 | 46.463 | 46.487 | 46.706 | 46.706 | +0.52 | +0.242 | 46.47 | long300_r1.csv |
| 15 | 43.908 | 44.029 | 44.318 | 44.318 | +0.93 | +0.410 | 44.03 | long300_r1.csv |
| 16 | 35.819 | 35.865 | 35.902 | 35.902 | +0.23 | +0.084 | 36.02 | long300_r2.csv |
| 17 | 32.930 | 32.952 | 33.152 | 33.152 | +0.67 | +0.221 | 32.85 | long300_r1.csv |
| 18 | 30.232 | 30.300 | 30.464 | 30.464 | +0.77 | +0.230 | 30.00 | long300_r2.csv |
| 19 | 40.932 | 41.013 | 41.153 | 41.153 | +0.54 | +0.216 | 40.11 | long300_r1.csv |
| 20 | 29.146 | 29.146 | 29.146 | 29.146 | +0.00 | +0.000 | 29.28 | long300_r1.csv |
| 21 | 41.154 | 41.248 | 41.265 | 41.265 | +0.27 | +0.110 | 41.15 | long300_r2.csv |
| 22 | 29.694 | 29.733 | 29.796 | 29.796 | +0.34 | +0.102 | 29.72 | long300_r2.csv |
| 23 | 35.735 | 35.945 | 36.389 | 36.389 | +1.83 | +0.644 | 35.20 | long300_r3.csv |
| 24 | 47.773 | 47.791 | 47.866 | 47.866 | +0.19 | +0.093 | 47.75 | long300_r1.csv |
| 25 | 27.507 | 27.551 | 27.685 | 27.685 | +0.65 | +0.180 | 27.78 | long300_r2.csv |

sum of judge-point headroom over 25 tests: +6.14  (x4 on the 100-test final)
top 6: 10 +0.95, 23 +0.64, 06 +0.53, 13 +0.43, 15 +0.41, 03 +0.34  = +3.29

Ranking cross-check with the judge's own data: the tests with the largest judge gain from 0.2 s to 4.6 s are 13 (8.8%),
10 (8.1%), 23 (6.8%), 6 (5.3%), 3 (4.3%) and 15 (3.1%). That is the same six tests.

Caveats:
- **Test 13.** Its proxy is unfaithful: proxy 39 vs judge 25.4 points. On the judge, 0.5 s → 4.6 s gains only +0.9%,
  so its real headroom is probably below the +0.43 listed.
- **9, 12, 20, 22, 25.** The stand-ins agree with fleet/pxb's near-exact DP and 300 s runs: about 0.3%.
- **Final testset.** Every number is ×4 on the 100-test final.

How the chained continuations behaved:
- From the 300 s best, round 2 improved 10 (+0.33%), 23 (+0.56%), 3 (+0.18%), 18 (+0.11%), 4 (+0.09%), 13 (+0.08%) and
  8 (+0.07%). The other 12 tests gained nothing.
- Round 3 improved 10 again (+0.38%). 23, 13 and 15 stayed flat.
- So best-known is near a plateau everywhere except test 10, which went 36.15 → 36.82 → 36.94 → 37.08 over
  4.6 s → 300 → 600 → 900 s and is still rising.
- **Independent fresh 600 s runs** (seed 7) gave 10 +2.00%, 23 +1.61%, 6 +1.37% and 13 +1.54%: below the chained best
  on 10, 23 and 13. On 6 it found the same value (38.4640) as the separate 73.6 s run, so that is probably a strong
  attractor. Chaining beats one longer run.

## 2. Time curve on the top six (single runs; headroom vs the 4.6 s mean)

| test | 18.4 s | 73.6 s | 300 s | 300+300 s chained | +300 more |
|---|---|---|---|---|---|
| 10 | +1.37% | +1.54% | +1.87% | +2.20% | +2.59% |
| 23 | +1.12% | +1.42% | +1.26% | +1.82% | +1.83% |
| 6 | +0.77% | +1.38% | +1.33% | +1.33% | – |
| 13 | +0.91% | +1.25% | +1.59% | +1.67% | +1.67% |
| 15 | +0.41% | +0.59% | +0.93% | +0.93% | +0.93% |
| 2 | +0.43% | +0.55% | +0.73% | +0.74% | – |

A 4× longer run (18.4 s) captures 50–75% of the long-run headroom on 10, 23, 13 and 6, about 1.8 judge points on the
top six. A search four times as efficient per CPU-second would be worth about that much. The fleet's 12-file average
(18.4 s: +0.44%) hides how steep the curve is on these tests.

## 3. What the best-known solutions have that the 4.6 s ones lack

**Decomposition** of each test's headroom: 100·Δln(Q+G) | −100·ΔC/B | −0.2·ΔE (mean over the 4 baseline seeds vs the
best-known), plus chains of consecutive edges whose successor is among the row's top 5 by w = S/(Q+G) − 0.002R:

| test | headroom % | gain term | cost term | risk term | mean top5-chain 4.6s/best | edges in top5-chains>=5, 4.6s/best |
|---|---|---|---|---|---|---|
| 01 | +0.39 | +0.13 | +0.16 | +0.10 | 2.28 / 2.28 | 0.159 / 0.170 |
| 02 | +0.74 | +0.15 | +0.23 | +0.36 | 2.25 / 2.44 | 0.140 / 0.125 |
| 03 | +0.97 | +0.05 | +0.38 | +0.55 | 1.44 / 1.56 | 0.008 / 0.040 |
| 04 | +0.51 | +0.52 | +0.13 | -0.14 | 1.76 / 1.90 | 0.050 / 0.081 |
| 05 | +0.77 | +0.21 | +0.10 | +0.46 | 1.34 / 1.38 | 0.003 / 0.000 |
| 06 | +1.37 | +0.26 | +0.75 | +0.35 | 2.06 / 2.24 | 0.069 / 0.132 |
| 07 | +0.03 | -0.03 | +0.00 | +0.05 | 1.49 / 1.47 | 0.000 / 0.000 |
| 08 | +0.34 | +0.02 | +0.05 | +0.26 | 1.55 / 1.56 | 0.020 / 0.031 |
| 09 | +0.42 | +0.09 | +0.03 | +0.30 | 1.62 / 1.65 | 0.020 / 0.023 |
| 10 | +2.56 | +0.83 | +0.83 | +0.90 | 2.44 / 2.74 | 0.196 / 0.238 |
| 11 | +0.28 | -0.45 | +0.26 | +0.47 | 1.99 / 1.91 | 0.059 / 0.103 |
| 12 | +0.26 | +0.09 | -0.00 | +0.17 | 1.12 / 1.12 | 0.000 / 0.000 |
| 13 | +1.66 | +0.39 | +0.82 | +0.44 | 1.84 / 1.99 | 0.072 / 0.106 |
| 14 | +0.52 | +0.23 | +0.14 | +0.15 | 2.04 / 2.15 | 0.130 / 0.113 |
| 15 | +0.93 | +0.65 | +0.00 | +0.28 | 2.15 / 2.27 | 0.099 / 0.159 |
| 16 | +0.23 | -0.05 | +0.07 | +0.22 | 1.41 / 1.38 | 0.000 / 0.000 |
| 17 | +0.67 | +0.29 | +0.15 | +0.23 | 1.74 / 1.86 | 0.047 / 0.072 |
| 18 | +0.77 | +0.28 | +0.11 | +0.37 | 1.34 / 1.34 | 0.000 / 0.000 |
| 19 | +0.54 | +0.09 | +0.08 | +0.36 | 2.35 / 2.35 | 0.179 / 0.214 |
| 20 | +0.00 | +0.00 | -0.00 | -0.00 | 1.25 / 1.25 | 0.000 / 0.000 |
| 21 | +0.27 | +0.17 | +0.05 | +0.05 | 1.41 / 1.46 | 0.011 / 0.000 |
| 22 | +0.34 | +0.13 | +0.08 | +0.13 | 1.51 / 1.60 | 0.013 / 0.034 |
| 23 | +1.81 | +0.93 | +0.20 | +0.69 | 2.56 / 2.48 | 0.198 / 0.218 |
| 24 | +0.19 | -0.26 | +0.18 | +0.27 | 2.18 / 1.94 | 0.153 / 0.095 |
| 25 | +0.64 | -0.56 | +0.04 | +1.16 | 1.17 / 1.11 | 0.000 / 0.000 |

Judge-weighted sum over the 25 tests: gain +1.46, **cost +1.74, risk +2.89** points.
- **Cost** dominates only on 10 (early: C/B 0.700 → 0.687 within the first 300 s) and 13; it is a sizeable part on 6
  and 3.
- **Risk** is positive on 23 of 25 tests and is the largest term on 2, 3, 5, 6, 9, 11, 18, 19, 25.
- **Gain** leads on 4, 15, 23 and is negative on 11, 24, 25, where gain was traded for risk.

**Solution statistics**, best-known vs the mean of the 4.6 s solutions:

| test | dS/e | dR/e | dC/B | Smith disp 4.6/best | top1 4.6/best | top5 4.6/best | S>=90 4.6/best | shared edges best vs 4.6 | mean |dpos| |
|---|---|---|---|---|---|---|---|---|---|
| 10 | +0.71 | -0.0090 | -0.0083 | 0.125 / 0.119 | 0.211 / 0.232 | 0.593 / 0.625 | 0.498 / 0.501 | 0.39 | 41.1 |
| 23 | +0.81 | -0.0069 | -0.0020 | 0.122 / 0.120 | 0.233 / 0.244 | 0.610 / 0.615 | 0.507 / 0.531 | 0.44 | 36.1 |
| 06 | +0.35 | -0.0035 | -0.0075 | 0.120 / 0.111 | 0.161 / 0.160 | 0.504 / 0.533 | 0.448 / 0.451 | 0.45 | 28.5 |
| 13 | +0.54 | -0.0045 | -0.0082 | 0.181 / 0.176 | 0.141 / 0.164 | 0.472 / 0.533 | 0.606 / 0.633 | 0.33 | 31.9 |
| 15 | +0.92 | -0.0029 | -0.0000 | 0.075 / 0.076 | 0.143 / 0.178 | 0.521 / 0.550 | 0.642 / 0.678 | 0.43 | 26.0 |
| 03 | +0.06 | -0.0055 | -0.0038 | 0.078 / 0.076 | 0.091 / 0.104 | 0.338 / 0.375 | 0.527 / 0.521 | 0.47 | 13.7 |
| 02 | +0.22 | -0.0045 | -0.0023 | 0.075 / 0.074 | 0.164 / 0.175 | 0.559 / 0.586 | 0.664 / 0.682 | 0.47 | 22.4 |
| 05 | +0.28 | -0.0052 | -0.0010 | 0.062 / 0.061 | 0.066 / 0.069 | 0.259 / 0.269 | 0.500 / 0.506 | 0.49 | 9.8 |
| 14 | +0.32 | -0.0020 | -0.0014 | 0.072 / 0.069 | 0.144 / 0.147 | 0.508 / 0.524 | 0.630 / 0.644 | 0.48 | 20.1 |
| 17 | +0.40 | -0.0028 | -0.0015 | 0.045 / 0.043 | 0.126 / 0.132 | 0.443 / 0.455 | 0.587 / 0.569 | 0.50 | 15.0 |
| 18 | +0.38 | -0.0037 | -0.0011 | 0.058 / 0.057 | 0.076 / 0.072 | 0.260 / 0.271 | 0.463 / 0.473 | 0.49 | 10.0 |
| 19 | +0.13 | -0.0057 | -0.0008 | 0.104 / 0.101 | 0.212 / 0.223 | 0.571 / 0.591 | 0.502 / 0.509 | 0.51 | 17.9 |

- **Edge quality.** The best solutions use a higher share of top-5 successors, by +1 to +6 points (13: 0.47 → 0.53),
  and of top-1 successors (15: 0.14 → 0.18). R/edge is uniformly lower, by 0.002–0.009, at equal or higher S.
- **Coarse order is about the same.** Smith displacement barely changes (≤ 0.006 of N; slightly closer to Smith on 10,
  13 and 6).
- **Cost on test 10 is long-range.** On 10, the 4.6 s solutions' extra cost over the Smith order (0.084–0.090 B vs
  0.074 B) sits a third in inverted pairs more than 100 positions apart and a third at 50–100 (`invdist.py`).
- **Different basins.** Best and 4.6 s solutions share only **33–51% of their edges**, with mean position shifts of
  10–41. Two independent 4.6 s runs also share only 30–45%. Many near-equal basins exist, and the 4.6 s anneal stops in
  a worse one. Window DP and 2-block exchange cannot bridge this; earlier rounds showed 4.6 s outputs are already local
  optima for both.

What a constructive or guided method could target: per-agent successor quality (top-5 share +3–6 points), lower-risk
edges at fixed S, and on 10/13/6 a cheaper coarse order, all without loss of the other terms. The difference is global
restructuring, not polish.

## 4. Mechanism tested: cost weight during the main phase (`sol_gap.cpp`, knob `CW`, `CWEND`=0.85)

Rationale: on 10, 13 and 6 the long runs first reduce cost, so I tested a cost term weighted ×CW until 85% of the
schedule and then the true objective. CW=1 is byte-identical to g4 (checked at fixed MAXIT). Paired runs were 6 loose
tests (10, 23, 6, 13, 15, 2) × 3 seeds at 4.6 s, all on one pinned core:

| CW | mean vs g4 | se | per test |
|---|---|---|---|
| 0.7 | **−0.46%** | 0.12 | all six negative (−0.14…−0.85) |
| 1.5 | +0.04% | 0.08 | 23 +0.39, 10 −0.06, 15 −0.12 … noise |

The SA's cost balance is already right; re-weighting cost does not shorten the convergence gap. `sol_gap.cpp` is
therefore not a candidate.

## 5. Conclusions and what I would do next

1. **+8 is not reachable by search alone at our best-known level.** That level is +6.1 on these proxies, probably
   +5.8 after discounting test 13. Even a perfect search would need to beat our ~15-min best-known by another ≈ 0.2%
   on average. That is plausible only on 10, 23 (still climbing), 6, 13, 15 and 3.
2. **The lever is search efficiency on the loose / sparse half,** not new terms or weights: 10, 23, 6, 13, 15, 3, then
   2, 5, 17, 18, 14. These are unconverged at 4.6 s; a 4× efficiency gain ≈ +1.8 points on the top six.
3. **Most specific untried idea: sparse-aware heat-bath for tests 10 and 23** (Q = 0, 80% of S = 0). The full O(N)
   insertion scan spends most of its work on positions whose new edges have S = 0. Candidate positions next to the
   ~100 nonzero-S partners of the segment ends, plus a cheap cost-only proposal for the rest, could make each move
   several times cheaper there. Earlier neighbour-list attempts lost on dense-S sets, which is a different regime.
   Second: risk-aware candidate ordering, since half the headroom is risk.
4. **Constrained tests are done:** 9/12/22/25/20, as fleet/pxb found, plus 7/16/24/21 (≤ 0.3%).
