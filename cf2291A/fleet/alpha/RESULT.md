# alpha — assignment ("alpha-nearness") prior for the annealer: negative

## Summary

- **The prior is not good enough to bias the annealer.** The windowed assignment (max-weight successor matching on
  S/(Q+G) − 0.002R, successors within ±80 Smith ranks, windows/precedence respected, dummy for the path ends; 16 ms at
  N=500) predicts only **0.34–0.37** of the successors of an independent 300 s solution, and 0.23–0.38 of the run's own
  final. The presence memory already predicts **0.38–0.44 at 10%** of the schedule and 0.44–0.58 at 30–60%.
  - The prior beats only the current order at 10% (0.27–0.32).
  - Its most confident 10–30% of edges (by dual margin) reach precision 0.43–0.60, still below the memory's active
    set at 10% (0.6–0.8 of its own run, 22–37% coverage).
- **Correction of my earlier figure:** the "46–52% top-1" I reported counted every edge with zero reduced cost. The
  assignment duals are degenerate (many ties at 0); the unique matched successor is the honest top-1.
- **Every use is null on loose (old + proxy v2) and mid proxies**, measured as concurrent pairs vs sol_idea:
  - bonus with or without memory initialisation;
  - strong bonus (harmful, −0.28%);
  - confident-edges-only bonus;
  - candidate lists for the neighbour moves, also with more of those moves;
  - start order, also with a colder start;
  - a refreshed mid-run assignment (dominated offline).
- **Why it differs from LKH:** α-nearness speeds up a search that only looks at candidate edges, and there ~99% of
  optimal edges are among the 5 nearest. Here the assignment ignores the global order (cost) coupling: top-5 recall is
  only 72–77%. And our heat-bath already scans every position, so better candidates do not speed it up, while a bonus
  on 35%-accurate predictions misleads as often as it helps.

## Accuracy: prior vs presence memory (`runs/dump`, sol_alpha with prior off = sol_idea, ADUMP)

Against the run's own final solution (TL 4.6, seed 1). "act" = precision of active memory candidates (ema ≥ 0.4) and,
in brackets, their coverage.

| inst | prior | mem@10 | act@10 | cur@10 | mem@30 | act@30 | mem@60 | act@60 |
|---|---|---|---|---|---|---|---|---|
| p01 | 0.295 | 0.533 | 0.78 (0.36) | 0.408 | 0.721 | 0.86 (0.69) | 0.840 | 0.91 (0.90) |
| p02 | 0.383 | 0.460 | 0.69 (0.34) | 0.347 | 0.625 | 0.81 (0.63) | 0.830 | 0.92 (0.84) |
| p06 | 0.226 | 0.422 | 0.60 (0.37) | 0.340 | 0.622 | 0.77 (0.67) | 0.872 | 0.94 (0.88) |
| p10 | 0.248 | 0.368 | 0.58 (0.33) | 0.334 | 0.514 | 0.65 (0.61) | 0.746 | 0.87 (0.82) |
| p14 | 0.311 | 0.467 | 0.80 (0.34) | 0.407 | 0.692 | 0.86 (0.66) | 0.867 | 0.92 (0.91) |
| p15 | 0.328 | 0.405 | 0.64 (0.28) | 0.303 | 0.601 | 0.79 (0.58) | 0.850 | 0.93 (0.85) |
| v02 | 0.338 | 0.463 | 0.75 (0.34) | 0.345 | 0.690 | 0.91 (0.63) | 0.855 | 0.92 (0.89) |
| v14 | 0.311 | 0.373 | 0.62 (0.27) | 0.345 | 0.540 | 0.75 (0.57) | 0.890 | 0.94 (0.90) |
| v15 | 0.230 | 0.280 | 0.51 (0.22) | 0.188 | 0.489 | 0.70 (0.54) | 0.737 | 0.89 (0.75) |

Against an independent 300 s g4 solution of the same instance (the fair comparison, since a run's own memory is
self-consistent):

| inst | prior | mem@10 | cur@10 | mem@30 | mem@60 | 4.6 s final |
|---|---|---|---|---|---|---|
| p02 | 0.372 | 0.443 | 0.305 | 0.435 | 0.453 | 0.417 |
| p14 | 0.342 | 0.413 | 0.319 | 0.540 | 0.577 | 0.554 |
| p15 | 0.342 | 0.384 | 0.269 | 0.499 | 0.484 | 0.476 |

- **Window:** ±80 is best. Accuracy vs 300 s: ±30 → 0.21–0.25, ±60 → 0.30–0.35, ±80 → 0.33–0.39, ±120 → 0.30–0.35,
  unrestricted → 0.15–0.19.
- **Inversion-cost penalty** (AKAP=0.1): only helps unrestricted (→ 0.24–0.27).
- **Refreshed prior** (assignment with window |pos_i − pos_j| ≤ 40 in the order at 10% / 30%): 0.24–0.40 / 0.42–0.52,
  always below the memory at the same time.
