# c12 TIGHT (judge tests 4, 17, 12, 25) — family specialist, round 3

Baseline everywhere: `sol_final_r2.cpp` (md5 d863ec50...), TL 4.75 s. Local runs use the CPU-clock build (wallSlack 100).
Paired gain = 100 ln(cand/base); "4-arm A/B" = the referee protocol (base, cand, base2, cand2 at once, one per core,
rotated), driver `tools/ab4.py` (= `fleet/ref/ref.py` with a custom instance list).

## Summary
- **Sub-family 12/25 (dense precedence, M ≈ 11N): a beam over precedence ideals, injected with the annealer's order,
  gives +0.109 ± 0.010 % (11.2 se, 96 jobs, 85/96 better, 0 invalid)** on 4 stand-ins + 8 fresh instances of p12 and p25
  and 8 fresh instances of q12 (test 12 with the v2.1 random-pair precedence instead of layers). Per family:
  p12 +0.098 ± 0.009, p25 +0.088 ± 0.022, q12 +0.156 ± 0.012. Three independent A/B runs (seeds 1001-1007) agree.
- Patch: `beam_patch_c3.cpp` + 2 hook lines, **+2,982 bytes** (file 66,374 B; needs the minifier's savings).
  A 4,155-byte version (regret shaping + 4 final candidates + hash dedupe) measured the same within noise.
- Gate: `n>=200 && m>=4n && 0.375 <= fullWindowShare < 0.65` (judge: fires on 12 and 25 only; 5/18 have share 0.25-0.33).
  Every other family is byte-identical at `MAXIT=300000 SEED=37` (78/78 files outside 12/25; also p25 instances where the
  beam is skipped). Statement samples 14.2551175793.
- **Sub-family 4/17: clean negative.** 300 s headroom is real (+0.30 % / +0.70 %), but a calibration screen (midF off,
  base x0.75/x1.33, acceptance targets x0.7/x1.4) is flat or negative and the injected beam finds nothing (poset too wide).
- Class-level expectation (4 tests, 4/17 at 0): about +0.05 %; per judge test about +0.03 points on 12 and on 25
  (+0.05 on the 25 preliminary tests, about +0.2 on the final 100). Stand-ins over-respond on constrained families, but this
  gain is structural (search method), not a time-curve effect; I expect most of it to transfer if tests 12/25 really have
  M ≈ 11N precedence (decoded M = 4941 / 4960).

## 1. Headroom map (seed 1; 4.75 s -> 60 s -> 300 s)
| inst | 4.75 s | 60 s | 300 s | 300 vs 4.75 |
|---|---|---|---|---|
| p04 s1..s4 | 32.880 32.540 32.812 32.785 | 32.946 32.618 32.901 32.839 | 32.981 32.700 32.886 32.848 | +0.31 +0.49 +0.23 +0.19 (mean +0.30 %) |
| p17 s1..s4 | 33.361 33.289 33.066 33.169 | 33.498 33.424 33.159 33.365 | 33.574 33.561 33.295 33.383 | +0.64 +0.81 +0.69 +0.64 (mean +0.70 %) |
| p12 s1..s4 | 27.480 27.482 27.494 27.518 | 27.462 27.484 27.509 27.539 | 27.483 27.480 27.511 27.546 | +0.01 -0.01 +0.06 +0.10 (mean +0.04 %) |
| p25 s1..s4 | 27.673 27.319 27.569 27.741 | 27.685 27.356 27.602 27.795 | 27.689 27.367 27.609 27.782 | +0.06 +0.18 +0.15 +0.15 (mean +0.13 %) |

- 4/17: the 300 s gain is mostly risk (E -2.4 per run, about +0.45 %) plus S; cost is unchanged. The 4.75 s and 300 s orders
  share only 40-55 % of edges (max displacement 200-300 positions: full-window agents relocate). Same glassy picture as the
  loose families.
- 12/25: by annealer standards nearly converged. Structure (stand-ins): comparable pairs 95 % (p12) / 86 % (p25);
  tightened window width 22 / 44; at most 31 / 60 agents can occupy any position. q12 (random pairs span 0.26): 90 %, 35, 48.
- Annealer at 2.5 s vs 4.75 s: p12 -0.10 ± 0.03, p25 -0.12 ± 0.06, q12 -0.08 ± 0.04 (n 12/12/8).

## 2. The method: DP / beam over precedence ideals
State after k placements = (set of placed agents, last agent). Windows (tightened by precedence) force all agents with
hi <= k into the set and keep agents with lo > k out, so the set is determined by a bitmask over the "alive" agents
(lo <= k < hi). Alive agents are interval-coloured into 64 slots once, so a state is one 64-bit mask + last agent.
Objective: the annealer's linearisation, sum_edges (S/(Q+G0) - 0.002 R) - Cost/B (G0 from the injected order).
**Smith potential** (exact reformulation): Cost = SmithCost(all) + sum over placements of the Smith inversions created,
i.e. placing x when the set P is placed costs sum_{y not in P, y Smith-before x} (O_x pin_y - pin_x O_y). With it, states
with different sets become comparable, so a value-ranked beam works (without it the beam is -0.3..-3 %).
Per state, the inversion sum is O(1) per child: prefix sums of placed alive agents in Smith order, indexed by popcount.

- **Exact** (no width limit) on layered p12: <= 105k states/stage, 1.8-2.9 s CPU. Global optimum vs annealer @4.75 s:
  +0.035..+0.112 %, mean +0.075 %, 12/12 instances positive (4 stand-ins + 8 fresh). The 300 s annealer is also below it
  (p12_s1: 27.4825 vs optimum 27.5012). The DP optimum differs from the annealer's order in about 14 blocks of 15-30 positions.
- Exact DP is infeasible on p25 / q12 (> 2M states/stage). Corridor DP (each agent +-6 / +-10 around the annealer's order,
  exact): 0 .. +0.04 % (the annealer is corridor-optimal).
- Plain beam (value ranking + Smith potential), vs annealer @4.75 s, seed-1 reference: q12 cap 3k +0.04 ± 0.03 (0.55 s),
  10k +0.17 ± 0.04 (1.8 s), 30k +0.21 ± 0.03 (4.7 s); p25 cap 10k +0.01 ± 0.03 (2.6 s), 30k +0.15 ± 0.05 (7.5 s).
- **Injected beam** (the annealer's prefix state is always kept, so the beam can only improve on it): as a post-pass on the
  4.75 s annealer output, q12 +0.13 ± 0.03 (cap 3k, 0.45 s) / +0.20 ± 0.03 (cap 10k, 1.3 s); p25 +0.09 ± 0.02 / +0.14 ± 0.03.
  Iterating the injected beam on its own output: no further gain. Forward + backward (reversed instance) beams = one
  forward beam of twice the width. Corridor polish of the beam output: +0.002 / +0.012. Regret shaping (half best in/out
  edge): +0.02..0.04 on 4 instances, not resolved in the solver (dropped in the compact patch).
- p25 instances with more than 64 overlapping windows (2 of 12 fresh): restrict to a +-31 corridor around the annealer's
  order; p25_s17 +0.21 %, p25_s18 +0.05 %; on instances that fit, the corridor costs nothing measurable.

## 3. Solver integration (time split) and measurements
Gate before the annealer; the annealer gets TL x 0.4, then the beam runs to TL - 0.03 s with a width that starts at 9000
and is rescaled every stage (x0.5..x1.2, max 20000) so the projected finish stays inside the deadline.
Beam share screen (16 instances, seed 1, paired vs base): 0.2 +0.05 ± 0.03, 0.3 +0.07 ± 0.04, 0.45 +0.09 ± 0.03,
**0.6 +0.12 ± 0.03**, 0.75 +0.10 ± 0.03, 0.9 +0.10 ± 0.03.

| run | build | seeds | jobs | p12 | p25 | q12 | TOTAL | wins | invalid | max CPU |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | share 0.3, readable | 1001-2 | 64 | +0.085 ± 0.013 | +0.069 ± 0.026 | +0.151 ± 0.023 | +0.095 ± 0.013 | 55/64 | 0 | 4.72 |
| 2 | share 0.6 + corridor, readable | 1003-4 | 64 | +0.096 ± 0.010 | +0.065 ± 0.028 | +0.171 ± 0.022 | +0.103 ± 0.013 | 56/64 | 0 | 4.67 |
| 3 | **compact patch (shipped)** | 1005-7 | 96 | +0.098 ± 0.009 | +0.088 ± 0.022 | +0.156 ± 0.012 | **+0.109 ± 0.010** | 85/96 | 0 | 4.68 |
Floors (base2-base) in the three runs: +0.001 ± 0.014, +0.010 ± 0.013, +0.017 ± 0.009. Max RSS 58-61 MB (base 15 MB).

## 4. Sub-family 4/17 (negative)
Calibration screen (knob build `tools/knob` equivalents; 8 p04 + 8 p17 instances, seed 1, paired, 4.75 s):
midF off +0.013 ± 0.055; base x0.75 -0.156 ± 0.062; base x1.33 -0.044 ± 0.069; acceptance targets x0.7 -0.142 ± 0.058,
x1.4 -0.162 ± 0.052. The injected beam (cap 3k, corridor +-12 / +-25 around the annealer's order) returns the annealer's
order unchanged on p04_s1/s2 and p17_s1/s2. Exact DP impossible (100-200 agents can occupy each position).
EOF
echo done