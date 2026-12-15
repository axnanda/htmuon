# fleet/mid: the mid family (judge tests 3, 4, 8, 16, 17, 21)

## Result

**`cf2291A/sol_mid.cpp`** (59,733 bytes) is `sol_g4.cpp` plus a cheap instance-statistics gate and four parameter overrides
that apply only when the gate fires. Every other family runs exactly as sol_g4: outputs were byte-identical to sol_g4 at a
fixed `MAXIT` on 55 non-mid instances (loose proxies, p05/p07/p09/p12/p13/p18/p20/p22/p25, tight, pinned, small, samples).

On fresh proxies (instance seeds 5-8, never used for selection) with solver seeds 11, 12 and 13, the paired comparison over
96 pairs gives:

**sol_mid vs sol_g4: +0.139% +/- 0.025 (5.6 se), 70 of 96 wins.** Each solver seed is positive (+0.179, +0.103, +0.134).
Every test family is positive:

| proxy | p03 | p03q (pinned) | p04 | p08 | p16 | p16q (pinned) | p17 | p21 |
|---|---|---|---|---|---|---|---|---|
| fresh, % | +0.30 | +0.38 | +0.08 | +0.07 | +0.03 | +0.09 | +0.11 | +0.06 |
| selection seeds 1-4, % | +0.22 | +0.56 | +0.06 | +0.08 | +0.05 | +0.08 | +0.16 | +0.08 |

On the selection seeds (32 files x 4 seeds, 128 pairs) the result was +0.162% +/- 0.023 (98/128 wins), so the fresh-seed
number shrank only slightly. The gain is almost entirely lower risk: on the fresh seeds dR/edge was -0.0020, dS/edge +0.02 and
dC/B -0.0001, the same pattern as longer runs.

Rough judge expectation, if the proxies carry over: test 3 (N=500, 3.3% pinned) about +0.3 to +0.4% (≈ +0.12 points). Tests
4, 8, 16, 17 and 21 about +0.03 to +0.1% each. The total is roughly +0.2 to +0.3 points on the 25-test set. This is a small
but solid gain. The family is close to converged (see the diagnosis below), so large gains were not available here.

### What changes inside the gate (`if(midF)` in sol_mid.cpp)

1. **Controller acceptance target A0 = 0.07** (g4: 0.03). With g4 the acceptance controller holds T at about 0.20·base from
   el = 0.05 to 0.87; the acceptance rate falls by itself as fast as the target does. With A0 = 0.07 the run starts at
   T ≈ 0.26·base and cools to 0.20 by mid-run, which makes it a real annealing phase.
2. **No skip moves** (skipRate 0, g4: 26/128 of single-agent heat-bath moves, or 128/128 when ≥2% of windows are tight).
   Instrumented: 98.4% of chosen skip moves are plain shifts, and only 1.6% actually hop an immovable agent (0.8% unpinned).
   Each skip move costs 2-3x an AVX2 insertion (a scalar scan of about 105 positions). A safety valve keeps g4's skip rate
   when ≥5% of the tightened windows have width ≤4 (heavier pinning than any mid test).
3. **No Metropolis moves** (PHB 82 / PHS 18 instead of 70 / 12 + 18% block exchange, 3-cycle, swap, reversal). In this family
   they used 7% of the CPU for about 0.5% of accepted moves and contributed nothing after el = 0.6.
4. **Memory bonus kept until 0.94** of the schedule (g4: removed at 0.87). This part is weak (about +0.03%, see below).

Env knobs `A0`, `PHB`, `PHS`, `SKIPRATE` still override. `MIDF=0/1` forces the gate off or on, which is useful for experiments.

### The gate (cheap, computed from the raw input before window tightening)

`midF = n >= 150 && 0.12 <= fullFrac <= 0.65 && 0.03 <= meanNarrowWidth/n <= 0.25 && 0.5 <= M/n <= 4 && (fullFrac >= 0.375 || SmithCost/B < 0.87)`

On the decoded judge parameters it fires on tests 3 (full 0.25, M/N 0.93, Smith/B 0.848), 4 (0.50, 1.14, 0.953), 8 (0.25,
3.04, 0.824), 16 (0.25, 1.16, 0.836, N≈202), 17 (0.50, 1.07, 0.941) and 21 (0.25, 3.09, 0.785). It stays off for:
- 9 and 22: Smith/B 0.906 and 0.891. These bind the budget on the judge (S/edge ≤ 71), which our proxies do not reproduce, so
  they are left to sol_g4 or the budget-family work. The margin on both sides of the 0.87 threshold is about 0.02.
- 5, 18 (M = 5N), 12 and 25 (M = 11N).
- 7 and 20 (n < 150).
- All loose tests (80% full windows).

The same decisions hold on all proxy seeds, and the gate is off for every instance of the local tight, pinned, main and small
sets.

## Diagnosis: what limits the score in this family

### Time headroom (sol_g4, SEED 1)

