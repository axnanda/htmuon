# fleet/scr — an independent solver core for the loose family (negative result)

**Bottom line.** I wrote my own annealer from scratch (`scr_core.cpp`). It uses no part of sol_g4's annealer:
- moves are proposed one at a time, each with an O(1) objective delta (prefix sums of O and pin give the cost change exactly);
- proposals are targeted through per-agent lists of top-K partners;
- windows and precedence are checked only for proposals that pass the acceptance test.

It runs **21–27 M proposals/s against sol_g4's 2.1–2.8 M iterations/s**, but **loses on every one of 54 paired runs**:

| comparison (18 loose proxies × 3 run seeds) | mean log-score difference vs g4 |
|---|---|
| all 54 pairs (0 wins) | **−3.85% ± 0.62** |
| excluding the sparse-S tests p10/p23 | about −1.5% |
| p10/p23 alone | about −12% |

More time does not rescue it: at **60 s it is still 0.5% below g4 at 4.6 s**. Used as a polish stage after g4 it finds **nothing** (0.000% on 4 files).

So the full-scan heat-bath wins clearly, for measurable reasons given in §3. I produced no `sol_scr.cpp`: there is no winning or hybrid stage to package. `scr_core.cpp` is a prototype for loose instances only. It has no repair for an over-budget start, so it must not be submitted.

## 1. Design

The objective is F = ln(Q+G) − C/B − 0.002·E, with C = const + Σ_{i before j} O_i·pin_j.
- Moving a segment X past a block Y changes C by O(Y)·pin(X) − O(X)·pin(Y).
- A swap changes C by the 6-term formula over the sums strictly between the two positions.
- Both are O(1) from position prefix sums PO and PP.
- Adjacency changes are 3 edges (segment insertion) or 4 (swap).
- The log is applied as a second-order delta.
- G and E are kept as running sums, the cost as an exact integer. The best order is re-validated at the end.

Proposal families, each evaluated in O(1). Windows, precedence and the O(distance) update are paid only on acceptance.
1. **Edge-driven.** Sample an edge u→v from candidate lists (u uniform with v from its successor list, or v uniform with u from
   its predecessor list). Make it adjacent: either the segment headed by v moves behind u, or the segment ending in u moves in
   front of v.
2. **Segment-driven.** Pick segment X by a tournament on its boundary edges. Move it behind a candidate predecessor of its head,
   in front of a candidate successor of its tail, or by a log-uniform local shift.
3. **Swaps**, local or partner-driven.

Candidate lists come in two kinds:
- **static:** top-K by S/(Q+G) − 0.002R;
- **dynamic, position-aware:** top-K among agents currently within ±R positions, rebuilt every 2M proposals. Partners far away
  in position are useless because of the cost term.

Schedules tried: geometric, and an acceptance-rate controller. Segment length is geometric, up to LMAX. Also tried: a restricted
heat-bath, i.e. Gibbs choice over about 40 candidate gaps (partner gaps plus local gaps) instead of all gaps.

## 2. Numbers (sol_g4 = reference, same CPU-time clock, TL 4.6 s, 4 processes on 4 cores)

Screening on p02, p06, p11 and p15 (seed-1 instances) gave the variants' relative standing:

| variant | proposals/s | vs g4 |
|---|---|---|
| static top-10 edge-driven, geometric T 0.3→0.01 base | 27 M | −1.8% (T variants −1.7..−2.0%) |
| restricted heat-bath, about 40 candidate gaps, 60–80% share | 2.3 M (= g4's rate) | −1.9..−2.4% |
| dynamic ±64 candidates, segment-driven 60% + edge 20% + shift 10% | 21 M | −1.6% |
| … with LMAX=20 (best) | 21 M | **−1.42%** |
| … with K=12, ±96 / K=16, ±128 / T1=0.008 | | −1.51 / −1.59 / −1.60% |
| … plus acceptance-rate controller (targets 1%→0.1%; on p02, p06, p10, p15) | | −2.1% (p10 −8.4% → −3.0%, others no better) |

Time scaling of the best variant on the same 4 files, against g4 at 4.6 s:

| run | vs g4 at 4.6 s |
|---|---|
| my core, 4.6 s | −1.42% |
| my core, 18.4 s | −0.91% |
| my core, 60 s | −0.52% |
| g4, 18.4 s | **+0.54%** |

My core therefore needs well over 13× the CPU to reach g4's 4.6 s quality.

Full paired benchmark of the best variant: 18 loose proxies (p01 p02 p06 p10 p11 p14 p15 p19 p23, both instance seeds) ×
run seeds 1–3, zero_or_invalid = 0. Totals per seed: g4 760.54 / 759.86 / 760.07, scr 735.33 / 735.47 / 733.72. Per-test
mean differences:

| p01 | p02 | p06 | p10 | p11 | p14 | p15 | p19 | p23 |
|---|---|---|---|---|---|---|---|---|
| −1.15% | −1.34% | −2.60% | −11.90% | −0.80% | −1.33% | −1.58% | −1.71% | −12.20% |

## 3. Why heat-bath wins (measured)

1. **Evaluations per second.** g4 runs 2.1–2.8 M iterations/s. About 70% of them are heat-bath insertions that score every legal
   gap (about N = 400–500) with AVX2 gathers. That is on the order of 10⁹ gap evaluations/s (roughly 0.5–1.0 billion), at about 1 ns each.

   My proposals cost 40–50 ns each: random rows of the 2 MB S/R matrix, branches, an RNG draw. At 22 M/s that is **30–45×
   fewer evaluated insertion points** per second. Targeting cannot make up a factor of 30–45.
2. **The quality of accepted moves differs, not their number.** On p02, g4 accepts 163k moves in 4.6 s and my core 179k. But
   g4's moves are Boltzmann choices among *all* gaps, so they concentrate on the best gap at low T. Mine are the first acceptable
   proposal.
3. **Good moves are not near the candidates.** In g4's 4.6 s solutions on the loose proxies (`edgerank.py`):
   - only 16–23% of edges are the head's best successor, 66–75% are in its top-8, 84–90% in its top-16, 95–99% in its top-32;
   - agents sit on average 21–65 positions (90th percentile 52–135) from their Smith rank.

   The optimum is full of mediocre-but-cost-favourable edges at medium distances. Candidate lists and local windows do not
   cover those moves. That is why the restricted heat-bath loses about 2% *at the same proposal rate as g4*.
4. **Plateaus.** On sparse-S instances (p10/p23: Q = 0, 80% of S zero) most positions are neutral for the edge terms. Gibbs moves
   wander freely along these plateaus: g4 keeps 3.5% → 0.5% of its proposals accepted at T ≈ 0.2–0.3 base. Targeted Metropolis
   proposals almost always break a nonzero edge, so acceptance collapses to 0.02% and the run freezes at 32.8 vs g4's 36.9.
5. **No complementarity.** Starting my core from g4's final orders at low T (0.6 s) gives exactly 0.000% on p02/p06/p11/p15. g4's
   end state is already a local optimum for every move type here. The earlier `sol_y1` lean engine (−0.99% vs s8) failed the
   same way. Targeting and position-aware candidates move this design from about −1.8% to about −1.4% vs g4 (g4 is itself
   +0.43% over s8), not past it.

## 4. What I would do next (for whoever continues)

- The cheap-proposal route is closed for this structure. To gain on the loose family, either make the full scan cheaper or
  better spent:
  - fewer wasted scans on segments whose best gap is their current one: a stale-value cache, re-scanning only segments whose
    neighbourhood changed;
  - multi-gap scans that reuse the gathered row for several segment lengths;
  - or reduce the effective N (contraction or backbone) so each sweep is cheaper.
- If anyone reuses this core: the acceptance-rate controller fixes most of the sparse-S failure (p10 −8% → −3%). It is the
  piece of g4's design that matters on plateaus.

## Files (`fleet/scr/`)

| file | purpose |
|---|---|
| `scr_core.cpp` | standalone core; env knobs: PX, PPART, PSHIFT, PHB, K, DYNR, REB, LMAX, DMAX, D, DH, T0, T1, CA0, CA1, TL, SEED, VERB, INIT |
| `scan.sh` | screening helper, % vs a reference directory |
| `edgerank.py` | candidate-rank and displacement analysis |

Best configuration: `PX=60 PPART=20 PSHIFT=10 T0=0.3 T1=0.016 DYNR=64 K=8 LMAX=20`.

Build and run:
```
g++ -O2 -std=c++20 -o scr_core fleet/scr/scr_core.cpp
PX=60 PPART=20 PSHIFT=10 T0=0.3 T1=0.016 DYNR=64 K=8 LMAX=20 SEED=1 ./benchp.sh ./scr_core OUT $(ls proxy/inst/p{01,02,06,10,11,14,15,19,23}_s*.txt)
```
