# fleet/sa2 — independent replication of a plain O(1)-delta annealer (negative result)

**Bottom line.** I wrote a second O(1)-proposal annealer from the statement alone. I read only PROBLEM.md,
local_scorer.cpp and the benchmark scripts, plus sol_g4's clock function. I did not read sol_g4's annealer or the scr worker's
code until I had my own numbers. I tuned it carefully.

At equal CPU (TL 4.6 s) it loses to sol_g4 on **every one of the 30 loose and mid proxy files**:
- **loose: −1.34% ± 0.16** (18 files × 3 run seeds, 0/54 wins);
- **mid: −0.98% ± 0.10** (12 files × 3 seeds, 0/36 wins).

More time does not rescue it. At 60 s (13× CPU) it is still **−0.54%** below sol_g4 at 4.6 s, while sol_g4 itself gains +0.64%
from 4.6 s to 60 s.

So the "a commonly found simpler approach converges better on the loose tests" hypothesis is **not supported**. Two independent
implementations (this one and fleet/scr) and the earlier `sol_y1` all lose by about the same amount, for the same measurable
reasons.

There is no winning family, so I did not build a complete standalone program. The one transplantable idea (a cost-weight
schedule) is neutral inside sol_g4; see §5.

## 1. What I built (`fleet/sa2/sa.cpp`, research solver, env knobs)

**Objective.** F = ln(Q+G) − Cost/B − 0.002·E. The adjacency part is linearised in a float matrix
W[a][b] = S_ab/(Q+G) − 0.002·R_ab. W is rebuilt when Q+G drifts by more than 0.5%, and G, E and Cost are tracked exactly.

**Cost.** Cost = const + Σ_{x before y} O_x·pin_y. With position prefix sums PO and PP:
- every block transposition [i,j)[j,k) → [j,k)[i,j) (insert, or-opt, adjacent swap; the full orientation-preserving 3-opt
  family) costs dC = SO(X)·SP(A) − SO(A)·SP(X), which is O(1);
- a swap at distance d has the 6-term O(1) formula;
- the adjacency delta is 6 W lookups.

**Feasibility.** Windows (O(span) shift check), precedence (successor-in-crossed-block check over the smaller side) and the
budget (hard) are checked only after the Metropolis test passes. Applying a move costs O(span) prefix updates.

**Start.** Smith-priority list scheduling, guarded by an EDF feasibility test on adjusted release dates and deadlines. Then
cost-only descent if over budget (sufficient for loose/mid; this is not a submission-grade repair).

**Final configuration** (defaults in sa.cpp). 26–36 M proposals/s, about 120 M per 4.6 s run at N = 319–500.
- 70% neighbour-guided transpositions:
  - pick an agent u and a partner from its static top-10 successor or predecessor list by W, giving a target edge x→y;
  - realise it in one of 3 ways: segment headed by y moves behind x; segment ending in x moves in front of y; or, when
    y lies before x, a split of [pos y, pos x];
  - segment length is 1 with probability 0.6, otherwise uniform 2..8.
- 30% random local transpositions: block 1 (p 0.6) or 2..6, displacement uniform 1..40.
- Temperature in "S-units" (one point of S on one edge = 1/(Q+G)), geometric in time from 30 to 4.
- **Cost-weight schedule λ:** the cost term is weighted ×4 at the start, decaying geometrically to ×1 at 95% of the run
  (`LAM`, `LAMEND`).

**Diagnostics built in.**
- `ENUM=1`: exhaustively enumerate all transpositions, block exchanges (|A|,|B| ≤ 4) and reversals (L 3–12) of the final
  state.
- `DPK=k`: exact Balas–Simonetti window DP. It finds the optimal reordering in which agents k or more apart keep their order,
  with exact cost via the state's O-sum, windows and precedence.
- `INIT=file`: start from a given order.

## 2. Numbers (sol_g4 = reference, same CPU clock, TL 4.6, 4 processes on 4 cores)

