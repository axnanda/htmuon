# fastsa — lean Metropolis SA engine (tournament family "top heuristic-contest competitor")

Branch `claude/fleet-fastsa`, file `cf2291A/fleet/fastsa/sol_fastsa.cpp` (single C++20 file, about 43 KB, no AVX needed; compiles with -Wall clean).

## Bottom line

**Clean negative.** A lean Metropolis SA with O(1) proposals loses to the heat-bath baseline by about 2.5% at TL 4.75
on the referee's large set, and does not close the gap with 4x the time. It beats the baseline on no family.
Closest on budget-bound / constrained families (12 -0.24%, 21 -0.43%, 25 -0.46%, 05 -0.66%, 18 -0.92%), worst on
sparse S (10 -8.6%, 23 -8.8%); loose/mid families -1.6..-3.4%.

Referee (TL 4.75, `ref.sh`, 68 large jobs): **final version -2.460% +- 0.302 (-8.2 se)**, 0 of 68 jobs better than the
baseline, 0 invalid; v3 -2.540% +- 0.313. Validity: `small` mode 60/60 valid (small, tight-budget, pinned).

## What was built

- State: `perm/pos`, prefix sums of O and pin over positions (order-dependent cost delta of any insertion, swap or
  block exchange in O(1)), cached removal value per agent, bitsets of positions sitting on a window bound (window
  checks for single-agent shifts in O(1)), cached first-successor / last-predecessor per agent over the transitive
  reduction (precedence check of an insertion or swap in O(1); block moves O(shorter block)).
- Exact bookkeeping: S and R are parsed as integer thousandths; G, E and Cost are tracked exactly (int64) on every
  accepted move; acceptance uses a float linearised edge matrix W = S/(Q+G) - 0.002 R (rebuilt when G drifts 0.2%)
  and every candidate acceptance is re-checked with the exact log-score delta. A debug mode (`FSA_CHK=1`) recomputes
  everything from scratch after every accepted move: 90k-164k checks per run, 0 mismatches.
- Moves: insertion (near: uniform in the agent's legal window +-D; partner: next to one of the agent's top-K
  successors/predecessors by W among legal targets, both directions), swap (near / partner), block move (length
  2..16, near / partner), block exchange (both lengths 1..16), and a Metropolis-Hastings insertion (near+partner
  mixture with the exact proposal-probability ratio).
- Temperature in units of the log-score, scaled like the baseline's `base` (mean absolute deviation of
  S/(Q+G) and 0.002 R with the denominator floored at half the G upper bound). Geometric schedule or plateau+quench.
- Budget: hard wall, or the baseline-style temperature-scaled soft wall (best tracked only when Cost <= B).
- Throughput at N = 500: 19-31M proposals/s, i.e. 90-145M proposals per 4.75 s run (about 30M/s for the plain mix,
  about 20M/s when MH insertion dominates). Acceptance with a geometric schedule 1.0 -> 0.02 base: 10.7% in the first
  5% of the run, 0.3% at 25%, 0.03% at 50%, 0.002% at the end; at the baseline's operating temperature (0.2-0.3 base)
  0.25-0.5% per proposal.

## Why it loses (measured)

1. **Neighbour-biased proposals without a Hastings correction distort the stationary distribution.** Starting from the
   baseline's own 4.75 s solution of p03 (F = 17.0925) at a fixed T = 0.245 base: partner-only proposals drop F to about
   17.02 within 5% of the run; symmetric proposals hold about 17.065; MH-corrected insertion holds about 17.06.
   Exact check on an N = 8 instance (all 36,991 feasible orders enumerated, Boltzmann mean of F):
   | T | exact | symmetric | partner-biased | MH, lists rebuilt from current adjacency | MH, neighbour-keeping lists |
   |---|---|---|---|---|---|
   | 0.01 | 6.20294 | 6.20302 | 6.19348 | 6.19579 | 6.20336 |
   | 0.03 | 6.09686 | 6.10059 | 6.08818 | 6.09656 | 6.09548 |
   The partner-biased chain is hotter than its nominal T; MH is exact once the lists do not depend on the current
   adjacency (rebuilding lists that exclude current neighbours is an adaptive kernel and biases the chain).
2. **With a correct sampler the climb is ~10x slower than the heat-bath's.** From the Smith/EDF start on p03, MH +
   symmetric moves at the baseline's temperatures go F 16.96 -> 17.03 over the whole run; the heat-bath reaches 17.03
   at 10% of its run and 17.085 at 90%. The baseline is still climbing at the end of its run, so the race is the climb
   rate. A Gibbs scan over the ~24 legal targets of a segment (average at N = 500) moves to an improving target almost
   every time it moves; one O(1) proposal rarely hits one. The legal ranges are narrow, so the scan is cheap and acts
   as a near-perfect proposal.