- **Confident subset** (top-k by dual margin), precision vs 300 s: top 10% 0.50–0.60, top 30% 0.45–0.48, all
  0.34–0.37.

## Paired benchmarks (pair.py: the variants of one file/seed run at the same time on separate cores)

"Loose" = 01 02 06 10 11 14 15 19 23 24 from old proxies and proxy v2 (20 types); "mid" = 03 04 08 16 17 21
(12 types). All vs sol_idea (= sol_alpha with everything off).

| variant | set, seeds | result |
|---|---|---|
| bonus 0.2·base → 0 at 30% + memory init (AE0 0.4) | loose, 1–2 | −0.008 ± 0.042 |
| memory init only | loose, 1–2 | −0.014 ± 0.046 |
| strong bonus 0.4 → 0 at 50% + init | loose, 3–4 | **−0.281 ± 0.050** |
| weak bonus 0.1 → 0 at 20% + init | loose, 3–4 / 10–11 | +0.052 ± 0.044 / −0.027 ± 0.044 |
| assignment reduced-cost candidate lists (ANB) | loose, 3–4 / 5–6 | +0.062 ± 0.039 / −0.008 ± 0.067 |
| ANB + all block moves neighbour-guided (PNB=55) | loose, 5–6 / 7–9 | +0.120 ± 0.054 / −0.039 ± 0.042 |
| control: PNB=55 with raw-value lists | loose, 7–9 | −0.091 ± 0.035 |
| ANB with KN=5 | loose, 5–6 | +0.029 ± 0.050 |
| start order following prior successors (≤ 8 in a row, EDF otherwise) | loose, 1–2 | −0.028 ± 0.052 |
| same + T0M 0.5 / T0M 0.5 alone | loose, 1–2 | −0.070 ± 0.046 / −0.031 ± 0.051 |
| bonus on the 30% most confident prior edges, 0.2 → 0 at 15% | loose, 10–11 | +0.041 ± 0.044 |
| same + memory init of those edges | loose, 10–11 | +0.026 ± 0.044 |
| confident bonus / ANB | mid, 1–3 | +0.050 ± 0.025 / +0.051 ± 0.037 |
| **confirmation, 100 instances (50 old + 50 v2), seed 21: confident bonus / ANB** | all 25 tests | **+0.074 ± 0.025** (53/100) / −0.012 ± 0.025 |
| **second confirmation, same 100, seed 22: confident bonus** | all 25 tests | **+0.017 ± 0.027** (54/100) |

The start order raises the start score by 0.3–0.4 log units (about 190 prior edges followed), but the anneal forgets
its start.

The only variant with a positive estimate is the bonus on the 30% most confident prior edges (0.2·base, gone at 15%
of the schedule). Its two fresh-seed confirmations pool to **+0.046% ± 0.018** (200 runs, 2.5 se), with the selection
runs ≈ +0.045 ± 0.015. That is marginal (≈ 0.4 points on the 25-test total) and the two seeds disagree (+0.074 vs
+0.017), so treat it as "possibly a hair positive, certainly not the missing idea".

## sol_alpha.cpp

sol_idea.cpp (g4 + colder cost term) plus the windowed-assignment prior. **Default: confident-edge bonus on** (APB=0.2,
APE=0.15, APSEL=0.3, AW=80; AMEM=0).
- Start-up cost 16 ms at N=500, included in TL. `APB=0` restores sol_idea exactly.
- 62,278 bytes. tight / pinned / small: zero_or_invalid = 0; 0 invalid in all 900+ benchmark runs; samples sum to
  14.2551175793; MinGW 13.2 builds.
- The negative branches (dumps, start order, ANB lists, cost penalty) are stripped to stay under 64 KB. The full
  experimental build is `fleet/alpha/sol_alpha_exp.cpp`; it is identical to sol_alpha.cpp at fixed MAXIT with the
  defaults. Env knobs there:
  - `APB`/`APE`: bonus strength × base, and the el at which it reaches 0.
  - `AMEM`/`AE0`: memory initialisation and its starting ema.
  - `AW`: rank window.
  - `AKAP`: inversion-cost penalty.
  - `APSEL`: confident fraction.
  - `ANB`: candidate lists.
  - `ASTART`/`ASLK`: start order.
  - `ADUMP`: prefix for the prior/memory dumps.

Files: `a1.txt` .. `a7.txt`, `conf_alpha.txt`, `conf_alpha2.txt` (benchmark outputs), `dumprun.sh`, `pair.py`.
Proxy v2 = claude/fleet-bb2 fleet/pv2 @ fd41fd3, built with `OUT=... fleet/pv2/mk.sh`, renamed `v*.txt` here because
pair.py names outputs by basename.
