# c09 (Q25: judge tests 9, 22 | 5, 18 | 8, 21) — family specialist, round 3

Status: IN PROGRESS (this file is updated as results come in). Baseline: `cf2291A/sol_final_r2.cpp`, TL 4.75 s CPU clock
(`wallSlack=100`), 4 arms at once, one per core. Gains are 100 ln(cand/base).

## Step 0: headroom map (stand-ins pv3 p05/p09/p18/p21/p22 s1-s4 + generated p08 s1-s4, N=319)

Baseline at 4.75 s: 3 seeds per instance (sd of a single run 0.05-0.12 %). 60 s: 1 run per instance (24). 300 s: 8 instances.
Gain per term: S = ln(Q+G) part, R = -0.002 dE part, C = -dC/B part (all in %).

| family | 60 s total (S / R / C) | 300 s total (S / R / C) | n(300) |
|---|---|---|---|
| p05 (M=5N) | +0.104 (+0.007 / +0.076 / +0.021) | +0.196 (-0.016 / +0.224 / -0.011) | 1 |
| p18 (M=5N) | +0.303 (+0.324 / -0.020 / -0.001) | +0.376 (+0.362 / +0.010 / +0.004) | 1 |
| p09 (S band) | +0.256 (+0.164 / +0.050 / +0.042) | +0.387 (+0.277 / +0.017 / +0.092) | 2 |
| p22 (S band) | +0.319 (+0.196 / +0.269 / -0.147) | +0.351 (+0.101 / +0.407 / -0.157) | 2 |
| p08 (low R) | +0.070 (+0.032 / +0.062 / -0.024) | +0.117 (+0.267 / -0.183 / +0.033) | 1 |
| p21 (low R) | +0.081 (+0.093 / -0.000 / -0.012) | +0.037 (+0.035 / -0.119 / +0.121) | 1 |

Class mean at 300 s: about +0.25 % on stand-ins, i.e. about +0.12 % on the judge after the known 2x over-response of
constrained stand-ins (pv3 RESULT §4). The class is nearly converged: 5, 8, 21 have essentially nothing left in time;
9, 18, 22 have +0.35-0.39 % (stand-in) left, about half of it after transfer. Raw rows: `headroom.tsv`, table `headroom.txt`.

Structure of the final orders (4.75 s, `reach.py`): cost is 0.4-2.4 % of B above the Smith order; median insertion reach
is only 5-7 positions (p22: 12-14) because 4-11 % of agents sit on a window wall and block shifting; two runs of equal
quality share only 40-50 % of their edges on 9/18/22 (72 % on p05): a glassy landscape.

Assignment relaxation (window- and precedence-compatible arcs, cost at Smith; `bound.py`) vs our 300 s order:
p09 7.4 %, p22 7.8 %, p05 9.5 %, p18 10.5 %, p08 4.1 %, p21 4.6 % above us (loose bound; structural share being measured).

## Gates on this class
All six stand-in families run with midF=1, ldF=0, sparseS=0, looseF=0, scanDef=0, skipRate=0 (midF sets it to 0 because
fewer than 5 % of agents are tight), pHB=82, pHS=18 (so only heat-bath insertion and heat-bath swap moves run), MGk=1.

## Step 1a: one-knob calibration screens (24 stand-ins x 1 seed, one shared base arm per job; se 0.025-0.05)

| knob (multiplier) | ALL | notes per family (4 jobs each, noisy) |
|---|---|---|
| adA0 x0.6 / x1.6 | -0.074 ± 0.028 / -0.057 ± 0.036 | |
| adA1 x0.6 / x1.6 | -0.080 ± 0.038 / -0.008 ± 0.026 | |
| qF x2.5 | -0.020 ± 0.025 | |
| qM x2.5 / x0.5 | -0.045 ± 0.034 / -0.057 ± 0.033 | |
| glue off / GB x2 | -0.136 ± 0.051 / -0.106 ± 0.029 | glue off: p09 -0.41, p22 -0.46 |
| fU x2.5 | +0.036 ± 0.025 | |
| pHB 70 / 94 | -0.020 ± 0.029 / -0.019 ± 0.031 | |
| tournament off | -0.060 ± 0.029 | |
| lenMax 12 | +0.029 ± 0.040 | |
| pLq x2 / x0.5 | +0.018 ± 0.032 / +0.001 ± 0.052 | |
| base x0.7 / x1.4 | +0.001 ± 0.031 / -0.059 ± 0.033 | |
| skipRate 26 / 64 / 128 | -0.001 ± 0.032 / +0.030 ± 0.032 / +0.048 ± 0.039 | |
| Metropolis branch 8 % / 4 % / 2 % | -0.029 ± 0.024 / -0.078 ± 0.024 / -0.016 ± 0.026 | |

Sub-family screens (8 stand-ins x 3 seeds = 24 jobs):
- 9/22: GB x1.5 +0.042 ± 0.037, gThr x0.75 +0.057 ± 0.041, gThr x1.25 -0.033 ± 0.035.
- 5/18: skipRate 128 -0.002 ± 0.031, base x0.7 +0.068 ± 0.026, fU x2.5 -0.007 ± 0.035.
