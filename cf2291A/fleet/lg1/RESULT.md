# lg1 — long-run vs short-run orders, and the PREDICTION angle (round 5)

Worker `lg1`, families p03 (windowed + pins), p14 and p15 (loose). Base solver: `sol_final_r3_readable.cpp` with a CPU clock
(`wallSlack=3.75 -> 100`; long runs `-> 1e9`). Stand-ins `fleet/ref/inst/p{03,14,15}_s{1,2,3}` (p14 is N=383, the judge size of
test 14); fresh instances `fresh/p{03,14,15}_s{11..18}` from pv3 `gen6.py` + `specs_v3.txt`.
Gains are 100·ln(cand/base) in percent of the log-score. All runs valid (0 invalid anywhere).

**Bottom line.** The long orders share a predictable EDGE structure (not positions), and the short run's own early thermal
statistics predict it better than its final order does. A proposal bias that protects target edges from being cut
("focus", energy unchanged) turns a perfect target into 50–80 % of the 600 s gain at 4.75 s — but only when applied from
the start of the anneal. Every target that can be obtained inside the 4.75 s budget is too weak, too late, or
self-reinforcing: all in-budget focus variants are null or negative (fresh, 48 paired jobs each: −0.002 ± 0.031,
+0.032 ± 0.018, −0.015 ± 0.029). Clean negative for the route; reasons in §3. One small resolved positive on one family:
the existing early-frequency bonus (gap60) opened to the windowed+pins class (c3F) gives **+0.095 ± 0.023 % on fresh p03**
(91 paired jobs, 4.1 se), byte-identical elsewhere, +8 bytes (§2d, `sol_lg1.cpp`).

## 1. Step-1 evidence (6 short 4.75 s + 2 long 600 s runs per instance, r3, CPU clock)

| inst | n | short pts (sd%) | long pts | gap % | S | risk | cost | edges L-L | S-L | S-S | pos MAD L-L | S-L | S-S |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| p03_s1 | 500 | 34.997 (0.21) | 35.254/35.259 | +0.74 | +0.44 | +0.24 | +0.06 | 0.56 | 0.42 | 0.38 | 16 | 19 | 20 |
| p03_s2 | 500 | 34.853 (0.26) | 35.136/35.154 | +0.84 | +0.35 | +0.44 | +0.05 | 0.56 | 0.43 | 0.39 | 12 | 17 | 19 |
| p03_s3 | 500 | 34.653 (0.16) | 34.937/34.973 | +0.87 | +0.31 | +0.53 | +0.03 | 0.67 | 0.47 | 0.41 | 9 | 15 | 17 |
| p14_s1 | 383 | 47.113 (0.11) | 47.256/47.269 | +0.32 | +0.20 | +0.17 | -0.05 | 0.70 | 0.55 | 0.51 | 15 | 22 | 23 |
| p14_s2 | 383 | 46.888 (0.11) | 47.071/47.115 | +0.43 | +0.13 | +0.32 | -0.02 | 0.75 | 0.52 | 0.49 | 12 | 23 | 23 |
| p14_s3 | 383 | 46.797 (0.06) | 46.868/46.879 | +0.16 | +0.10 | +0.00 | +0.06 | 0.57 | 0.54 | 0.50 | 20 | 21 | 24 |
| p15_s1 | 479 | 44.608 (0.10) | 44.789/44.795 | +0.41 | +0.22 | +0.19 | +0.01 | 0.54 | 0.42 | 0.37 | 37 | 46 | 51 |
| p15_s2 | 479 | 44.707 (0.13) | 44.950/44.933 | +0.52 | +0.18 | +0.31 | +0.03 | 0.51 | 0.42 | 0.39 | 40 | 48 | 53 |
| p15_s3 | 479 | 44.524 (0.13) | 44.720/44.721 | +0.44 | +0.27 | +0.12 | +0.05 | 0.50 | 0.43 | 0.39 | 36 | 45 | 50 |

