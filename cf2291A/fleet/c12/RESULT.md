# c12 TIGHT (judge tests 4, 17, 12, 25) — family specialist, round 3

Baseline everywhere: `sol_final_r2.cpp` (md5 d863ec50...), TL 4.75 s. Local runs use CPU-clock builds (wallSlack 100).
Paired gain = 100 ln(cand/base). "4-arm A/B" = the referee protocol (base, cand, base2, cand2 at once, one per core,
rotated), driver `tools/ab4.py` (= `fleet/ref/ref.py` with a custom instance list). Machine: 4 cores, nothing else running.

## Summary
- **Deliverable: `cand_c12.cpp` (66,523 B, md5 1f94cb6f...) = `sol_final_r2.cpp` + `mk_c12.py` (patch script, +3,131 B;
  bytes are no longer a constraint with `cf2291A/tools/minify.py`).** After the annealer, a **beam over precedence ideals
  injected with the annealer's best order** (it can only improve that order; every output is re-verified exactly).
- Two gates (computed from the input in microseconds):
  - g1, tests 12/25: `n>=200 && m>=4n && 0.375 <= fullWindowShare < 0.65`; beam gets 60 % of TL.
  - g2, tests 8/21 (added at the coordinator's request after c09's measurement): `n>=200 && 2.5n <= m < 4n`; beam 45 % of TL.
  - Judge (decoded N, M, window share): g1 fires on 12 and 25 only, g2 on 8 and 21 only (5/18 have m >= 4n but share
    0.25-0.33; every other test has m < 2.5n).
  - Beam deadline T_START + TL − 0.1 s (max user CPU 4.59-4.60 s in the final runs; was up to 4.74 with −0.03).
- **12/25 (final build, seed 1013, 32 jobs): +0.133 ± 0.017 % (8.0 se), 2+2 +0.130 ± 0.016, 30/32 better**; p12 +0.093 ± 0.014,
  p25 +0.140 ± 0.035, q12 +0.182 ± 0.027. Same method, earlier builds, 4 more runs on seeds 1001-1010 (320 jobs):
  +0.095 ± 0.013, +0.103 ± 0.013, +0.109 ± 0.010, +0.109 ± 0.010 (run 4: p12 +0.090 ± 0.009, p25 +0.076 ± 0.018, q12 +0.187 ± 0.015).
- **8/21 fresh (final build, seeds 1001-1002, 32 jobs): +0.063 ± 0.011 % (5.9 se), 2+2 +0.061 ± 0.008, 28/32 better**;
  p08 +0.061 ± 0.015, p21 +0.066 ± 0.016. (c09's own run of an earlier build: +0.060 ± 0.008 at share 0.30; 0.15/0.30/0.45
  = +0.039/+0.064/+0.071.) 0 invalid in every run.
- **Every other family is byte-identical** at `MAXIT=300000 SEED=37` (72/72 files: families 02 03 04 05 06 09 10 13 14 15 17
  18 22 23, incl. 8 fresh p04 and 8 fresh p17). Harness small mode 0 invalid (see section 3). Statement samples 14.2551175793.
- **Sub-family 4/17: clean negative.** 300 s headroom is real (+0.30 % / +0.70 %), but 11 one-knob calibration screens are
  flat or negative and the injected beam finds nothing there (poset far too wide).
- Expected judge effect: about +0.1 % on 12 and 25 and +0.06 % on 8 and 21 (≈ +0.03 / +0.025 points per test; ≈ +0.1 point
  on the 25 preliminary tests, ≈ +0.4 on the final 100). Structural gain (search method, not a time-curve effect); both
  plausible structures of test 12 (layers K=16, random pairs span 0.26) gain. Class c12 average ≈ +0.05 % (4/17 at 0).
- Combination question (coordinator): measured as a post-pass on the 4.75 s annealer, the INJECTED beam beats "plain beam,
  then keep the better of beam and annealer": q12 cap 10k +0.20 vs +0.165, p25 +0.14 vs +0.04, q12 cap 3k +0.13 vs +0.06,
  p25 cap 3k +0.085 vs 0.000. The beam's order as the annealer's start was not tried (the annealer re-heats at T0 and would
  forget it).

