# asg diagnostic (b): is the coarse position the slow variable on loose instances?

Method (`restrict.py`): take a reference solution, cut every agent's window to a neighbourhood of its reference position
(pm k: +-k positions; dec d: the band of d equal bands that contains it), intersected with the original window. Run sol_g4
4.6 s (seeds 1, 2) on the restricted instance and score it on the original instance. References: g4 60 s (SEED 1) and,
as the control, g4 4.6 s (SEED 2). Numbers: % vs the mean of g4 4.6 s seeds 1-3 on the original instance.

| proxy | 60 s | 4.6 s ref | pm5 | pm15 | pm40 | dec10 | dec5 | dec4 |
|---|---|---|---|---|---|---|---|---|
| p02_s1 | +0.16 | -0.00 | +0.16 / -0.00 | +0.16 / +0.01 | +0.05 / -0.13 | +0.17 / +0.01 | -0.20 / -0.27 | -0.15 / -0.17 |
| p10_s1 | +1.74 | -0.59 | +1.74 / -0.59 | +1.74 / -0.59 | +1.74 / -0.67 | **+1.74** / -0.45 | +1.52 / -1.34 | +0.89 / -1.06 |
| p15_s1 | +0.57 | -0.18 | +0.57 / -0.18 | +0.58 / -0.18 | +0.32 / -0.35 | +0.50 / -0.32 | +0.13 / -0.47 | +0.02 / -0.28 |
| p06_s1 | +0.42 | -0.08 | +0.42 / -0.08 | +0.42 / -0.08 | -0.02 / -0.46 | +0.27 / -0.06 | +0.20 / -0.19 | -0.12 / -0.33 |
| p14_s1 | +0.34 | +0.01 | | +0.34 / +0.01 | | +0.34 / +0.01 | +0.30 / -0.01 | +0.16 / -0.25 |
| p23_s1 | +1.37 | -0.29 | | +1.37 / -0.29 | | **+1.37** / -0.34 | +0.83 / -0.47 | +0.71 / -1.13 |

Cells: restricted to the 60 s solution / restricted to the 4.6 s solution.
- Deciles of the 60 s solution recover 95% of its gain (mean +0.73 of +0.77); on p10 and p23 the 4.6 s run reproduces the
  60 s order exactly (500/500 positions). Quintiles recover 60%, quartiles 32%.
- Deciles of a 4.6 s solution recover nothing (the run lands at the reference's own score): the restriction itself is not
  what helps, the 60 s coarse positions are.
- Coarse bands (dec5/dec4) around a 4.6 s solution are even worse than the reference: band windows also switch g4's
  loose-instance detection off (all windows < 70% of n -> openRoute=false, no pickCut), so the restricted runs are a
  different regime; the dec10/pm comparisons are the clean ones.