(`edges` = share of directed adjacent pairs in common; `pos MAD` = mean |position difference|. Two long runs differ from
each other by 0.00–0.09 % in score. p14_s3 is the weak case: gap +0.16 %, L-L barely above S-L.)

- **Decomposition.** The gain is pairing S plus risk, cost ~0: p03 S +0.31..0.44 / risk +0.24..0.53; p15 S +0.18..0.27 /
  risk +0.12..0.31; p14 S +0.13..0.20 / risk +0.17..0.32, cost −0.02..−0.05. **By position** (`bypos.py`): S and risk gains are
  spread over all ten deciles (no decile above ~+0.17 %); per-decile cost swings of ±0.5..1.5 % cancel to ~0 (agents trade
  places between deciles). The gain is not localised.
- **Long runs agree with each other on edges far more than short runs do** (L-L 0.50–0.75 vs S-S 0.37–0.51; S-L in between,
  close to S-S). Positions agree only weakly: corr of displacement (L1−S̄, L2−S̄) 0.12–0.45 against 0.13–0.47 for the
  short-run control; long runs move 23–59 % of agents by >20 positions relative to a short run, as two short runs do.
  So the long-run "target" is an adjacency structure, not a set of positions. Better orders are more alike (big valley).
- **What predicts the long edges** (overlap of a top-(n−1) edge set with the two long orders, `static.py`, `pred.py`):

  | predictor | p03 | p14 | p15 |
  |---|---|---|---|
  | input only: top static V, AP solution | 0.09–0.10 | 0.21–0.23 | 0.23–0.26 |
  | input only: AP restricted to window-compatible pairs | 0.26 (s1) | – | 0.25 (s1) |
  | short final order | 0.43–0.47 | 0.55–0.57 | 0.40–0.43 |
  | short run's thermal edge frequency, el 0–0.05 | 0.42–0.44 | 0.46–0.49 | 0.29–0.35 |
  | same, el 0–0.2 | 0.50–0.54 | 0.57–0.58 | 0.39–0.46 |
  | same, el 0.05–0.35 | 0.51–0.55 | 0.59–0.62 | 0.45–0.50 |
  | 3 independent short runs, el 0.05–0.35, consensus | 0.59 (s1) | – | 0.55 (s1) |
  | (the other long run) | 0.56–0.67 | 0.70–0.75 | 0.50–0.54 |

  Single thermal snapshots at el 0.1–0.4 overlap only 0.20–0.44: the information is in the time average. The early thermal
  frequency beats the final order after el ≈ 0.1–0.2 of the run; three short runs' consensus is as long-like as a long run.
- **Wrong edges / displaced agents** (`wrong.py`, AUC, 3 instrumented short runs per instance): 37–48 % of a short final
  order's edges are in neither long order. The edge's early frequency (el .05–.35) flags them with AUC 0.78 (p03), 0.81 (p14),
  0.81 (p15), static edge value V 0.69–0.73, late frequency 0.64–0.76; window width, precedence degree, |Smith rank − pos|
  0.46–0.58. Agents displaced >20 positions (23 % p03, 31 % p14, 59 % p15) are flagged by their positional sd at el .3 with
  AUC 0.76–0.78 (window width 0.79 on p03, trivially). For the CURRENT edges at el 0.1–0.4 the cumulative frequency flags
  the right ones with AUC 0.85–0.92 (static V 0.74–0.80) — but edge age alone gives 0.81–0.87; the history before the edge's
  current lifetime gives only 0.55–0.80. In-run, the predictive signal available in time is mostly persistence.
- **Path relinking** (`relink.py`, greedy best feasible block insertion toward the target, intermediate infeasibility allowed
  only when no feasible move exists): never monotone. Barrier (minimum along the path, % of log-score):
  S→L −4.8 (p15_s1), −4.6 (p15_s2), −5.2 (p14_s1), −11.5 (p03_s1), −10.6 (p03_s2); L→L −4.9, −4.8, −2.7, −8.6, −8.5.
  144–254 block moves (median length 2, median distance 17–42); the gain appears only in the last ~10 % of moves; on p03
  ~150 of 250 steps had no feasible candidate. Short and long orders are separated by a large-scale rearrangement, as two
  long orders are.

