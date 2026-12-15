# fleet/band: is the judge regime a banded sequencing problem? (proxy v2 vs old proxies)

## Bottom line
- **sol_loo still gains on proxy v2:** +0.150% ± 0.046 (3.3 se), 51/72 concurrent pairs, all six gated tests
  positive (02 +0.15, 06 +0.11, 10 +0.30, 14 +0.10, 15 +0.07, 23 +0.18).
  - Old proxies: +0.163 ± 0.046.
  - Keep it in the merge. On v2 the gate fires on the same tests (02 06 10 14 15 23) and stays off on the gen13 test-13
    stand-in.
- **The loose tests are not banded on v2 either.** A small cost excess does not imply small displacement. On v2 loose
  tests, g4's agents sit 29-59 positions from their Smith rank (median 17-40) and edges jump 46-89 ranks. The excess is
  small only because the keys of the swapped agents are close (OP=logu / corr). Only mid tests p08, p16 and p21 are near
  banded (mean displacement 12-13, median 8-9).
- **All four banded methods lose to sol_g4, on v2 and on the old proxies alike** (table below). `sol_band.cpp` =
  sol_g4 + a default-off scan-distance knob (`HBD`). It is byte-identical to g4 by default, not a candidate.

v2 = `claude/fleet-bb2` @fd41fd3236 (`fleet/pv2`, still being calibrated), instances proxy2/inst/pNN_s1..4.
All comparisons are concurrent pairs (`pair.sh`, A and B on the same file at the same time) on fresh solver seeds.

## (1) Measurements (s1 instances; sol_g4 4.6 s vs 60 s; `tools/bandstat.py`)
| v2 test | pts 4.6 → 60 s | exc/B 4.6 → 60 | mean |pos−Smith| (median) | mean |rank jump| per edge | excess share d≤8 / 9-32 / 33-128 / >128 |
|---|---|---|---|---|---|
| 02 | 43.74 → 43.98 | .0157 → .0145 | 29 (17) → 31 (18) | 46 → 46 | .39 .44 .16 .00 |
| 06 | 38.03 → 38.46 | .0426 → .0376 | 41 (31) → 38 (29) | 57 → 53 | .16 .36 .44 .04 |
| 10 | 36.81 → 37.05 | .0474 → .0456 | 46 (36) → 44 (33) | 67 → 66 | .14 .32 .48 .05 |
| 14 | 46.96 → 47.11 | .0121 → .0124 | 34 (21) → 33 (21) | 54 → 50 | .36 .44 .19 .01 |
| 15 | 43.89 → 44.17 | .0156 → .0153 | 59 (37) → 59 (40) | 89 → 86 | .10 .25 .49 .16 |
| 23 | 35.54 → 35.67 | .0444 → .0505 | 43 (30) → 45 (32) | 64 → 67 | .15 .33 .48 .05 |
| 03 | 34.57 → 34.94 | .0090 → .0074 | 22 (12) → 22 (13) | 34 → 34 | .37 .42 .18 .02 |
| 04 | 33.16 → 33.25 | .0153 → .0132 | 23 (14) → 22 (13) | 35 → 34 | .37 .49 .14 .00 |
| 05 | 29.77 → 29.91 | .0035 → .0031 | 20 (14) → 19 (13) | 29 → 29 | .26 .45 .29 .00 |
| 08 | 39.60 → 39.64 | .0029 → .0034 | 13 (8) → 13 (8) | 20 → 21 | .35 .48 .17 .00 |
| 16 | 36.04 → 36.03 | .0239 → .0220 | 12 (9) → 11 (9) | 17 → 16 | .47 .49 .04 .00 |
| 17 | 32.75 → 33.02 | .0112 → .0111 | 34 (21) → 34 (20) | 53 → 52 | .16 .36 .44 .03 |
| 18 | 29.89 → 30.05 | .0114 → .0124 | 17 (13) → 17 (13) | 25 → 25 | .35 .50 .14 .00 |
| 21 | 40.96 → 41.05 | .0053 → .0051 | 13 (9) → 14 (9) | 21 → 21 | .38 .53 .09 .00 |

- The 60 s solutions are **not** more Smith-ordered on v2: displacement is equal or larger on 02, 15 and 23.
  The 60 s gap is edge quality at similar disorder.
- Accepted heat-bath insertion distances (g4, block moves):
  - v2 loose p02: 13% of accepted moves travel 40-80 positions; p15: 19-23% travel 40-80 and 10-15% travel 80-160 late in
    the run.
  - v2 mid p08, p21, p16: 80-100% of accepted moves stay within 20 positions.
- Average heat-bath scan per move: v2 loose 98-117 positions; mid p08/p21 ~35; p16 19; p03 55.

## (2) Banded methods retried
| method | v2 | old proxies |
|---|---|---|
| (a) ideal-beam DP (pxb `beamdp.cpp`, order-ideal states) on the most banded tests p16/p08/p21 | K=3000 (3-6 s): −0.90 / −0.28 / −0.71%; K=20000 (30-73 s): −0.52 / −0.15 / −0.53% vs g4 at 4.6 s | K=3000: −0.49 / −0.21 / −0.82% |
| (a') same beam on the near-Smith loose tests p02/p14/p15 | K=3000 (33-49 s): −3.1% / no feasible order (all states pruned) / −1.2%; K=20000 (470-515 s): −2.7% / −3.0% / not finished (stopped after 18 min) | (old beam, b3: −2.7% on old loose) |
| (b) bounded-displacement DP polish (bb2 `bs.cpp`, exact cost, windows, precedence) on g4 4.6 s outputs | K=10: **0.0000%** on all 14 loose + mid; K=12: 0.0000-0.0001% on 10 | K=10: 0.0000% on all 30 old loose; bb2: +0.004% on old constrained, and DP-polished annealer snapshots never beat the final result |
| (c) window re-annealing (`fleet/loo/tools/win.py`, sub-instances, 1.5 s per window) | p08 W=50 +0.023% / W=100 0; p21 +0.0005 / +0.01%; p02 +0.03 / +0.15%. Each needs 6-10 s of extra CPU, so it loses at equal time | 50-windows already optimal; 100: +0.05% once |
| (d) restrict moves by distance (`HBD`: heat-bath insertion, hop and swap scans limited to ±D) | loose ±40: **−0.644 ± 0.073** (2/48 wins); mid ±20: **−0.488 ± 0.075** (3/48) | loose ±40: −0.724 ± 0.146 (2/36); mid ±20: −0.397 ± 0.063 (3/36) |

No verdict depends on the proxy version. The banded structure, where it exists (mid p08/p16/p21), is already solved
exactly by g4 at scale ≤ 12. The 60 s headroom is global on both proxy sets.

## Files
- `sol_band.cpp`: sol_g4 + default-off `HBD` (scan half-width).
- `fleet/band/pair.sh` and `summ.py`: concurrent paired benchmark and its summary. `pair.sh` now refuses an output path
  that cannot be created.
- `fleet/band/tools/bandstat.py`: displacement, rank jump and excess-by-scale statistics.
- External tools used, unchanged:
  - `claude/fleet-bb2:cf2291A/fleet/bb2/bs.cpp`;
  - `claude/fleet-pxb:cf2291A/fleet/pxb/beamdp.cpp`;
  - `claude/fleet-bb2:cf2291A/fleet/pv2/*` (proxy v2 generator).
