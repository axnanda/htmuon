# fleet/vote — can the coarse placement be estimated inside one run (position memory)? Premise check: NO

**Bottom line.** Averaging an agent's position over a 4.6 s run does not find a good coarse placement:
- not during the hot phase, not later, not across independent runs;
- it agrees with a long-run placement barely more than the final 4.6 s order does;
- locking a fresh run to the deciles of those averages is strongly harmful, **−0.8% … −10.7%**;
- the same lock built from a long-run solution gives +0.9% … +2.6%, reproducing that solution, which confirms asg's
  diagnosis.

The coarse placement is a discrete choice of basin, and there are many good ones: two independent long runs share only
62–73% of deciles. Averages over different basins are compromises that correspond to no good arrangement. A position
memory with a soft pull toward the time-average would pull toward a worse placement. Round 10 had already measured
position memory at −0.03…−0.05%. **I did not implement it.**

## Data (v1 proxies s1, loose tests; references = fleet/gap best-known orders, 300–900 s)

**1. Closeness to the long-run placement.** 10 loose tests (1, 2, 6, 10, 11, 13, 14, 15, 19, 23) × 2 seeds. Positions
were dumped at 200 points of the 4.6 s schedule (`premise.py`). Time averages are ranked into a permutation first.

| estimator | mean abs. position error | same decile | within ±15 |
|---|---|---|---|
| final 4.6 s order | 24.8 | 0.578 | 0.564 |
| average over el 0.1–0.3 | 23.1 | 0.585 | 0.558 |
| average over el 0.2–0.5 | **22.9** | **0.593** | 0.568 |
| average over el 0.5–0.8 | 23.9 | 0.588 | 0.570 |
| average over el 0.7–0.97 | 24.2 | 0.586 | 0.568 |
| mean of 2 independent finals | 21.9 | 0.584 | 0.564 |

Baselines:
- two independent long runs (600 s fresh vs 300 s): decile agreement 0.62–0.73 (mean error 19–31);
- 4.6 s finals vs best-known on 10/23/6/13: 0.42–0.63.

**2. Decile lock test.** asg's `restrict.py`, dec 10, intersected with the original windows. Averages were turned into a
feasible order with `avg2order.py`: deadline first, otherwise smallest average, precedence-safe, tracking average ranks
within 0.05–0.12. Fresh g4 4.6 s, seeds 1–2, scored on the original instance, % vs the g4 4.6 s mean of 4 seeds:

| test | avg 0.2–0.5 | avg 0.5–0.8 | avg 0.7–0.97 | mean of 2 finals | own final | best-known |
|---|---|---|---|---|---|---|
| 10 | −8.64% | −4.58% | −2.15% | −10.73% | +0.71% | **+2.59%** |
| 23 | −8.41% | −3.48% | −3.54% | −10.20% | +0.51% | **+1.83%** |
| 15 | −2.58% | −1.06% | −1.27% | −2.90% | −0.49% | **+0.92%** |
| 6 | −2.54% | −1.38% | −0.80% | −4.49% | +0.68% | **+1.37%** |

- **Best-known deciles** make the 4.6 s run land exactly on the best-known order on all four tests, as in asg's 60 s
  experiment.
- **The own-final lock** effectively doubles the time (two 4.6 s stages). Its +0.5–0.7% is no more than 9.2 s of plain
  g4 gives.

## What this implies

- **The slow variable is real** (asg): a good coarse placement makes the fine search trivial at 4.6 s.
- **It cannot be estimated by averaging.** Good placements are many and mutually distinct, and the anneal's time
  average mixes them.
- **What would work has to search the coarse level combinatorially**, not average it:
  - an explicit coarse model (asg's two-stage line);
  - large coarse moves that relocate whole chains or blocks between bands while keeping local structure (gap60's line).
  Either must reach a coarse placement *better than the one a 4.6 s run ends in*.
- **The rate at which a run changes its coarse placement is a usable diagnostic.** The averages drift as the walker
  switches basins.

## Files

- `premise.py`: closeness metrics.
- `avg2order.py`: feasible order from averaged positions.
- `restrict_asg.py`: copy of asg's restrict.py.
- `lock_results.txt`: raw lock-test scores.

The dump solver is sol_g4 plus a `POSDUMP` snapshot of `pos[]` at 200 schedule points (one line, scratch only).