## 2. Step 2 — prediction used to bias the annealer

Hook (`mkguide.py` → `r3guide`): a guide edge set G (weights w ∈ [0,1]). **Bonus** = add GK·base·w to V (energy) for el in
[GE0,GE1). **Focus** = the segment-start tournament of the main segment move uses key eV[left]+eV[right] +
GF·base·(w(left)+w(right)) instead of eV[left]+eV[right], so edges with high w are cut less; energy unchanged. In-run
versions (`mkfocus.py` → `r3focus`): edge counts of the thermal state at el in [FC0,FC1), 200 samples per schedule; focus
weight = frequency (FK), optionally decoded once into a one-successor/one-predecessor binary target (FB=1).
Both builds are byte-identical to r3 at fixed MAXIT when off.

### 2a. Oracle (guide = long order L101's edges), stand-ins, 4 seeds, gain vs 16-run (s1) / 6-run (others) base mean

| arm | p03_s1 | p03_s2 | p14_s1 | p14_s2 | p15_s1 | p15_s2 |
|---|---|---|---|---|---|---|
| 600 s gap (L101, L102) | +0.71/+0.72 | +0.81/+0.86 | +0.30/+0.33 | +0.39/+0.48 | +0.41/+0.42 | +0.54/+0.51 |
| bonus GK 0.3 or 1 (copies L101) | +0.71 | – | – | – | +0.41 | – |
| **focus GF 2 from el 0** | **+0.33 ± 0.07** | **+0.43 ± 0.07** | **+0.25 ± 0.02** | **+0.31 ± 0.06** | **+0.30 ± 0.04** | **+0.32 ± 0.02** |
| focus GF 5 from el 0 | +0.30 ± 0.09 | | | | +0.18 ± 0.10 | |
| focus from el 0.1 | +0.13 ± 0.07 | | | | +0.23 ± 0.07 | |
| focus from el 0.2 | +0.24 ± 0.02 | | | | +0.23 ± 0.05 | |
| focus from el 0.35 | −0.01 ± 0.08 | +0.22 ± 0.11 | +0.09 ± 0.06 | +0.08 ± 0.10 | −0.01 ± 0.08 | +0.18 ± 0.07 |

Focus from the start converts a perfect target into 50–80 % of the 600 s gain at 4.75 s, and the result is long-like
against the OTHER long run too (edge overlap with L102 0.51–0.72 vs 0.42–0.55 for normal short runs). Applied from el 0.35
it keeps 0–40 % of that. The coarse structure is decided at el < 0.3.

### 2b. Non-oracle targets (p03_s1 / p15_s1, gain vs 16-run base)

| target (focus GF 2 from el 0 unless noted) | cost of the target | p03_s1 | p15_s1 |
|---|---|---|---|
| another short order S2 (bonus GK 1 instead) | one extra 4.75 s run | −0.08 ± 0.01 | +0.08 ± 0.01 |
| another short order S2 | one extra 4.75 s run | +0.12 ± 0.06 | +0.13 ± 0.05 |
| one run's early frequencies (weights) | one extra run | +0.14 ± 0.05 | −0.02 ± 0.07 |
| same, decoded top-(n−1) binary | one extra run | +0.02 ± 0.12 | +0.17 ± 0.06 |
| 3 runs' early-frequency consensus (weights) | three extra runs | +0.24 ± 0.13 | +0.04 ± 0.04 |
| same weights, focus only from el 0.35 (GF 2 / 5) | one extra run | +0.05 / +0.00 | −0.04 / −0.02 |
| static AP on V | free | −0.06 ± 0.05 | +0.07 ± 0.07 |
| static AP, window-compatible pairs | free | −0.05 ± 0.08 | +0.11 ± 0.05 |
| pre-pass 0.5 s (its order) + main 4.25 s | in budget | +0.00 ± 0.06 | −0.22 ± 0.06 |
| pre-pass 1.2 s + main 3.55 s | in budget | −0.23 ± 0.07 | +0.00 ± 0.06 |
| in-run counts el 0–0.1 (weights), focus from 0.1 | in budget | −0.14 ± 0.05 | +0.12 ± 0.07 |
| in-run binary target decoded at el 0.05 / 0.10 / 0.15 | in budget | −0.16 / −0.01 / +0.07 (±0.05) | −0.08 / −0.06 / −0.07 (±0.03–0.04) |
| in-run running counts from el 0, FK 0.5 / 1 / 2 (to .35) | in budget | +0.03 / +0.11 / +0.02 | +0.04 / +0.08 / +0.01 |

