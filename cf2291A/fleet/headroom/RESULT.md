# fleet/headroom — brief 5 (a) planted ground truth, (d) assignment bounds, and an assignment-patched start

**Bottom line.**
- **(a) No trapping wherever the optimum is known.** sol_merge (c6215e3) reaches the exact optimum at 4.6 s on all 22
  out/diag families with known optima at N=500, and on 3 of 4 new realistic plants. On the fourth it beats the planted
  order. Planted ground truth therefore cannot expose the gap to the leaders. The judge-like iid instances are hard in a
  different way: many near-equal basins and no dominant structure.
- **(d) The assignment bound cannot certify any large test as tight.**
  - Even with the forced cost of each adjacent inverted pair charged, it lies 2.4% (test 8) to 18–19% (tests 10/23)
    above the best achieved.
  - On a planted instance with a known optimum the same bound is only 0.9% above it, which shows the iid gaps are
    mostly bound looseness: the relaxation ignores the long-range cost of the order its arcs imply.
  - Ranked by bound gap: 10, 23, 6, 19, then 12/25/1/3. Tests 8 and 21 are the tightest, at 2.4–3.0%.
- **(c) An assignment-patched start does not help measurably.**
  - The start is built as: assignment, Karp patching, chains sorted by Smith ratio, window repair.
  - It scores 8–26 points against finals of 36–48, and the hot phase erases it.
  - Paired A/B results are in §3.

## 1. (a) Ground truth with known optima (N=500, sol_merge TL 4.6 s, 2 seeds; 8.8 s identical)

| instance | optimum (known) | sol_merge 4.6 s | gap |
|---|---|---|---|
| 22 out/diag families with `.opt` (g_plant10/90/99_q0, g_plant90_q100, r_plant, r_binplant_d3/d10, c_chain_b100/b1005, c_longchain_b100, c_b100..b300, c_zeroO_b102, ...) | by construction | equal on all 22 | 0.000% |
| pa1 (planted S~U(99,100), R~U(0,0.005)) | ≥ 51.895 | 51.895 (path recovered exactly) | 0.00% |
| pa5 (S~U(95,100), R~U(0,0.02)) | ≥ 50.802 | 50.802 (exact) | 0.00% |
| pa10 (S~U(90,100), R~U(0,0.05)) | ≥ 49.178 | 49.178 (exact) | 0.00% |
| pa20 (S~U(80,100), R~U(0,0.1)) | ≥ 46.268 | **46.348**, beats the plant | −0.17% |

The pa* instances come from `gen_plant.py`:
- N=500, iid S~U(0,100), R~U(0,1), Q~U(0,100);
- a near-Smith hidden order with the planted edges above;
- 80% full windows, the rest ±0.1N around the hidden order;
- M = N precedence pairs consistent with it;
- B = cost(hidden)/0.65.

The planted order's score is a hard lower bound on the optimum. No instance in the suite was left with a gap at 4.6 s,
so the planned 60/300 s runs were unnecessary.

## 2. (d) Assignment upper bounds per large v2 proxy (s1)

`apbound.py`: F ≤ ln(Q+G0) − G0/(Q+G0) + max over path covers Σ w′ − C_Smith/B.
- **Arcs**: restricted to pairs that can legally be adjacent:
  - tightened windows overlap at consecutive positions;
  - no precedence b ≺ a;
  - no agent forced between them.

  A dummy node marks the path's start and end.
- **B0**: w′ = S/(Q+G0) − 0.002R.
- **B1**: additionally subtracts inv(a,b)/B = max(0, O_a·pin_b − O_b·pin_a)/B. An adjacent pair that is inverted against
  Smith forces at least that much excess cost, since C − C_Smith is the sum over all inverted pairs.
- **G0**: iterated from the achieved G, taking the minimum bound.
- **Calibration**: on planted pa10 (optimum 49.18), B1 = 49.62, i.e. 0.9% above.

