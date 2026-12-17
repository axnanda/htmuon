# fleet/pt — equilibrium tempering instead of a cooling schedule: clean negative

**Bottom line.** Every tempering engine I built loses to sol_final on the large stand-in set, or is exactly neutral when
it only runs in the last 17% of the schedule. Neither coupled replicas (replica exchange) nor re-heating (sawtooth,
simulated tempering) recovers what splitting or re-heating costs. Referee (`ref.sh`, default mode, TL 4.75, 68 jobs, 0
invalid in every run, duplicate floors within 1 se):

| engine | referee gain % (cand − base) | both-copies estimate |
|---|---|---|
| A. parallel tempering K = 3 (from el 0.4) | **−0.357 ± 0.067 (−5.3 se)** | −0.347 ± 0.060 |
| A. parallel tempering K = 4 (from el 0.4) | **−0.359 ± 0.069 (−5.2 se)** | −0.341 ± 0.059 |
| A. parallel tempering K = 8 (from el 0.4) | **−0.278 ± 0.054 (−5.1 se)**; compact deliverable `sol_ptA.cpp`: −0.373 ± 0.064 (−5.8 se) | −0.269 ± 0.047; −0.359 ± 0.063 |
| A. parallel tempering K = 4, late (from el 0.8) | **+0.000 ± 0.021 (0.0 se)** | −0.007 ± 0.018 |
| B. sawtooth with measured melting, 4 cycles (from el 0.4) | **−0.140 ± 0.035 (−4.0 se)** | −0.153 ± 0.034 |

Logs: `refruns/`. No family is significantly positive for any variant. The constrained stand-ins (05 12 13 18 21 25)
sit at about 0 (±0.1, inside the per-family noise). The losses come from the families where the baseline is still
improving late in the run (23, 10, 17, 03, 15, 22, 04; see the mechanism section).

## Mechanism: the baseline is relaxation-limited, not barrier-limited

1. **The late run does not idle in one basin.** sol_final's acceptance controller keeps T almost flat (±20%, T/base
   0.15–0.25 by family, 0.09 on 13) from el ≈ 0.1 to 0.87 while acceptance falls from 2–4% to about 0.5%. The best order keeps
   improving after el 0.4 by 0.03% (13) up to 2.6% (23) (`diag/late_gain_s3.txt`, one baseline run per family).
2. **PT forfeits a fixed share of that late progress.** Per family, the PT referee loss (mean of K = 3, 4, 8) against
   the baseline's best-order gain after el 0.4 has Pearson r = −0.99 (Spearman −0.95); the loss is about 0.6 × the late gain:

   | family | baseline best-order gain after el 0.4 (%) | PT loss, referee mean K=3/4/8 (%) | measured-melting sawtooth (%) |
   |---|---|---|---|
   | 13 | 0.03 | +0.02 | +0.01 |
   | 12 | 0.07 | +0.02 | +0.02 |
   | 05 | 0.10 | −0.06 | +0.06 |
   | 25 | 0.15 | −0.05 | +0.05 |
   | 21 | 0.24 | +0.02 | −0.01 |
   | 14 | 0.24 | −0.13 | −0.11 |
   | 18 | 0.28 | +0.01 | +0.08 |
   | 02 | 0.38 | −0.11 | +0.05 |
   | 06 | 0.39 | −0.06 | −0.10 |
   | 09 | 0.64 | −0.15 | −0.20 |
   | 04 | 0.76 | −0.25 | −0.21 |
   | 22 | 0.76 | −0.42 | −0.31 |
   | 15 | 0.87 | −0.43 | −0.20 |
   | 03 | 0.94 | −0.45 | −0.32 |
   | 17 | 1.62 | −0.83 | −0.48 |
   | 10 | 2.07 | −1.23 | −0.07 |
   | 23 | 2.60 | −1.53 | −0.63 |

   Where the baseline has already converged by el 0.4, tempering is free; where it is still relaxing, tempering pays
   for each replica's shorter relaxation and gets nothing back. (Sawtooth: r = −0.78.)
3. **Coupling adds nothing measurable** (local screens, same 68 instances, seed 11): K = 4 ladder with exchanges −0.31,
   the same ladder with exchanges off −0.32, flat ladder (= 4 independent chains from the fork, best of 4) −0.39.
4. **Leaving the controller's temperature costs even without a split.** Simulated tempering (one chain random-walking on
   the K = 4 ladder) −0.34. Fixed sawtooth −0.21. Measured-melting sawtooth −0.11..−0.17 (the reheat melts only 20% of the
   edges). Single late reheat (one cycle from el 0.7) −0.01, late PT (from el 0.8) +0.01 / referee 0.000: the loss shrinks
   with the share of the run that is tempered and never turns positive.