### 2c. Fresh instances, equal CPU (paired, all arms of a job simultaneously, one per core, rotated; `ab.py`)

| run | arm | p03 | p14 | p15 | all |
|---|---|---|---|---|---|
| fr1 (24 inst × 2 seeds, 2 cores) | in-run running counts FK 1 | −0.029 ± 0.073 | +0.006 ± 0.034 | +0.016 ± 0.048 | −0.002 ± 0.031 (n=48) |
| fr2 (24 × 2, 4 cores) vs mean of 2 base copies | static window-compatible AP, GF 2 | −0.070 ± 0.052 | −0.060 ± 0.028 | +0.086 ± 0.058 | −0.015 ± 0.029 (n=48) |
| fr2, same | in-run binary target decoded at el 0.15, FK 2 | +0.015 ± 0.026 | +0.019 ± 0.031 | +0.061 ± 0.037 | +0.032 ± 0.018 (n=48) |
| fr2 floor | base copy 2 − base copy 1 | +0.086 ± 0.082 | −0.020 ± 0.031 | +0.064 ± 0.056 | +0.043 ± 0.035 (n=48) |

### 2d. The one resolved positive: early-frequency bonus (existing gap60) on the windowed+pins family

r3 already has an in-run "prediction" mechanism on the loose families: gap60 counts the thermal state's edges at el
.05–.35 and adds 0.2·base·frequency to V (energy) for edges seen in ≥ 5 % of samples during el .35–.87. It is gated to
`looseF`. Step 1 shows the same early frequencies predict the long-run edges on p03 as well as on p15 (AUC 0.78 vs 0.81;
top-(n−1) overlap 0.51–0.55 vs a final-order overlap of 0.43–0.47), so I opened the gate for the windowed+pins class:
`if(looseF&&gp60&&gpSym)` → `if((looseF||c3F)&&gp60&&gpSym)` (+7 bytes readable, +8 minified).

Fresh p03 (`fresh/p03_s11..s18`), TL 4.75 CPU, 4 arms per job (base, cand, base copy, cand or variant), one per core, rotated:

| batch | seeds | cand vs mean of 2 base copies | other arm | floor base2 − base |
|---|---|---|---|---|
| g60 | 1–4 | +0.109 ± 0.048 (n=32) | bonus 0.4·base: +0.016 ± 0.036 | +0.046 ± 0.034 |
| g60c | 5–8 | +0.054 ± 0.038 (n=32) | bonus 0.1·base: +0.012 ± 0.038 | +0.005 ± 0.043 |
| g60d | 9–12 | cand +0.138 ± 0.046, duplicate +0.112 ± 0.050 (vs base; n=27–32) | | −0.005 ± 0.048 |
| **pooled** | 1–12 | **+0.095 ± 0.023 (n=91 jobs, 4.1 se)** | | +0.022 ± 0.024 |
| p03 stand-ins s1–s4 | 21–24 | +0.058 ± 0.065 / duplicate +0.104 ± 0.076; both copies vs both bases +0.081 ± 0.056 (n=16) | | −0.037 ± 0.065 |
| TL 4.0, fresh | 31–34 | +0.033 ± 0.038 / duplicate +0.085 ± 0.041; both copies vs both bases +0.059 ± 0.036 (n=32) | | |

