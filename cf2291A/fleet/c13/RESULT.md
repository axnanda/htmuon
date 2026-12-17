# c13 (COPULA, judge test 13): family specialist, round 3 — WORK IN PROGRESS

Baseline: `cf2291A/sol_final_r2.cpp` (CPU-clock build, `wallSlack=100`), TL 4.75 s. Gains are 100 ln(cand/base), paired.
Stand-ins: `fleet/ref/inst/p13_s1..s4` (pv3, Gaussian copula, latent cSR 0.97 -> Pearson corr(S,R) 0.967).
Fresh instances: `tools/mk_fresh.sh` (gen6.py, spec line 13, seeds 11-18, latent cSR 0.97 / 0.8135 / 0.5176 -> Pearson 0.97 / 0.80 / 0.50;
same seed = same S, Q, O, pin, constraints; only R changes).

## Step 0: headroom (one seed per instance, CPU clock)

| p13 | 0.2 s | 0.5 s | 1 s | 2 s | 4.75 s | 60 s | 300 s |
|---|---|---|---|---|---|---|---|
| s1 | 25.257 | 25.369 | 25.395 | 25.430 | 25.490 | 25.505 | 25.506 |
| s2 | 25.309 | 25.408 | 25.514 | 25.571 | 25.597 | 25.647 | 25.659 |
| s3 | 25.130 | 25.283 | 25.329 | 25.346 | 25.419 | 25.445 | 25.440 |
| s4 | 25.387 | 25.497 | 25.541 | 25.580 | 25.591 | 25.613 | 25.629 |

- 4.75 -> 60 s: +0.11 %; 4.75 -> 300 s: +0.13 % (s1 +0.06, s2 +0.24, s3 +0.08, s4 +0.15). **Below 0.2 %: the class is converged for this solver.**
- 0.2 -> 4.75 s is only +1.0 % with r2 (the judge's +8.8 % for 0.2 -> 4.6 s was measured with an older build).
- Terms at 300 s vs 4.75 s: nothing systematic (ln(Q+G) +-0.006, C/B +-0.001, 0.002E +-0.005 per instance).
- corr 0.8 (c13r80_s11/s12): 4.75 -> 60 s +0.35 / +0.50 %; corr 0.5 (c13r50_s11/s12): +0.69 / +0.91 %.

## Which correlation is test 13?
Judge readings for test 13 (old builds): S/edge 55 (bucket 52.5-57.5), R/edge 0.35 (0.325-0.375), score 25.4.
r2 on the copula at 4.75 s: corr 0.97 -> S/edge 56-57, R/edge 0.37-0.38, 25.4-25.6; corr 0.8 -> S/edge 70, R/edge 0.23, 32.6;
corr 0.5 -> S/edge 82, R/edge 0.14, 39.5. Only corr ~0.965-0.97 fits the judge's readings (the probe bucket ">= 0.2" is just its top bucket).

## Upper bounds (p13_s1, 300 s order)
- Pairing value v = S/den - 0.002R: sd 1.47e-4 per pair (x and y sds 5.7e-4 each); Smith-adjacent swap costs 3.9e-8, rank distance 50: 3.2e-6.
- Assignment bound on pairing alone 0.221 vs our 0.174; a valid bound with a displacement charge per edge leaves a 5.6 % gap (loose: its
  cost side is 2.5x below the true cost of our own order). Inconclusive.

## Balas-Simonetti DP polish (lead from the brief): exact zero
`tools/bsdp.cpp`: exact DP over all orders with displacement < K relative to the current order (cost exact because the placed set fixes
the prefix sum; ln(Q+G) linearised, re-evaluated exactly; windows and precedence enforced). Verified: repairs a perturbed order exactly
(+0.543 %). On r2 outputs: K=8, 10, 12, 13 -> +0.000 % on p13_s1 (0.2 s and 4.75 s outputs), s2, s3. The solver's final orders are optimal
in the whole K<=13 neighbourhood; all remaining differences between runs are coarse (displacements >= 13).
