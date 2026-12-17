# c09 (Q25: judge tests 9, 22 | 5, 18 | 8, 21) — family specialist, round 3

**Verdict: clean negative. The class is nearly converged in time and the solver is calibrated for it. No patch is proposed.**
Nothing reached the win line (+0.15 % at 3 se on fresh instances); the largest resolved effects are +0.025 % (8/21) and
an unconfirmed +0.03-0.05 % (5/18), both too small to be worth bytes. The class-specific structural move (precedence-closure
insertion for the precedence-limited sub-families) is valid but negative on 5/18 and null on 8/21 (section 5).
Follow-ups requested by the coordinator: (i) planted experiment (section 6): r2 recovers the planted optimum EXACTLY on
5/9/18 at 4.75 s and on 22 at 60 s, so confinement hides no search loss here and soft constraints are not indicated;
(ii) c12's precedence-ideal beam (section 7): +0.060 ± 0.008 % on fresh 8/21 (2+2, 7 se; +0.071 ± 0.013 with a 45 %
time share), null on 5, negative on 18. Resolved but below the +0.15 % line; free to add if the c12 beam ships anyway.

Baseline: `cf2291A/sol_final_r2.cpp` (md5 d863ec50...), TL 4.75 s, CPU clock (`wallSlack=100`), runs pinned one per core,
4 at a time. Gain = 100 ln(cand/base), paired per job. Stand-ins: pv3 `p05 p09 p18 p21 p22 _s1..s4` and generated
`p08_s1..s4` (N=319, `gen6.py` + `specs_v3.txt` line 08). Fresh: `_s11..s18` of all six (48 files, same generator).
Generator check: `gen6.py` reproduces `p21_s1` byte for byte.

## 1. Headroom map (Step 0)

Baseline at 4.75 s: 3 seeds per instance (single-run sd 0.05-0.12 %). 60 s: 1 run per instance (4 per family).
300 s: 1-3 runs on 8 instances. Term split: S = ln(Q+G) part, R = -0.002 dE part, C = -dC/B part (all in %).

| family | judge test | 60 s gain (S / R / C) | 300 s gain (S / R / C) | n(300 s) |
|---|---|---|---|---|
| p05 (M=5N) | 5 | +0.104 (+0.007 / +0.076 / +0.021) | +0.196 (-0.016 / +0.224 / -0.011) | 1 |
| p18 (M=5N) | 18 | +0.303 (+0.324 / -0.020 / -0.001) | +0.32 mean of 3 (sd 0.06), first run +0.376 (+0.362 / +0.010 / +0.004) | 3 |
| p09 (S band) | 9 | +0.256 (+0.164 / +0.050 / +0.042) | +0.387 (+0.277 / +0.017 / +0.092) | 2 |
| p22 (S band) | 22 | +0.319 (+0.196 / +0.269 / -0.147) | +0.31 mean of 3 (sd 0.04); 2-instance mean +0.351 (+0.101 / +0.407 / -0.157) | 2 (+2) |
| p08 (low R) | 8 | +0.070 (+0.032 / +0.062 / -0.024) | +0.117 (+0.267 / -0.183 / +0.033) | 1 |
| p21 (low R) | 21 | +0.081 (+0.093 / -0.000 / -0.012) | +0.037 (+0.035 / -0.119 / +0.121) | 1 |

- Class mean at 300 s about +0.25 % on stand-ins, i.e. about **+0.12 % on the judge** after the 2x over-response of
  constrained stand-ins (pv3 RESULT §4). By the brief's rule (< +0.2 %) the class is nearly converged.
- 5, 8, 21: nothing left in time. 9, 18, 22: +0.31-0.39 % (stand-in), of which 60 s already gets +0.26-0.32 %;
  60 -> 300 s adds only about +0.03 %/doubling. The 300 s level is sharp: 3 runs each on p18_s1 / p22_s1 have sd 0.06 / 0.04 %.
- Raw: `headroom.tsv`, `data/h300b.tsv`; table `headroom.txt` (`head.py`).

## 2. What the class looks like to the solver

- Gates (all six families): midF=1, ldF=0, sparseS=0, looseF=0, scanDef=0, skipRate=0, pHB=82, pHS=18 (only heat-bath
  insertion and heat-bath swap run), MGk=1, kSl 8 (9/22/8/21) or 16 (5/18), anyOvf=0.
