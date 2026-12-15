# BRIEF 3 (panel verdict, rank 3) — wall-pressure diagnostics: KILLED at step 0b, step 0a mixed

**Verdict.** Soft precedence walls are not worth building. Own-precedence walls bind often on loose instances, but they
almost never hide a better move:

| measure | result |
|---|---|
| right scan stopped by the own successor | 20–46% of length-1 scans |
| left scan stopped by the own predecessor | 18–31% |
| best gap beyond that wall beats the best legal option (including "stay") by > 3T | **0.013–0.064% of scans on average** |
| same, maximum over schedule buckets | 0.15% |

The brief's kill threshold is 3%, so this is 50–200× below it. The numbers are the same at TL 4.6 and at the
judge-equivalent TL 8.8, and for the 3 mid proxies.

Step 0a is mixed, see below. No step-1 code was built, and the depth-1 push fallback is unmotivated for the same reason.

Base for all runs: `sol_merge.cpp` / `sol_merge_full.cpp` at claude/fleet-mid **90913ac**; proxy v2 instances (seed s1).
The judge is about 1.9× faster than this container, so both TL 4.6 and TL 8.8 are reported.

## Step 0a — does removing precedence (M = 0, windows kept) shrink the 60 s headroom?

sol_merge on v2 p01, p02, p06, p14, p15 (instance s1), solver seeds 1–2. Gain = 100·ln(score at 60 s / score at TL).

| test | with precedence: 60 − 4.6 | 60 − 8.8 | M = 0: 60 − 4.6 | 60 − 8.8 | pts at 60 s, orig / M=0 |
|---|---|---|---|---|---|
| 01 | +0.44 | +0.33 | +0.35 | +0.25 | 48.28 / 48.92 |
| 02 | +0.46 | +0.37 | +0.40 | +0.19 | 44.04 / 44.29 |
| 06 | +0.86 | +0.35 | +0.63 | +0.42 | 38.45 / 39.02 |
| 14 | +0.43 | +0.52 | +0.27 | +0.36 | 47.17 / 47.52 |
| 15 | +0.55 | +0.95 | +0.39 | −0.03 | 44.59 / 44.77 |
| **mean (se)** | **+0.55 (0.07)** | **+0.50 (0.11)** | **+0.41 (0.06)** | **+0.24 (0.06)** | |

- At TL 4.6 the M = 0 headroom stays above the brief's 0.3% line: by that criterion, walls are not the glass.
- At TL 8.8 it falls to +0.24%. That passes the line, but removing all precedence also makes the instances easier
  (60 s scores rise 0.4–1.6%). So this is only weak evidence that precedence is part of what makes the search slow.
- Step 0b decides it.

## Step 0b — direct wall pressure

`tools/walldiag.patch` adds counters to the fast segment heat-bath of `sol_merge_full.cpp`, enabled by env `WALLDIAG=1`.
It is used only for length-1 segments, which is the path that loose and mid instances take in merge, since skip moves are
off there. Per scan it records:
- the legal width;
- the binding bound on each side (own successor or predecessor wall, own window, sequence end, or a third-party agent
  that cannot shift);
- when an own-precedence wall binds, the dF of up to 20 gaps beyond it, using the scan's own formula (edges, exact cost
  from prefix sums, budget slack, third-party shift limits).

"Pressure" = the best beyond-wall dF exceeds max(0, best legal dF) by more than 3T, with T the current temperature.

| proxy, TL | length-1 scans | mean legal width | own wall binds (L, R) | third-party block binds (L, R) | pressure: max bucket | mean |
|---|---|---|---|---|---|---|
| p01 4.6 / 8.8 | 2.3 M / 4.7 M | 74 / 86 | .20,.23 / .24,.28 | .52,.49 / .46,.31 | 0.150% / 0.070% | 0.064% / 0.047% |
| p02 4.6 / 8.8 | 2.1 M / 3.8 M | 136 / 125 | .29,.46 / .29,.43 | .27,.14 / .24,.31 | 0.060% / 0.080% | 0.018% / 0.037% |
| p06 4.6 / 8.8 | 1.8 M / 3.6 M | 149 / 154 | .30,.27 / .31,.30 | .28,.39 / .29,.32 | 0.080% / 0.060% | 0.039% / 0.025% |
| p14 4.6 / 8.8 | 2.3 M / 4.4 M | 87 / 128 | .18,.24 / .31,.32 | .43,.49 / .28,.23 | 0.080% / 0.070% | 0.026% / 0.021% |
| p15 4.6 / 8.8 | 2.1 M / 4.1 M | 138 / 118 | .31,.27 / .28,.25 | .34,.28 / .41,.36 | 0.050% / 0.040% | 0.019% / 0.022% |
| mid p03 4.6 / 8.8 | 5.0 M / 10.9 M | 25 / 26 | .07,.06 / .06,.06 | .58,.62 / .58,.60 | 0.030% / 0.030% | 0.015% / 0.013% |
| mid p04 4.6 / 8.8 | 4.9 M / 9.7 M | 68 / 64 | .22,.18 / .19,.18 | .26,.33 / .35,.34 | 0.040% / 0.050% | 0.013% / 0.015% |
| mid p17 4.6 / 8.8 | 4.8 M / 10.3 M | 54 / 52 | .14,.12 / .14,.13 | .50,.42 / .55,.41 | 0.040% / 0.050% | 0.013% / 0.016% |

Full per-bucket tables (el in fifths): `data/b3_step0b_walldiag.txt`.

**Reading.**
- The walls are real, since they stop a quarter to a half of the scans, but the region behind them almost never holds a
  move the annealer would want.
- That is consistent with the earlier negatives: chain-aware proposals −0.06..−0.45, skip moves neutral or negative.
- The most frequent binder on loose and mid instances is a **third-party** agent that cannot shift (window at its
  boundary). Hopping those is what the skip move does, and merge already turned it off on loose and mid because it did
  not pay (scan: SKIP=0 +0.05..0.09%; mid: skipRate 0 +0.08%).
- The M = 0 headroom reduction at TL 8.8 (0.50 → 0.24) is therefore more plausibly "easier instance" than "walls trap the
  search".

To rebuild the diagnostic binary: `patch -o merge_wd.cpp sol_merge_full.cpp < tools/walldiag.patch`. The patch is a plain
diff against 90913ac:cf2291A/sol_merge_full.cpp; this command was checked to reproduce the binary's source byte for byte.

Files: `tools/m0.py` (M = 0 copies), `tools/b3_job.sh`, `tools/walldiag.patch`,
`data/b3_step0a.csv` / `.txt`, `data/b3_step0b_walldiag.txt`.
