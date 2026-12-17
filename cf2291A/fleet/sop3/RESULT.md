# fleet/sop3: SOP-3-exchange iterated local search (Gambardella–Dorigo family) — result: NEGATIVE

## Bottom line
- **As a standalone engine the SOP-3 ILS loses badly: −1.29 ± 0.30 % on the referee (quick, 17 jobs, −4.3 se, 1/17 wins).**
- **As a tail after the annealer (SA 80 % of the time, ILS 20 %) it is neutral to slightly negative: referee −0.032 ± 0.027
  (68 jobs; 2+2 arms −0.038 ± 0.020) and, on the exact final file, −0.056 ± 0.022 (2+2 arms −0.034 ± 0.018); pooled with
  3 local pv2.1 seeds −0.035 ± 0.016 over 238 paired jobs.**
  More ILS time is worse (35 %: −0.089 ± 0.043); strict acceptance is worse (T = 0: −0.152 ± 0.040).
- No family is positive beyond noise in any run (per-family table below).
- **The annealer's final states are local optima of the FULL, UNCAPPED SOP-3 neighbourhood** (every feasible swap of two adjacent
  segments of any lengths; ~160k feasible triples at N = 479): 0 improving moves on 4/4 instances. The same pass gains
  +55..64 % from the raw constructive start, so it works. Final polish by segment swaps is exhausted, not only or-opt/2-opt/block.
- Deliverable: `sol_sop3_final.cpp` (58,041 bytes, SA + 20 % ILS tail, T = 1e-4). Its SA part is output-identical to the
  baseline under fixed iterations (MAXIT, 4 instances); samples sum 14.2551175793; N = 1, N = 2 ok; referee small mode: 0 invalid, max CPU 4.74 s.
  It should NOT replace the baseline.

## What was built (`engine.inc`, readable solver `sol_sop3.cpp` = baseline readable source + engine)
- Move: path-preserving 3-exchange SW(h,i,j) = swap of adjacent segments L = P[h+1..i], R = P[i+1..j].
  O(1) delta: 3 edges out / 3 in for S and R (linearised value S/(Q+G) − 0.002 R, exact log check before applying),
  token cost dC = O_R·P_L − O_L·P_R from prefix sums of O and pin, hard budget C + dC ≤ B.
  Windows in O(1) with slack arrays: min SR over L ≥ |R|, min SL over R ≥ |L| (monotone breaks).
  Precedence by GD labelling on the transitive reduction: the moving segment's successors (or predecessors) are stamped
  incrementally; a scan breaks at the first stamped node.
- Neighbourhood: neighbour lists by edge value (K = 10 successors and predecessors). For an anchor a, every segment swap
  that creates a new top-K edge (a,c) or (c,a) better than a's current edge: six families (c after/before a × the new edge in
  each of the three junctions), each a 1-D scan with incremental feasibility. Optional complete or-opt scan (segments of
  length ≤ 3 at the anchor, all positions within 50) and an uncapped full lexicographic SOP-3 pass (polish).
- Search: don't-push stack (anchors = endpoints of changed edges), best improvement per anchor, journal undo.
- ILS: localised kicks = segment-local double bridge B C D → D C B (lengths 1..3, two segment swaps; only the 8 touched
  endpoints are pushed); optional cost-reducing long-segment swap kicks; optional weak-edge tournament for the kick site.
  Acceptance: tempered (fixed T or annealed), best tracked.
- Speed at N ≈ 480: ~25 M move evaluations/s; 70–200 k kick + re-optimise cycles/s (5–11 µs each).

## Measurements (TL 4.75 s CPU)
Referee (`claude/fleet-ref`, q4 protocol, floors clean, 0 invalid, max CPU 4.75):

| run | jobs | gain % cand−base | 2+2 arms | floors base / cand |
|---|---|---|---|---|
| tail ILS 20 %, T = 1e-4 (`CAND_ENV=ILSF=0.2 ILST=1e-4`, readable source) | 68 | −0.032 ± 0.027 | −0.038 ± 0.020 | +0.023 / +0.012 |
| pure ILS (0.15 s quick anneal, then ILS, T 1e-3 → 1e-5) | 17 (quick) | −1.290 ± 0.302 | −1.238 ± 0.285 | −0.001 / +0.103 |
| final file `sol_sop3_final.cpp` (same variant, minified, defaults baked in) | 68 | −0.056 ± 0.022 | −0.034 ± 0.018 | −0.034 / +0.012 |
| final file, small mode (20 small + 16 tight + 24 pinned) | 60 | −0.019 ± 0.015 | −0.011 ± 0.009 | −0.005 / +0.011 |

Pure ILS by family (referee quick, one job each): 02 −0.65, 03 −3.41, 04 −0.60, 05 −0.69, 06 −0.45, 09 −1.52, 10 −4.25,
12 −0.47, 13 +0.03, 14 −0.88, 15 −1.51, 17 −1.28, 18 −0.44, 21 −0.51, 22 −1.21, 23 −3.55, 25 −0.54.
Worst on sparse S (10, 23) and the pinned mid test 03; closest on 13 (copula S/R), 18, 12, 06.

