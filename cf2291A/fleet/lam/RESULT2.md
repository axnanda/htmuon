# fleet/lam, round 2: panel briefs 1 and 4 (event rate at fixed temperature; vacancy floor)

**Both briefs are killed.** The extra test I added answers the question brief 1 was after.

* **Brief 1.** N1 (sol_n1's stale-probability tournament) does **not** produce more accepted events at the same
  temperature on the merged base (0.96–0.97×), and it is **harmful** at that same T: −0.47 ± 0.05 % at TL 4.6 and
  −0.30 ± 0.05 % at TL 8.8. Under the controller it runs hotter, not colder.
* **Events vs time.** At TL 8.8, replaying the TL 4.6 temperature path recovers the entire time-curve gain.
  * TL 8.8 vs TL 4.6, both with the controller: +0.229 ± 0.037 %.
  * TL 8.8 with the TL 4.6 T(el) replayed vs TL 4.6: +0.217 ± 0.047 %.
  * The two TL 8.8 arms against each other: +0.012 ± 0.042 %.

  So unbiased events at the same temperature are worth exactly what time is worth. A speed-up that simulates the same
  chain faster (brief 2's exact thinning) should deliver +0.36 % × ln(speed-up), and the controller needs no retuning for
  it. Biased selection (N1) fails because its scans are not equivalent to the chain's steps, not because the controller
  hides its gain.
* **Brief 4.** The vacancy floor under the replayed baseline T is neutral on fresh seeds: −0.017 … +0.006 % for K0 = 3,
  4, 5. The screen's best cell (+0.071 ± 0.038 %) was selection noise. The floor raises coarse-layout mobility
  1.6–4.3× (position-decile changes per run), but the score never follows; strong floors lose up to −0.7 %. So
  coarse-layout mobility is not the bottleneck, which also lowers brief 3.

**Base and set.** The base is `sol_merge_full.cpp` from claude/fleet-mid 90913ac. The test set is 16 loose proxy-v2
files: tests 01 02 06 10 14 15 19 23 (all loose tests with N ≥ 300 except test 13), instance seeds 1 and 2. Run seeds
1–3 give 48 pairs per arm; the brief 4 confirmation used fresh seeds 4–6.

**Method.** All arms of a (file, seed) run at the same time on the 4 cores (`ev/bench2.sh`). Percentages are paired
100·ln(points / points_ref), ± the standard error over pairs. Every result is given at TL 4.6 and TL 8.8 (judge
4.6 s ≈ local 8.8 s).

## Tooling (`ev/mkev.py` → `ev/sol_ev.cpp`)

Defaults are byte-identical to `sol_merge_full` at fixed MAXIT (checked on p02, p10, p24, p03, p13).

**`TDUMP=dir`.** At the end of the run, writes `dir/<n>_<L0>_<B>_<SEED>.T`. Each of the 64 el-bins holds:
* the geometric mean of the controller temperature Tad/base (before the quench factor);
* the number of controller samples;
* accepted events and scans;
* floored path edges and position-decile changes.

A last line holds the totals and S/edge and R/edge (at the floor end and at the end). TDUMP does not change behaviour.

**`TREPLAY=dir`.** For N ≥ 200 the acceptance controller is bypassed. T is the log-linear interpolation of the table
at the bin centres. The final quench (reset to best, ×0.2) is unchanged.

**`N1=1`.** A faithful port of sol_n1:
* after every normal iteration come 7 priority heat-bath insertion scans of length 1–3;
* the segment start is a weighted tournament of 8 random starts, weighted by the stale per-(length, agent) move
  probability (+0.01);
* the move probability is updated by every fast insertion scan and reset to 1 around every accepted fast insertion;
* as in sol_n1, priority scans are **not** counted by the controller; `N1CNT=1` counts them.

**`VF=1 VK0 VKR VSTART VEND`** is the brief 4 floor:
* Inside `rebuildV`, while VSTART ≤ el < VEND, V/VT entries below `v_ref − κT` are raised to that value. v_ref is the
  median V of the current path, and T is the temperature at the rebuild.
* κ ramps from VK0 to 3·VK0 at VEND.
* The floor applies to base values, before the persistence bonus, and not to the dummy row/column. The exact moves use W
  and stay unfloored.
* A rebuild is forced whenever the floor switches on or off, and the matrices are rebuilt at least every 0.05 of the
  schedule.

**Bug found and handled.** The first replay reader assumed 4-column tables. Dumps from the second build have 8 columns,
so on the first fresh-seed brief 4 batch TREPLAY silently fell back to the controller. That batch is discarded, and the
reader now parses only the first 3 fields. All other batches replayed 4-column tables and were checked to follow them.

## Brief 1: deconfounded event-rate test

TL 4.6 / TL 8.8, 48 pairs each:

| | TL 4.6 | TL 8.8 |
|---|---|---|
| (a) baseline with TREPLAY of its own dump vs plain | +0.088 ± 0.051 | +0.023 ± 0.029 |
| (a') replay-only arms in the brief 4 batches | −0.066 ± 0.041, −0.045 ± 0.040 (fresh seeds) | −0.014 ± 0.049 |
| (b) N1 + controller vs plain: T/T_base at el 0.2 / 0.5 / 0.8 | 1.044 / 1.080 / 1.069 | 1.042 / 1.071 / 1.083 |
| (b) N1 + controller: score | −0.133 ± 0.043 (12/48 wins), events 1.60× | −0.109 ± 0.047, events 1.54× |
| (c) N1 + TREPLAY(baseline) vs plain | **−0.474 ± 0.053** (3/48), events **0.96×** | **−0.298 ± 0.050** (7/48), events **0.97×** |
| (d) N1, N1CNT=1, A0 and A1 × 0.959 (event ratio from c) | −0.459 ± 0.050, events 1.06× | −0.267 ± 0.047 |
| N1, N1CNT=1, default targets | −0.340 ± 0.057; T 0.95 / 1.12 / 1.13; events 1.09× | −0.273 ± 0.049; T 0.95 / 1.08 / 1.05 |
| N1, sol_n1 controller, A0 and A1 × 0.508 (T-matched) | −0.467 ± 0.060; events 1.21× | −0.298 ± 0.048 |

**Replay.** Replay alone is neutral: the five estimates are spread around 0 within about ±0.09.

**Why N1 adds no events.** At the same T, the priority scans have 0.875× the per-scan acceptance of the merge's own
selection. The merge already picks segments by a tournament on edge values (tourK 3) plus pickCut, which targets bad
edges better than stale move probabilities do. The priority scans also take the easy moves away from the normal
iterations, whose acceptance falls to 0.51×.

**Why the controller heats.** It counts only normal iterations, which is why N1 runs hotter under it. The panel expected
1.3–2× colder; with all scans counted (`N1CNT=1`) it is 5 % colder at el 0.2 and 5–13 % hotter later. So on this base
the controller confound is small, and the earlier proposal A/Bs were not hidden wins.

**Kill criterion** — "(c) and (d) both below +0.08 % at 2.5 se while events are ≥ 2×" — is met.

### The question brief 1 was after: are events at the same T worth as much as time?

TL 4.6 and 8.8 runs on the same files and seeds, all concurrent, 48 pairs (`ev/run_q3.sh`):

| | result |
|---|---|
| TL 8.8, controller, vs TL 4.6, controller | **+0.229 ± 0.037** (42/48 wins) |
| TL 8.8 replaying the TL 4.6 T(el) table vs TL 4.6 | **+0.217 ± 0.047** |
| TL 8.8 controller vs TL 8.8 replaying the 4.6 table | +0.012 ± 0.042 |
| T(8.8 controller) / T(4.6 controller) at el 0.2 / 0.5 / 0.8 | 1.000 / 0.987 / 0.956 |
| accepted events per run: TL 4.6 / TL 8.8 with the 4.6 path / TL 8.8 | 247 k / 431 k / 471 k |

95 % of the time-curve gain is "more unbiased events at the same temperature path". The controller barely moves its
path when it gets 1.9× the time. In numbers, +0.229 % for ln 1.91 = 0.65 gives about **+0.35 % per e-fold of speed**,
for a speed-up that leaves the chain unchanged. That is the measured basis for brief 2's prediction
(+0.3 % × ln speed-up).

### Does the equilibrium data (round 1) predict this?

**Partly.** In equilibrium, τ ∝ ρ^−1.8 (β > 1), so accepted events are not the currency of relaxation: the events
needed per relaxation time grow as ρ^−0.8 when the system cools. The turnover measurement also showed the structural
relaxation time growing in proportion to elapsed time under the controller. Extra events from re-scanning
already-mobile agents are the cheap, non-structural kind, so I would have predicted about 0 from N1, not
+0.3 % × ln r.

Equilibrium physics also implies that unbiased extra steps of the same chain at the same T(el) are worth what time is
worth, and the events-vs-time test confirms that directly.

**What it did not predict:**
* that N1 makes no extra events at all on the merged base (a fact about the merge's selection);
* that N1 actively hurts at the same T, by −0.3 … −0.5 %. The likely cause is starved coverage, or a biased stationary
  distribution under state-dependent selection.

## Brief 4: vacancy floor (under TREPLAY of the baseline T)

Each cell is compared with the plain baseline and with the replay-only arm at the same T path. "Floored" is the mean
number of floored path edges while the floor is on (out of 318–499). "Mobility" is position-decile changes per run
relative to replay.

| cell | vs plain | vs replay | floored | mobility |
|---|---|---|---|---|
| screen, TL 4.6, seeds 1–3: K0 2, end 0.6 | −0.342 ± 0.063 | −0.276 ± 0.075 | 67 | ×3.46 |
| K0 4, end 0.6 | +0.071 ± 0.038 | +0.137 ± 0.053 | 6.0 | ×1.60 |
| K0 6, end 0.6 | −0.002 ± 0.044 | +0.064 ± 0.054 | 0.7 | ×1.13 |
| K0 2, end 0.8 | −0.733 ± 0.094 | −0.667 ± 0.095 | 67 | ×4.26 |
| K0 4, end 0.8 | +0.029 ± 0.043 | +0.095 ± 0.047 | 5.8 | ×1.80 |
| K0 6, end 0.8 | −0.032 ± 0.047 | +0.034 ± 0.063 | 0.7 | ×1.14 |
| TL 8.8, seeds 1–3: K0 4, end 0.6 | +0.050 ± 0.031 | +0.064 ± 0.046 | 5.9 | |
| K0 4, end 0.8 | +0.049 ± 0.034 | +0.063 ± 0.050 | 5.7 | |
| **fresh seeds 4–6, TL 4.6: K0 3, end 0.6** | −0.015 ± 0.038 | +0.030 ± 0.057 | 18.1 | ×2.24 |
| **K0 4, end 0.6** | −0.010 ± 0.046 | +0.035 ± 0.044 | 6.0 | ×1.58 |
| **K0 5, end 0.6** | −0.017 ± 0.040 | +0.028 ± 0.043 | 2.2 | ×1.27 |
| **K0 4, end 0.8** | +0.006 ± 0.045 | +0.051 ± 0.041 | 5.8 | ×1.80 |

**S/edge and R/edge** at the floor end are 86.4 and 0.132 for K0 4, against 87.0 and 0.128 at the end. The floor costs
about 0.6 S/edge while it is on, and the end state is within noise of the baseline.

**Decile changes per accepted move** fall from 1.75 to 1.6 (K0 4) and to 0.6–1.4 (K0 2–3). The extra accepted moves are
short defect moves.

**Kill criterion** — "best cell < +0.1 % at 2.5 se" — is met on fresh seeds. The brief also asked: "if mobility rose
severalfold and the score did not, record that coarse layout mobility is not the bottleneck". It rose 2.2–4.3× at
K0 2–3 with no gain, so that is recorded here, and it lowers brief 3's prior.

**Productizing note**, in case anyone revisits this: with the acceptance controller on, the floor inflates acceptance
about 8× and the controller cools to about 0.01–0.04×base. That cost −0.6 % in the smoke test, and −0.4 … −1.3 % in the
discarded batch where replay had failed. A product version would need a controller that ignores floor-created events.

## Files

**`ev/`:**
* `mkev.py` (builds `sol_ev.cpp` from `sol_merge_full.cpp`);
* `bench2.sh` (concurrent arms; `@OUT@` in env values; instances from proxy2);
* `ana_b1.py`, `ana_b4.py`;
* `run_b1.sh`, `run_q2.sh` … `run_q5.sh` (the exact batches);
* `files16.txt`;
* `pv2/` (proxy-v2 generator copied from fleet/merge).

**`data/ev/`:**
* `results_ev.csv` (1,920 runs);
* `analysis.txt` (all analysis outputs);
* `T_base_*` (baseline T tables at TL 4.6 and TL 8.8, seeds 1–6; usable with TREPLAY by anyone).

**Commands:**

```
cd cf2291A && OUT=$PWD/proxy2/inst SEEDS="1 2" TESTS="01 02 06 10 14 15 19 23" fleet/lam/ev/pv2/mk.sh
python3 fleet/lam/ev/mkev.py && g++ -O2 -std=c++20 -o fleet/lam/ev/bin_ev3 fleet/lam/ev/sol_ev.cpp
fleet/lam/ev/run_b1.sh ; fleet/lam/ev/run_q2.sh ; fleet/lam/ev/run_q3.sh   # binaries named inside
```