### Development ladder (loose, 18 files, run seed 1; seed 1 was used for selection)

| variant | vs g4 |
|---|---|
| random local transpositions + distance swaps, T 30→0.5 | −1.89% |
| + neighbour-guided transpositions; swaps off (they never pass at low T) | −1.83% |
| K = 5 / 20 candidates; segment length 3 / 16 | −2.35 / −2.18 / −1.91 / −2.05% |
| T0 = 60 / T1 = 6 / melted start T0 = 100–300 | −1.9..−2.0% (no help) |
| **+ cost-weight schedule λ = 4 → 1 by 95%** (λ = 8 → 1 by 70% gives −1.33) | **−1.35%** |
| + heat-bath scan insertion (Gumbel-max over ±100 gaps, about 2 ns/gap scalar, 30% of iterations) | −1.46% |
| + position-aware tournament targets (best of 8–16 agents within ±60..100) | −1.60..−1.76% |

### Formal paired comparison (final config; seeds 2 and 3 are fresh)

| set | seed 1 | seed 2 | seed 3 | per-file mean ± se (instance level) | wins |
|---|---|---|---|---|---|
| loose (p01 p02 p06 p10 p11 p14 p15 p19 p23, both instance seeds) | −1.374 | −1.289 | −1.345 | **−1.336 ± 0.157** | 0/54 |
| mid (p03 p04 p16 p17 p08 p21, both instance seeds) | −0.967 | −0.888 | −1.072 | **−0.976 ± 0.097** | 0/36 |

Per test (mean of 6 runs):

| p01 | p02 | p06 | p10 | p11 | p14 | p15 | p19 | p23 |
|---|---|---|---|---|---|---|---|---|
| −0.82 | −1.05 | −1.26 | −2.08 | −0.89 | −0.93 | −1.31 | −0.96 | −2.71 |

| p03 | p04 | p08 | p16 | p17 | p21 |
|---|---|---|---|---|---|
| −1.41 | −1.01 | −0.58 | −0.88 | −1.14 | −0.84 |

Best single file: −0.48%. Worst: p23_s2 −3.29%. zero_or_invalid = 0 throughout. Per-file values are in `results.txt`.

### Time curve (15 s1 files, 9 loose + 6 mid; mean % log-score vs sol_g4 at 4.6 s, run seed 1)

| TL | g4 loose | g4 mid | g4 all | sa2 loose | sa2 mid | sa2 all |
|---|---|---|---|---|---|---|
| 1 s | −1.48 | −0.70 | −1.17 | −2.23 | −1.47 | −1.92 |
| 4.6 s | 0 | 0 | 0 | −1.27 | −1.11 | −1.21 |
| 18 s | +0.53 | +0.35 | +0.46 | −0.64 | −0.93 | −0.76 |
| 60 s | +0.81 | +0.38 | +0.64 | −0.48 | −0.63 | −0.54 |

- g4 at 1 s ≈ sa2 at 4.6 s.
- sa2 at 60 s is still below g4 at 4.6 s.
- The heat-bath engine is more than 13× more time-efficient at this quality level.

## 3. Why it loses (measured, p01_s1 unless noted)

1. **The end state is decided early.** The trace freezes at T ≈ 4–6 S-units. The final states of *both* solvers are exact
   local optima for:
   - all 5.41 M transpositions (0 improving; only 5 (mine) and 10 (g4) within 16 S-units);
   - all 791 k block exchanges with |A|,|B| ≤ 4;
   - all reversals of length 3–12;
   - the exact window DP for k up to 14 (0 improvement on either state).

   The DP is correct: on a 0.03 s state it gains +1.8%. g4's 4.6 s state is simply a deeper basin:
   - started from it, my annealer at T 8→2 drifts to 47.95 and never returns above its 48.06;
   - from scratch at a fixed T = 8 it equilibrates around 47.2.

   The basin is chosen at T ≈ 8–25, and the quality of that choice is set by sampling efficiency there.
