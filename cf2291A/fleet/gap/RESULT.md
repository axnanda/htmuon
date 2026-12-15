# fleet/gap — where can +8 judge points be? (IN PROGRESS, partial tables)

Instances (`inst/`, not committed): proxy/inst/pNN_s1 for tests 1–8, 10, 11, 13–19, 21, 23, 24; fleet/pxb stand-ins
(gen4.py, seed 1) for 9, 12, 20, 22, 25 (they reproduce the judge's scores and per-edge S/R). Baseline: sol_g4, TL 4.6,
seeds 1–4. Brute force: sol_g4 TL=300 (seed 1), then chained warm starts (sol_pxb INIT hook). Judge score per test =
submit7's (probes/decoded.json col 12). Headroom % = best-known / mean(4.6 s) − 1; judge points = headroom % × judge score.

Partial table (round 1 still running; rows without a long result show only the best-of-4 seed headroom):

| test | g4@4.6 mean (4) | best of 4 | best long | best known | headroom % | judge pts | judge score | from |
|---|---|---|---|---|---|---|---|---|
| 01 | 48.056 | 48.098 | - | 48.098 | +0.09 | +0.042 | 47.66 | base |
| 02 | 43.515 | 43.569 | 43.834 | 43.834 | +0.73 | +0.318 | 43.32 | long300_r1.csv |
| 03 | 33.756 | 33.824 | 34.023 | 34.023 | +0.79 | +0.273 | 34.47 | long300_r1.csv |
| 04 | 32.656 | 32.681 | - | 32.681 | +0.08 | +0.025 | 32.67 | base |
| 05 | 29.970 | 30.002 | - | 30.002 | +0.11 | +0.033 | 29.95 | base |
| 06 | 37.942 | 38.076 | 38.447 | 38.447 | +1.33 | +0.509 | 38.30 | long300_r1.csv |
| 07 | 32.249 | 32.258 | - | 32.258 | +0.03 | +0.010 | 32.09 | base |
| 08 | 39.524 | 39.552 | - | 39.552 | +0.07 | +0.028 | 39.74 | base |
| 09 | 29.112 | 29.120 | - | 29.120 | +0.03 | +0.008 | 29.22 | base |
| 10 | 36.145 | 36.301 | 36.821 | 36.821 | +1.87 | +0.684 | 36.52 | long300_r1.csv |
| 11 | 47.056 | 47.098 | - | 47.098 | +0.09 | +0.041 | 46.65 | base |
| 12 | 27.215 | 27.252 | - | 27.252 | +0.13 | +0.037 | 27.54 | base |
| 13 | 39.066 | 39.206 | 39.686 | 39.686 | +1.59 | +0.403 | 25.42 | long300_r1.csv |
| 14 | 46.463 | 46.487 | 46.706 | 46.706 | +0.52 | +0.242 | 46.47 | long300_r1.csv |
| 15 | 43.908 | 44.029 | 44.318 | 44.318 | +0.93 | +0.410 | 44.03 | long300_r1.csv |
| 16 | 35.819 | 35.865 | - | 35.865 | +0.13 | +0.046 | 36.02 | base |
| 17 | 32.930 | 32.952 | - | 32.952 | +0.07 | +0.022 | 32.85 | base |
| 18 | 30.232 | 30.300 | - | 30.300 | +0.22 | +0.067 | 30.00 | base |
| 19 | 40.932 | 41.013 | - | 41.013 | +0.20 | +0.079 | 40.11 | base |
| 20 | 29.146 | 29.146 | - | 29.146 | +0.00 | +0.000 | 29.28 | base |
| 21 | 41.154 | 41.248 | - | 41.248 | +0.23 | +0.093 | 41.15 | base |
| 22 | 29.694 | 29.733 | - | 29.733 | +0.13 | +0.039 | 29.72 | base |
| 23 | 35.735 | 35.945 | 36.186 | 36.186 | +1.26 | +0.444 | 35.20 | long300_r1.csv |
| 24 | 47.773 | 47.791 | - | 47.791 | +0.04 | +0.018 | 47.75 | base |
| 25 | 27.507 | 27.551 | - | 27.551 | +0.16 | +0.044 | 27.78 | base |

sum of judge-point headroom over 25 tests: +3.92  (x4 on the 100-test final)
top 6: 10 +0.68, 06 +0.51, 23 +0.44, 15 +0.41, 13 +0.40, 02 +0.32  = +2.77