| proxy | 60 s vs 4.6 s | 300 s vs 4.6 s |
|---|---|---|
| p03 | +0.59, +0.85, +1.05, +0.93 (s1-s4) | +0.92, +1.03 |
| p03q (pinned) | +1.54, +1.17 | +2.17 |
| p04 | +0.19..+0.44 | +0.58 |
| p08 | +0.08..+0.19 | +0.20 (saturated) |
| p16 | +0.04..+0.25 | +0.15 |
| p16q (pinned) | | +0.50 |
| p17 | +0.46..+0.82 | +0.48 |
| p21 | +0.16..+0.33 | +0.17 (saturated) |

- 60 s over all 24 unpinned files: +0.388% +/- 0.059. Tests 8, 16 and 21 are converged: 65x the time gives only +0.15 to
  +0.2%. Tests 3 (especially in its pinned form), 4 and 17 have the headroom.
- Long runs gain mostly through lower R/edge (p03: 0.0956 -> 0.0877 at 300 s) and somewhat higher S/edge; C/B barely moves.
- Frontier on p03_s1: the minimum C/B under windows and precedence is 0.880 (Smith 0.848), and g4 reaches 0.905. With the
  cost ignored entirely, the solver reaches S/edge 88.5 (4.6 s) or 89.0 (60 s), against 88.1 in the cost-aware solution. So
  the gain is within about 1 S unit of its window-limited ceiling. The score here is mostly structural, and the remaining
  headroom is search.
- **Proxy fix: judge tests 3 and 16 have 3.3% pinned agents (probe5); proxies p03 and p16 have none.** `gen3p.py` (gen3 +
  `pin=`) makes p03q and p16q, which keep the same instance otherwise. Pinning costs g4 about 1-2% at 4.6 s, and the pinned
  form has by far the most headroom (+2.2% at 300 s). It also switches g4 into skipRate 128 (≥2% tight windows), a regime
  the unpinned proxies never exercised. Two independent 4.6 s runs place a third of the agents in different "rooms" between
  pins, so crossing a pin is not what blocks the search.

### Move statistics (instrumented g4, `mkinstr.py`)

- Cycles on p03_s1: linear AVX2 insertion (len 1-3) 50%, heat-bath swap 14%, skip insertion 12%, long segments 3%,
  Metropolis moves 7%. The Metropolis moves had about 0 accepted after el = 0.6.
- On p03q the skip insertion takes 45% of the cycles.
- Scans are already restricted to the feasible range (window slack, precedence, first blocker). Proposals of agents that
  cannot move at all are 0.7% (p08) to 3.4% (p03q) and are cheap. 43-47% of heat-bath proposals have no candidate above
  -14T; the rest mostly pick "stay", and about 2% move. The "O(N) scan is wasted" hypothesis is therefore false here. The
  waste is in the skip moves' scalar scans and in the Metropolis moves.
- Best-so-far stops improving at el ≈ 0.5 on p08 and is still improving at 0.85 on p03 and p03q.

## Screens (32 files = p03, p04, p08, p16, p17, p21, p03q, p16q × instance seeds 1-4; paired %, se)

vs sol_g4 (seeds 1-2 unless noted):
- A0 0.02 -0.177 ± 0.029; 0.05 +0.089 ± 0.024; 0.07 +0.085 ± 0.030 (seeds 3-4 +0.043 ± 0.026); 0.10 +0.070 ± 0.029.
  With the full config, A0 0.05 is -0.055 ± 0.026 and A0 0.10 is +0.003 ± 0.023 vs A0 0.07: a plateau at 0.07-0.15.
- A1 0.001 -0.093; 0.002 +0.006; 0.006 +0.062 (seeds 3-4 +0.029); 0.008 +0.007. A0 0.05 with A1 0.006 gave +0.065.

On top of A0 = 0.07 (vs A0 = 0.07):
- skip rate 0: +0.078 ± 0.028 (seeds 3-4 +0.092 ± 0.029).
- no Metropolis: +0.053 ± 0.021 (seeds 3-4 +0.022).
- bonus to 0.94: +0.047 ± 0.018 (seeds 3-4 +0.007).
- Combined: A0 + skip0 + no Metropolis = +0.184 / +0.138 vs g4; adding bonus to 0.94 (the chosen config) = +0.194 / +0.130.
  Bonus to 0.94 without no-Metropolis = +0.189.

## What did not help (negatives)

- Colder schedules: A1 0.001 (-0.09), A0 0.02 (-0.18). A warmer end on top of A0 0.07 (A1 0.008): -0.061 ± 0.017.
- Memory-bonus strength 0.45·base: -0.039; 0.2·base: -0.045. Presence threshold 0.3: +0.014. Bonus removed at 0.80: -0.031.
  g4's bonus parameters are already right for this family.
- Final quench 6% instead of 3%: -0.023.
- **Heat-bath non-adjacent segment swap** (new move, len 2-3, `mkv3.py`, exact feasibility, drift-free): +0.011 at 6% of
  iterations and -0.044 ± 0.023 at 12%. Not used.