5. **Exchange statistics.** With the ladder spanning 0.5..1.3 × T(fork), neighbours overlap only for rung ratios ~1.15
   (K ≈ 8); a diffusive round trip then needs ~K²/acceptance rounds, while the PT phase has 94–818 rounds. Round trips were
   zero in almost every run (table below).

## What I built

`sol_pt_full.cpp` = `sol_final_full.cpp` (claude/fleet-mid) plus the engines below, all behind env switches; with all
of them off it behaves as sol_final. Only the late-run temperature control is replaced. The kernel, moves, memory bonus,
gap60, loo, budget multiplier, startup and final quench are sol_final's.

**A. Parallel tempering / replica exchange (`PTK=K`).**
- At schedule fraction `PTS` (0.4) the single chain forks into K identical replicas on a geometric ladder
  `[PTLO, PTHI] × T(fork)`. The default 0.5..1.3 is the range sol_final's controller covers in its last 60%: flat until
  0.87, then down to ~0.5× in the final drop.
- Replicas run round-robin with `PTSW` sweeps (n moves) per slice. After every round, neighbour exchanges are attempted on
  alternating even/odd pairs and accepted with min(1, exp((β_s − β_{s+1})(F_{s+1} − F_s))). F is the annealer's own
  linearised objective: Σ V over the order's edges (memory bonus included) minus cost × invB × loo factor. The exchange is
  therefore exact for the Hamiltonian the kernel samples.
- Ladder adaptation (`PTAD`): every 16 rounds the log-spacings are rescaled ∝ (acceptance + 0.05)^0.5, with the ends fixed.
- Best-so-far: every feasible accepted move of any replica. This is a superset of the coldest replica.
- At 1 − qF (0.97) the coldest replica takes over and sol_final's final quench runs from the best order (controller
  restarted at the coldest rung).
- Replica state is the permutation plus its budget multiplier. Switch-in rebuilds positions, prefix sums, slack arrays,
  edge caches and precedence slots in O(n + m), about 10 µs. V/VT are shared, with the relabelling frozen at the fork.
  Verbose runs end with zero drift of G/E/C and zero layout mismatches.
- Memory bonus (`PTMEM`): 0 = sampled from whichever replica is on the coldest rung, 2 = frozen at the fork (better).
- Controls: `PTX=0` (same ladder, exchanges off), `PTLO=PTHI=1` (flat ladder), `PTCW=c` (coldest slot gets c× slice time).

**B. Re-heating on a single chain.**
- `SAW=C`: fixed sawtooth, C cycles from 1.6× down to 0.5× T(fork), between el 0.4 and 0.97.
- `SAWO=C`: sawtooth with a **measured** melting point. Each cycle stores the successor of every agent, heats
  (T × 1.005 per 256 moves) until fewer than `SAWOV` (80%) of those edges survive, then cools geometrically to `SAWL` × T(fork)
  (0.5) at the cycle end. Measured tops: 1.1–2.1 × T(fork), lowest in the first cycle.
- `ST=1/2` with `PTK=K`: simulated tempering, one chain random-walking on the PT ladder (±1 rung per slice), with weights
  from the running mean F per rung. ST=2 uses the current rung's mean only. ST=1 stalls at the cold end because the energy
  drifts (aging breaks the equilibrium weight estimate).

## Local screens (same 68 stand-ins as the referee, seed 11, q4 protocol: base + 3 arms at once, CPU clock)

| arm | gain % ± se |
|---|---|
| PT K=2, cold slot 3× time, ladder 0.7..1.5 | −0.243 ± 0.045 |
| PT K=3 (frozen memory) | −0.290 ± 0.051 |
| PT K=4 (frozen memory) | −0.314 ± 0.062 |
| PT K=4 (memory from cold rung) | −0.374 ± 0.068 |
| PT K=4, cold slot 3× time | −0.382 ± 0.066 |
| PT K=6 (frozen memory) | −0.331 ± 0.059 |
| PT K=8 (memory from cold rung) | −0.374 ± 0.063 |
| PT K=8, 1-sweep slices (4× more rounds) | −0.314 ± 0.066 |
| PT K=4 from el 0.8 (late) | +0.006 ± 0.027 |
| control: K=4 ladder, exchanges OFF | −0.315 ± 0.052 |
| control: K=4 flat ladder (= 4 independent chains from the fork) | −0.387 ± 0.075 |
| simulated tempering, K=4 ladder | −0.338 ± 0.057 |
| fixed sawtooth, 4 cycles | −0.209 ± 0.053 |
| measured-melting sawtooth, 2 / 4 / 8 cycles | −0.122 ± 0.039 / −0.107 ± 0.035 / −0.167 ± 0.038 |
| measured-melting sawtooth, 4 cycles, 90% overlap (shallower) | −0.149 ± 0.044 |
| one measured-melting reheat from el 0.7 | −0.011 ± 0.030 |

