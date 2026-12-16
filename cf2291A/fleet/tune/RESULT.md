# fleet/tune — statistical tuning of sol_g4's constants, ported onto sol_merge

## Bottom line (rewritten 2026-12-16 05:00, after the coordinator's audit 2)

**Time regime.** The judge runs at about 1.0–1.2× local speed (coordinator, seed round 1), so judge 4.6 s ≈ local TL 4.6–5.3. The
TL 4.6 results below are the relevant ones. The two TL 8.8 sections further down were run on an earlier 1.9× estimate and are
**superseded** (kept for the record only).

**Decisive tests at TL 4.8** (audit 2 item 5; `q4/`): integrator's q4 protocol, i.e. every job runs all 4 arms at once on rotated
cores, with a duplicated base arm and CPU-only clock builds (wallSlack 100), on fresh proxy v2.1 instances never used before. 0 invalid.

| test | arms (vs base = mean of the two base arms) | result | verdict |
|---|---|---|---|
| (a) sparse, 10/23 × inst seeds 9–16 × 6 seeds (96 jobs), real v5/v6/v7 compact files | v7 (= c6b) − v6 set | **+0.109 ± 0.040** at TL 4.8 (10 +0.158, 23 +0.060); +0.029 ± 0.047 at TL 2.4 | **keep c6b** (in v7 / sol_final) |
| | v7 − v5 / v6 − v5 | +0.407 ± 0.038 / +0.298 ± 0.039 at 4.8; +0.679 / +0.650 at 2.4 | floor +0.044 ± 0.042 |
| (b) loose-dense, 01 02 06 11 14 15 19 × inst seeds 9–12 × 6 seeds (168 jobs), v5 knob build | full ld set − v5 | **+0.085 ± 0.013** all; **+0.059 ± 0.014 without 06/19** (4.3 se) | **passes** (bar +0.04 and 2.5 se) |
| | {A0, CUT, GTHR, AHI1} − v5 | +0.076 ± 0.014 all; +0.039 ± 0.015 without 06/19 | full − subset +0.010 ± 0.014; floor −0.008 ± 0.014 |
| (c) mid A0, 03 04 08 16 17 21 × inst seeds 9–12 × 6 seeds (144 jobs) | A0 0.055 / 0.045 − v5's 0.07 | −0.010 ± 0.014 / −0.001 ± 0.016 | **keep 0.07** (no change); floor +0.015 ± 0.016 |

Per test (b), full set: 01 +0.099, 02 +0.111, 06 +0.178, 11 +0.041, 14 +0.020, 15 +0.023, 19 +0.124. Per test (c): test 17 gains at
A0 0.045 (+0.172 ± 0.043) while test 03 loses (−0.137 ± 0.058): a per-test variant candidate, not a class setting.