## 1. Headroom map (seed 1; 4.75 s -> 60 s -> 300 s)
| inst | 4.75 s | 60 s | 300 s | 300 vs 4.75 |
|---|---|---|---|---|
| p04 s1..s4 | 32.880 32.540 32.812 32.785 | 32.946 32.618 32.901 32.839 | 32.981 32.700 32.886 32.848 | +0.31 +0.49 +0.23 +0.19 (mean +0.30 %) |
| p17 s1..s4 | 33.361 33.289 33.066 33.169 | 33.498 33.424 33.159 33.365 | 33.574 33.561 33.295 33.383 | +0.64 +0.81 +0.69 +0.64 (mean +0.70 %) |
| p12 s1..s4 | 27.480 27.482 27.494 27.518 | 27.462 27.484 27.509 27.539 | 27.483 27.480 27.511 27.546 | +0.01 -0.01 +0.06 +0.10 (mean +0.04 %) |
| p25 s1..s4 | 27.673 27.319 27.569 27.741 | 27.685 27.356 27.602 27.795 | 27.689 27.367 27.609 27.782 | +0.06 +0.18 +0.15 +0.15 (mean +0.13 %) |

- 4/17: the 300 s gain is mostly risk (E −2.4 per run ≈ +0.45 %) plus S; cost unchanged. 4.75 s and 300 s orders share only
  40-55 % of edges (max displacement 200-300 positions: full-window agents relocate) — the loose-family glassy picture.
- 12/25: by annealer standards nearly converged. Structure of the stand-ins: comparable pairs 95 % (p12) / 86 % (p25),
  tightened window width 22 / 44, at most 31 / 60 agents can occupy a position. q12 (random pairs, span 0.26): 90 %, 35, 48.
- Annealer 2.5 s vs 4.75 s: p12 −0.10 ± 0.03, p25 −0.12 ± 0.06, q12 −0.08 ± 0.04 (n 12/12/8).

## 2. Method: DP / beam over precedence ideals
State after k placements = (placed set, last agent). Windows tightened by precedence force every agent with hi <= k into
the set and keep agents with lo > k out, so the set is a bitmask over the "alive" agents (lo <= k < hi). Windows are
interval-coloured into 64 slots once; a state is one 64-bit mask + last agent.
Objective: the annealer's linearisation, sum_edges (S/(Q+G0) − 0.002 R) − Cost/B, with G0 from the injected order.
**Smith potential** (exact reformulation of cost): Cost = SmithCost(all) + sum over placements of the Smith inversions
created: placing x after set P costs sum over y not in P, y Smith-before x, of (O_x pin_y − pin_x O_y). States with
different sets become comparable, so a value-ranked beam works (value-only ranking: −0.3 .. −3 %). Per child it is O(1):
prefix sums of the placed alive agents in Smith order, indexed by popcount(mask & below(x)).

- **Exact** (no width limit) on layered p12: <= 105k states per stage, 1.8-2.9 s CPU. Global optimum vs the annealer at
  4.75 s: +0.035 .. +0.112 %, mean +0.075 %, 12/12 instances positive. The 300 s annealer is also below it (p12_s1 27.4825 vs
  27.5012). The optimum differs from the annealer's order in about 14 blocks of 15-30 positions (same agent sets).
- Exact DP blows up on p25 / q12 (> 2M states per stage). Exact corridor DP (each agent ±6 / ±10 around the annealer's
  order): 0 .. +0.04 % — the annealer is corridor-optimal.
- Plain beam (Smith potential, value ranking) vs annealer at 4.75 s (seed-1 reference): q12 cap 3k +0.04 ± 0.03 (0.55 s),
  10k +0.17 ± 0.04 (1.8 s), 30k +0.21 ± 0.03 (4.7 s); p25 cap 10k +0.01 ± 0.03 (2.6 s), 30k +0.15 ± 0.05 (7.5 s).