Per-family numbers: `screens/r*.txt`; arms: `screens/arms*.txt`. The score against K is flat within noise:
−0.24..−0.39 locally and −0.28..−0.36 at the referee for K = 2..8. No K comes close to 0.

## Exchange diagnostics (verbose traces, `diag/`)

Neighbour exchange acceptance with frozen memory, default ladder 0.5..1.3 × T(fork), 4 sweeps per slice, PT phase 2.7 s,
instances p02/p10/p17/p22 (s2):

| K | rung ratio | acceptance per neighbour pair | rounds in PT phase | round trips (all replicas) |
|---|---|---|---|---|
| 3 | 1.61 | 0.000 – 0.009 | 204 – 543 | 0 – 1 |
| 4 | 1.37 | 0.007 – 0.11 | 314 – 818 | 0 – 3 |
| 6 | 1.21 | 0.06 – 0.28 | 116 – 274 | 0 |
| 8 | 1.15 | 0.20 – 0.41 | 94 – 205 | 0 |

The acceptance matrix is flat across pairs after adaptation (example K = 8, p02: 0.39 0.41 0.36 0.38 0.37 0.41 0.36), so no
single rung is the bottleneck. With the memory sampled from the cold rung, p02 s1 reached 0.42–0.46 per pair and 113 round
trips (mean 21.6 rounds, `diag/memchk_*`), and the score was no better (−0.37 against −0.31 in the screens).

## Deliverables

- `sol_ptA.cpp` (63,790 bytes): design A, PT with K = 8 from el 0.4, frozen memory, adapted ladder, active for n ≥ 350
  only (sol_final below). Built by `mkdeliv.py` + `compact.py` from `sol_ptA_full.cpp`. Same engine as
  `sol_pt_full.cpp PTK=8 PTMEM=2`.
- `sol_ptB.cpp` (62,256 bytes): design B, measured-melting sawtooth, 4 cycles from el 0.4, n ≥ 350 only.
- Both are under 64,000 bytes without removing anything. Nothing was deleted. Both are above the 60,000 in TOURNAMENT.md,
  as sol_final itself (61,608) is. Both compile with plain g++ (C++20; the `_WIN32` clock code is unchanged). Samples sum to
  14.2551175793 and N = 1 prints `1`. Referee `small` mode: see the validity section.
- Neither should be submitted: both lose.

## Validity

- `ref.sh sol_ptA.cpp small` (20 small, 16 tight-budget, 24 pinned/narrow-window instances): 0 invalid in all arms, max
  user CPU 4.74 s, 15.5 MB; −0.029 ± 0.016 against sol_final (it is sol_final below n = 350).
- `ref.sh sol_ptB.cpp small`: 0 invalid, max user CPU 4.75 s, 15.4 MB; −0.003 ± 0.010.
- `ref.sh sol_ptA.cpp` (default, the compact deliverable itself): **−0.373 ± 0.064 (−5.8 se)**, 0 invalid. This agrees with
  the readable build's K = 8 run (−0.278 ± 0.054) within 1.1 se, so the deliverable is the engine that was measured.

## Mechanism probe at TL 20 s (not a result: wrong budget, 17 jobs, local q4)

PT K = 8 (frozen memory, same ladder) against sol_final, both at TL 20 s CPU: −0.324 ± 0.104 (first copies), −0.383 ± 0.126
(both copies), duplicate floor +0.046 ± 0.038 (`screens/r_tl20.txt`). With 4.2× the time the replicas still lose about the
same. A 4× faster kernel would not make replica exchange pay at n = 400–500 either.

## What I would not do again / what is left

- Do not retry replica exchange, population or re-heating variants of this annealer at this budget. The per-family
  relation in the mechanism section predicts their loss from the baseline's own late gain, and the controls show the
  coupling is worth 0.
- The only regime where tempering is free is where the baseline has already converged (13, 12, 05, 25, 21, 18), and there
  it gains nothing either.
- Tempering would need each replica to relax within 1/K of the late phase. At TL 20 s that is still not the case. The
  temperature control is not where the gap to the leaders is.