- 23-31 M iterations per 4.75 s run, 2.4-2.7 % of them accepted (0.6-0.8 M moves, about 1,500 per agent). Normal speed.
- The acceptance controller keeps T almost **flat** from 5 % to 90 % of the run (p18: 2.2-2.9e-4, p09: 1.7-2.2e-4),
  then the glue is removed (94 %) and the quench drops T 3-5x. The upper clamp is only approached near the end
  (Tad/thi 0.75-0.85 at el 0.85-0.90). Trace: `knob_dbgT.cpp` (CPU-clock build), env `DBGT=1`, prints every 5 % of the run.
- Final orders: cost 0.4-2.4 % of B above the Smith order. Median insertion reach 5-7 positions (p22: 12-14).
  What stops an insertion (`reach2.py`, share of agents, right / left):
  5/18: successor or predecessor 54-56 %, another agent's window wall 19-24 %, own window 19-24 %;
  8/21: precedence 41-46 %, wall 23-35 %, own window 24-29 %;
  9/22: wall 45-63 %, own window 30-42 %, precedence 4-10 %.
- Glassy: two runs of equal quality share only 40-50 % of their edges on 9/18/22 (72 % on p05); 35-40 % of the
  full-window agents sit > 20 positions apart between runs.

## 3. Is the gap to the bound search failure? (no)

Assignment relaxation (`bound.py`: arcs allowed if window-compatible and not implied by precedence through an
intermediate; cost at Smith; ln(Q+G) linearised at G0, best G0 of five) vs our 300 s (or 60 s) order:

| family | N=120 (4.75 s = 60 s, identical orders) | N=200 | N=300 | stand-in N |
|---|---|---|---|---|
| 18 (M=5N) | 7.06 / 7.31 % | 7.34 / 8.39 % | 9.10 / 8.48 % | 10.5 % (N=500) |
| 9 (S band) | 7.27 / 7.21 % | | | 7.4 % (N=400), p22 7.8 % (N=440) |
| 21 (low R) | 6.25 / 6.05 % | | | 4.6 % (N=358), p08 4.1 % (N=319) |
| 5 (M=5N) | | | | 9.5 % (N=450) |

At N=200 and 300 the search is converged (60 s vs mean of two 4.75 s runs: -0.02, +0.06, +0.03, +0.17 %) and the gap
still grows smoothly with N (the relaxation gains freedom as windows widen in absolute positions). So the 4-10 % gap is
bound looseness, not a search failure; it gives no reason to expect more than the measured +0.3-0.4 % time headroom.

## 4. Calibration screens (Step 1a) — all null

Screen design: one shared base arm + 3 candidates per job, knob build `knob.cpp` (env multipliers; with no env it is
byte-identical to r2 at MAXIT=300000 SEED=37). The shared base makes arms in one batch correlated: a +-0.1 swing of the
base on one family moves all three arms (seen in sw5/g1); confirmations use the 2+2 protocol.

All 24 stand-ins x 1 seed (se 0.025-0.05):

| knob | result (ALL) | notable per family (4 jobs each, noisy) |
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
| skipRate 26 / 64 / 128 (wall-skipping insertion; 0 in this class) | -0.001 ± 0.032 / +0.030 ± 0.032 / +0.048 ± 0.039 | |
| Metropolis branch 8 / 4 / 2 % (pHS 10/14/16) | -0.029 ± 0.024 / -0.078 ± 0.024 / -0.016 ± 0.026 | |

Sub-family screens (8 stand-ins x 3 seeds = 24 jobs):

| sub-family | arm: gain |
|---|---|
| 9/22 glue | GB x1.5 +0.042 ± 0.037; GB x1.25 -0.018 ± 0.032; gThr x0.75 +0.057 ± 0.041; gThr x1.25 -0.033 ± 0.035; glue start 0.05 +0.022 ± 0.038; start 0.2 +0.007 ± 0.033; gSamp x2 -0.024 ± 0.028; gSamp x0.5 -0.101 ± 0.034; fU x0.5 -0.014 ± 0.025 |
| 9/22 other | upper T clamp x0.7 -0.092 ± 0.044, x0.85 -0.042 ± 0.036, x1.2 -0.008 ± 0.045; record harvest 4x as often (cap 2 %) +0.001 ± 0.030; harvest from 10 % -0.023 ± 0.031; tournament of 3 -0.067 ± 0.044 |
| 5/18 | skipRate 128 -0.002 ± 0.031; fU x2.5 -0.007 ± 0.035; base x0.7 +0.068 ± 0.026 and +0.053 ± 0.029 (two batches); base x0.5 +0.058 ± 0.032; upper clamp x0.7 +0.077 ± 0.028 and +0.008 ± 0.036 (two batches); x0.55 +0.052 ± 0.028; x0.85 +0.035 ± 0.027 |
| 5/18 fresh, 2+2 (16 fresh files x 2 seeds) | upper clamp x0.7: +0.011 ± 0.031 first copies, **+0.030 ± 0.020** 2+2 (p05 -0.003 ± 0.026, p18 +0.063 ± 0.029); floors -0.018 ± 0.032 / +0.020 ± 0.025; 0 invalid |
| 8/21 | base x0.7 +0.018 ± 0.015; pLq x2 -0.029 ± 0.018; lenMax 12 -0.015 ± 0.014; upper clamp x0.7 **+0.025 ± 0.010**, x0.85 +0.027 ± 0.012, x1.2 +0.000 ± 0.015 |