2. **The gap is global arrangement, not local adjacency.** Combined edge value S − (0.002/w)·R per edge: g4 83.1 vs mine
   80.6–81.9.
   - g4 lets agents roam further (mean |displacement from Smith rank| 26.6 vs 22.3) and pays about 0.004–0.01 more cost/B.
   - Yet a band-limited assignment problem around *each solver's own positions* finds nothing: the AP bound within ±10 is
     83.18 vs g4's 83.10. AP + patching returns g4's own path for bands ≤ 5 and worse paths for wider bands; the same holds for
     my states.

   Both are locally assignment-optimal. g4's positions admit better neighbourhoods.
3. **Cost springs freeze hot.** Without λ my annealer ends at cost/B 0.622 vs g4 0.616 on p01. The excess is about
   N·T_freeze/2 S-units, the thermal energy of N quadratic "springs" frozen at T ≈ 4–8. Weighting cost ×4..8 early and
   decaying to ×1 buys +0.5% (−1.83 → −1.33). It does not close the gap, and in g4 it is neutral (§5): g4's heat bath already
   relaxes the cost dimension.
4. **Pure-adjacency check.** With the cost term switched off (pure asymmetric TSP on the combined weights):
   - my annealer reaches 84.3 S-units/edge;
   - the assignment bound is 91.38, and assignment + Karp patching gives a 91.33 path.

   k-opt annealing is weak on random asymmetric weights in wide bands, a known fact for random ATSP. But with the real cost,
   the effective band is narrow, and there both solvers are already AP-optimal (item 2). A band AP around the Smith order,
   patched, peaks at f = 10.0048 (band 20) vs g4's 10.0460 (−4%): a good constructor, not a competitor.
5. **Scanning more gaps alone does not fix it.** A scalar heat-bath scan of ±100 gaps at about 2 ns/gap (up to 1.8 G gap evaluations per run at a 50% scan share) gave −1.46%, the same as Metropolis. So the gap to g4 is not just evaluation count. g4's whole design contributes,
   including:
   - the acceptance-rate controller;
   - the persistence bonus from rounds 7–8 (acceptance-side memory that keeps settled edges cold);
   - the swap scans;
   - the tournament segment choice.

## 4. Agreement / disagreement with fleet notes and fleet/scr (read after my runs)

- **Agree on the verdict and its size.**
  - HANDOFF round 5: `sol_y1` lean O(1) Metropolis (28–36 M/s) was −0.99% vs s8, i.e. about −1.4% vs g4 (g4 = s8 + 0.43%).
  - fleet/scr: −1.42% (best variant, 4 files) and about −1.5% excluding p10/p23.
  - Mine: −1.34% on all 18 loose files. Three independent cheap annealers land within about 0.1% of each other.
- **Agree on time scaling.** scr at 60 s: −0.52% vs g4@4.6 (4 files). Mine at 60 s: −0.54% (15 files). Both need well over 13×
  the CPU.
- **Agree on local optimality.**
  - HANDOFF round 4/5: g4 outputs are optimal for 2-block exchanges, segment DP and assignment neighbourhoods.
  - scr: starting its core from g4's final orders gives 0.000%.

  I reproduce all of these independently, and extend them: exhaustive 5.4 M transpositions, block exchanges, reversals, and an
  exact Balas–Simonetti DP up to k = 14.
- **Agree on mechanism.**
  - scr found that targeted lists miss "mediocre-but-cost-favourable edges at medium distances". My tournament and dynamic
    targets also failed, and my accepted-move histogram is dominated by single-agent insertions at displacements 4–128, not
    short ones.
  - The lead's guess "short-distance moves dominate acceptance at low T" is not what I measured. Per unit of distance short
    moves are denser, but most accepted moves are 16–64 positions long.
