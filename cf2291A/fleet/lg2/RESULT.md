# fleet/lg2: the long-run gap seen as DYNAMICS (families 06 symmetric, 10 and 23 sparse)

**Bottom line: clean negative for the dynamics route.**

- **No short sequence of moves bridges a short order and a long one.** They differ by one or two giant alternating
  cycles, and every relinking path dips 3–14 % (200–700 T) below the start.
- **During a run, the long run's advantage builds up while T falls through the freezing range** (second half of the
  schedule). On the plateau, extra time buys nothing: a 60 s run at the plateau T is stationary.
- **The elementary rearrangements in that range are composite**: chains of 2–3 nearby insertions that share a hole
  (alternating 5-, 7- and 9-cycles). Their one-move-at-a-time replay costs a median 1.5–2 T. The kernel already
  crosses them, and making them cheap does not pay:

| attempt | result | n |
|---|---|---|
| joint heat-bath chain move, equal iterations | +0.06 ± 0.04 % | 36 |
| same move, rate ×4 | +0.08 ± 0.06 % | 24 |
| same move, CPU cost | about 50 % of throughput at the 5 % rate | |
| post-move hole repair, equal CPU | −0.25 ± 0.08 % | 18 |
| more time for the descent (plateau compression), equal CPU | −0.24 … −0.36 % | 18 |
| less time for the descent (plateau stretch), fresh instances, equal CPU | +0.01 ± 0.05 % | 54 |
| periphery-focused proposals, equal CPU | −0.06 … −0.08 % | 18 |

- **New fact: where the short run's errors sit.** About a third of the short run's final edges are absent from both
  long runs. These edges formed late (stable only since el ≈ 0.75–0.95) and fluctuate (occupancy 0.45–0.56). The
  edges both long runs agree on are the early, stable core (occupancy ≈ 0.8, stable since el ≈ 0.45).
  - The run's own trajectory flags the bad edges with AUC 0.76–0.86. Edge value alone reaches AUC 0.69–0.74.
  - So the short run gets the core right and freezes a hasty periphery.
  - The periphery needs more events near the freezing temperature. None of the moves above supplies them.

Everything below: stand-ins `fleet/ref/inst/p{06,10,23}_s{1,2,3}` (N = 500). Solver `sol_final_r3_readable.cpp`
with `wallSlack=100` (CPU clock) = `r3cpu.cpp`. Gains are 100·ln(points ratio).

## 1. Step 1: long vs short (9 instances, 2 long TL=600 + 4 short TL=4.75 each)

| inst | long pts | short mean (sd) | gain % | S | E | cost | shared edges LL/LS/SS | agents >20 apart LL/LS/SS | n−LIS / max dip % / moves >20 pos |
|---|---|---|---|---|---|---|---|---|---|
| p06_s1 | 38.647 38.668 | 38.484 (0.017) | +0.45 | +0.40 | +0.16 | −0.12 | 316/261/249 | 119/165/177 | 233 / 4.3 / 137 |
| p06_s2 | 38.735 38.729 | 38.493 (0.047) | +0.62 | +0.43 | +0.29 | −0.10 | 311/230/230 | 101/183/189 | 277 / 6.7 / 164 |
| p06_s3 | 37.838 37.917 | 37.728 (0.021) | +0.40 | +0.45 | −0.12 | +0.07 | 311/264/247 | 132/168/188 | 253 / 6.6 / 156 |
| p10_s1 | 38.089 38.134 | 37.899 (0.107) | +0.56 | +0.71 | +0.24 | −0.39 | 344/275/245 | 163/213/239 | 274 / 10.0 / 206 |
| p10_s2 | 37.702 37.681 | 37.304 (0.111) | +1.03 | +0.26 | +0.75 | +0.03 | 342/257/236 | 143/214/215 | 284 / 13.8 / 204 |
| p10_s3 | 37.969 37.823 | 37.540 (0.096) | +0.94 | +0.42 | +0.72 | −0.20 | 294/248/228 | 163/222/237 | 293 / 12.3 / 204 |
| p23_s1 | 37.004 37.088 | 36.777 (0.060) | +0.73 | +0.36 | +0.33 | +0.04 | 342/280/240 | 160/222/247 | 266 / 11.7 / 199 |
| p23_s2 | 36.801 36.786 | 36.549 (0.162) | +0.67 | +0.94 | −0.35 | +0.07 | 335/266/239 | 171/227/256 | 276 / 13.2 / 208 |
| p23_s3 | 37.003 36.989 | 36.670 (0.072) | +0.89 | +0.67 | +0.38 | −0.17 | 325/254/228 | 160/229/250 | 286 / 11.7 / 202 |