Gates and r2 items re-checked on this class only (all 24 stand-ins x 2 seeds = 48 jobs, `knob5`/`KMID`):
midF forced off (the class then runs the ldF parameter set) +0.016 ± 0.021; Metropolised-Gibbs kernel off (item D,
also drops the x1.24 targets) -0.001 ± 0.022; periodic record harvest off (item C) -0.024 ± 0.019. The class is
indifferent to all of them; nothing to gate.

Reading: every knob of the controller, glue, quench, move mix and segment lengths is at (or within noise of) its optimum
on all three sub-families. The only consistent sign is a slightly cooler end of the anneal on 5/18 and 8/21
(about +0.03 %, i.e. about +0.02 % on the class, and stand-ins over-respond); 9/22 want the opposite. Not worth a gate.

## 5. Structural move for the precedence-limited sub-families (Step 1b) — negative

The diagnosis points at two class-specific structures: precedence stops 45-56 % of insertion reach on 5/18 and 8/21,
window walls stop 45-63 % on 9/22. Wall passing already exists (skip insertion, section 4: null at every rate).
For precedence I implemented a **precedence-closure heat-bath insertion** (`knob_pci.cpp`, env `KPCI`=share of len-1
insertions out of 128, `KPCD`=max carried agents (3), `KPCR`=scan range (48)): agent x moving right carries the
descendants it meets (they are re-inserted right after x in their order), moving left it carries its ancestors
(placed before x); every non-carried agent in the range shifts by the number of carried agents before/after it.
O(1) incremental score per scanned position (pairing chain, cost by block aggregates), exact recomputation on apply.
Validated with a check after every accepted move (`KPCV=1`: `evaluateOrder` + recomputed G, E, cost): 0 errors over
about 120k moves on p05/p08/p09/p18.

- Only 1.7-4.2 % of accepted PCI moves actually carry an agent (p09 0.3 %): carrying a successor breaks too many good edges.
- Screens (8 stand-ins x 3 seeds, shared base, 0 invalid): 5/18 KPCI 32 / 64 / 128: -0.075 ± 0.034 / -0.073 ± 0.036 /
  -0.051 ± 0.034; 8/21: +0.012 ± 0.019 / +0.004 ± 0.017 / -0.010 ± 0.018. The scalar scan is slower than the SIMD
  insertion it replaces and the extra reach is almost never used.

## 6. Planted experiment (requested by the coordinator after the c15 result) — no confinement loss

Method (`plant.py`): for p05_s1, p09_s1, p18_s1, p22_s1 take the instance with M=0 and every window [1,N] and run r2 for
300 s; its order pi* is the reference. Then regenerate precedence and windows AROUND pi* with the family's gen6 statistics
(M, 25 % full windows, pinned share, span 0.22 or 1.0, u2 or exp extents with w=0.1N), two planting seeds each. pi* is
feasible in every planted file (checked with the scorer), and the planted files have the same tightened-window overlap
(p05 62/63, p18 68/67, p09 122/101, p22 113/125) and closure density (0.74-0.76 for M=5N, 0.010-0.011 for M=N) as the
originals. Rows: `data/plant.tsv`, `data/u300.tsv`.

| family | P(pi*) | r2 4.75 s on planted (2 plants x 2 seeds) | r2 60 s on planted | unconstrained r2 4.75 s vs pi* |
|---|---|---|---|---|
| 5 | 33.313 | 0.000 % (all four runs output exactly pi*) | 0.000 % | -0.277 % |
| 9 | 30.776 | 0.000 % (exactly pi*) | 0.000 % | -0.168 % |
| 18 | 33.655 | 0.000 % (exactly pi*) | 0.000 % | -0.484 % |
| 22 | 31.312 | -0.370 / -0.273 % (runs -0.58 -0.16 -0.15 -0.40) | 0.000 % | -0.140 % |

