# c03 (WIN: judge tests 3, 16; small 7, 20) — work in progress

Baseline `cf2291A/sol_final_r2.cpp`, TL 4.75 s, CPU clock (`wallSlack=100`). Stand-ins: `p03_s1..4` (fleet/ref), fresh `p03_s5..16`,
`p16_s1..16`, `p07_s1..8`, `p20_s1..8` from pv3 `gen6.py` + `specs_v3.txt` lines 03/16/07/20 (p03_s1 reproduced byte for byte).
Gain = 100 ln(cand/base), paired by (instance, seed).

## Step 0: headroom (1 seed, CPU clock), gain over TL 4.75 (S, risk, cost terms)
| inst | TL 60 | TL 300 |
|---|---|---|
| p03_s1 | +0.879 (+0.287 +0.604 -0.013) | +0.922 (-0.122 +0.876 +0.167) |
| p03_s2 | +0.723 (+0.132 +0.512 +0.078) | +0.778 (+0.319 +0.421 +0.039) |
| p03_s3 | +0.484 (+0.197 +0.320 -0.033) | +0.971 (+1.061 -0.186 +0.096) |
| p03_s4 | +0.778 (+0.248 +0.718 -0.189) | +1.150 (+0.425 +0.730 -0.005) |
| p16_s1 | +0.356 | +0.356 (identical order) |
| p16_s2 | +0.240 | +0.269 |
| p16_s3 | +0.081 | +0.049 |
| p16_s4 | +0.173 | +0.108 |
| p07_s1..4 | +0.004 +0.330 +0.202 +0.058 | - |
| p20_s1..4 | 0 0 0 0 (identical orders) | - |

Test 3 has the headroom (+0.72 % at 60 s, +0.96 % at 300 s). Test 16 converges by 60 s (+0.2 %). Test 20 is converged; test 7 has ~0.15 %.

(more below as it is measured)