- **Injected beam** (the annealer's prefix state is always kept, so the beam can only improve on it), as a post-pass on the
  4.75 s annealer: q12 +0.13 ± 0.03 (cap 3k, 0.45 s) / +0.20 ± 0.03 (cap 10k, 1.3 s); p25 +0.09 ± 0.02 / +0.14 ± 0.03.
  Iterating it on its own output: nothing. Forward + backward (reversed instance: O<->pin, S/R transposed) = one forward beam
  of twice the width. Corridor polish of the beam output: +0.002 / +0.012. Parent pruning by value bound: skips < 0.1 %
  of parents. Threshold-estimated child filtering: −25..40 % children, no time gain.
- More than 64 overlapping windows (p25_s17/s18): restrict to a ±31 corridor around the annealer's order (<= 63 alive);
  p25_s17 +0.21 %, p25_s18 +0.05 %; on instances that fit, the corridor costs nothing measurable.

## 3. Integration and measurements
Gate before the annealer. The annealer gets 40 % of TL; then the beam runs to TL − 0.03 s. Width: starts at 9000, then
K = remaining time / (remaining stages × measured cost per state), capped at 30000 (about 7-8M states per run on p25/q12).
Dedupe of children by an open-addressing table on (mask, last); top-2K children pre-cut by nth_element.
Beam-share screen (16 instances, seed 1, single arm vs base): 0.2 +0.05 ± 0.03, 0.3 +0.07 ± 0.04, 0.45 +0.09 ± 0.03,
**0.6 +0.12 ± 0.03**, 0.75 +0.10 ± 0.03, 0.9 +0.10 ± 0.03.

| run | build | seeds | jobs | p12 | p25 | q12 | TOTAL (cand−base) | 2+2 arms | wins | max CPU |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | share 0.3, readable | 1001-2 | 64 | +0.085 ± 0.013 | +0.069 ± 0.026 | +0.151 ± 0.023 | +0.095 ± 0.013 | +0.097 ± 0.010 | 55/64 | 4.72 |
| 2 | share 0.6 + corridor | 1003-4 | 64 | +0.096 ± 0.010 | +0.065 ± 0.028 | +0.171 ± 0.022 | +0.103 ± 0.013 | +0.107 ± 0.011 | 56/64 | 4.67 |
| 3 | compact, sort dedupe | 1005-7 | 96 | +0.098 ± 0.009 | +0.088 ± 0.022 | +0.156 ± 0.012 | +0.109 ± 0.010 | +0.096 ± 0.008 | 85/96 | 4.68 |
| 4 | **compact, hash dedupe (shipped)** | 1008-10 | 96 | +0.090 ± 0.009 | +0.076 ± 0.018 | +0.187 ± 0.015 | **+0.109 ± 0.010** | +0.113 ± 0.008 | 87/96 | 4.66 |
| 5 | + regret shaping vs run-4 build | 1011-2 | 64 | +0.003 ± 0.001 | +0.021 ± 0.022 | +0.007 ± 0.005 | +0.011 ± 0.008 | +0.007 ± 0.006 | 24/64 | 4.67 |
| 7 | **final build** (g1+g2, deadline −0.1 s) | 1013 | 32 | +0.093 ± 0.014 | +0.140 ± 0.035 | +0.182 ± 0.027 | **+0.133 ± 0.017** | +0.130 ± 0.016 | 30/32 | 4.59 |

Run 6 (final build, tests 8/21, fresh p08 s11-18 and p21 s11-18, seeds 1001-1002, 32 jobs): p08 +0.061 ± 0.015
(2+2 +0.072 ± 0.011), p21 +0.066 ± 0.016 (2+2 +0.051 ± 0.010), TOTAL **+0.063 ± 0.011** (2+2 +0.061 ± 0.008), 28/32 better,
floor +0.007 ± 0.012, 0 invalid, max user CPU 4.60 s. Fresh instances: specs_v3 lines 08 / 21 with seed=11..18.
Floors (base2−base): +0.001 ± 0.014, +0.010 ± 0.013, +0.017 ± 0.009, −0.013 ± 0.011, +0.001 ± 0.005. 0 invalid in every run.
Run 5 is not resolved (1.3 se) and costs +285 B, so shaping is out.

Final build validity: harness small mode (60 small / tight / pinned instances, 4 arms): 0 invalid, TOTAL +0.002 ± 0.010; the
widened gate fired on one of them (c12_n400_2, n 400: beam ran, 4.03 s CPU, +0.125 % 2+2); max candidate user CPU 4.749 s on
s3_n60 where the beam never runs (baseline timing). Statement samples 14.2551175793.

Byte cost: +3,131 B (beam 2,836 B + two hooks). The file is 66,523 B; minify last with `cf2291A/tools/minify.py`.
Trims already taken: shaping (−285 B), sort-based variant (−86 B but 50 % fewer states), single final candidate.


## 3b. Official harness, default mode (68 stand-ins, all 17 families, 1 seed; real-clock candidate)
Family 12: +0.105 ± 0.026 (2+2 +0.117 ± 0.021); family 25: +0.187 ± 0.059 (2+2 +0.110 ± 0.035). 0 invalid, max user CPU
4.74 s, max RSS 66 MB. The other 15 families run identical logic (byte-identical at fixed MAXIT), so their rows are noise;
this run's TOTAL floor (base2−base) is −0.077 ± 0.026, i.e. a noisy run by the README rule; TOTAL cand−base −0.023 ± 0.025.
Log: `harness_default_c12e.log`.

## 4. Sub-family 4/17 (negative)
One-knob screens with a knob build (16 instances: p04/p17 stand-ins s1-s4 + fresh s11-s14, seed 1, paired vs base, 4.75 s):
| knob | p04 | p17 | all |
|---|---|---|---|
| midF gate off | +0.038 ± 0.050 | −0.012 ± 0.103 | +0.013 ± 0.055 |
| base × 0.75 | −0.147 ± 0.083 | −0.165 ± 0.098 | −0.156 ± 0.062 |
| base × 1.33 | +0.022 ± 0.073 | −0.111 ± 0.117 | −0.044 ± 0.069 |
| acceptance targets × 0.7 | −0.123 ± 0.096 | −0.161 ± 0.070 | −0.142 ± 0.058 |
| acceptance targets × 1.4 | −0.031 ± 0.056 | −0.294 ± 0.058 | −0.162 ± 0.052 |
| move mix pHB 70 / pHS 12 | −0.013 ± 0.068 | +0.034 ± 0.110 | +0.010 ± 0.063 |
| move mix pHB 90 / pHS 10 | +0.029 ± 0.062 | −0.001 ± 0.081 | +0.014 ± 0.049 |
| glue bonus 0 | −0.496 ± 0.054 | −0.494 ± 0.162 | −0.495 ± 0.082 |
| glue bonus × 2 | −0.096 ± 0.073 | +0.013 ± 0.087 | −0.041 ± 0.057 |
| final quench 6 % | −0.007 ± 0.054 | +0.049 ± 0.113 | +0.021 ± 0.061 |
| glue removal fU 0.13 | +0.007 ± 0.062 | +0.042 ± 0.066 | +0.024 ± 0.044 |
The injected beam (cap 3k, corridor ±12 / ±25 around the annealer's order) returns the annealer's order unchanged on
p04_s1/s2 and p17_s1/s2; exact DP is impossible (100-200 agents can occupy each position).

## 5. Files
- `cand_c12.cpp` — candidate (real clock, wallSlack 3.75; md5 1f94cb6f). `mk_c12.py sol_final_r2.cpp OUT` reproduces it
  byte for byte. Minify last with `cf2291A/tools/minify.py` (claude/ecstatic-knuth-o41fzi).
- `beam_patch_c12e.cpp` — the inserted beam code; `beam_readable.cpp` — readable reference version (hash dedupe, shaping).
- `tools/idp2.cpp` exact ideal DP (+ corridor), `tools/idp6.cpp` / `idp7.cpp` beam with Smith potential, injection,
  shaping, corridor; `tools/ab4.py` 4-arm A/B on any instance list; `tools/run.py`, `sweep.sh`, `ident.sh`, `anal.py`,
  `cmp.py`, `rev.py` (reversed instance). Logs `ab_run*.log`.
- Fresh instances: `gen6.py` + `specs_v3.txt` lines for 04/12/17/25 with `seed=11..18`; q12 = the 12 line of
  `specs_v21.txt` (`span=0.26 R=band:0.03:0.97`, random pairs) with `qmean=51.7`, seeds 11-18.

## 6. What I would try next
- 4/17: nothing class-specific found; the gap there behaves like the loose families' (glassy, risk-driven).
- 12/25: the beam is time-limited on p25/q12 (gain still rising with width: 3k → 10k → 30k). A faster child loop
  (AVX2 candidate filter, measured −15 % time standalone) or packed history to allow a larger width would add a little.
  The exact DP covers layered 12 completely (+0.075 % ceiling vs the 4.75 s annealer).
- Cross-class (measured, information only; the gate excludes these): as a post-pass on a full 4.75 s annealer the injected
  beam (cap 10k, ±31 corridor) also improves p05 +0.10..+0.22 % (mean +0.15), p18 0..+0.15 (mean +0.06), p21 +0.04..+0.14
  (mean +0.07). Integrated (annealer time traded for beam time, gate widened to m >= 3n), 4-arm A/B on the 12 stand-ins x
  3 seeds: beam share 0.6 −0.031 ± 0.035 (p05 −0.03, p18 −0.10, p21 +0.04 ± 0.02); share 0.2 +0.026 ± 0.025 (p21
  +0.045 ± 0.019). Their annealer time curve is steeper, so the trade does not pay there at these shares.