In this class confinement helps the search: with 75 % windowed agents the planted feasible set is a narrow funnel around
pi* and r2 finds pi* exactly on 5/9/18 at 4.75 s; on 22 it is about 0.3 % short at 4.75 s (0.2 % beyond the
unconstrained search's own shortfall) and exact at 60 s. This is the opposite of the loose families (c15: 1.15 % planted
loss with 80 % full windows). Soft/annealed constraints are therefore not indicated here (coordinator trigger: >= 0.3 %).
Caveat: a planted optimum is a deep, unconstrained-quality funnel; in the real instances the windows sit on the
near-Smith hidden order, so this bounds the confinement loss, not the measured 4.75 -> 300 s headroom (+0.31-0.39 % on
9/18/22).

## 7. c12's precedence-ideal beam on this class (requested by the coordinator) — small resolved gain on 8/21 only

`cand_c12.cpp` from claude/fleet-c12 @07b5363 with its gate widened by env (`c12x`: `BGX=3` -> beam on when n>=200 and
m>=3n; `BFR` = beam share of the time, c12 default 0.6; source `c12x.cpp`). The beam needs at most 64 overlapping
precedence-tightened windows (`overlap.py`): p08 47-50, p21 50-55, p05 62-63 fit; p18 67-68 does not, so the c12 code
narrows windows to +-31 around the annealer's best first; 9/22 (101-125) are out of reach.

| set | protocol | BFR 0.15 | BFR 0.30 | BFR 0.45 | BFR 0.60 |
|---|---|---|---|---|---|
| 8/21 stand-ins (16 x 2 seeds) | shared base | | p08 +0.101 ± 0.020, p21 +0.025 ± 0.028 | | p08 +0.093 ± 0.020, p21 +0.032 ± 0.020 |
| 8/21 FRESH (16 x 2) | 2+2 | | **+0.060 ± 0.008** (p08 +0.069 ± 0.010, p21 +0.051 ± 0.012); floors +0.002 ± 0.009 / +0.008 ± 0.009; 0 invalid | | |
| 8/21 FRESH (16 x 2) | shared base | +0.039 ± 0.010 | +0.064 ± 0.012 | +0.071 ± 0.013 (p08 +0.093, p21 +0.049) | |
| 5/18 stand-ins (16 x 2) | shared base | | p05 -0.034 ± 0.047, p18 -0.083 ± 0.036 | | p05 +0.026 ± 0.054, p18 -0.147 ± 0.055 |
| 5/18 FRESH (15 x 2) | shared base | -0.036 ± 0.030 | -0.007 ± 0.027 | -0.033 ± 0.031 | |

The same build with the gate closed (`c12off`) is -0.011 ± 0.016 against r2, i.e. c12's file is r2 elsewhere.
Reading: on the M=3N families (8/21) the beam is a real, resolved gain of about +0.06-0.07 % (stand-ins; expect less
on the judge), growing with its time share; on M=5N it is null (5) or negative (18, window narrowing). If the c12 beam
ships, widening its gate by `|| (n>=200 && m>=2.5n && m<4n)` (judge tests 8 and 21 only: every other judge test has
m/n near 1, 5, 10-11) would add this at no extra code. Max user CPU 4.754 s (beam deadline), worth a look by c12.

## 8. Open
- Judge transfer: all numbers above are stand-in numbers. Expect at most half of any time-related gain on the judge.
- Not tried here: raw speed (a 2x faster engine is worth about +0.08 % on 9/18/22 stand-ins, +0.04 % judge, from the
  measured time curve); anything that needs the true optimum of N=400-500 instances to evaluate.

## Files
`knob.cpp` (env-knob build of r2: KA0 KA1 KHI KHI1 KLO KLO1 KQF KQM KG KWIN KHB KHS KTOUR KTK KLEN KPLQ KSKIP KMG KCUT
KFU KGB KGT KGE KGS KBASE KHF KHS0 KHC; with no env it is byte-identical to r2 at fixed MAXIT), `knob_pci.cpp`
(= knob.cpp + the precedence-closure move, off unless KPCI is set), `knob5.cpp` (= knob.cpp + `KMID` to force the midF gate), `c12x.cpp` (c12 candidate with env gate `BGX`/`BFR`; CPU-clock build, wallSlack=100), `run.py` / `sweep.py` (runners), `an.py` / `an22.py`
(analysis), `head.py`, `reach.py`, `reach2.py`, `cmp2.py`, `bound.py`; raw rows in `data/` (sw*/g*/b*/c*/a*/pci_*:
screens; cf_hi07: fresh 2+2; small/mid: N=120/200/300; h300b: extra 300 s runs).