**Last two tests (coordinator 04:57; TL 4.75, same q4 protocol, base = sol_final with the ld set on, instances from proxy v2.1 AND
pv3's v3, claude/fleet-pv3 8bc6dca; `q4/RESULTS_final.txt`):**

| test | result | verdict |
|---|---|---|
| test 13 under the ld gate, 16 instances (8 v2.1 + 8 v3) × 4 seeds (64 jobs) | ld − base **+0.038 ± 0.008** (4.9 se; v2.1 +0.049 ± 0.011, v3 +0.027 ± 0.010); floors +0.003 / −0.001 | **13 stays in the ld gate** |
| controller schedule shape el → el^g (target and bounds only), loose (01 02 06 14 15 19, ld set on) | g 0.7 / 0.85 / 1.2 / 1.4 vs 1: −0.044 ± 0.027 / −0.029 ± 0.022 / −0.002 ± 0.019 / −0.021 ± 0.027 | **kill** (bar +0.06 at 2.5 se) |
| same, mid (03 04 08 16 17 21) | −0.011 ± 0.031 / +0.027 ± 0.028 / +0.013 ± 0.025 / −0.015 ± 0.027 | **kill** |

(12 instances = 6 tests × (1 v2.1 + 1 v3) × 4 seeds per class and batch; two batches per class, each with its own duplicated g = 1
base; floors −0.036 … +0.015, all within 1.3 se. No g won, so no replication was needed.)

**Status of my constants in the fleet solver:** sparse c6b is in v7 (claude/fleet-mid 139edce) and the final candidate sol_final
(878a446). The full loose-dense set (A0 0.045, A1 0.005, AHI 1.78, AHI1 22.2, BASEM 1.08, CUT 10.6, EDGEF ×1.16, GEND 0.114,
GFLOOR 0.457, GTHR 0.343, LENMAX 27, PCY 23, PHB 68, PLONG 14, TRYMAX ×1.11, ZHI 9.67; gate n ≥ 200 && !midF && !sparseS) passed
and was handed to the integrator. Mid: nothing (v5's mid settings stay).

**`sol_tune.cpp`** (my g4-based deliverable, 60,793 bytes): per the audit its mid constant set is deleted (mid instances now run
sol_g4 exactly); the loose-dense and sparse tables are unchanged from the version confirmed on held-out data at TL 4.6 vs sol_g4:
loose-dense +0.123 ± 0.017, sparse +0.750 ± 0.077 (360 pairs in all, +0.165 ± 0.019 overall incl. the old mid set). Superseded for
submission by sol_final, which contains the sparse part.

**Which tuned constants depend on run length** (optimum moved between 1.15 s, 4.6 s and 8.8 s in my data): the controller's
acceptance targets A0/A1 (loose-dense A1 + at 4.6 s, − at 8.8 s; A0 slopes halve per 4× time), the temperature bounds
(AHI/AHI1/ADAT0/T1M, same pattern), and the persistence-bonus size (sparse optimum 0.55·base at 4.6 s on g4, 0.45 at 8.8 s on v5).
Structural knobs (CUT, EDGEF, GSAMP, GTHR, PHB, LENMAX, TOUR) kept their direction across lengths. These are the ones to re-check if
the time budget changes again (e.g. the 2.2–3.4 s starved tests; (a) at 2.4 s shows the sparse set holds there).
**Not swept** by me: the shape of the controller schedule was swept last (el^g, g 0.7–1.4: flat, see above); still unswept: the
short-segment length mix (P(len=1,2,3) = ½,¼,¼), phase-0 constants (inactive on feasible starts), and any v5 piece constant other than
LAM0/LAMP/THB/GBS. The persistence bonus (9 constants), start/end temperatures and bounds, controller gain/window/step, move mix,
pickCut and budget-multiplier knobs were all swept (tables below).

---

## Original campaign (vs sol_g4, TL 4.6 — still the relevant regime)

`sol_tune.cpp` (60,896 bytes at the time) is sol_g4 with per-class tuned constants baked in. It is confirmed against the real sol_g4 binary
on data never used for any decision, with fresh run seeds and paired runs (same SEED):

| test set | pairs | mean % (100·ln ratio) | se | t | wins | points |
|---|---|---|---|---|---|---|
| **held-out** instances (15 families × seeds 21–24) × run seeds 501–506 | 360 | **+0.165** | 0.019 | **8.8** | 246/360 | 14326.97 → 14349.86 |
| standard 50 proxies (`proxy/inst`, all 25 families) × run seeds 601–604 | 200 | **+0.165** | 0.020 | **8.3** | 143/200 | 7421.85 → 7433.89 |

Per class on held-out: loose-dense **+0.123 ± 0.017**, loose-sparse **+0.750 ± 0.077**, mid +0.019 ± 0.013 (mid alone is not significant).
On the standard proxies: loose-dense +0.131 ± 0.028, loose-sparse +0.759 ± 0.108, mid +0.068 ± 0.024, the non-training families that the gate
sends to the tuned configs gain too (p13 → loose-dense config +0.43 ± 0.08; p05/p09/p12/p18/p22/p25 → mid config +0.139 ± 0.026),
the n < 200 families (p07, p20, p24) run untouched code (+0.007 ± 0.012, noise).
Gates: zero_or_invalid = 0 on tight (16), pinned (24), small (49), the 50 proxies and all 12,492 tuning runs; samples 14.0714859355 +
0.1836316438 = 14.2551175793; 4.58–4.60 s CPU and 15 MB at N = 500; compiles with g++ 13 and with `x86_64-w64-mingw32-g++` 13 (posix)
at `-O2 -std=c++20` (not run under Windows: no wine here).

## Update (SUPERSEDED: based on the 1.9× speed estimate): re-check at TL = 8.8

After the campaign the coordinator reported that the judge machine is about 1.9× faster than these containers (claude/fleet-bb2
timecal), so judge 4.6 s ≈ local TL 8.8 s. Re-check of the same `sol_tune` vs sol_g4 at TL = 8.8, held-out 60 files × fresh run seeds
701–702, paired (`res/fin88.jsonl`):

| class | pairs | at TL 4.6 (above) | **at TL 8.8** |
|---|---|---|---|
| all | 120 | +0.165 ± 0.019 | **+0.103 ± 0.026** (t 3.9, wins 75/120) |
| loose-sparse (p10, p23) | 16 | +0.750 ± 0.077 | **+0.597 ± 0.097** |
| loose-dense | 56 | +0.123 ± 0.017 | +0.050 ± 0.027 (≈ 2 se) |
| mid | 48 | +0.019 ± 0.013 | −0.001 ± 0.018 |

So only the sparse-class constants keep a large gain at judge-equivalent time; the loose-dense gain roughly halves (as the 1.15 s →
4.6 s comparison predicted: slopes halve per 4× time) and the mid gain is zero. Revised judge estimate: tests 10/23 ≈ +0.43, loose-dense
≈ +0.15, the rest ≈ 0 → about **+0.6 points** vs sol_g4. The tuning should be redone at TL 8.8, and on top of `sol_merge` v4
(claude/fleet-mid bf3353d), which already contains a sparse bonus of 0.45·base, A0 0.07 for mid, and a loose tournament of 3; the part of
this work most likely to add to it is the sparse-class set (bonus 0.55·base with BASEM 1.40, CUT 8.2, GTHR 0.34, A0/A1, PHB 66, fewer
pickCut tries). Not tested on top of sol_merge.

## Update 2 (SUPERSEDED: TL 8.8 regime): port onto sol_merge v5 at TL 8.8 (proxy v2.1)

The fleet's current solver is `sol_merge` v5 (claude/fleet-mid 96d86d8: g4 + spd2 + scan + loo + sparse bonus 0.45·base + gap60 +
mid gate with A0 0.07 + xfer + rev). `mkknob5.py` turns its readable form into `v5knob.cpp`/`v5knob2.cpp` (my knobs + GBS, LAM0, LAMP,
THB), output-identical to v5 at fixed MAXIT (16/16 each). My per-class constants, applied on top of v5 (mid without A0, keeping v5's
0.07; sparse bonus as GBS 0.394 × BASEM 1.398 = 0.55·base instead of v5's 0.45), TL 8.8, proxy v2.1 built from claude/fleet-bb2 3b00717
`specs_v21.txt` (inst seeds 1–4, tests 10/23 also 5–8), run seeds 801–806, paired vs v5 (`res/q6.jsonl`, `port5.json`):

| class | pairs | vs v5 at TL 8.8 |
|---|---|---|
| sparse (10, 23) | 96 | **+0.122 ± 0.035** (t 3.5; 10 +0.16, 23 +0.09) |
| loose-dense | 112 | +0.044 ± 0.017 (t 2.6) |
| mid | 96 | +0.007 ± 0.015 |

The sparse set was handed to the integrator as a v6 candidate. Test × knob interactions for the seed-selection line (pxb):
`hetero.py` → `hetero.txt` (TOUR mid p = 3e-8 and ld p = 1e-4, GTHR ld p = 8e-6, bonus size mid p = 0.001, A0).
TL 8.8 response-surface round on v5 for the sparse class (`v5ls1`: 22 knobs incl. GBS, LAM0, LAMP, THB; 360 foldover units on 24 fresh
v2.1 sparse instances, seeds 11–22; residual 0.25 %). At the port center the bonus is now too strong (BASEM −0.113 ± 0.014 /step,
GBS −0.078 ± 0.015) and loo's cost weight too (LAM0 −0.059 ± 0.013); A0 +0.038 ± 0.013. Verification on tests 10/23 inst seeds 1–8,
fresh run seeds 821–826, paired vs v5, 96 pairs each (`res/v5verls1.jsonl`):

| sparse-class config on v5 | vs v5 at TL 8.8 |
|---|---|
| port set | +0.094 ± 0.034 (first replicate +0.122 ± 0.035) |
| full step c6a | +0.007 ± 0.036 (overshoots again) |
| **half step c6b** (`c6b5.json`) | **+0.163 ± 0.033** (t 4.9, wins 72/96; 10 +0.16, 23 +0.16); c6b − port = +0.069 ± 0.031 |

c6b (sparse only): A0 0.0437, A1 0.00456, AHI 2.78, AHI1 25.6, BASEM 1.25, GBS 0.36 (bonus 0.45·old base), CUT 8.19, EDGEF ×1.29,
GEND 0.129, GSAMP 253, GTHR 0.35, LAM0 1.41, LENMAX 32, PHB 66, TFREQF ×0.947 — sent to the integrator for v6.
Loose-dense on v5 at TL 8.8: a round around the port set (`v5ld1`, 25 knobs, 364 units on 28 fresh instances, residual 0.144 = noise)
finds the ld knobs nearly flat there (A1 −0.041 ± 0.008 /step back toward 0.004, GSAMP +0.023 ± 0.008, A0 −0.018 ± 0.008; predicted step
gain +0.014 %). Replicate on fresh instances (inst seeds 5–8, run seeds 831–834, 112 pairs): port +0.032 ± 0.015, port + step
+0.031 ± 0.016. Port pooled over both replicates (set fixed before both): **+0.038 ± 0.011 (t 3.4, 224 pairs)**. Sent to the integrator.

Second sparse round on v5 around c6b (`v5ls2`, 360 units): the bonus is at its optimum (BASEM, GBS flat); A1 −0.087 ± 0.013 and
A0 −0.078 ± 0.013 /step (the targets zig-zag between rounds), CUT −0.047, GSAMP +0.042, EDGEF +0.041, PHB +0.038. Verification on
independent run seeds 841–846 (96 pairs each, vs v5): **c6b +0.135 ± 0.034** (unbiased replicate; it was chosen on seeds 821–826),
half step c8b +0.148 ± 0.033 (c8b − c6b = +0.013 ± 0.033), full step +0.074 ± 0.033. The sparse class has converged at c6b.

Gate coverage on proxy v2.1 (v5's own gates, seed 1): mid → 03 04 05 08 09 12 16 17 18 21 22 25; sparse → 10 23; loose, not sparse,
not mid, n ≥ 200 → 01 02 06 11 13 14 15 19 (06 and 19 are not `mixed` on v2.1, unlike on proxy v1); untuned n < 200 → 07 20 24. The ld set on test 13 (true model, inst seeds 1–8 × 12 run seeds, vs v5): +0.010 ± 0.007 (96 pairs):
harmless, so the ld set can be gated as n ≥ 200 && !midF && !sparseS.

Mid gate on v5 (`v5mid1`: 12 v2.1 tests incl. budget-bound 05/09/12/18/22/25, 36 fresh instances × 10 units, 24 knobs with ladders
centred on v5's mid defaults A0 0.07, PHB 82, PHS 18, GEND 0.06, incl. budget knobs MUR/ZLO/ZHI/WALL/WALLCAP): **flat** — residual
0.144 (noise), largest slopes GSAMP +0.021 ± 0.008, MUR +0.021 ± 0.008, CUT −0.022 ± 0.009 per step, predicted step gain +0.003 %.
Nothing to verify; v5's mid settings are a local optimum at TL 8.8.

**Summary of the v5 phase** (all paired vs sol_merge v5 at TL 8.8 on proxy v2.1, 0 invalid in 4,792 runs):

| class (v5 gate) | tests | best set | vs v5 |
|---|---|---|---|
| sparse | 10 23 | c6b (`c6b5.json`) | +0.163 ± 0.033 (selection seeds), **+0.135 ± 0.034** (independent seeds) |
| loose, not sparse, not mid | 01 02 06 11 14 15 19 (+13) | port ld set (`port5ld.json`) | **+0.038 ± 0.011** (224 pairs); 13: +0.010 ± 0.007 |
| mid | 03 04 05 08 09 12 16 17 18 21 22 25 | v5 as is | port +0.007 ± 0.015; round flat |

Judge translation (≈ 36 points per test): sparse +0.14 % × 2 tests ≈ +0.10, ld +0.04 % × 7 tests ≈ +0.11 → about **+0.2 judge points**
over v5. Small: at judge-equivalent time the constants of v5 are close to optimal everywhere; tuning gains at 4.6 s mostly vanish at
8.8 s except in the sparse class.

## What was built (all in `fleet/tune/` unless noted)

| file | what |
|---|---|
| `mkset.sh` | tuning sets: 15 families (loose p01 p02 p06 p10 p11 p14 p15 p19 p23, mid p03 p04 p08 p16 p17 p21) × seeds 11–16 (training, 90) and 21–24 (held-out, 60), parameters copied from `proxy/mk.sh`; `insto/` = the 7 other large families (p05 p09 p12 p13 p18 p22 p25) × seeds 11–14 |
| `mkknob.py` → `sol_knob.cpp` | tuning build: every constant of the n ≥ 200 path is an env knob (55 screened, listed in `knobs.py`). With no knob set the output is **byte-identical to sol_g4 at fixed MAXIT** (16/16 runs on 8 instances × 2 seeds) |
| `knobs.py` | knob table: env name, default, step, 5 levels (two each side) |
| `run.py` | driver: one solver per core (`taskset`), scorer after each run, resume, and automatic re-run of any run whose wall time exceeds TL + 0.25 s (disturbed core) |
| `design.py`, `design2.py` | foldover random-balance designs (screen; per-class centers and active sets) |
| `analyze.py` | regressions: slopes from pair differences, curvatures from pair sums with instance fixed effects, HC1 se |
| `step.py` | shrunken Newton step per knob (zero below \|t\| = 2, concavity prior), proposes the next center |
| `pair.py` | paired CRN comparisons and their analysis (per class / per family) |
| `mktune.py` → `../../sol_tune.cpp` | deliverable: `sol_knob.cpp` whose knob reads go through `tgetenv()` = env if set, else the tuned value of the instance class, else the g4 default. Identical to `sol_knob` + the class's env at fixed MAXIT (26/26 runs, all classes), identical to sol_g4 on n < 200 and on the samples |
| `mktable.py` → `knob_tables.md` | the knob tables below |
| `c*.json`, `cfinal.json` | the centers of every step (in level units) |
| `res/*.jsonl`, `jobs/*.design.json` | every run (id, points, wall) and every design; `jobs/*.jsonl` (env per run) are regenerable and git-ignored |

Class gate in `sol_tune.cpp` (computed once after the window/precedence propagation from quantities g4 already has):
n < 200 or open route → untuned; `mixed` (g4's own flag) → loose: **ls** if more than half of the S entries are 0, else **ld**; not mixed → **mid**.
On all 150 tuning instances and the 50 proxies this reproduces the intended classes exactly (`class_info.txt`, `class_proxy.txt`).

## Noise (default config, 3 run seeds × 90 training files)

| run sd of 100·ln(points) | ld | ls | mid | all |
|---|---|---|---|---|
| TL 4.6 s | 0.141 | 0.337 | 0.125 | 0.175 |
| TL 1.15 s | 0.241 | 0.491 | 0.184 | 0.270 |

4.6 s vs 1.15 s: +0.18 (p16) … +2.0 % (p23) per family.

## Step 3 — is 1.15 s a valid proxy for 4.6 s? Only for the big knobs

The same 540 screening units (same configurations, same seeds) were run at both time limits (`cmp_tl.py`):
slopes correlate 0.82 (ld 0.73, mid 0.78, ls 0.63), but the 4.6 s slopes are only **0.45–0.52 ×** the 1.15 s slopes, and several knobs
change verdict: GDEC (−0.058 ± 0.017 at 1.15 s, −0.006 ± 0.014 at 4.6 s), GCAP (−0.068 vs −0.016), TRYF in ld (−0.051 vs −0.007), A1 in ld
(+0.068 vs +0.018), MUR in mid (+0.057 vs +0.008) are significant only at 1.15 s; AHI1, GEND, TOUR in ld only at 4.6 s.
Decision: everything after the screen was run at 4.6 s (1.15 s gives 1.65× the information per CPU second, but would have steered
several knobs the wrong way).

## Step 4 — screening design over all 55 knobs

Design: 5 levels per knob (two steps each side; steps ×1.2…×1.6 or additive, see Table A), every knob moved in every run, levels balanced
and shuffled independently per knob; each unit = (training instance, run seed, x) is run as a **foldover pair** x and −x with the same
SEED. Pair differences cancel the instance effect, every curvature and every 2-factor interaction exactly, so slopes are free of them;
curvatures come from pair sums with instance fixed effects. 1080 units at 1.15 s (2160 runs) and the first 540 of them at 4.6 s
(1080 runs). Precision of a slope ≈ 0.010–0.015 %/step for all classes together (ld, mid ≈ 0.010; ls ≈ 0.10–0.18, see below).
Residual sd per run was 0.64 against 0.175 pure noise: moving 55 knobs by up to two steps at once creates large higher-order effects
(mostly in ls, residual 1.3 there), so the screen is a direction finder, not a final answer. With half steps and only the active knobs
(the refinement designs) the residual fell to the noise level (ld 0.15–0.17, mid 0.13–0.14, ls 0.33–0.44).

Main screening findings at 4.6 s (Table A has every knob):
* **A0** (target acceptance at the start of the controller schedule): the largest effect for ld and mid, +0.10 and +0.08 %/step,
  optimum ≈ +1 step (0.03 → 0.045). Temperature-level knobs (ADAT0, AHI, BASEM, T1M, AHI1) point the same way ("hotter"); the
  controller holds T/base nearly constant (≈0.15–0.30) while the acceptance target decays, so A0/A1 set the schedule.
* **CUT** (heat-bath candidate cutoff −CUT·T) is negative in every class and every round (smaller cutoff → fewer candidates per scan).
* Loose-sparse (p10, p23: 80 % zero S, Q = 0) behaves differently from everything else: it wants a stronger persistence bonus
  (BASEM, GCAP) and hotter end bounds (AHI, AHI1, T1M), and its response is strongly non-additive.
* Nulls at 4.6 s (|slope| < 2 se in every class in the screen): AG, ASTEP, AWINF, ALO1, AQF, AQM, SDK, ZLO, WALL, WALLCAP, REBTH,
  PLQ, RHOREF, RHOPOW, PLMIN, GREP, GINIT, GSTART, PNB, PSW, PRV, KN, SKIPF, TRYF, TRYMID, GDEC, and LSDECAY except in ls
  (TRYF and GDEC are significant at 1.15 s only).

## Step 4b — refinement (all at 4.6 s, per class)

Sequential response-surface steps: center → half-step foldover design over the class's active knobs (|t| ≥ 1 or curvature |t| ≥ 1.5 in
the previous design) → shrunken Newton step (`step.py`: slope shrunk by max(0, 1 − 4/t²), concave prior −0.02 %/step² unless the measured
curvature is significantly negative, moves capped at 1 step) → paired verification of the new center on training files with fresh seeds.

| center | built from | verification (training, fresh seeds, paired vs sol_g4 defaults) |
|---|---|---|
| c1 (ld, mid) | 4.6 s screen | +0.046 ± 0.012 (300 pairs, seeds 401–404): ld +0.063 ± 0.017, mid +0.027 ± 0.016 |
| c2 (ld, mid) | round r1 around c1 (624 units, residual = noise) | +0.080 ± 0.015 (360 pairs, seeds 405–408): ld +0.113 ± 0.016, mid +0.022 ± 0.015; other 7 families +0.113 ± 0.020 (112 pairs) |
| c2 (ls) | design ls1 around the default (360 units) | +0.078 ± 0.060 (96 pairs, seeds 409–416) — weak |
| c3 (ls) | ls2 around c2 | +0.283 ± 0.057; c3 − c2 = +0.205 ± 0.064 |
| c4 (ls) | ls3 around c3 (damped moves on knobs that reversed) | +0.477 ± 0.048 (seeds 417–424); c4 − c3 = +0.206 ± 0.057 |
| **c5b (ls)** | ls4 around c4, half step | **+0.617 ± 0.059** (seeds 425–432); c5b − c4 = +0.185 ± 0.051; the full step c5a: c5a − c4 = −0.054 ± 0.044 |
| **final ld/mid** | round r2 around c2 (468 units): only GTHR (ld), CUT and GSAMP (mid) still had \|t\| > 2; TOUR checked per setting (k=3 ≈ k=4) | not separately verified; confirmed on held-out (above) |

The loose-sparse path zig-zagged (A0, A1, PHB, TRYF, and in round 4 BASEM/GCAP reversed sign between rounds): its knobs interact
strongly (bonus strength vs acceptance targets), so every step there was verified before the next one.
Final loose-sparse bonus = GCAP·BASEM = 0.394 × 1.398 = 0.55·base (g4: 0.30); c4's 0.675 overshot.

Final values per class: Table C. Total cost: 12,492 runs, 13.8 solver-hours.

## What did not work / negatives

* Reduced-time tuning (1.15 s): see step 3 — not trustworthy for the small knobs.
* Moving all 55 knobs at ±2 steps simultaneously: fine as a direction finder, but the residual (0.64 vs 0.175 noise) made it 3× less
  precise than designs with half steps over the active knobs only.
* Mid class: after c1 nothing more was found (c2 +0.022, held-out +0.019 ± 0.013). The mid constants of g4 were already near a local optimum.
* Full Newton steps in loose-sparse overshoot (c2's A0/A1 move, c5a); half steps were better twice.
* Not done: a global quadratic model with interactions over all loose-sparse rounds (2,880 runs are on disk for it); ld/mid round 3.
* The persistence-bonus constants of round 8 (decay, replacement threshold, start, refresh, samples) are flat at 4.6 s for ld and mid;
  only the bonus size (GCAP, BASEM), the presence threshold GTHR and the removal point GEND moved, mostly for ls (Table C).

## What I would do next

1. Loose-sparse is still moving (+0.19 % per verified step in rounds 3–4): one or two more damped rounds, or a full quadratic fit on the
   four ls designs, are the cheapest remaining gain (2 of 25 tests).
2. Tune the budget-bound / heavy-precedence families (5, 9, 12, 18, 22, 25, and 13) on their own: they currently inherit the mid / ld
   configs and already gain +0.14 / +0.43 % on their proxies, so their own optimum is probably further away.
3. Before submitting, check `sol_tune` at 2.2–3.4 s CPU (the judge sometimes gives that); the 1.15 s screen suggests the tuned direction
   (hotter A0, smaller CUT) is right at short times too, but this was not verified for the final config.

## Reproduce

```
cd cf2291A && ./mkinst.sh && SEEDS="1 2" proxy/mk.sh && g++ -O2 -std=c++20 -o sol_g4 sol_g4.cpp
cd fleet/tune && ./mkset.sh && python3 mkknob.py ../../sol_g4.cpp sol_knob.cpp && g++ -O2 -std=c++20 -o sol_knob sol_knob.cpp
python3 mktune.py sol_knob.cpp cfinal.json ../../sol_tune.cpp && g++ -O2 -std=c++20 -o sol_tune_bin ../../sol_tune.cpp
python3 pair.py make finhold 4.6 hold 501,502,503,504,505,506 g4bin.json tunebin.json   # g4bin/tunebin.json hold absolute paths
python3 run.py jobs/finhold.jsonl res/finhold.jsonl 4 && python3 pair.py an finhold
python3 mktable.py cfinal.json r1:ld r2:ld r1:mid r2:mid ls1:ls ls2:ls ls3:ls ls4:ls      # the tables below
```

## Knob tables

Effects are differences of 100·ln(points) (≈ % of score), ±1 se (HC1). "Step" = one level of Table A's ladder. Table A: screening at
4.6 s with all 55 knobs moved at once (effects vs the sol_g4 default for all 15 families; slopes per class; last column = slope at 1.15 s).
For TOUR and TRYMID the ladder is not numeric, so their quadratic summary is only indicative (TRYMID levels −2, −1, 0 are identical).
Table B: local slopes per step in the refinement designs, around the center of that round (ld/mid r1 around c1, r2 around c2; ls1 around
the default, ls2 around c2, ls3 around c3, ls4 around c4). Table C: the final constants.

### Table A — screening (4.6 s; bold = |t| >= 3)

| knob | group | levels -2 / -1 / **0** / +1 / +2 | eff -2 | eff -1 | eff +1 | eff +2 | slope ld | slope mid | slope ls | slope all @1.15 s |
|---|---|---|---|---|---|---|---|---|---|---|
| A0 | ctrl | 0.01333 / 0.02 / **0.03** / 0.045 / 0.0675 | **-0.398**±0.061 | **-0.134**±0.020 | +0.003±0.020 | -0.124±0.061 | **+0.100**±0.011 | **+0.078**±0.011 | -0.070±0.138 | **+0.186**±0.012 |
| A1 | ctrl | 0.001778 / 0.002667 / **0.004** / 0.006 / 0.009 | -0.196±0.068 | -0.056±0.021 | -0.029±0.021 | -0.142±0.068 | +0.018±0.011 | +0.004±0.011 | +0.152±0.108 | **+0.064**±0.011 |
| AG | ctrl | 0.03906 / 0.0625 / **0.1** / 0.16 / 0.256 | -0.124±0.070 | -0.034±0.021 | -0.021±0.021 | -0.098±0.070 | +0.002±0.010 | +0.005±0.010 | +0.080±0.174 | +0.012±0.012 |
| ASTEP | ctrl | 0.03906 / 0.0625 / **0.1** / 0.16 / 0.256 | +0.028±0.069 | +0.009±0.020 | +0.000±0.020 | +0.010±0.069 | -0.019±0.011 | +0.011±0.010 | -0.028±0.122 | +0.024±0.012 |
| AWINF | ctrl | 0.3906 / 0.625 / **1** / 1.6 / 2.56 | -0.077±0.069 | -0.019±0.021 | -0.020±0.021 | -0.078±0.069 | -0.001±0.009 | -0.008±0.014 | -0.163±0.132 | -0.025±0.013 |
| AHI | ctrl | 0.7812 / 1.25 / **2** / 3.2 / 5.12 | **-0.222**±0.066 | **-0.077**±0.021 | +0.008±0.021 | -0.053±0.066 | +0.016±0.010 | +0.018±0.011 | +0.408±0.149 | **+0.080**±0.014 |
| AHI1 | ctrl | 6.25 / 10 / **16** / 25.6 / 40.96 | -0.124±0.066 | -0.049±0.021 | +0.023±0.021 | +0.020±0.066 | **+0.041**±0.012 | +0.006±0.012 | +0.058±0.127 | **+0.048**±0.013 |
| ALO | ctrl | 0.03906 / 0.0625 / **0.1** / 0.16 / 0.256 | +0.133±0.068 | +0.035±0.021 | +0.028±0.021 | +0.118±0.068 | +0.012±0.010 | -0.009±0.010 | -0.142±0.129 | +0.003±0.013 |
| ALO1 | ctrl | 0.1953 / 0.3125 / **0.5** / 0.8 / 1.28 | +0.053±0.061 | +0.020±0.019 | -0.008±0.019 | -0.003±0.061 | -0.009±0.009 | -0.003±0.010 | -0.073±0.112 | -0.014±0.013 |
| AQF | ctrl | 0.01172 / 0.01875 / **0.03** / 0.048 / 0.0768 | +0.033±0.077 | +0.017±0.024 | -0.018±0.024 | -0.036±0.077 | -0.003±0.011 | -0.010±0.011 | -0.035±0.103 | -0.002±0.014 |
| AQM | ctrl | 0.07812 / 0.125 / **0.2** / 0.32 / 0.512 | +0.000±0.067 | +0.004±0.021 | -0.013±0.021 | -0.034±0.067 | -0.000±0.011 | -0.001±0.011 | +0.057±0.110 | +0.025±0.013 |
| ADAT0 | ctrl | 0.3906 / 0.625 / **1** / 1.6 / 2.56 | **-0.301**±0.069 | **-0.108**±0.022 | +0.023±0.022 | -0.038±0.069 | +0.021±0.012 | +0.030±0.011 | +0.270±0.186 | **+0.088**±0.014 |
| T1M | ctrl | 0.3906 / 0.625 / **1** / 1.6 / 2.56 | -0.026±0.060 | -0.017±0.019 | +0.026±0.019 | +0.060±0.060 | +0.022±0.011 | +0.028±0.012 | +0.284±0.146 | +0.025±0.011 |
| BASEM | base | 0.64 / 0.8 / **1** / 1.25 / 1.562 | -0.073±0.063 | -0.044±0.019 | **+0.060**±0.019 | +0.135±0.063 | +0.028±0.010 | +0.010±0.010 | +0.335±0.125 | +0.037±0.013 |
| SDK | base | 0.48 / 0.6 / **0.75** / 0.9375 / 1.172 | +0.081±0.062 | +0.016±0.019 | +0.032±0.019 | +0.111±0.062 | +0.003±0.009 | +0.002±0.011 | +0.165±0.179 | +0.006±0.011 |
| GFLOOR | base | 0.32 / 0.4 / **0.5** / 0.625 / 0.7812 | +0.056±0.066 | +0.033±0.020 | -0.042±0.020 | -0.094±0.066 | -0.030±0.011 | +0.008±0.012 | -0.102±0.155 | -0.002±0.012 |
| MUR | budget | 0.0007812 / 0.00125 / **0.002** / 0.0032 / 0.00512 | -0.115±0.065 | -0.046±0.022 | +0.025±0.022 | +0.027±0.065 | +0.013±0.010 | +0.008±0.011 | +0.163±0.144 | +0.021±0.013 |
| ZLO | budget | 1.531 / 2.143 / **3** / 4.2 / 5.88 | +0.012±0.065 | +0.007±0.020 | -0.008±0.020 | -0.019±0.065 | +0.004±0.009 | -0.005±0.011 | -0.014±0.105 | -0.011±0.012 |
| ZHI | budget | 5.102 / 7.143 / **10** / 14 / 19.6 | -0.038±0.056 | -0.023±0.019 | +0.031±0.019 | +0.069±0.056 | +0.017±0.010 | +0.015±0.011 | +0.020±0.110 | +0.019±0.013 |
| WALL | budget | 19.53 / 31.25 / **50** / 80 / 128 | -0.123±0.063 | -0.033±0.020 | -0.023±0.020 | -0.103±0.063 | -0.003±0.012 | +0.009±0.011 | +0.094±0.117 | -0.016±0.012 |
| WALLCAP | budget | 0.01953 / 0.03125 / **0.05** / 0.08 / 0.128 | +0.033±0.071 | -0.000±0.021 | +0.034±0.021 | +0.102±0.071 | -0.005±0.010 | -0.014±0.010 | -0.014±0.115 | +0.013±0.012 |
| CUT | misc | 8.96 / 11.2 / **14** / 17.5 / 21.88 | +0.065±0.061 | +0.036±0.018 | -0.044±0.018 | -0.096±0.061 | -0.029±0.011 | -0.023±0.011 | -0.274±0.140 | **-0.060**±0.011 |
| REBTH | misc | 0.007812 / 0.0125 / **0.02** / 0.032 / 0.0512 | +0.013±0.062 | +0.004±0.020 | +0.001±0.020 | +0.006±0.062 | +0.007±0.010 | +0.008±0.013 | -0.107±0.151 | +0.027±0.011 |
| LENMAX | seglen | 18 / 23 / **30** / 39 / 51 | -0.005±0.062 | -0.004±0.019 | +0.006±0.019 | +0.015±0.062 | -0.029±0.010 | +0.009±0.011 | +0.269±0.174 | -0.010±0.012 |
| PLQ | seglen | 82 / 102 / **128** / 160 / 200 | +0.011±0.060 | +0.012±0.018 | -0.026±0.018 | -0.064±0.060 | +0.002±0.010 | +0.008±0.012 | -0.052±0.148 | -0.009±0.012 |
| RHOREF | seglen | 0.1792 / 0.224 / **0.28** / 0.35 / 0.4375 | -0.043±0.061 | -0.007±0.021 | -0.022±0.021 | -0.073±0.061 | -0.009±0.010 | -0.005±0.009 | -0.097±0.126 | -0.027±0.013 |
| RHOPOW | seglen | 2.367 / 3.077 / **4** / 5.2 / 6.76 | -0.005±0.066 | +0.009±0.019 | -0.031±0.019 | -0.084±0.066 | -0.003±0.009 | +0.010±0.012 | -0.177±0.139 | -0.012±0.011 |
| PLMIN | seglen | 0.01562 / 0.025 / **0.04** / 0.064 / 0.1024 | -0.054±0.065 | -0.010±0.020 | -0.025±0.020 | -0.084±0.065 | +0.000±0.012 | -0.010±0.010 | +0.116±0.115 | -0.015±0.013 |
| LSDECAY | seglen | 0.9111 / 0.8667 / **0.8** / 0.7 / 0.55 | -0.078±0.062 | -0.029±0.019 | +0.010±0.019 | -0.000±0.062 | +0.001±0.010 | +0.001±0.011 | +0.275±0.101 | -0.006±0.013 |
| GSAMP | bonus | 102 / 143 / **200** / 280 / 392 | -0.030±0.054 | +0.003±0.018 | -0.038±0.018 | -0.110±0.054 | -0.008±0.010 | -0.006±0.010 | -0.091±0.113 | **-0.035**±0.011 |
| GDEC | bonus | 0.949 / 0.9286 / **0.9** / 0.86 / 0.804 | +0.005±0.062 | +0.004±0.019 | -0.008±0.019 | -0.020±0.062 | -0.009±0.009 | +0.018±0.011 | -0.132±0.134 | **-0.061**±0.012 |
| GREP | bonus | 0.08876 / 0.1154 / **0.15** / 0.195 / 0.2535 | -0.044±0.060 | -0.015±0.019 | +0.000±0.019 | -0.014±0.060 | -0.009±0.010 | +0.001±0.010 | -0.041±0.142 | -0.011±0.012 |
| GINIT | bonus | 0.05102 / 0.07143 / **0.1** / 0.14 / 0.196 | -0.002±0.056 | +0.006±0.018 | -0.020±0.018 | -0.055±0.056 | +0.015±0.010 | +0.001±0.011 | -0.019±0.213 | -0.011±0.012 |
| GTHR | bonus | 0.28 / 0.34 / **0.4** / 0.46 / 0.52 | -0.033±0.058 | +0.002±0.018 | -0.040±0.018 | -0.117±0.058 | -0.030±0.011 | -0.005±0.011 | -0.139±0.170 | +0.012±0.012 |
| GCAP | bonus | 0.2083 / 0.25 / **0.3** / 0.36 / 0.432 | -0.079±0.059 | -0.011±0.019 | -0.044±0.019 | -0.144±0.059 | +0.002±0.009 | -0.024±0.010 | +0.212±0.123 | -0.040±0.014 |
| GSTART | bonus | 0.03 / 0.065 / **0.1** / 0.135 / 0.17 | +0.026±0.059 | +0.004±0.019 | +0.014±0.019 | +0.046±0.059 | +0.002±0.010 | +0.007±0.011 | -0.050±0.101 | +0.005±0.012 |
| GREF | bonus | 0.02551 / 0.03571 / **0.05** / 0.07 / 0.098 | -0.112±0.070 | -0.049±0.021 | +0.036±0.021 | +0.060±0.070 | +0.003±0.010 | +0.011±0.010 | +0.019±0.125 | +0.014±0.013 |
| GEND | bonus | 0.0832 / 0.104 / **0.13** / 0.1625 / 0.2031 | +0.096±0.061 | +0.028±0.018 | +0.011±0.018 | +0.062±0.061 | **-0.035**±0.010 | -0.013±0.012 | +0.026±0.111 | +0.008±0.012 |
| PHB | mix | 60 / 65 / **70** / 75 / 80 | +0.019±0.064 | +0.018±0.020 | -0.034±0.020 | -0.084±0.064 | **-0.031**±0.010 | -0.008±0.010 | +0.124±0.161 | -0.009±0.012 |
| PHS | mix | 4 / 8 / **12** / 16 / 20 | -0.034±0.066 | -0.011±0.021 | -0.002±0.021 | -0.017±0.066 | -0.003±0.011 | +0.023±0.011 | +0.067±0.119 | -0.002±0.012 |
| PNB | mix | 13 / 19 / **25** / 31 / 37 | -0.088±0.070 | -0.019±0.023 | -0.030±0.023 | -0.108±0.070 | +0.001±0.010 | +0.003±0.009 | +0.208±0.110 | +0.000±0.015 |
| PSW | mix | 5 / 10 / **15** / 20 / 25 | -0.054±0.061 | -0.010±0.019 | -0.024±0.019 | -0.082±0.061 | -0.015±0.009 | -0.008±0.010 | +0.126±0.137 | -0.001±0.012 |
| PRV | mix | 2 / 6 / **10** / 14 / 18 | +0.038±0.070 | +0.019±0.022 | -0.020±0.022 | -0.039±0.070 | -0.002±0.010 | +0.005±0.011 | -0.031±0.154 | -0.008±0.012 |
| PCY | mix | 8 / 14 / **20** / 26 / 32 | -0.028±0.061 | -0.014±0.020 | +0.012±0.020 | +0.024±0.061 | **+0.031**±0.010 | -0.014±0.010 | -0.102±0.155 | -0.006±0.013 |
| PLONG | mix | 5 / 10 / **15** / 20 / 25 | -0.020±0.067 | +0.005±0.022 | -0.034±0.022 | -0.098±0.067 | -0.020±0.011 | -0.006±0.011 | -0.053±0.150 | -0.001±0.014 |
| DS | mix | 7 / 9 / **12** / 16 / 20 | -0.084±0.066 | -0.029±0.020 | +0.003±0.020 | -0.020±0.066 | +0.025±0.011 | -0.008±0.010 | -0.046±0.149 | -0.004±0.011 |
| KN | mix | 5 / 6 / **8** / 10 / 14 | +0.039±0.056 | +0.008±0.019 | +0.016±0.019 | +0.055±0.056 | +0.015±0.010 | -0.003±0.010 | +0.040±0.150 | +0.012±0.012 |
| REVMAX | mix | 5 / 6 / **8** / 10 / 14 | +0.076±0.059 | +0.021±0.019 | +0.013±0.019 | +0.060±0.059 | +0.004±0.011 | -0.023±0.010 | +0.172±0.130 | -0.005±0.012 |
| SKIPF | mix | 0.5102 / 0.7143 / **1** / 1.4 / 1.96 | -0.006±0.063 | +0.006±0.020 | -0.025±0.020 | -0.068±0.063 | -0.012±0.011 | -0.005±0.011 | +0.018±0.122 | -0.024±0.012 |
| TOUR | tour | TOURP=0 / TOURP=64 / **k=2** / k=3 / k=4 | -0.126±0.057 | -0.046±0.018 | +0.013±0.018 | -0.006±0.057 | **+0.036**±0.010 | +0.032±0.011 | +0.067±0.175 | -0.005±0.012 |
| TRYF | cut | 0.5102 / 0.7143 / **1** / 1.4 / 1.96 | -0.004±0.068 | -0.002±0.021 | +0.002±0.021 | +0.005±0.068 | -0.007±0.010 | -0.014±0.011 | +0.003±0.110 | **-0.041**±0.013 |
| TRYMAXF | cut | 0.5102 / 0.7143 / **1** / 1.4 / 1.96 | -0.095±0.070 | -0.037±0.021 | +0.016±0.021 | +0.012±0.070 | +0.031±0.012 | +0.002±0.011 | +0.015±0.119 | +0.026±0.011 |
| TFREQF | cut | 0.6944 / 0.8333 / **1** / 1.2 / 1.44 | -0.040±0.063 | +0.004±0.021 | -0.053±0.021 | -0.154±0.063 | -0.009±0.010 | -0.018±0.011 | -0.130±0.093 | **-0.044**±0.013 |
| EDGEF | cut | 0.64 / 0.8 / **1** / 1.25 / 1.562 | -0.134±0.072 | -0.039±0.022 | -0.015±0.022 | -0.085±0.072 | +0.029±0.010 | +0.014±0.012 | -0.121±0.132 | -0.009±0.013 |
| TRYMID | cut | off / off / **off** / 4 / 9 tries | +0.042±0.062 | +0.022±0.020 | -0.024±0.020 | -0.050±0.062 | -0.005±0.010 | -0.015±0.010 | -0.160±0.130 | -0.014±0.012 |

### Table B — local slopes per step in the refinement rounds (bold = |t| >= 3; blank = knob not in that design)

| knob | r1:ld | r2:ld | r1:mid | r2:mid | ls1:ls | ls2:ls | ls3:ls | ls4:ls |
|---|---|---|---|---|---|---|---|---|
| A0 | +0.011±0.010 | -0.002±0.010 | +0.023±0.009 | +0.011±0.009 | -0.061±0.025 | **+0.363**±0.023 | -0.062±0.021 | **+0.151**±0.019 |
| A1 | **+0.033**±0.010 | -0.015±0.010 | +0.021±0.009 | +0.005±0.008 | **-0.075**±0.024 | **+0.112**±0.023 | **-0.111**±0.022 | **+0.061**±0.017 |
| AG | +0.004±0.010 |  |  |  |  |  |  |  |
| ASTEP | -0.004±0.010 |  | -0.001±0.009 |  |  |  |  |  |
| AHI | -0.026±0.011 | -0.002±0.010 | +0.004±0.008 | +0.005±0.009 | +0.068±0.026 | +0.039±0.023 | -0.001±0.021 | +0.010±0.019 |
| AHI1 | +0.001±0.011 |  |  |  | **+0.082**±0.024 | +0.034±0.022 | +0.036±0.024 | -0.003±0.018 |
| ALO | -0.012±0.009 | +0.013±0.010 |  |  | -0.019±0.025 | +0.010±0.021 | -0.027±0.021 | -0.011±0.019 |
| ALO1 | -0.014±0.010 | -0.003±0.010 |  |  | +0.002±0.023 | -0.001±0.023 | -0.006±0.021 | +0.010±0.019 |
| ADAT0 | +0.006±0.010 | +0.005±0.011 | -0.003±0.009 |  | +0.002±0.025 | +0.011±0.023 | -0.032±0.020 | -0.010±0.018 |
| T1M | -0.003±0.011 |  | +0.006±0.009 |  | +0.043±0.024 | -0.001±0.021 | -0.015±0.022 | +0.007±0.018 |
| BASEM | -0.001±0.010 |  | -0.016±0.009 | +0.002±0.009 | **+0.254**±0.025 | +0.006±0.022 | **+0.140**±0.022 | **-0.149**±0.018 |
| GFLOOR | +0.006±0.010 | +0.010±0.010 | -0.011±0.008 | +0.003±0.009 |  |  |  |  |
| MUR | +0.000±0.011 |  |  |  |  |  |  |  |
| ZHI | -0.022±0.010 | +0.005±0.011 | -0.003±0.008 |  |  |  |  |  |
| WALL | -0.002±0.009 |  |  |  |  |  |  |  |
| WALLCAP |  |  | -0.003±0.009 |  |  |  |  |  |
| CUT | **-0.048**±0.010 | -0.007±0.009 | -0.023±0.009 | -0.025±0.010 | **-0.127**±0.023 | -0.034±0.023 | -0.064±0.021 | **-0.065**±0.018 |
| LENMAX | -0.004±0.010 |  |  |  | +0.052±0.024 | -0.027±0.022 | -0.011±0.020 | +0.003±0.018 |
| PLQ | +0.017±0.010 | +0.014±0.011 |  |  |  |  |  |  |
| LSDECAY |  |  |  |  | -0.023±0.022 | -0.038±0.022 | +0.018±0.022 | +0.034±0.020 |
| GSAMP | -0.001±0.011 |  | +0.005±0.008 | +0.023±0.009 | +0.064±0.024 | -0.015±0.023 | +0.040±0.022 | -0.031±0.019 |
| GDEC |  |  | +0.014±0.009 | +0.016±0.009 |  |  |  |  |
| GREP |  |  | +0.015±0.009 | +0.004±0.010 |  |  |  |  |
| GINIT | +0.014±0.010 | +0.001±0.012 |  |  |  |  |  |  |
| GTHR | -0.014±0.010 | **-0.036**±0.010 | -0.004±0.010 |  |  | -0.005±0.023 | **-0.081**±0.021 | +0.005±0.018 |
| GCAP | +0.003±0.010 |  | -0.024±0.008 | -0.007±0.009 | **+0.162**±0.024 | -0.015±0.022 | **+0.092**±0.022 | **-0.120**±0.018 |
| GREF | -0.003±0.010 |  | -0.006±0.009 |  |  | +0.025±0.023 | -0.018±0.021 | +0.028±0.018 |
| GEND | +0.002±0.010 |  | +0.003±0.009 |  |  | -0.037±0.023 | -0.047±0.022 | -0.007±0.018 |
| PHB | -0.015±0.010 | +0.005±0.009 |  |  |  | **-0.092**±0.021 | +0.055±0.023 | -0.036±0.017 |
| PHS | +0.001±0.010 |  | +0.000±0.009 |  |  |  |  |  |
| PNB |  |  |  |  | -0.017±0.023 | +0.001±0.024 | +0.004±0.022 | -0.003±0.018 |
| PSW | -0.007±0.011 |  |  |  |  |  |  |  |
| PCY | +0.001±0.009 |  | -0.004±0.009 | +0.012±0.010 |  |  |  |  |
| PLONG | -0.023±0.010 | +0.004±0.009 |  |  |  |  |  |  |
| DS | +0.005±0.010 |  |  |  |  |  |  |  |
| KN | -0.008±0.010 |  |  |  |  |  |  |  |
| REVMAX |  |  | -0.018±0.008 | -0.014±0.009 | -0.030±0.023 | -0.002±0.022 | -0.021±0.022 | +0.009±0.018 |
| SKIPF | +0.010±0.009 |  |  |  |  |  |  |  |
| TOUR | +0.014±0.010 | **+0.035**±0.010 | +0.019±0.009 | **+0.034**±0.011 |  |  |  |  |
| TRYF |  |  | +0.010±0.009 |  | -0.009±0.024 | **-0.164**±0.024 | +0.051±0.021 | **-0.073**±0.018 |
| TRYMAXF | -0.018±0.010 | -0.018±0.010 | -0.001±0.008 |  |  |  |  |  |
| TFREQF |  |  | +0.010±0.008 | -0.008±0.009 | +0.022±0.025 | **-0.102**±0.023 | +0.029±0.022 | -0.003±0.019 |
| EDGEF | +0.027±0.010 | +0.008±0.009 | -0.001±0.009 |  | +0.050±0.023 | +0.012±0.023 | **+0.064**±0.021 | -0.031±0.018 |
| TRYMID |  |  | -0.009±0.008 |  |  |  |  |  |

### Table C — final values (sol_tune.cpp; "=" = sol_g4 default)

| knob | sol_g4 default | ld | mid | ls |
|---|---|---|---|---|
| A0 | 0.03 | A0=0.045 | A0=0.0440969 | A0=0.0394442 |
| A1 | 0.004 | A1=0.00499931 | A1=0.00425083 | A1=0.00456341 |
| AHI | 2.0 | AHI=1.77828 | = | AHI=2.77916 |
| AHI1 | 16.0 | AHI1=22.2333 | = | AHI1=25.6 |
| ADAT0 | 1.0 | = | ADAT0=1.17881 | = |
| T1M | 1.0 | = | T1M=1.09856 | = |
| BASEM | 1.0 | BASEM=1.08123 | = | BASEM=1.39754 |
| GFLOOR | 0.5 | GFLOOR=0.457305 | = | = |
| ZHI | 10.0 | ZHI=9.66913 | = | = |
| CUT | 14.0 | CUT=10.5923 | CUT=12.383 | CUT=8.19491 |
| LENMAX | 30 | LENMAX=27 | = | LENMAX=31 |
| GSAMP | 200 | = | GSAMP=214 | GSAMP=253 |
| GTHR | 0.4 | GTHR=0.343 | = | GTHR=0.34 |
| GCAP | 0.3 | = | GCAP=0.276369 | GCAP=0.39436 |
| GEND | 0.13 | GEND=0.11371 | = | GEND=0.128558 |
| PHB | 70 | PHB=68 | = | PHB=66 |
| PCY | 20 | PCY=23 | = | = |
| PLONG | 15 | PLONG=14 | = | = |
| TOUR | TOURP=128,TOURK=2 | TOURK=3 | = | = |
| TRYF | 1.0 | = | = | TRYF=0.645704 |
| TRYMAXF | 1.0 | TRYMAXF=1.10621 | = | = |
| TFREQF | 1.0 | = | = | TFREQF=0.946772 |
| EDGEF | 1.0 | EDGEF=1.15609 | = | EDGEF=1.29255 |
