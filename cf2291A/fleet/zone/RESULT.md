# fleet/zone: zone / region annealing for large N — clean negative

Engine family: exploit the quasi one-dimensional structure at N = 350..502 (regions far apart in the order are nearly
independent) with (A) zone annealing, (B) region-adaptive temperature, (C) region effort allocation, plus (D) a moving
freeze front. All are env-gated variants of `sol_final` (fleet-mid 878a446) in `zone.cpp` (readable, not size-reduced);
with no zone env set it runs the same algorithm as sol_final.

**Bottom line: no member of the family beats sol_final at TL 4.75. All are null or negative.** The premise fails
twice: the long-run gain is spread along the whole chain, not concentrated in a few windows. And time spent re-annealing
windows (even with exact keep-best acceptance) is worth at most the same time given to the global anneal.

## Setup
- Instances: pv3 stand-ins (fleet-mid `fleet/merge/pv3`, copied to `pv3/`) for the 17 large tests 02 03 04 05 06 09 10
  12 13 14 15 17 18 21 22 23 25, seeds s1-s4 (68 files).
- Referee: `claude/fleet-ref` `ref.py`, run on a local copy (1558aca; the later commits change only the busy check and
  small-mode printing). The official `inst/` (2a85fb6) is md5-identical to these pv3 files (checked p03_s1, p13_s4), and its
  `base/sol_final.cpp` is byte-identical. The runs are therefore equivalent to official referee runs (same seeds 1001...).
  - Why a local copy: until 2a85fb6 the branch had no `inst/*.txt.xz` and no `base/sol_final.cpp` (`cf2291A/.gitignore`
    matches `inst/` and `sol_*`).
  - The copy uses the 68 pv3 files above and base = sol_final 878a446 with wallSlack=100 (CPU clock).
  - The candidate is `zone.cpp` with wallSlack=100, configured with `CAND_ENV`.
  - Protocol: 4 arms at once (base, cand, base2, cand2), one per core, TL 4.75.
  - Gains are 100·ln(cand/base) in %, ± se. §4 gives both the first pair ("gain% cand-base", the number the referee README
    says to report) and the 2+2-arm estimate.
  - quick = 17 jobs (s1), default = 68 jobs (s1-s4).
- Premise experiments use `run.py` (3 parallel jobs) and `ana.py` (paired % ± se), and `prof.py` for local profiles.

## 1. Premise: is the 4.75 s → 5 min gain localized?
`prof.py` computes a linearized local score density along positions. The edge terms are S/(Q+G) − 0.002·R. The cost
inversion excess over the Smith order is (O_i·pin_j − O_j·pin_i)/B per inverted pair, attributed half to each agent's
position. It then compares two orders in 50-position windows (`runs/short`, `runs/long` hold the solutions).

| instance | pair | total gain | windows with gain | per-window mean / sd | top-3 of 10 windows | shared edges | displacement median / p90 |
|---|---|---|---|---|---|---|---|
| p03 (mid) | short s1 → 5 min | +1.163% | 14/19 | +0.121 / 0.135 | +0.804 | 0.33 | 9 / 53 |
| p03 | short s2 → 5 min | +0.984% | 18/19 | +0.096 / 0.070 | +0.511 | 0.40 | 7 / 45 |
| p06 (loose, sym S) | short s1 → 5 min | +0.413% | 12/19 | +0.041 / 0.099 | +0.271 | 0.53 | 12 / 59 |
| p06 | short s2 → 5 min | +0.513% | 12/19 | +0.044 / 0.164 | +0.781 | 0.48 | 14 / 64 |
| p14 (loose) | short s1 → 5 min | +0.371% | 9/15 | +0.038 / 0.110 | +0.450 | 0.52 | 9 / 56 |
| p14 | short s2 → 5 min | +0.467% | 10/15 | +0.052 / 0.102 | +0.403 | 0.56 | 7 / 53 |
| p03 | short s1 → short s2 | +0.179% | 10/19 | +0.024 / 0.120 | | 0.39 | 9 / 45 |
| p06 | short s1 → short s2 | −0.100% | 7/19 | −0.003 / 0.135 | | 0.45 | 12 / 61 |
| p14 | short s1 → short s2 | −0.096% | 7/15 | −0.015 / 0.126 | | 0.48 | 10 / 80 |

- On p03 the 5-min gain is a fairly uniform shift: every 50-window gains 0.04-0.19% in the s2 pair.
- On p06/p14 the per-window mean shift (+0.04-0.05%) is a third of the per-window noise. That noise has the same size as
  the difference between two 4.75 s runs (sd 0.12-0.135%).
- The "top-3 windows" share is large only because it picks up that noise.
- Short vs long differ about as much as two short runs do: shared edges 0.33-0.56 vs 0.39-0.48, median displacement
  7-14 in both cases.
- **The gain is not localized.**