3. **Not throughput.** Score vs time on 4 loose/mid instances (p03, p06, p14, p17), relative to the baseline at 4.75 s:
   | TL (s) | 1.2 | 2.4 | 4.75 | 9.5 | 19 |
   |---|---|---|---|---|---|
   | fastsa | -4.14% | -3.52% | -3.26% | -3.07% | -3.10% |
   | baseline | -0.95% | -0.31% | 0 | -0.12% | |
   4x the proposals (about 560M) does not close the gap.
4. **Budget handling is not the lever.** Hard wall vs the baseline-style soft wall (Bw = B(1 + min(0.05, k T))):
   -1.23% / -1.22% (k = 50) / -1.18% (k = 200) on the 6 budget-bound families.
5. **Forced best-of-k is much worse.** Taking the best of 8 or 16 targeted O(1) candidates and moving whenever it is
   within 14T (the baseline's cut) gives -24..-30%: forced moves need the true best alternative, i.e. the full scan.
6. **Side finding about the baseline:** its sampler already includes the stay option (`tot0` in `sampleAvx`), so it is a
   proper Gibbs sampler; a patch that adds a second stay weight changes it by -0.09% (noise).

## What this means beyond this engine
- At N = 350-500 an agent has only about 24 legal insertion targets on average, so a vectorised Gibbs scan costs about
  six O(1) proposals and is close to a perfect proposal. An O(1) proposal hits an improving target rarely, and the
  baseline is still climbing at the end of its run (p03: F 17.03 at 10% -> 17.085 at 90%), so the race is the climb
  rate per second, not equilibrium sampling. That is where Metropolis loses: 4x the proposals does not help.
- Neighbour-biased Metropolis proposals without a Hastings correction run hotter than their nominal temperature
  (measured exactly at N = 8, and at N = 500 from the baseline's own solution). Any engine that mixes biased Metropolis
  moves into an annealer at a controlled temperature should either correct them or treat them as a heating term.
  Partner lists rebuilt from the current adjacency are an adaptive kernel and bias even a corrected MH chain.
- Bias in *which agent* to move (tournament on the removal value) is cheap and helped a little (+0.3% on dev);
  bias in *where* to move it built structure faster but distorted the equilibrium.
- A much better constructive start (band-limited greedy, start score 17 -> 29 points on p03) was erased by the anneal;
  it did not change the final score of this engine.

## What did not help (8 dev instances, single seed, mean gain vs baseline)
- temperature sweeps (T0, T1 from 0.08..1.5 base, geometric): -3.4..-3.8%; plateau T 0.25-0.35 base + quench: -4.6..-4.8%
- block lengths up to 16 or 30: -3.5..-3.8%; more partner insertion / more blocks / no swaps: -3.3 / -3.3 / -3.9%
- best-of-k insertion with Metropolis acceptance: -3.3%
- symmetric proposals only: -3.9..-4.3% (correct equilibrium, slow climb)
- MH insertion + symmetric moves: -4.4%; with biased partner swaps/blocks kept: -3.3%
- biased proposals for the first 50% of the run, then MH insertion + symmetric moves: -2.8% (best variant, default)

## Late additions
- Tournament agent selection (2 random agents, move the one with the lower cached removal value, i.e. the weaker
  current edges): -2.95% -> -2.62% on the 8 dev instances (default in the final version). 3 candidates: -2.74%.
- Band-limited greedy start (at each position, among the first 12 available agents in Smith order, the best edge from
  the previous agent; EDF-feasibility kept): start score p03 17.4 -> 29.3 points, p10 3.5 -> 21.7, but the final result
  does not improve (-3.13%; with a colder start T0 = 0.2 base -3.73%): the anneal erases the greedy structure, and
  starting colder freezes it in.

## Referee

v3 (biased proposals for the first half, then MH insertion + symmetric moves; no tournament), default run, 68 jobs:
```
02 -2.552 +- 0.107   03 -2.462 +- 0.093   04 -1.529 +- 0.061   05 -0.721 +- 0.147   06 -2.942 +- 0.190
09 -1.389 +- 0.142   10 -8.933 +- 0.426   12 -0.338 +- 0.048   13 -1.305 +- 0.064   14 -2.213 +- 0.082
15 -3.748 +- 0.209   17 -2.227 +- 0.179   18 -1.024 +- 0.170   21 -0.503 +- 0.046   22 -1.499 +- 0.075
23 -9.188 +- 0.333   25 -0.613 +- 0.158
TOTAL -2.540 +- 0.313 (-8.1 se); both copies -2.582 +- 0.314; floors base2-base +0.047 +- 0.026, cand2-cand -0.036 +- 0.057
jobs where cand > base: 0/68; invalid 0; max user CPU 4.71 s; max RSS 10.9 MB
```
v2 (plain biased Metropolis), quick run, 17 jobs: TOTAL -2.970 +- 0.665. v1 quick: -3.241 +- 0.912.
`small` mode: v3 60 jobs, 0 invalid, -0.309 +- 0.101; final version 60 jobs, 0 invalid, -0.325 +- 0.098 (max CPU 4.71 s).

Final version (v3 + tournament agent selection; this is the committed default), default run, 68 jobs:
```
02 -2.448 +- 0.165   03 -2.459 +- 0.202   04 -1.593 +- 0.111   05 -0.655 +- 0.091   06 -3.117 +- 0.165
09 -1.142 +- 0.140   10 -8.564 +- 0.321   12 -0.238 +- 0.055   13 -1.193 +- 0.045   14 -2.455 +- 0.186
15 -3.404 +- 0.148   17 -2.454 +- 0.150   18 -0.916 +- 0.108   21 -0.429 +- 0.055   22 -1.508 +- 0.227
23 -8.783 +- 0.193   25 -0.462 +- 0.049
TOTAL -2.460 +- 0.302 (-8.2 se); both copies -2.496 +- 0.302; floors base2-base -0.033 +- 0.025, cand2-cand -0.104 +- 0.046
jobs where cand > base: 0/68; invalid 0 (all four arms); max user CPU 4.71 s; max RSS 10.9 MB
```

## Efficiency profile of the final version (p03 seed 1, N = 500, TL 4.75)

100.0M proposals in 4.67 s of annealing (21.4M/s; the plain biased mix without MH insertion and tournament runs at
about 30M/s, 140M per run). 177,638 accepted moves (0.18%). For comparison the baseline makes about 23M scans, each a
Boltzmann draw over ~25-100 legal positions, about 2.3% of which move (about 0.5M moves).

| phase (5% each) | T/base | cumulative proposals | acceptance | points of current state |
|---|---|---|---|---|
| 1 | 0.288 | 3.7M | 1.12% | 31.62 |
| 3 | 0.234 | 11.8M | 0.52% | 33.07 |
| 5 | 0.190 | 20.9M | 0.26% | 33.56 |
| 8 | 0.139 | 36.3M | 0.10% | 33.97 |
| 10 (switch to MH) | 0.113 | 47.5M | 0.05% | 34.06 |
| 14 | 0.075 | 68.1M | 0.07% | 34.08 |
| 17 | 0.055 | 84.0M | 0.011% | 34.10 |
| 20 | 0.040 | 100.0M | 0.005% | 34.10 (best 34.1008) |

Baseline on the same instance: 35.009 (start 17.40, 10% of its run already at the level fastsa reaches after 50%).
Acceptance per legal proposal by move type (whole run): partner insertion 1.62%, partner block 1.04%, near insertion
0.50%, partner swap 0.33%, near block / block exchange 0.14-0.15%, MH insertion 0.10%, near swap 0.08%.
Share of proposals that pass all constraint checks: insertion 42-59%, swap 50-78%, blocks 8-16%.

## Reproduce
- Build: `g++ -O2 -std=c++20 sol_fastsa.cpp`. Knobs (env, all optional): `FSA_TL` (4.75), `FSA_LOG=1|2` (stats,
  phases), `FSA_DIAG=1` (Boltzmann mass of insertion targets), `FSA_CHK=1` (full consistency check after every
  accepted move), `FSA_INIT=file` (start from an order), `FSA_TABS=T` + `FSA_SCHED=1` (fixed temperature),
  `FSA_AVG=1` (time-averaged F), move weights `FSA_PIN/PIP/PSN/PSP/PBN/PBP/PX/PIB/PIH`, `FSA_SWITCH`.
- Exactness test: `python3 mk_tiny.py 5 8 t8.txt 0.01 0.03` (script in the notes below) and `FSA_TABS=0.01 FSA_AVG=1
  FSA_SCHED=1 FSA_QF=0.0001 FSA_TL=1.5` with the move weights above.