How to read the table:
- **gain, S, E, cost**: mean over the 8 long×short pairs. S, E and cost are the parts of the gain due to pairing, risk
  and token cost.
- **shared edges**: directed edges, sentinels included, out of 501.
- **n−LIS**: the number of single insertions needed to relink short→long. Max dip is how far the greedy best-feasible
  insertion path falls below the start. The last number counts its moves longer than 20 positions. All three are
  averaged over 2 shorts.

Answers to the step-1 questions:
- **Decomposition.**
  - Pairing gain S carries most of the gain (+0.26 … +0.94). Risk is usually positive too (−0.35 … +0.75). Cost is
    flat or slightly worse (−0.39 … +0.07).
  - By position the gain is spread over all ten deciles. Sign and size vary from decile to decile; no region
    dominates (`rl` per-bucket output).
- **Long vs long.**
  - Long runs share 294–344 edges with each other, against 230–280 with a short run and 228–249 between two short
    runs. They therefore partly agree on a target, but still differ in a third of their edges.
  - The 72–113 edges both long runs have and the short run lacks were nearly all *visited* during the short run:
    occupancy 0.12–0.20 of 200 snapshots, and 0–11 of them never seen.
  - So most of the gain is search depth, not a hidden target. The part the long runs agree on is something the
    short run sees but does not keep.
  - Can the short run tell those edges apart from the other 6–8.6 k edges it visited and dropped (`tools/auc2.py`,
    6 instances)? By occupancy, AUC is 0.90–0.96, but precision is only 0.21–0.35 when the top-k by occupancy is
    taken (k = number of consensus edges).
  - So the signal exists but is mostly false positives. That fits the closed edge-consensus guides.
- **Displaced agents (>20 positions).** There are 165–229 per long–short pair on average, and 55–74 % of them are
  shared by the two long runs.
  - Only window width correlates: +0.22 … +0.26. That is trivial, since pinned agents cannot move.
  - Everything else stays at |corr| ≤ 0.17: Smith rank, O, PI, precedence degree, row/column S/R statistics, and the
    value of the agent's two edges in the short order (−0.04 … −0.17).
  - **Not predictable from the input or from the short order at agent level.** It is predictable at *edge* level from
    the short run's trajectory (section 3).
- **Path relinking** (`tools/lis.cpp`, `tools/rl.cpp`):
  - Short→long needs 233–293 single insertions (n−LIS). 59–75 % of them move more than 20 positions.
  - Both greedy best-feasible paths (the LIS single-insertion path and the block-join path) are strongly
    non-monotone. They fall 3–14 % below the start and turn around near the middle of the path.
  - Block-join paths stall on window or precedence feasibility before reaching the target. Their blocks are 40–50 %
    single agents and about 20 % pairs; 8 % are ≥ 10 agents and 0–7 are ≥ 32.
  - The edge difference between any two finished orders is one or two giant alternating cycles (70–261 edges;
    `tools/altcyc.py`). It does not split into independent local exchanges. This agrees with `lk`'s relinking.

## 2. When the gap forms (`r3snap.cpp`: 200 snapshots per run; `r3splice.cpp`: restart from a snapshot at a given el)

- **Cooling is fast in both runs.** T reaches its plateau within the first 1 % of the run (about 65 k iterations,
  limited by the controller step) in both short and long runs. The temperature path is the same in el.
- **Quenched quality at equal el.** Quench = a 0.5 s tail-of-schedule anneal from the snapshot; mean of 4 snapshots
  per point. Long vs short:

