# fleet/syn — synthesis of every fleet report (2026-12-15, ~22:30 UTC)

Sources: every `cf2291A/fleet/*/RESULT.md` on the fleet branches (bb1, pt, bb2, cand, pv2, xch, loo, cost, band, mid, merge,
idea, px13, pxb, scan, scr, v2, gap, rev, rf, spd, spd2, sa2), the running branches lam and tune (data only, no report yet),
HANDOFF.md rounds 4–10 and FLEET.md (incl. the 21:06 status) on claude/ecstatic-knuth-o41fzi.

> **Status update 23:00 UTC (read first).**
>
> | direction | status |
> |---|---|
> | 1. validate v2 as a response model | **Executed; see `RESULT.md`.** Faithful for mid, constrained and uniform-S loose tests. Decisively wrong for lowS test 6 (z −4..−8 for all three older solvers) and partly for 19 and 2. On those tests the judge shows a *ceiling*: every solver from d1 on lands within ~0.4% of g4. Loose-family refinements since d1 transfer at ≈ 50%. The g4 1.0 s → 4.6 s time sensitivity matches v2 on loose and mid. |
> | 2. structure probe | Superseded by pxb's `sol_sprobe1` (with the user). Its "residual top singular value" and "S > 90 share" channels are the right readings for 6 and 19. My bonus-off arm is withdrawn (the bonus transfers at 71–88% outside test 6). |
> | 3. sparse-S base retune | With tune (c1/c2 designs). Note: 10/23 lineage mismatches are within the judge's 0.7% run noise, so v2 is usable there. |
> | 5. thread probe | Run by the coordinator: **negative** (helper CPU is charged; one core). Dropped. |
>
> **Update 23:30 UTC.**
> - Panel BRIEF 3 (soft precedence walls) is **killed at step 0b**: wall pressure is 0.013–0.064% of scans against a 3%
>   threshold. See `BRIEF3.md`.
> - BRIEF 5(b): v2's 0.2 s → 4.6 s time gain is faithful on 5, 9, 18, 22 and 25. Test 12 is a borderline flag
>   (0.53–0.61× the judge's), but late in the run the judge is flatter there, not steeper. See `BRIEF5b.md`.
>
> Generator search for 6/19/2 is split with loo (`claude/fleet-loo` fleet/v3). My 14 structures (agent-level S/R, correlation, value grids, O/pin, span, windows, Q, κ) do not reproduce test 6.

**The puzzle.**
- About 20 teams score 911.3–914.0; we score 906.0 (sol_g4). That is +5.3..8.0 points, +0.6..0.9%.
- The snapshot was taken **~2h10m after the contest started**.
- The verified fleet gains sum to about +1.3 points (sol_merge on proxy v2: +0.144% ± 0.022).
- Brute compute with our own solver reaches +3.9 points (60 s, v2) and at most +6.1 points (best-known chained 5–15 min
  runs, v1 proxies + stand-ins).

## 1. Every experiment on one page

Effect = mean 100·ln(variant / sol_g4), ± se, paired.
- v1 = `proxy/inst`; v2 = proxy v2 (`fleet/pv2`); st = stand-ins (pxb/bb1/px13).
- "loose" = tests 1 2 6 10 11 14 15 19 23; "mid" = tests 3 4 8 16 17 21 (+ pinned q-variants).

**Verified gains (all in `sol_merge.cpp`)**

| idea (worker) | effect | set, pairs |
|---|---|---|
| raw speed: precedence slots, float prefilter, SIMD skip (spd) | +0.051 ± 0.015 (1.18× iterations) | v1 all, 300 |
| always-inline AVX2 kernels (spd2) | +0.001 ± 0.019 (1.047× iterations) | v1 all, 150 |
| loose defaults: pickCut 5, no skip-HB, tournament 3 (scan) | +0.08 ± 0.03 | v1 loose, fresh seeds, 152 |
| mid gate: A0 0.07, no skip, no Metropolis, bonus to 0.94 (mid) | +0.139 ± 0.025 | v1 mid fresh, 96 |
| cost weight ×1.5 → 1 at 40–80%, loose n ≥ 350 (loo) | +0.163 ± 0.046 / +0.150 ± 0.046 | v1 63 / v2 72 |
| double-centred temperature base, agent-structured S/R (px13) | +0.101 ± 0.021; byte-identical elsewhere | test-13 stand-ins, 12 |
| N < 200 exact-wall final phase + block exchange (rev) | 1152/1152 certified (g4 1147); ≈ 0 on judge-like | exact, N 12–20 |
| **sol_merge = all of the above** | **+0.144 ± 0.022 / +0.222 ± 0.024** | **v2 200 / v1 232** |

**Insurance or neutral (safe, ≈ 0 on judge-like inputs)**

| idea (worker) | effect | set, pairs |
|---|---|---|
| cliff-budget BS-DP mode, μ ≥ 60 (bb1) | +0.81 ± 0.24 cliff; −0.009 ± 0.020 proxies | cliff 48; v1 150 |
| BS-DP final polish, K 8–10 (bb2) | +0.002 exact; +0.007 ± 0.020 timed | constrained, 70 |
| cost ×1.5 → 1 at 90%, ungated (idea) | +0.060 ± 0.024 (loose +0.12) | v1 all, 150 |
| cost ×2 → 1 at 60% in g4 (sa2) | +0.05 ± 0.05 | v1 loose, 54 |
| heat-bath equal-length block exchange (xch) | +0.014 ± 0.018 | v1 all, 300 |
| late cost pulse / Smith start (cost) | +0.055 ± 0.076 / +0.005 ± 0.068 | v1 loose, 36 |

**Negative: other search engines**

| idea (worker) | effect | set, pairs |
|---|---|---|
| O(1)-proposal annealers: scr / sa2 / y1 | −3.85 ± 0.62 / −1.34 ± 0.16 (mid −0.98 ± 0.10) / −0.99 vs s8 | v1 loose 54 / 54 + 36 / v1 all |
| same, at 60 s | scr −0.52, sa2 −0.54 vs g4 at 4.6 s | 4 / 15 files |
| parallel tempering, replicas, go-with-the-winners (pt) | −0.07 … −0.63; late fork ≈ 0 | v1 loose, 54 each |
| ILS hybrids (loo) | −0.16 ± 0.05 … −1.91 ± 0.30 | v1 loose |
| LK/KL ejection chains (loo) | 0 improving chains in 115k | v1 |
| candidate-restricted heat-bath (cand) | −0.17 … −0.21 | v1, 36 |
| distance-limited scans (band) | −0.64 ± 0.07 loose; −0.49 ± 0.08 mid | v2, 48 each |
| beam DP over ideals (band, pxb) | −0.15 … −0.90 vs g4 even at 30–73 s | v2/v1 mid; s12 |
| multi-length joint scans / persistent-gap masks (scan) | −0.15 ± 0.06 / noise | v1 loose |
| exact scan cache (rf) | 0.87–0.90× throughput | v1 |
| cost weight 0.7 / 1.5 in the main phase (gap) | −0.46 ± 0.12 / +0.04 ± 0.08 | v1 loose, 18 |
| fixed μ; wall, temperature, glue, quench variants (bb1, pxb) | worse or noise | budget family; st |

**Negative: earlier rounds**

| idea | effect |
|---|---|
| t1/t2 | 0 |
| n1 priority scans | −0.05 |
| x1 assignment LNS | +0.000–0.016 |
| g1/g2 backbone contraction with windows | +0.02 (+0.38 without windows) |
| h1/h2 bonus variants | ≈ 0 |
| cooling cycles with memory | −0.01 … −0.25 |
| position memory | −0.03 … −0.05 |

**Exact / bounds**

| check (worker) | result |
|---|---|
| brute force N ≤ 11, 5300 instances (rev) | 0 gaps |
| exact DP N 12–20 (rev) | g4 382–383/384, rev 384/384 |
| exact band DP, narrow-band tight/pinned (bb2) | g4 optimal on 20/22 |
| BS-DP K ≤ 13 on 4.6 s and 300 s outputs (bb2, band) | +0.004% / 0 |
| exhaustive local optimality of final states (sa2, cost) | all 5.4 M transpositions, block exchanges, reversals, block swaps X Y Z → Z Y X: optimal |
| near-exact beam DP, test-12 stand-in (pxb) | g4 0.25% below |
| ub13 bound (px13) | 5.5–6.2% above g4 on test-13 families; **8–28% on uniform proxies** |
| AP bound (bb2) | 8.6–10.8% |

**Headroom of sol_g4 vs 4.6 s**

| source | numbers |
|---|---|
| pv2, v2 | 60 s +0.43% ≈ 3.9 pts (10: +1.16, 3: +0.97, 15: +0.76) |
| v2 worker | loose +0.42 at 18 s, +0.57 at 60 s; mid +0.33 / +0.45 |
| gap, v1 + st | best-known +6.1 pts (+0.68%); test 10 still rising at 900 s |
| idea | power-law extrapolation: loose +1.7% at infinite time |
| rev | starvation ≈ 0.2 pts per submission |

**Proxy fidelity**
- v1 was off by more than 1% on 9 tests (test 13 by +43%).
- v2 reproduces **g4's** per-test judge score within ±1%, and its S/R buckets and C/B, on all 25 tests (sum 904.68 vs
  905.98).