- **Skip-scan distance cap** 48 (`mkv2.py`): +0.016 ± 0.023. Skip rate 64: +0.014. Both are superseded by skip rate 0.
- **AVX2 prefix for the skip move** (`mkv4.py`): scans the blocker-free prefix with filtInsR/filtInsL and continues
  scalar. Its candidate sets equal the scalar scan exactly (1M checks on p03q and p04), but it saves only 2.5% CPU because
  blockers sit close to the moving agent. Not used.
- Window-aware proposal bias: not needed. Only 0.7-3.4% of proposals pick an agent with zero range, and they are cheap.
- Final screen on top of the chosen config (vs the chosen config, seeds 1-2): heat-bath swap share 10%: -0.008; 24%:
  +0.035 ± 0.022 (not significant, not taken); LENMAX 10: -0.012; LENMAX 3: -0.003; tournament 64/128: -0.063 ± 0.027;
  A1 0.003: -0.022. The chosen config sits at a local optimum of these knobs.

## Gates on sol_mid.cpp

- Compiles with `g++ -O2 -std=c++20` and with `x86_64-w64-mingw32-g++ -O2 -std=c++20` (GCC 13). The Windows clock code is
  unchanged. The source is 59,733 bytes.
- Samples: s1 + s2 = 14.0714859355 + 0.1836316438 = 14.2551175793.
- Byte-identical to sol_g4 at a fixed MAXIT on 55 non-mid instances. On mid instances, identical to the screened knob build
  (`mid_v1` with the c2 env) at a fixed MAXIT.
- zero_or_invalid = 0 in every screen run (about 90 runs of 32 mid proxies) and in the fresh-seed runs.
- `benchp.sh` tight / pinned / small: zero_or_invalid = 0 (348.75 / 743.51 / 1662.33). With `MIDF=1` forcing the mid
  settings onto those sets, also 0 invalid.
- `stress.sh`-style runs (`stressb.sh`): 600 instances with n ≤ 14 at TL 0.03 and 200 with n ≤ 130 at TL 0.15. Both give
  0 bad, with and without `MIDF=1`.
- CPU time 4.58-4.59 s user + 0.01-0.02 s sys at N=500 (p03q, p03, p17), the same as sol_g4. Peak RSS is 15.5 MB.
- Reduced time (TL = 2.5, as on loaded judge machines): +0.191% +/- 0.037 vs sol_g4 at the same TL (47/64), so the change
  is robust to fewer iterations.

## Notes for the coordinator

- One commit on this branch (41fd27f) accidentally added run outputs and instances. The next commit untracks them (force push
  was not allowed). If you merge, squash or take only `sol_mid.cpp` and `fleet/mid/*`.
- sol_mid.cpp changes only parameters inside the gate. It composes with other family-specific work: apply its `midF` block
  and the gate to whatever the merged base is.

## What I would do next

- Pinned regime (judge test 3): it still has +2% headroom at 65x time. Everything that moved it was search dynamics (a hotter
  start, cheaper moves). A pinned-only A0 sweep (64 pairs) is flat for 0.07-0.15:
  +0.320, +0.281 and +0.318 vs g4, with p03q +0.55, so no separate pinned value is needed. A further idea is a faster replacement
  for single-agent hops: for example, hop candidates only beyond the first blocker, evaluated with precomputed room sums.
- Tests 8, 16 and 21 are converged within about 0.2% of what this annealer reaches in 300 s. Only a different algorithm could
  move them.
- Tests 9 and 22 were excluded deliberately. If the budget-bound worker produces faithful proxies, test whether the mid
  settings help there too.

## Files

`fleet/mid/`:
- Scripts: `NOTES.md` (chronological log), `decomp.py`, `cmp.py`, `screen.sh`, `queue.sh`, `showq.sh`, `q*.txt` (all
  screens), `mkinstr.py` (instrumentation), `mkv1..4.py` (knob prototypes, default = g4 at a fixed MAXIT), `mkmid2.py`
  (builds sol_mid.cpp from sol_g4.cpp), `gen3p.py` (pinned proxies), `mkfresh.sh`, `inst_stats.py`, `solcmp.py`,
  `rooms.py`, `variant_inst.py`, `validity.sh`, `stressb.sh`.
- Run outputs, instances and binaries are not committed. To regenerate: `SEEDS="1 2 3 4" proxy/mk.sh`, then
  `fleet/mid/mkfresh.sh 5 6 7 8` (fresh mid proxies). Pinned proxies: `gen3p.py ... pin=0.033` (commands are in
  `mkfresh.sh`; seeds 1-4 used the same arguments).
- Rebuild sol_mid: `python3 mkmid2.py ../../sol_g4.cpp ../../sol_mid.cpp A0=0.07 PHB=82 PHS=18 SKIP=0 FU=.06`