| test | bound B0 | bound B1 (inversion-charged) | g4/merge 4.6 s | 8.8 s | 300 s | B1 gap vs 4.6 s | B1 gap vs best | judge pts of B1 gap vs best |
|---|---|---|---|---|---|---|---|---|
| 01 | 52.769 | 52.608 | 48.015 | 48.174 | 48.358 | +9.57% | +8.79% | 4.19 |
| 02 | 47.200 | 46.949 | 43.784 | 43.878 | 44.058 | +7.23% | +6.56% | 2.84 |
| 03 | 37.648 | 37.584 | 34.742 | 34.815 | 35.138 | +8.18% | +6.96% | 2.40 |
| 04 | 35.566 | 35.481 | 33.162 | 33.203 | 33.177 | +6.99% | +6.86% | 2.24 |
| 05 | 31.630 | 31.625 | 29.799 | 29.894 | 29.960 | +6.13% | +5.56% | 1.66 |
| 06 | 43.359 | 43.252 | 38.271 | 38.345 | 38.519 | +13.01% | +12.29% | 4.71 |
| 08 | 40.572 | 40.561 | 39.584 | 39.600 | 39.623 | +2.47% | +2.37% | 0.94 |
| 09 | 31.553 | 31.490 | 29.444 | 29.532 | 29.616 | +6.95% | +6.33% | 1.85 |
| 10 | 44.056 | 43.973 | 37.009 | 37.112 | 37.406 | +18.82% | +17.56% | 6.41 |
| 12 | 29.658 | 29.645 | 27.010 | 27.046 | 27.082 | +9.75% | +9.46% | 2.61 |
| 13 | 27.420 | 27.369 | 25.645 | 25.669 | 25.682 | +6.72% | +6.57% | 1.67 |
| 14 | 50.055 | 49.929 | 46.920 | 46.909 | 47.151 | +6.41% | +5.89% | 2.74 |
| 15 | 46.897 | 46.887 | 44.194 | 44.436 | 44.704 | +6.10% | +4.88% | 2.15 |
| 17 | 35.170 | 35.161 | 33.081 | 33.103 | 33.294 | +6.29% | +5.61% | 1.84 |
| 18 | 32.140 | 32.111 | 29.839 | 29.925 | 30.095 | +7.61% | +6.70% | 2.01 |
| 19 | 44.819 | 44.656 | 39.920 | 39.938 | 40.127 | +11.86% | +11.29% | 4.53 |
| 21 | 42.253 | 42.202 | 40.942 | 40.963 | 41.008 | +3.08% | +2.91% | 1.20 |
| 22 | 32.077 | 32.021 | 29.676 | 29.786 | 29.922 | +7.90% | +7.01% | 2.08 |
| 23 | 42.441 | 42.358 | 35.558 | 35.803 | 36.196 | +19.13% | +17.02% | 5.99 |
| 25 | 30.148 | 30.133 | 27.471 | 27.552 | 27.662 | +9.69% | +8.93% | 2.48 |

The 300 s column comes from one sol_merge run per test; 4.6 and 8.8 s are means of 2 seeds. 300 s gains over 4.6 s: +0.05% (test 4) to
+1.79% (test 23), largest on 23, 15, 3, 10 and 18. The last column converts the B1 gap into judge points; it is an upper
bound on what any method could gain, and mostly looseness.

Reading:
- **The B1 charge barely tightens anything** (≤ 0.25 points), because the cost excess comes from long-range
  displacement, not from adjacent inversions.
- **Tests 8 and 21 are the closest to tight** (2.4–3.0%). Both are mid tests with M ≈ 3N and narrow R (0.03–0.18).
- **Tests 10/23 are the loosest** (sparse S: the assignment takes ~100 nonzero partners per agent), followed by 6 and
  19 (low-S power law).
- **No test passes as provably tight** (≤ 1.5%).
- **A useful bound needs to couple cost and adjacency**, e.g. a time-indexed or Lagrangian relaxation of position.
  The assignment bound can only rank tests.

## 3. (c) Assignment-patched start fed to sol_merge (INIT hook in the readable build)

How the start is built (`apstart.py` / `apstart2.py`):
1. Assignment on B1 weights over legal arcs.
2. Karp patching of the cycles by best 2-exchange, into one path.
3. Cut at the weakest 30% of arcs; sort the chains by Smith block ratio.
4. Deadline-first repair to window/precedence feasibility.

Results:
- **Validity**: 7 of 8 loose tests; p02 fails the repair. The plain variant without chain sorting was valid on only 4
  (budget or windows).
- **Start scores**: p01 26.3, p06 16.4, p10 8.5, p14 22.7, p15 24.0, p19 19.8, p23 7.8. The finals are 36–48; the normal
  startup scores 2.6–22.

**Concurrent paired A/B**: the INIT-start build against itself without INIT, 7 loose tests (v2 s1) × 3 seeds, on
otherwise idle cores. B = chain-sorted assignment start, A = normal start:

| setting | mean | se | wins |
|---|---|---|---|
| TL 4.6 s | +0.032% | 0.048 | 3/7 |
| TL 8.8 s (≈ the judge's 4.6 s) | +0.014% | 0.038 | 3/7 |
| TL 4.6 s, T0M 0.3 (keeps more of the start) | +0.029% | 0.058 | 3/7 |

**No effect.** The anneal's hot phase replaces the start within a fraction of a second. An earlier run of the plain patched
start, on 4 tests during oversubscription, gave +0.17 ± 0.14 / +0.03 ± 0.11 and is superseded by this clean run.

## Files

- `gen_plant.py`: planted generator.
- `apbound.py`, `allbounds.py`: bounds.
- `apstart.py`, `apstart2.py`: constructive start.
- `bounds_table.md`.
- CSVs: `r46.csv`, `r88.csv`, `r300.csv` (sol_merge runs with orders), `diag46.csv`, `apinit_*.csv`.
- The INIT-hook build is `bin/sol_merge_init.cpp` (scratch, from sol_merge_full + one line).
