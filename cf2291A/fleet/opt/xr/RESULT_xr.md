# XR: window-preserving exchange for full-window agents on sol_merge v7 — NULL (kill criterion met)

Coordinator spec (02:47): on v7 (claude/fleet-mid 139edce), TL 5.0, mix in at rate XR% of proposals a swap where agent a is
drawn from the full-window class (free or precedence-only) and partners b are restricted to the same class, heat-bath over
the whole precedence-feasible range, everything between a and b fixed (windows untouched), temperature shared.

Implementation (`v7xr.cpp` = `sol_merge_full.cpp` of v7 + XR): v7's own swap scan already covers the full range (D = n) with
exact window/precedence checks, so XR = (a) with probability XR/100 force the swap branch and draw a from the class list
instead of startAt(1) (no tournament), (b) filter the scanned candidates to class partners before the heat-bath draw
(XRANY=1 keeps all partners). XR=0 is byte-identical to v7 (checked on 03 at fixed MAXIT). Env HIST=1 prints accepted-move
histograms by distance and phase (insertions and swaps).

## 1. measurement on 03 (TL 5.0, seed 3; `m*.err`)

| XR | iterations in 5 s | points | late (el>=0.9) accepted ins+swap | >20 pos | >50 pos | XR swaps accepted el 0.7-0.9 / >=0.9 |
|---|---|---|---|---|---|---|
| 0 | 23.3M | 34.7665 | 12429 | 12.0% | 0.3% | - |
| 5 | 20.5M (-12%) | 34.7670 | 11258 | 14.4% | 1.4% | 8 / 0 (of 1.0M picks) |
| 15 | 16.4M (-30%) | 34.7626 | 9430 | 17.0% | 1.6% | 6 / 0 (of 2.5M picks) |
| 30 | 12.4M (-47%) | 34.6650 | 6093 | 14.3% | 2.3% | 737 / 0 (of 3.7M picks) |

Long class-to-class exchanges are essentially never accepted once the temperature is low (0 accepted in the last 10% at any
XR), and the full-range scan costs 12-47% of the iterations. (v7's own late moves on 03 are already 12% > 20 positions;
the 3% figure measured earlier was v3, insertions only, 4.6 s.)

## 2. paired test (`pair.py`, `pairs.csv`, `pairs_by_inst.txt`)

8 mid-gated v2.1 instances (specs 03 05 08 09 18 21 22 04, seed 1; mid=1 confirmed by VERB), 4 seeds each, TL 5.0, XR=0 and
XR=x run concurrently per (instance, seed), 4 processes on 4 cores:

| XR | pairs | mean | se | t | wins |
|---|---|---|---|---|---|
| 5 | 32 | +0.030% | 0.027% | +1.1 | 21/32 |
| 15 | 32 | -0.050% | 0.030% | -1.7 | 12/32 |
| 30 | 32 | -0.151% | 0.042% | -3.6 | 7/32 |

Best +0.030% < +0.05% kill threshold -> NULL. 3-cycle variant not tried (no signal), loose/lowS check not needed (not shipped).