- **Disagree on the sparse-S tests (p10/p23).** scr lost about 12% there; I lose 2.1% / 2.7%. Even before λ, my plain version
  was −2.75 / −3.79%. I attribute the difference to two things:
  - My temperature is in S-units of 1/(Q+G) with a fixed 30→4 range, which stays warm enough on the zero-S plateaus. scr's own
    acceptance-rate-controller experiment moved p10 from −8% to −3%, which supports a temperature cause.
  - My 30% uniform local transpositions act as plateau moves.

  So the sparse-S collapse is an implementation artefact, not intrinsic. Even repaired, the cheap engine is still about 2% behind
  there.

## 5. `sol_sa2.cpp` = sol_g4 + cost-weight schedule knob (default off → identical output to g4)

Two added lines (`LAMS`, `LAME`): invB = invB0·mu·λ(el), with λ = LAMS^(1 − el/LAME) before LAME and 1 after. With the default
LAMS = 1 the output is byte-identical to g4 at a fixed MAXIT.

Loose, vs g4:

| setting | seed 1 | seeds 2, 3 |
|---|---|---|
| λ = 2 → 60% | +0.078 ± 0.080 | +0.009 ± 0.106, +0.061 ± 0.090 |
| λ = 1.5 → 40% | −0.05 | |
| λ = 4 → 95% | −0.40 | |
| λ = 0.7 → 50% | −0.21 | |

**Neutral. Not a candidate.** I kept the file only to make the experiment reproducible; do not submit it in preference to g4.

## 6. What I would do next

- **Stop investing in cheap-proposal engines for the loose family.** Three independent implementations agree.
- If the top-20 cluster really comes from a "simpler" method, its edge is very unlikely to be on the loose or mid tests as the
  proxies model them. Two places fit better:
  - tests where the proxies do not represent the judge: 13 (judge 25.4 vs proxy 39), and 9/12/22/25 (1–2 points harder on the
    judge);
  - the budget-bound regime.

  That is where I would look for the 8 points.
- On loose tests, the measured headroom (+0.64% at 60 s, +1.7% at 300 s on p10) needs a more efficient *heat-bath*, not a
  cheaper proposal:
  - stale-value caching of segment scans;
  - multi-length scans that reuse gathered rows;
  - backbone contraction to cut the effective N.
- The pure-ATSP result (k-opt 84.3 vs assignment 91.3 on wide bands) suggests the largest unexploited structure is on the
  instances with the widest effective band: sparse S (p10/p23) and cheap-to-move agents. An AP-guided move (target the
  successor that a band-limited assignment over the current neighbourhood prefers) is the one untested idea from this work.

## Files

- `sa.cpp` — research solver.
  - Main knobs: T0, T1, PNB, PSW, K, LNB, D, MAXA, LAM, LAMEND, PSCAN, DSC, LSC, TOURK, PTOUR, DT.
  - Diagnostics: ENUM, DPK, INIT, BESTFROM, VERB, TL, SEED.
- `results.txt` — per-file paired results (3 seeds) and the time-curve table.
- `tools/`:
  - `tune.sh`, `formal.sh`, `tcurve.sh` — benchmark drivers (paths point to my scratchpad; adjust SP);
  - `anal.py` — edge-quality and displacement profile;
  - `apb.py` — band-AP bound around a solution;
  - `patch.py` — AP + Karp patching, pure ATSP;
  - `bandpatch.py`, `apsmith.py` — band AP + patching around a solution or the Smith order;
  - `tc.py`, `pool2.py` — tables.
- `../../sol_sa2.cpp` — g4 + λ knob (neutral, see §5).

Reproduce:
```
g++ -O2 -std=c++20 -o fleet/sa2/sa_final fleet/sa2/sa.cpp
P=4 SEED=1 ./benchp.sh fleet/sa2/sa_final OUT $(ls proxy/inst/p{01,02,06,10,11,14,15,19,23}_s*.txt)
```
