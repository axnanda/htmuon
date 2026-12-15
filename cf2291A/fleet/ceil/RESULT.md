# ceil — can a fast textbook SA explain the leaders? (H1 instances vs H2 search efficiency)

**Verdict: H2 is dead for a textbook SA.** A properly tuned plain SA over the permutation at **3.1–3.3e7 proposals/s**
(N=500, O(1) deltas) is clearly worse than sol_merge at every time limit: **−2.23 ± 0.26 %** at 4.6 s (30 files),
and it needs **60 s to match sol_merge at 0.5 s** (−1.53 vs −1.68 %, 16 files; on 0 of 16 files does the 60 s
textbook run reach sol_merge at 4.6 s). The heat-bath machinery is ≈ 100× more time-efficient than the best
textbook SA, not the other way round. Meanwhile sol_merge itself gains only **+0.49 ± 0.12 %** from 4.6 s to 60 s
(loose +0.69, mid +0.30), so even a search 30–100× more efficient than ours is worth well under 1 % on proxy-like
instances. If the leaders' margin is larger than that, it is not search efficiency on instances like our stand-ins:
H1 (the judge instances differ from them / are easier for the leaders' methods).

All numbers: proxy v2 (judge-fitted specs from claude/fleet-mid `fleet/merge/pv2`), loose = p01 p02 p06 p10 p11 p14
p15 p19 p23, mid = p03 p04 p08 p16 p17 p21, seeds s1+s2 (30 files). Runs are paired: A and B jobs for the same
file/TL are adjacent in a 4-slot queue, one process per core (never more processes than cores). Scores are judge
points from `scorer`; comparisons are mean log-ratios in %, ± standard error over files. Zero invalid outputs in
all runs.

## 1. The textbook solver (`cf2291A/sol_ceil.cpp`, 15.5 KB, standalone)

* State: position-indexed `p[]`, `pos[]`, prefix sums `PO` (output tokens) and `PP` (input prices) over positions,
  flat `float` matrices S, R and V = S/(Q+G) − 0.002·R (ln linearised at the current G, V rebuilt when G drifts 1 %).
* Moves, all with O(1) ΔF from prefix sums + 6–8 V loads: pair swap (adjacent as the d=1 case, near |d|≤12, uniform
  far), single insertion, or-opt (segment of 2–3 to any gap). Metropolis with `T·log(u)` from a 4096-entry table,
  xorshift64. Feasibility (windows of every moved/shifted agent, transitive-reduced precedence, budget) is checked
  only after the Metropolis test passes. Apply is O(distance) (shift + prefix-sum rebuild of the touched range).
* Geometric cooling T0 = 3·base → T1 = 0.05·base (base = per-instance sampled edge-value spread, as sol_g4), best
  tracking, greedy cost descent if the start is over budget. Input reader, precedence reduction, window tightening
  and EDF start equivalent to sol_g4's.
* The one non-naive ingredient, and the biggest win in tuning: **candidate lists** (TSP-style): for each agent the
  K=16 best predecessors and successors by V; 80 % of insertions and 50 % of swaps / or-opts put the agent (segment)
  directly after a good predecessor or before a good successor. Without them the SA loses another ≈ 4 % (−2.5 % from
  the insertion lists alone).
* Speed (single process, 4.6 s, N=500): **3.14e7 proposals/s on p10_s1, 3.34e7 on p03_s1** after the speed pass
  (move type drawn once per block of 32 proposals so the type branch predicts, one xorshift draw per proposal,
  branchless direction / range selection, L1-resident log table and 16-bit candidate lists). Before that pass the
  same moves ran at 2.0–2.4e7/s. Uniform-random moves only: 2.9–3.1e7/s at the tuned temperatures (4.7–5.2e7/s at
  a too-cold schedule where almost nothing is accepted) — and they are worse per second than the candidate moves.

### Tuning (4.6 s; one seed per file; ± ≈ 0.3–0.5 % per comparison)

| knob (others at default) | result |
|---|---|
| T1 (×base): 0.03 / 0.1 / 0.3 / 1 (uniform moves, p10_s1+p03_s1) | best 0.03–0.1; 0.3 → −6 %, 1 → −30 % |
| T0 (×base): 3 / 10 / 30 / 100 | flat within noise; 3 kept |
| T1 0.02 / 0.035 / 0.05 / 0.08 (final solver, 8 files) | −0.01 / −0.17 / 0 / +0.04 (flat) |
| candidate insertions 0 → 30 / 60 % (K=8), 60 % K=4 / 16 | +1.6 / +2.0, +1.2 / **+2.5 %** |
| insertions 80 % + swaps 50 % + or-opt 50 % candidate (K=16) | further **+1.3 %**; K=32 −0.5 %; 95 % −0.4 % |
| far-move share 10 / 30 / 100 % | −1.8 / 0 / −0.4 % |
| near range 4 / 12 / 40 | −1.5 / 0 / +0.7 % (noise) |
| swap/insert/or-opt mix 35/45/20 vs 20/60/20, 50/40/10, 20/75/5 | +0.1 / −0.5 / −0.7 % (flat) |

From the first version (uniform moves, T 0.3→0.01·base) to the final one: p10_s1 31.8 → 34.3 points.

## 2. Convergence curve vs sol_merge (the key output)

Final solver (3.1–3.3e7/s) vs sol_merge (claude/fleet-mid c6215e3), paired, mean log-ratio vs **sol_merge at 4.6 s**:

| TL | textbook, 30 files | sol_merge, 30 files | textbook, 16-file subset | sol_merge, 16-file subset |
|---|---|---|---|---|
| 0.5 s | −3.81 ± 0.51 | −1.39 ± 0.18 | −4.68 ± 0.87 | −1.68 ± 0.31 |
| 1 s | −3.25 ± 0.39 | −0.69 ± 0.10 | −3.84 ± 0.67 | −0.83 ± 0.18 |
| 2 s | −2.70 ± 0.34 | −0.36 ± 0.09 | −3.26 ± 0.58 | −0.50 ± 0.17 |
| 4.6 s | **−2.23 ± 0.26** | 0 | −2.56 ± 0.46 | 0 |
| 20 s | | | −1.90 ± 0.31 | +0.35 ± 0.10 |
| 60 s | | | **−1.53 ± 0.31** | **+0.49 ± 0.12** |

16-file subset (20/60 s runs): p01 p06 p10 p14 p23 _s1, p06 p10 p23 _s2 (loose); p03 p04 p08 p16 p21 _s1, p03 p04
p21 _s2 (mid). Split on that subset: textbook 4.6 / 20 / 60 s = loose −3.76 / −2.85 / −2.40, mid −1.35 / −0.96 /
−0.67; sol_merge 20 / 60 s = loose +0.51 / +0.69, mid +0.19 / +0.30. Textbook at 60 s ≥ sol_merge at 0.5 s on
11 of 16 files; ≥ sol_merge at 4.6 s on 0 of 16.

`ceil` at 20/60 s uses T1 = 0.02·base (slightly better than 0.05 at 60 s in a 10-file check: +0.2 %, n.s.).

Reading it as a time-efficiency ratio: the textbook SA at 60 s ≈ sol_merge at 0.5 s, i.e. on these instances the
heat-bath machinery is **≈ 100× (120×) more time-efficient** than the tuned textbook SA. The textbook SA is
worst on the loose family (where the position space is largest), closest on mid.

An earlier run of the same comparison with the pre-speed-pass solver (2.0–2.4e7/s) gave −2.59 ± 0.31 % at 4.6 s
(30 files) and −1.73 ± 0.46 % at 60 s (10 files); the 1.5× speed-up is worth ≈ +0.35 %, consistent with the slope
of the textbook curve (≈ +0.5 % per doubling of time), and nowhere near the gap.

## 3. Accepted long moves (displacement > 30 positions)

Counted at every accepted move in both solvers (sol_merge copy instrumented at all nine acceptance sites: skip
insertion, HB segment insertion (two paths), HB swap, block exchange, block swap, 3-cycle, Metropolis swap,
reversal). Mean over the 30 files, per second of the run, 4.6 s runs:

| | fluid phase el < 0.6 | el ≥ 0.6 | all accepted, el < 0.6 |
|---|---|---|---|
| textbook SA | **191,500 /s** | 5,800 /s | 907,000 /s |
| sol_merge | 15,300 /s | 6,800 /s | 105,000 /s |

Per decile of the schedule (long moves accepted per second):

| decile | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---|---|---|---|---|---|---|---|---|---|
| textbook | 286,600 | 261,300 | 223,700 | 182,500 | 131,400 | 63,700 | 16,800 | 4,200 | 1,500 | 880 |
| sol_merge | 22,100 | 17,400 | 15,800 | 13,900 | 12,200 | 10,300 | 8,700 | 7,500 | 6,600 | 4,200 |

So the cheap moves do give **12.5× more accepted long moves per second in the fluid phase** (the threshold for the
hybrid was 10×), but they are hot-phase noise: in the cold half (deciles 7–9), where a long move is accepted only
if it is actually good, the heat-bath accepts **2–5× more** long moves than the textbook SA, because its scan finds
the rare good far position that uniform/candidate proposals almost never hit at low T.

## 4. Hybrid: cheap-move fluid phase → heat-bath refinement (tested because the rate passed 10×)

`hyb.sh`: sol_ceil runs HF seconds with its schedule truncated at el = 0.6 (`ELSTOP`) and dumps its current state;
sol_merge (copy with `INIT` warm start and `EL0` schedule entry) refines from it for the remaining 4.6 − HF s,
entering its own schedule at EL0. Paired against sol_merge 4.6 s (30 files):

| config (total 4.6 s) | all 30 | loose 18 | mid 12 |
|---|---|---|---|
| textbook 0.5 s → HB from el 0.5 for 4.1 s | −0.41 ± 0.05 | −0.47 ± 0.07 | −0.31 ± 0.08 |
| textbook 1.0 s → HB from el 0.5 for 3.6 s | −0.48 ± 0.07 (rerun −0.51 ± 0.06) | −0.58 ± 0.09 | −0.33 ± 0.10 |
| textbook 2.3 s → HB from el 0.6 for 2.3 s | −0.93 ± 0.09 | −1.10 ± 0.13 | −0.67 ± 0.11 |
| textbook 3.6 s → HB from el 0.4 for 1.0 s | −1.15 ± 0.13 | −1.37 ± 0.16 | −0.81 ± 0.19 |
| textbook 3.6 s → HB from el 0.6 for 1.0 s | −1.54 ± 0.14 | −1.86 ± 0.16 | −1.06 ± 0.18 |
| control: HB from el 0.5 for 3.6 s from sol_merge's constructive start (1 s unused) | −0.69 ± 0.13 | −0.90 ± 0.19 | −0.37 ± 0.09 |
| control: sol_merge 3.6 s from scratch (1 s unused) | −0.11 ± 0.04 | −0.15 ± 0.06 | −0.04 ± 0.03 |

Every split is negative and the loss grows monotonically with the share of time given to the cheap fluid phase.
The control rows separate the two effects. The 1 s textbook state is a slightly better entry point than the
constructive start (hybrid vs first control **+0.18 ± 0.09 %**), but it is far worse than what the heat-bath builds
in its own hot half: throwing the second away and running sol_merge from scratch for 3.6 s beats the hybrid by
**+0.40 ± 0.05 %**, even though the hybrid gives the heat-bath twice as much cold-phase time (3.6 s vs 1.8 s).
Spending time on the cheap fluid phase is worse than not spending it at all. The hybrid is dead.

## 5. What this says about H1 vs H2

* A contestant writing the plain textbook solver as efficiently as it can be written (≥ 3e7 moves/s) lands
  **−2.2 % below sol_merge at 4.6 s** and needs 60 s to reach sol_merge at 0.5 s. Textbook SA is not what
  the leaders have over us; if anything we are far ahead of it.
* The remaining search headroom on proxy-like instances is small: sol_merge 4.6 → 20 → 60 s is +0.35 → +0.49 %
  (loose +0.69, mid +0.30 at 60 s). Extrapolating the 20 → 60 s slope, a 30–100× more efficient search would be
  worth ≈ 0.5–0.8 % here, not more.
* The rate of accepted long moves is the wrong efficiency metric: the textbook wins it 12× in the hot phase and still
  loses, because what matters is finding good far positions at low temperature, where the heat-bath scan wins 2–5×.
* Therefore: unless there is a search idea that is not "SA with cheaper moves" (none found in pt / pin / asg / here),
  a leader margin of more than ~1 % has to come from the instances (H1).

## Files

* `cf2291A/sol_ceil.cpp` — the textbook solver (env knobs for the experiments: T0M T1M PSW PIN DSH PFAR PCAND PCANDS
  PCANDO KC, VERB=1 prints rates and per-decile long-move counts, ELSTOP / FLUIDOUT for the hybrid).
* `fleet/ceil/sol_merge_lc.cpp` — sol_merge copy with long-move counters (LCV=1) and INIT / EL0 warm start.
* `fleet/ceil/hyb.sh`, `ctl.sh` — hybrid and its control. `run.py` — pinned 4-slot job runner. `conv.py` — summary.
* `fleet/ceil/pv2/` — proxy v2 generator copy (from claude/fleet-mid); instances regenerated into `pv2inst/` (ignored).