| el | 0.05 | 0.2 | 0.35 | 0.5 | 0.65 | 0.8 | 0.9 |
|---|---|---|---|---|---|---|---|
| p23_s1 | 35.03/34.73 | 35.54/35.47 | 36.02/36.03 | 36.39/36.67 | 36.64/36.68 | 36.86/36.77 | 36.88/36.81 |
| p06_s2 | 37.94/37.87 | 38.10/38.13 | 38.38/38.26 | 38.46/38.38 | 38.62/38.42 | 38.66/38.40 | 38.58/38.43 |
| p10_s2 | 35.99/35.59 | 36.11/36.08 | 36.71/36.69 | 37.12/37.08 | 37.42/37.25 | 37.62/37.43 | 37.64/37.47 |

  Up to el 0.5 the long run (60× the short run's whole budget by then) is not or barely ahead. Its lead appears in
  the descent (el 0.5–0.9), consistent with `lam`'s freezing picture.
- **Fixed T at the plateau temperature** (p06_s1, T = 1.8e-4, from the el-0.5 state, 60 s ≈ 170 M iterations):
  - The run is stationary.
  - Quenched quality does not improve: 38.39 → 38.23 / 38.31 / 38.30 / 38.30 at 0 / 3 / 12 / 30 / 59 s.
  - Position fluctuations saturate at mean |Δpos| 10–14, and about 2/3 of the edges persist.
  - At 2.4e-4 the structure melts: −1.5 … −2.5 %, |Δpos| 28. At 3.0e-4: −5 … −7 %. At 3.6e-4: −9 … −11 %.
  - Mean |Δpos| saturates at every T, because cost and windows confine positions.
- **Agents that travel more than 20 positions between snapshots** are 64–69 % single agents and about 20 % pairs.
  Groups of more than 4 are rare (`tools/groups.py`).

## 3. Elementary events of the descent, and where the errors are

**Inherent-structure (IS) transitions** (`r3snapit.cpp` snapshot every ~500 iterations at el 0.80–0.83, p06_s1;
`tools/isq.cpp` zero-T local search with insertions len ≤ 12 and swaps; `tools/istrans.py`, `classify.py`,
`chainbar.py`, `show5.py`):
- Of 861 consecutive pairs, 279 are identical and 582 changed.
- Among small changes, single alternating cycles dominate: 5: 83, 7: 61, 9: 25, 11: 10. Also (5,3): 35 and (3,3): 13.
- Only 4 of the 582 changed pairs are one kernel move. The rest are composites of 2–3 nearby insertions sharing a
  hole: x leaves, y fills x's hole, and so on.
- Of the 582 changes, 76 (13 %) return to an IS already visited and 34 are immediate reversals. There are 506
  distinct IS in 0.44 M iterations.
- **Barriers.** Replayed one agent at a time in the best order, the barrier for 2-agent chains is median 1.5 T
  (mean 4.4, n = 25); for 3-agent chains it is median 2.0 T (mean 3.0, n = 12).
- These are low barriers. The kernel crosses them by itself.

**Where the short run's errors are** (`tools/edgeage.py`, `tools/auc.py`, `tools/consensus.py`). The short final's
edges are split by whether both, one or neither long run has them; the table gives the median "stable since" el.

| inst | both: n, occupancy, stable since | neither: n, occupancy, stable since | AUC occupancy | AUC edge value |
|---|---|---|---|---|
| p06_s1 | 203, 0.83, 0.39 | 195, 0.56, 0.82 | 0.758 | 0.712 |
| p06_s2 | 211, 0.80, 0.56 | 174, 0.49, 0.88 | 0.786 | 0.724 |
| p06_s3 | 198, 0.82, 0.65 | 214, 0.48, 0.98 | 0.835 | 0.743 |
| p10_s1 | 235, 0.81, 0.53 | 193, 0.49, 0.90 | 0.861 | 0.691 |
| p10_s2 | 247, 0.80, 0.51 | 168, 0.56, 0.76 | 0.778 | 0.740 |
| p10_s3 | 222, 0.82, 0.46 | 160, 0.49, 0.73 | 0.832 | 0.733 |
| p23_s1 | 250, 0.79, 0.56 | 166, 0.46, 0.94 | 0.856 | 0.727 |
| p23_s2 | 233, 0.78, 0.59 | 180, 0.45, 0.88 | 0.820 | 0.701 |
| p23_s3 | 211, 0.80, 0.44 | 207, 0.51, 0.80 | 0.812 | 0.727 |

"Stable since" near 0.97 partly reflects the reset to the best record at el 0.97. Occupancy has no such artefact.

**Reading.**
- The consensus core is found early by every run.
- The third of the edges that decides the gap is placed late, during freezing.
- Those late edges are weak and unstable, and the run can tell which they are.
- Fixing them is a global rearrangement of the periphery: the two long runs' peripheries differ from each other too.

## 4. Step 2: moves and schedules built from the path (all negative)

Implementation in `r3ch.cpp`, env-gated; with the knobs off the code path is the same as r3cpu.
- **CHP / CHA / CHZ**: joint heat-bath chain move.
  - Agent x's destinations are weighted by exp(dF/T)·Z₂, where Z₂ = 1 + Σ_y exp(dF_fill(y)/T) is the partition
    function of filling x's hole.
  - After x moves, a filler y is drawn: none, or one of all legal agents.
  - Each step is checked exactly.
  - This is the move that makes the 5-cycle transitions above cheap.
- **REP / REPA**: hole repair. After each accepted insertion or segment move, heat-bath fill of the hole from the
  16 candidate partners (nbS of the left end, nbP of the right end), chained up to REP deep.
- **PLE1 / PLE2**: plateau compression. The controller's el (acceptance target and clamps) runs through 0…PLE2 in
  0…PLE1, which gives the descent more time.
- **PFP / PFA**: periphery focus. From el ≥ PFA, PFP % of the starts are picked by a tournament of 3 on EMA stability
  of the two boundary edges.

| arm | protocol | gain % | n |
|---|---|---|---|
| chain 5 % of iterations, el ≥ 0.3 | equal iterations (MAXIT 15 M) | +0.061 ± 0.044 (p06 −0.01, p10 +0.17, p23 +0.02) | 36 |
| chain 20 %, el ≥ 0.3 | equal iterations | +0.076 ± 0.058 | 24 |
| chain 5 % (CPU cost) | | ~1.5–2× CPU per iteration; at equal CPU, iterations drop by half | |
| hole repair depth 1, el ≥ 0.3 | equal CPU, TL 4.75 | −0.248 ± 0.078 | 18 |
| hole repair depth 2 | equal CPU | −0.247 ± 0.074 | 18 |
| plateau compressed into el < 0.2 | equal CPU | −0.356 ± 0.091 | 18 |
| plateau compressed into el < 0.3 | equal CPU | −0.243 ± 0.072 | 18 |
| periphery focus 50 %, el ≥ 0.5 | equal CPU | −0.084 ± 0.058 | 18 |
| periphery focus 100 %, el ≥ 0.6 | equal CPU | −0.079 ± 0.088 | 18 |
| periphery focus 50 %, el ≥ 0.2 | equal CPU | −0.062 ± 0.068 | 18 |
| plateau stretched to el < 0.58 (descent compressed), screen | equal CPU, stand-ins s1/s2 | +0.108 ± 0.061 (p06 +0.06, **p10 +0.33 ± 0.08**, p23 −0.07) | 18 |
| plateau stretched to el < 0.65, screen | equal CPU, stand-ins | +0.039 ± 0.091 (p10 +0.28) | 18 |
| **plateau stretched to el < 0.58, fresh confirmation** | equal CPU, **fresh** p06/p10/p23 seeds 11–16, run seeds 71–73 | **+0.014 ± 0.049** (p06 +0.026 ± 0.043, p10 +0.035 ± 0.091, p23 −0.021 ± 0.109) | 54 |

Protocol notes:
- The screens use the stand-ins p{06,10,23}_s{1,2} with 3 run seeds. Paired per (instance, seed) against r3ch at
  default knobs, same seed, TL 4.75 CPU clock.
- Up to 3 screen processes ran at once, plus 2–4 long runs on the 4 cores. The CPU clock keeps the budget fair, but
  the cache sharing adds noise.
- Only the plateau stretch looked positive on the screen, and only through one family. It was re-run on 18 fresh
  instances (`fresh/`, made with pv3's `gen6.py` + `specs_v3.txt`, seeds 11–16; the generator reproduces the
  reference stand-in p10_s1 byte for byte) and came out null. The p10 effect was selection noise.
- So the schedule sits at an optimum in both directions: compressing the plateau loses 0.24–0.36 %, stretching it
  gives +0.01 ± 0.05 %. This agrees with `lam`.

**Why this route cannot reach the gap.**
- Every transition type on the path is already in the kernel's single-step repertoire: far single insertions, small
  blocks, swaps. The composites have barriers of only a few T.
- Making composites direct buys at most +0.06 ± 0.04 % per iteration, which no implementation recovers at equal CPU.
- Re-routing time between plateau and descent loses (the plateau is needed to equilibrate the short run). This
  agrees with `lam`.
- Focusing proposals on the late periphery loses, like `lam`'s N1 and `c10`'s activity tournaments.
- The gap is the quality of the late periphery decisions. Those need more unbiased events near the freezing point:
  speed, or many-hour depth. A cheaper path to the same orders does not exist.

## Files

| what | where |
|---|---|
| solver copies | `r3cpu.cpp` (CPU clock), `r3snap.cpp` (snapshots by el: SNAPN/SNAPF), `r3snapit.cpp` (snapshots every SNAPIT iterations in [SNAPA, SNAPB]), `r3splice.cpp` (INIT order, EL0, TSET, EMA0, TFIX fixed-T mode), `r3ch.cpp` (step-2 knobs above) |
| tools | `tools/rl.cpp` (decomposition, block-join relinking), `tools/lis.cpp` (single-insertion relinking), `tools/isq.cpp` (IS quench), `tools/*.py` (analyses named above), `tools/step1.sh`, `tools/summary.py`, `tools/quench.sh`, `tools/qcurve.sh` |
| data | `long/`, `short/` (orders, scores, CPU times), `snap/*.out` (snapshot runs' outputs; `.snap` files are git-ignored, regenerate with r3snap), `q/qcurve.txt`, `oracle/results.txt`, `screen/results.txt`, `screen2/results.txt`, `screen3/results.txt`, `conf/results.txt` (fresh instances are git-ignored; regenerate with `OUT=fresh SEEDS="11 12 13 14 15 16" TESTS="06 10 23" fleet/pv3/mk_v3.sh`) |
