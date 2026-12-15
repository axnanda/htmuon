# termT — separate weights for the cost and the adjacency part of F

## Summary

- **Only the ratio matters.** The annealer's acceptance-rate controller absorbs any common scale of ΔF, so "separate
  temperatures" for the S/R part and the Cost/B part reduce to one function: the cost weight relative to the edge weight,
  c(el). loo's trick is c = 1.5 until 40% of the schedule, then log-linear back to 1 at 80%. Test build:
  `sol_termT.cpp` (sol_merge + env overrides; defaults identical to sol_merge).
- **The map, from concurrent pairs vs sol_merge with ~100 pairs per class and old + proxy v2 mixed:**
  - **Level:** 1.5 is right. 2.5 hurts in every class: −0.13 to −0.18% on loose/sparse, −0.03% on mid. It
    over-compresses: lower Cost/B, but noticeably fewer edges.
  - **Duration:** holding 1.5 longer (to 60%, back at 90%) is never better than 40/80.
  - **Late weight:** cost weight 0.8 (let S win at the end) or 1.25 over the last 20% does nothing (all within
    ±0.03%). By 80% the global order is frozen; the final Cost/B moves by < 0.0002.
  - **Gate:** where loo's gate is on (loose n ≥ 350, sparse) its schedule is at the optimum of this family. Where it is
    off, turning it on helps the mid family (03 04 08 16 17 21) and, more weakly, loose n < 350 (01 11 19 24). It is
    neutral to slightly harmful on budget-bound / dense-precedence / small / test-13 tests.
- **Patch** (`merge_termT.patch`, 2 lines, +22 bytes, MinGW builds): widen loo's gate to mid and to loose n ≥ 100.
  Identical decisions to sol_merge on all 90 L1/SP/CON files at fixed MAXIT.
  - **Fresh-seed confirmation (seeds 81–83, 180 pairs on L2+MID): +0.038% ± 0.014** (2.7 se, 101/180 wins).
  - MID +0.062 ± 0.019, L2 +0.001 ± 0.019.
  - Pooled over all three runs: **MID +0.044 ± 0.010** (4.4 se), L2 +0.026 ± 0.010 (2.6 se, marginal).
  - Expected judge effect ≈ +0.1..0.15 points (MID ~210 pts × 0.05%, L2 ~180 pts × 0.02%).
  - If only the solid part is wanted, take just the `if(midF)lamL=log(1.5);` line.
- **On the hypothesis that "the remaining slow part is the global order (cost term)":** not supported. Schedule changes
  in the cost/edge ratio move the result by ≤ 0.05% on any class; this family is exhausted at loo's setting. Earlier
  (fleet/idea), the 4.6 → 300 s gain was mostly fine pairing (edges), and the excess cost over Smith is only ~0.03 B.
  The prediction curve of the presence memory saturates because the solution keeps changing in its fine pairing (two
  runs share ~45% of edges), not because cost is stuck.

## Classes

- **L1** = loose n ≥ 350 (02 06 14 15; loo on in sol_merge).
- **SP** = sparse loose (10 23; loo on).
- **L2** = loose n < 350 (01 11 19 24; loo off).
- **MID** = 03 04 08 16 17 21 (loo off).
- **CON** = 05 09 12 18 22 25 07 20 13 (loo off).

Each class uses old proxies s1/s2 plus proxy v2 s1–s4 (claude/fleet-bb2 fd41fd3, renamed v*).

## Results (% log score vs sol_merge, mean ± se, wins/pairs)

| variant (c schedule) | L1 | SP | L2 | MID |
|---|---|---|---|---|
| E15: 1.5 → 1 (0.4/0.8), all classes (set 1, seeds 51–58) | −0.003 ± 0.022 (= default) | +0.030 ± 0.050 (= default) | **+0.042 ± 0.019** (61/96) | **+0.045 ± 0.015** (69/108) |
| E25: 2.5 → 1 (0.4/0.8) | **−0.155 ± 0.028** | −0.129 ± 0.054 | **−0.178 ± 0.023** | −0.027 ± 0.017 |
| E15L: 1.5 → 1 (0.6/0.9) | −0.025 ± 0.024 | +0.005 ± 0.044 | +0.031 ± 0.018 | +0.036 ± 0.017 |
| E15 again (set 2, fresh seeds 61–68) | −0.012 ± 0.021 | −0.014 ± 0.051 | +0.037 ± 0.018 | +0.026 ± 0.017 |
| E15 + late 0.8 (from 0.8) | −0.028 ± 0.021 | +0.016 ± 0.054 | +0.046 ± 0.020 | +0.009 ± 0.019 |
| E15 + late 1.25 (from 0.8) | −0.037 ± 0.020 | −0.042 ± 0.047 | +0.040 ± 0.020 | +0.036 ± 0.017 |
| **patch (gate widened), seeds 81–83** | identical | identical | +0.001 ± 0.019 (72) | **+0.062 ± 0.019** (108) |

On CON, E15 everywhere gives −0.007 ± 0.023 / −0.023 ± 0.025 (seeds 71/72, 54 pairs each; test 18 −0.24% in both).
Keep it off there; the widened gate does not reach CON.

Mechanism (mean over the class runs, `mech.py`):

| class | variant | Cost/B | S/edge | R/edge |
|---|---|---|---|---|
| L2 | merge | 0.6387 | 89.13 | 0.1549 |
| L2 | E15 | 0.6334 | 88.83 | 0.1602 |
| L2 | E25 | 0.6291 | 88.36 | 0.1659 |
| MID | merge | 0.8802 | 90.01 | 0.1112 |
| MID | E15 | 0.8781 | 89.90 | 0.1125 |
| L1 | merge | 0.6791 | 88.55 | 0.0941 |
| L1 | E25 | 0.6744 | 88.10 | 0.0976 |

The late variants (L1/SP/L2/MID) change the final Cost/B by ≤ 0.0002.

Files:
- `sol_termT.cpp` (test build). Env: `TC0` early level, `TP1`/`TP2` hold end / back-to-1 point, `TCL`/`TL3` late level
  and start, `TCALL=1` to apply outside loo's gate.
- `sol_merge_termT.cpp` + `merge_termT.patch` (the proposed change).
- `classes.sh`, `set1.sh`, `set2.sh`, `pair.py`, `mech.py`.
- Raw summaries `s1_*.txt`, `s2_*.txt`, `s3_CON_*.txt`, `s4_*.txt`.