## 2. Premise: what is window time worth? (marginal test)
The first 4.75 s is a full sol_final anneal (ZF=0.5 at TL 9.5). The next 4.75 s goes either to more global annealing (b950)
or to the zone phase:
- windows of ZW positions, stride ZW/2, swept along the chain;
- origins inside the window; destinations clamped to the window (fixed agent set, so the score change is exactly
  local), or not clamped (ZX=1);
- temperature geometric from ZTH·base to ZTC·base over each window's slot;
- at the window end the best state seen is kept, which is exact keep-best.

Runs: p03 p06 p14 p13 p10 p18 (s1) × seeds 1,2 = 12 pairs.

| arm (TL 9.5) | vs b950 (9.5 s global) |
|---|---|
| b475 (plain 4.75 s) | −0.162 ± 0.071 |
| fixed set, W80, ZTH 0.1 → 0.03 | −0.012 ± 0.057 |
| fixed set, W80, ZTH 0.2 → 0.03 | −0.085 ± 0.074 |
| fixed set, W80, ZTH 0.05 → 0.02 | −0.169 ± 0.050 |
| fixed set, W120, ZTH 0.07 → 0.02 | −0.136 ± 0.050 |
| fixed set, W40, ZTH 0.1 → 0.03 | −0.051 ± 0.039 |
| fixed set, W80, 3 passes | −0.091 ± 0.056 |
| open boundaries, W80, ZTH 0.1 | +0.020 ± 0.076 |
| open boundaries, W120, ZTH 0.15 | +0.033 ± 0.056 |

Window time is worth at most what the same time is worth in the global anneal; most schedules are worth less. Cold
re-heats find almost nothing. From a finished 4.75 s order at ZTH 0.1, 0.09% of 20M proposals are accepted and no window
improves. Hot re-heats destroy more than the window's short re-anneal recovers.

## 2b. Premise: how much of the 5-min gain do the K worst windows recover? (oracle)
Setup:
- Start: the 4.75 s order (seed 1), loaded with INIT.
- Windows: the K = 3 windows of 50 positions where the 5-min order is locally best (oracle, from `prof.py`), against the 3
  windows where it is not (control).
- Effort: 2 s per window, about 12M proposals for 50 agents, so 240k per agent, 7× what the global 4.75 s run gives
  each agent.
- ZTH 0.2 → 0.03, exact keep-best. Seeds 1 and 2. `runs/p5.tsv`.

| instance | 5-min gain | oracle top-3 share (profile) | re-anneal oracle windows, fixed set | open boundaries | control windows |
|---|---|---|---|---|---|
| p03 | +1.163% | +0.804% | **+0.056%** (both seeds identical) | +0.017 / 0.000 | 0.000 |
| p06 | +0.413% | +0.271% | **0.000** | 0.000 | 0.000 |
| p14 | +0.371% | +0.450% | **0.000** | 0.000 | 0.000 |

- On p06/p14 the re-annealed windows return to exactly the starting arrangement after 200-300k accepted moves, with the
  same score at ZTH 0.3.
- On p03, ZTH 0.2 and 0.5 reach the same improved values: window [251,300] +0.038%, window [151,200] +0.018%.
- So the 4.75 s order is already at (or within 0.04% of) the optimum arrangement of each window's agent set.
- Wider windows do not help either. W = 150 on p03 (oracle: +0.58%, +0.31%, +0.22% in the three windows), 2 s each, ZTH
  0.25: the re-anneal ends 0.01-0.04% below the 4.75 s order and never beats it.
- Agent-set overlap per window is the same between a short and the long run as between two short runs, so every run
  settles on a different agent-to-window assignment:

  | W | short1-long | short2-long | short1-short2 |
  |---|---|---|---|
  | 50 | 0.66-0.70 | 0.61-0.74 | 0.63-0.71 |
  | 150 | 0.82-0.86 | 0.84-0.87 | 0.83-0.86 |
- **The 5-min gain is in which agents sit in which part of the chain (scale ≥ 50-150 positions), not in local
  arrangement.** Window-restricted moves cannot change that assignment, and the global anneal changes it only with time.

## 3. Uneven freezing along the chain (new fact)
Per-region acceptance in sol_final, 10 position regions, VERB=1 RI=1:
- From el ≈ 0.4 on, 30-60% of the chain is frozen (acceptance 0.00-0.1% per proposal). At the same time other regions
  still accept 2-4%.
  - p13 at el 0.5: regions 2-7 at 0.01-0.2%, regions 8-9 at 3-4%.
  - p06: regions 6-9 at 0.02-0.18%.
  - p03: regions 5-8 at 0.00-0.11%.
- The global acceptance controller keeps the target rate by heating the fluid regions. On p06, T/base rises from 0.13 to
  0.22 over the run.

This is the effect B and C were meant to exploit. Equalizing acceptance across regions needs only multipliers of 0.4-1.6
(RT=1 verbose), and it changes nothing in the score (below).

## 4. Referee results (TL 4.75)

