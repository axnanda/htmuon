# c12 TIGHT (judge tests 4, 17, 12, 25) — family specialist, round 3 (DRAFT, in progress)

Baseline: `sol_final_r2.cpp` (md5 d863ec50...), TL 4.75 s, CPU clock (wallSlack 100) for all local runs.

## Headroom map (seed 1, 4.75 s -> 60 s -> 300 s)
| inst | 4.75 | 60 | 300 | 300 vs 4.75 |
|---|---|---|---|---|
| p04 s1..s4 | 32.880 32.540 32.812 32.785 | 32.946 32.618 32.901 32.839 | 32.981 32.700 32.886 32.848 | +0.31 +0.49 +0.23 +0.19 (mean +0.30%) |
| p17 s1..s4 | 33.361 33.289 33.066 33.169 | 33.498 33.424 33.159 33.365 | 33.574 33.561 33.295 33.383 | +0.64 +0.81 +0.69 +0.64 (mean +0.70%) |
| p12 s1..s4 | 27.480 27.482 27.494 27.518 | 27.462 27.484 27.509 27.539 | 27.483 27.480 27.511 27.546 | +0.01 -0.01 +0.06 +0.10 (mean +0.04%) |
| p25 s1..s4 | 27.673 27.319 27.569 27.741 | 27.685 27.356 27.602 27.795 | 27.689 27.367 27.609 27.782 | +0.06 +0.18 +0.15 +0.15 (mean +0.13%) |
On 4/17 the 300 s gain is mostly risk (E -2.4 per run) plus S; 4.75 s and 300 s orders share only 40-55 % of edges
(max displacement 200-300: full-window agents relocate). On 12/25 the annealer is close to converged.

## Main result: beam over precedence ideals (12/25 sub-family)
See sections below (in progress).