Local screens (pv2.1 stand-ins of the 17 large tests × 2 instances, 4 arms per job on 4 cores, same seed; `bench4.py`):

| variant | gain % vs base (34 jobs) |
|---|---|
| tail 20 %, T = 0 (better-or-equal) | −0.152 ± 0.040 |
| tail 20 %, T = 1e-4 (seed 1 / 2 / 3) | −0.050 ± 0.035 / +0.009 ± 0.052 / −0.016 ± 0.051 |
| tail 20 %, T = 1e-4 + cost-reducing long-swap kicks (30 %) | −0.002 ± 0.039 |
| tail 20 %, T = 1e-4 + kick-site tournament of 3 (weak edges) | −0.020 ± 0.039 (23 jobs) |
| tail 20 %, T 3e-4 → 3e-5 | −0.068 ± 0.033 (23 jobs) |
| tail 35 %, T = 2e-4 | −0.089 ± 0.043 |
| baseline duplicate (same SA in my build) | +0.003 ± 0.037 |

Pooled tail 20 %, T = 1e-4 (3 local seeds + both referee copies, 238 paired jobs): −0.035 ± 0.016; per family
02 −0.01, 03 −0.01, 04 −0.09, 05 −0.00, 06 −0.10, 09 −0.08, 10 +0.05 ± 0.16, 12 −0.01, 13 −0.05, 14 −0.09, 15 +0.02 ± 0.08,
17 −0.05, 18 −0.00, 21 +0.01 ± 0.02, 22 −0.04, 23 −0.09, 25 −0.04 (se 0.02–0.16). Nothing to claim.

Pure ILS single runs on p15 (N = 479), SA reference ≈ 44.4 points: T = 0 43.41; T = 1e-4 43.60; T = 3e-4 43.81–43.88;
T 1e-3 → 1e-5 43.97; K = 16 43.66; short segments (15/15/20) 42.99 (3× more kicks, worse); + complete or-opt scan 43.53–43.81
(fewer kicks). Kick size 1..8 instead of 1..3: 43.39.

## Why it loses (mechanism, measured)
- Kick outcomes in the tail (ILS from the SA state, T = 1e-4): about 52 % of kicks are fully undone by the local search
  (same value), 30 % end more than 1e-3 worse (≈ 2 good edges), 6–40 % are infeasible (windows/precedence), and only
  ~0.2 % beat the current state; 0–3 new bests per 1 s of ILS (p15: 2 in 58k kicks; p13: 0 in 166k).
- The SA's final state is a local optimum for every segment swap of any length, so there is nothing left for a polish, and
  compound kick + repair moves rarely find a better basin nearby. Better solutions differ by coordinated displacement of many
  agents (loo: 60 s vs 4.6 s solutions share 41–45 % of edges, displacement 24–31 positions), which local kicks do not reach.
- Per second, the ILS tail does about as much as the SA's own last 20 % (the compressed SA loses that much and the ILS wins it
  back), never more; the longer the tail, the worse.
- As a standalone optimiser the neighbour-list SOP-3 search cannot handle the weak but global cost/position term: moves are
  only proposed when they create a better top-K edge; complete insertion scans (the heat-bath's strength) cost too much per
  kick in an ILS. On sparse S (80 % zeros) the edge-driven proposals are weakest (−4 %).

## Files
- `engine.inc`: the engine (namespace S3): state, O(1) evaluation, six neighbour-list families, or-opt scan, kicks, ILS loop,
  full SOP-3 polish. `sol_sop3.cpp`: readable solver (baseline readable source + engine; env knobs ILSF, ILST, ILST1, ILSK,
  ILSL, ILSR, ILSC, ILSKM, ILSPC, ILSLL, ILSCT, ILSO, ILSOD, ILSTK, POLISH, SKIPSA). Defaults there: ILSF = 0 (= baseline).
- `sol_sop3_final.cpp`: deliverable (≤ 60 kB, minified; SA + 20 % ILS tail by default; env TL, SEED, MAXIT, ILSF, ILST).
- `bench4.py`, `anal.py`, `prun.sh`: local 4-arm paired bench, analysis, single runs. `runs/`: raw tables (r1, r5, r6 local;
  ref*.tsv/log referee).
- `strip.py`, `mini.py`: knob stripping and token-level minifier used to build the deliverable (identity-checked).
- `base_full.cpp`, `base_final.cpp`: copies of the baseline (fleet-mid sol_final readable/compact) the engine was grafted on.
- Void runs (not reported): local r2/r3/r4 — a getenv() call inside the SA loop of my build slowed the candidate arms, and r4
  overlapped the end of r3. Fixed before r5.