- v2 is **not** checked against any other solver except on 9/12/20/22/25 (pxb) and 13 (px13).

## 2. Contradictions and untested assumptions

**C1 — "Converged" rests on our own long runs, not on bounds, wherever the points are.**
- Certificates exist only for N ≤ 20 (rev), narrow bands (bb2) and the test-12 family (pxb beam).
- On the loose and mid tests (≈ 600 of our 906 points) no bound is within 5%: px13's bound is 8–28% above, bb2's AP bound
  8.6–10.8%.
- "Headroom" everywhere means *best-known minus 4.6 s*, which is a lower bound. idea's extrapolation (+1.7% loose at
  infinite time) and gap's still-rising test 10 say the true headroom on loose tests may well exceed +1%.
- So the leaderboard does not contradict our proxies **if** the optimum is ≈ 1% above our best-known. It then only says the
  leaders' search is ≥ 13–200× more efficient than ours.

**C2 — Headroom estimates disagree by up to 2×.** They measure different things; all are lower bounds:
- 60 s single run: +3.9 points (pv2);
- chained 15 min: +6.1 points (gap, which includes test 13's unfaithful +0.43);
- the brief's "+0.7..1.7% at 60–300 s";
- extrapolation: +1.7% on loose (idea).

**C3 — v2 is a one-solver fit.**
- Its knobs were chosen so that *g4's* score, S/edge, R/edge and C/B match. A family can match all four and still have a
  different optimum, or rank solvers differently.
- The judge has per-test scores for four other solvers that v2 was never tested against: sol.cpp 897.07, d1/sol_submit
  903.46, submit7 903.91, the 0.2 s probe 883–887.
- These are **free data** for validating v2 as a *response model*. The judge's d1 − sol difference is +3.3% on test 10 and
  +3.7% on 23, but +0.0–0.7% elsewhere: big enough to resolve.

**C4 — v2's fitting devices are not verified structure.**
- What was fitted: R bands on 20 tests; `OP=logu/corr:0.95` O/pin reshaping on 9 tests; S bands on several.
- Equally good alternatives were found by other workers:
  - agent-level (row/column) S/R effects (px13 for test 13; idea and bb2 for 9/22);
  - narrow S (pxb for 9/22);
  - S–R correlation.
- The systematic judge signature "R/edge 0.01–0.04 above iid proxies, S/edge ≤ iid, on almost every test" has two readings:
  - v2 reads it as thinner R tails;
  - an agent-level reading would make g4's raw-spread temperature base too hot on every test. px13's fix only fires when
    the centred spread is below 0.9× the raw spread.
- The two readings imply different calibration and possibly different headroom.

**C5 — Cost near Smith is unexplained.**
- The judge implies C/B within about 0.01 of the Smith minimum on 14 tests (v1: 0.03–0.09).
- v2 gets there by reshaping O/pin, which the probes never measured.
- fleet/v2 notes v2 still overspends cost on 02/14/15 and the mid tests.

**C6 — Nobody has tried to explain the 2h10m leaderboard fact.**
- Three independent cheap annealers (scr, sa2, y1) score 1.0–1.4% *below* g4 on our proxies. So do ILS, LK, beam,
  populations and banded methods.
- A typical 2-hour solution should therefore score about 895–900 on proxies, not 911+.
- Either:
  - (a) 2-hour solutions are 13–200× more efficient than a days-tuned heat-bath annealer;
  - (b) the judge instances differ from the proxies in a way that favours them;
  - (c) resources differ (CPU accounting or timing).

  All fleet work so far implicitly assumes (a).
- Note that (c) alone cannot explain it: a plain annealer is −1.3% even before compute is counted.
- **(b) is the a-priori most plausible**, and it is exactly what C3 and C4 cannot rule out.

**C7 — Other judge facts nobody explained.**
- Why R/edge is high on nearly every test (see C4).
- The zero-S probe reads 0.004–0.012 on tests with dense S. The diagonal alone gives 0.002–0.003. Integer S grids would
  give ≈ 0.012. The timing channel is ±1 tick, so this is undecided.
- How the per-test 0.2 s → 4.6 s gain on the judge compares with v2 for the same solver (only checked for 9/12/13/20/22/25).

**C8 — Minor and resolved.**
- Cost-weight results (loo +0.16 gated, idea +0.06 ungated, gap +0.04 n.s., sa2 +0.05) are consistent once the gating is
  taken into account.
- Early sequential A/B runs carry ±0.1–0.3% VM drift. Only concurrent pairs are trustworthy below 0.1%.

**C9 — Untested combination.**
- "Hotter formative phase" signals: mid A0 0.07; tune A0 slope t = 9.2 on loose-dense.
- "Colder cost" signals: loo, idea.
- They were found separately and were never retuned jointly as a two-temperature schedule on the same family.

## 3. Ranked: the five most promising untested directions

**1. Validate v2 against every judge-measured solver (free, ~30 min of 4-core CPU; I am running it now).**
- Run sol.cpp, sol_d1, submit7/s8 and g4 (and the 0.2 s regime) on v2 and v1.
- Compare per-test *differences* with the judge's differences. A faithful response model must reproduce, for example,
  d1 − sol = +3.3/+3.7% on 10/23 and ≈ 0.1–0.7% elsewhere, within about 0.3% (4 instances × 2 seeds).
- Also run sa2 on v2. This makes a falsifiable prediction for direction 2.
- Points: none directly. It decides where the missing 4–7 points are searched for:
  - every residual small → C1/(a): invest only in search efficiency;
  - residuals on specific tests → those tests carry unmodelled structure.
- Consistent with all negatives, because it tests the instrument they were measured with.

**2. One "differential + structure" probe submission. Cost: 2 slots (the probe, then the best solver again).**
- A structurally different solver: the sa2-class O(1) annealer with g4's phase 0 for validity.
- Score-neutral memory/CPU channels per test:
  - agent-level variance share of S and of R (two-way additive fit R²);
  - P(R < 0.03) and P(S > 97);
  - within-pair corr(S, R) after removing row/column effects;
  - sd of ln(O/pin) and corr(O, pin).
- If v2 is faithful, it predicts about −1.1% vs g4 (≈ 896, with exact per-test predictions from direction 1). A loose/mid
  result at or above g4 would prove C6(b) and tell us which family.
- The structure channels settle C4/C5 and give a v3 proxy with verified structure. That is the precondition for trusting any
  "converged" verdict on 9/13/22 (C1).

**3. Sparse-S temperature retune for tests 10 and 23.** Owned by tune; the confirmation is what is untested.
- tune's foldover screen, class "ls" (= p10/p23 on v1-type sets, seeds 11–16; one BASEM step = base ×1.25):
  - BASEM +1 step +0.99 ± 0.37%, +2 steps +3.3 ± 1.4%;
  - REVMAX +2 steps +2.6 ± 1.0% (very noisy).
- These two tests hold the largest measured headroom: 60 s v2 +1.16/+0.65%; best-known v1 +2.6/+1.8%.
- 10 and 23 jumped +3.3/+3.7% on the judge when d1 fixed their temperature base, so this family is demonstrably sensitive
  to calibration.
- Expected +1–2% on 10/23 ≈ **+0.7–1.4 points**.
- Consistent with the negatives: every other knob screened was ≈ 0 on dense instances. This one acts where the response
  variance is 4× larger.

**4. Joint two-temperature schedule on large loose (C9).**
- A0/AHI1 hotter (tune class "ld": A0 +1 step +0.058 ± 0.017, t = 9.2 slope) together with loo's colder cost, refit jointly
  on v2.
- Expected +0.05–0.15% ≈ **+0.3–0.8 points**.
- Consistent: single-knob warps were measured at ≈ 0, but these two act on different terms.

**5. CPU-accounting probe. Low prior; 2 slots.**
- A 2–4-thread build: independent anneals with best-of at a 4.6 s wall time.
- If the judge does not sum thread CPU time, 4× compute is worth +0.33–0.46% ≈ **+3–4 points**, the size of the gap to
  20th place. If it does, every test TLEs → 0 → ignored (only the last positive submission counts).
- I believe Codeforces sums thread time (prior ≈ 10%). It cannot explain C6 by itself (see C6), but its payoff equals the
  gap and it is a clean binary test.
- **The coordinator or user should decide whether to use it.**

Not ranked, because the data already closes them:
- more local or exact neighbourhoods (sa2, bb2, cost, xch);
- populations (pt); cheaper proposals (scr, sa2, cand, rf);
- banded or AP constructions (band, idea, loo);
- further raw speed: each further 1.2× is worth about +0.05%.

## 4. Status

- Executing direction 1 now (proxy v2 generator from `claude/fleet-bb2:fleet/pv2`, concurrent pairs).
- Results will be appended in `fleet/syn/RESULT.md`.