| variant | env | mode | 2+2 arms | gain % cand−base (number to report) |
|---|---|---|---|---|
| A zone, fixed set W80/40, 30% of time | ZF=0.7 ZTH=0.1 | quick | −0.151 ± 0.041 | −0.217 ± 0.056 |
| A zone as windowed quench, 10% of time | ZF=0.9 ZTH=0.05 ZTC=0.02 | quick | −0.035 ± 0.028 | −0.047 ± 0.041 |
| A zone, same | same | default | **−0.041 ± 0.020** | −0.027 ± 0.027 (29/68 jobs cand > base) |
| A zone, open boundaries W120 | ZF=0.7 ZX=1 ZTH=0.15 ZW=120 ZS=60 | quick | −0.097 ± 0.026 | −0.088 ± 0.046 |
| B region T (equalize acceptance), step counting | RT=1 | quick | −0.029 ± 0.032 | −0.009 ± 0.074 |
| B region T, step counting | RT=1 | default | **−0.029 ± 0.018** | −0.015 ± 0.026 |
| B region T, smooth across regions, light counting | RT=2 | quick | −0.033 ± 0.045 | −0.032 ± 0.039 |
| B, same | RT=2 | default | **−0.052 ± 0.016** | −0.058 ± 0.024 (26/68) |
| C origins ∝ region acceptance | RC=1 | quick | −0.037 ± 0.036 | −0.063 ± 0.035 |
| C origins ∝ region improvement rate | RC=2 | quick | −0.068 ± 0.039 | −0.067 ± 0.054 |
| D moving freeze front | RF=0.7 RFW=40 | quick | −0.455 ± 0.094 | −0.492 ± 0.122 |

0 invalid outputs in every run. Max CPU 4.75 s. RSS ≤ 16 MB. Duplicate floors were within ±0.06.
RT=1 and RC carry about 4.5% per-iteration overhead from counting, about −0.025% (`MAXIT=8e6` p03: 1.67 s vs 1.60 s).
RT=2 counts cheaply and still reads −0.052 ± 0.016. B is null or slightly negative.

Per family (2+2 column), nothing is positive beyond 2 se in either default run; the largest is B 02 at 1.7 se, one of 17 families.
- A ZF 0.9: 14 +0.10 ± 0.11, 06 +0.06 ± 0.10, 04 +0.05 ± 0.06; 02 −0.10 ± 0.02 and 15 −0.20 ± 0.07 are clearly negative.
- B RT=1: 10 +0.15 ± 0.10, 15 +0.09 ± 0.07, 02 +0.07 ± 0.04; 09 −0.18 ± 0.05, 03 −0.18 ± 0.10, 17 −0.16 ± 0.05.
- No family or N range has a partial win to claim.

## What failed and why
Measured:
- A spends part of the budget on windows instead of the global schedule. Window time is worth at most global time (§2),
  and the window arrangement is already optimal for its agent set (§2b).
  - So A loses, and loses more as the zone share grows (2+2): ZF 0.9 −0.035 / −0.041, ZF 0.7 −0.10 to −0.15.
  - The fixed-set restriction gives about +15% iterations through shorter scans (p03: 28.8M vs 25.1M), which is not
    enough (one run each).
- D: freezing the chain front to back is strongly negative.

Explanations (not measured separately):
- A: exact keep-best per window cannot harvest the 0.12% per-window run-to-run noise. That noise comes with different
  agent sets, and a fixed set leaves almost no room (§2b).
- B: equalizing per-region acceptance removes the frozen/fluid split but not the quality limit. That limit appears to be
  the per-agent effort, which B neither adds to nor uses better.
- C: moving proposals from frozen to fluid regions probably removes rare but useful acceptances in frozen regions: their
  dF per proposal is small but positive late in the run. The fluid regions fluctuate around zero dF per proposal, so more
  proposals there buy nothing. Improvement-rate weights (RC=2) are noisy: the sign alternates between neighbouring
  regions because gains are attributed to the origin.

## What I would do next (not in this family)
§2b says the large-N gap is in the coarse agent-to-region assignment (about 30% of each 50-window's agents differ between
any two runs), while local order saturates within 4.75 s. A large-N engine would therefore need moves or a representation
that changes the assignment cheaply. Local polish of any kind (windows, DP, per-region T) has nothing left to find.
Coarse-layout shortcuts (asg, vote) and long-range exchanges are already closed, so I have no concrete candidate.

## Files
- `zone.cpp`: sol_final plus the env-gated variants.
  - A: ZF ZW ZS ZP ZTH ZTC ZX ZN, plus INIT/ZLIST for premise runs.
  - B: RT RN RG RM RW.
  - C: RC RCG RCF RCS RCE.
  - D: RF RFW RFP.
  - RI: per-region verbose statistics.
- `prof.py`: local profile comparison of two orders. `run.py` / `ana.py`: paired runner and analysis.
- `runs/*.tsv`: premise run data (p2: extra time; p3, p4: zone schedules at the margin).
- `pv3/`: generator copy.