Only the default strength 0.2·base helps (0.1 and 0.4 are null). Byte-identical to r3 at fixed MAXIT (MAXIT=300000 SEED=37)
on all 64 non-p03 reference stand-ins; changes exactly the four p03 ones; `c3F` fires on all 12 p03 instances checked and on
no loose one. Gate cost: none (c3F needs n ≥ 350, so small instances are untouched). Samples s1+s2 = 14.2551175793. `fleet/ref/ref.sh sol_lg1.cpp small` (20 small + 16 tight + 24 pinned instances, 4 arms): 0 invalid in every arm, max user CPU 4.75 s, max RSS 15.7 MB, total vs the ref baseline −0.006 ± 0.014 (`runs/ref_small.log`).
Files: `sol_lg1_readable.cpp` (68,932 B), `sol_lg1.cpp` (41,942 B, md5 04793ff6635d99c4db17de340847a73a, made with
`tools/minify.py`, its g++ verification passed; MinGW is not installed in this container, so the cross-compile check was
not run — the change is one boolean condition). This is below the +0.15 % three-family win line: one family (judge tests
3 and 16 if their c3F gate fires on the judge as on the stand-ins), about +0.1 % there, i.e. ≈ +0.07 points on the
preliminary set. Untested: other midF families (4, 17, 5, 18, 8, 21, 9, 22) — the gate is c3F only.

## 3. Why the gap cannot be reached by prediction at 4.75 s

1. The predictable part of the long orders is their edge structure, and the only good predictor of it is the run's own
   thermal history (input-only predictors overlap the long edges 0.09–0.26). That history becomes informative during the
   same early phase (el < 0.3) in which the coarse structure is decided.
2. Even a perfect target applied from el 0.35 is worth 0–40 % of the same target applied from el 0 (§2a). So the run's own
   late statistics cannot be used in time.
3. A target taken from the run's own early history reinforces that run's own early structure: decoded at el 0.05 it costs
   0.08–0.16 %, at 0.10–0.15 it is ~0. At the time cuts matter, the in-run signal for current edges is mostly persistence
   (age, AUC 0.81–0.87), which the glue bonus already uses; proposal-side persistence adds nothing (fresh −0.002 ± 0.031).
4. Targets that do carry independent information cost compute at the same rate as the time curve: an independent 4.75 s
   order as target buys +0.12–0.13 (two runs' compute; doubling the time is worth about +0.22), and pre-passes inside the
   budget lose (−0.23..0.00).
5. So the focus mechanism is real and efficient (it converts target knowledge into 50–80 % of the gap) but nothing cheap
   produces a target good enough. If anyone finds a cheap source of near-long-quality adjacency (e.g. an analytic edge
   marginal), `r3guide`'s focus is the converter: protect target edges from cutting, from el 0, GF ≈ 2.

## 4. Files
- `an.py` (loader/scorer/stats parser), `cmp.py`, `table.py`, `bypos.py`, `pred.py`, `static.py`, `wrong.py`, `relink.py`,
  `tlscan.py`, `gsum.py` (screen summaries), `ab.py` (paired multi-arm harness).
- Builds: `r3cpu.cpp` = r3 readable with `wallSlack=100`; `r3long.cpp` with `1e9`; `mkinst.py` (thermal statistics, env STATS),
  `mkguide.py` (GUIDE/GK/GF/GE0/GE1/GF1), `mkfocus.py` (FK/FC0/FC1/FS/FE/FB/FT/FS2). Generated .cpp files are git-ignored.
- Runs: `runs/short`, `runs/long` (orders + CPU times), `runs/guide` (screens), `runs/pre`, `runs/ab/<tag>/results.tsv`.
  Instrumented `.st` files (25 MB) are not committed.
