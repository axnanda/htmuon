# pin — pinned agents (judge tests 3, 16, 7, 20): compartments, pin-crossing moves, and what actually helps

**Bottom line.**
- Pins cut the order into compartments. **The slow variable on pinned instances is the assignment of agents to compartments**, not
  reachability.
- On p03q, a 4.6 s run restricted to the compartments of a 60 s solution recovers the full 60 s quality. Restricted to a 4.6 s
  solution's compartments, it gains nothing.
- **Both requested new neighbourhoods were built exactly and validated, and both are neutral**:
  - pin-jumping segment insertion, which also covers blocked agents: −0.04 … +0.06%;
  - compartment-balanced exchange with heat-bath re-insertion: −0.02 … +0.01%.
- What helps is letting the assignment mix longer and faster:
  - no scalar skip insertions (throughput);
  - more heat-bath swaps;
  - swap candidates in another compartment sampled at 2T, decaying to T by 90% of the run.
- `sol_pin.cpp` (59,331 bytes) gates this to instances with ≥2% pinned agents and n ≥ 150. Against sol_g4 on *fresh* instances and
  seeds it gives **+0.271% ± 0.073 (3.7 se, 16/24 wins)**: p03q +0.57%, p16q −0.03%.
- **This lever is the same one sol_mid already pulls** with its warmer controller and no skip moves. On top of sol_mid,
  my additions measure +0.036% ± 0.025 and +0.015% ± 0.029, i.e. nothing. If sol_mid is merged, no pin-specific code is needed.

## 1. Proxies and method
- Pinned proxies: `gen3p.py` (gen3 + `pin=`, from branch claude/fleet-mid), run via `mkpin.sh`.

  | proxy | judge test | parameters | pinned |
  |---|---|---|---|
  | p03q | 3 | N=500 | 3.3% |
  | p16q | 16 | N=200 | 3.3% |
  | p07q | 7 | N=127 | 6.25% |
  | p20q | 20 | N=63 | 12.5% |

  Instance seeds 1–4 are for selection, 5–8 are fresh.
- The 0.42% "pinned" reading on judge tests 9, 18 and 22 is one step of the probe's 1/240 memory quantization, so probably noise.
- Paired A/B with simultaneous runs on neighbouring cores: `pair.sh`, from branch claude/fleet-loo, with a fix so it creates its
  output directory first. Selection uses 16 files × 3 seeds = 48 pairs.

## 2. Hypothesis check: which moves cross pins
Instrumented g4 (`g4_cc.cpp`), counting accepted moves that change an agent's compartment over one 4.6 s run, seed 1:

| move | p03q_s1 (17 pins) | p16q_s1 (8 pins) | p07q_s1 (10 pins) |
|---|---|---|---|
| heat-bath swap | **6,130** of 19,138 accepted (32%) | 6,915 of 31,431 | 40,702 of 128,260 |
| skip insertion (L=1, hops blocked agents) | 898 of 90,974 | 3,406 | 50,553 |
| linear insertion (only in-place reversal of a 3-segment centred on a pin) | 168 | 830 | 20,653 |
| Metropolis swap / 3-cycle / reversal | 20 / 3 / 0 | 22 / 4 / 8 | 265 / 39 / 147 |
| block exchange | 0 | 0 | 0 |

- **Single agents change compartment thousands of times per run.**
- **No segment of length ≥ 2 can be inserted across a pin.** That part of the hypothesis is right, but it is not what limits the
  search (section 4).
- Different runs put 25–31% of agents in different compartments. The 60 s solution is no closer to either 4.6 s solution than those
  two are to each other.

## 3. Diagnosis: freezing experiment (`freeze.py`, `cmpsol.py`)
- Method: g4 runs 4.6 s on p03q with every agent's window cut to the compartment it occupies in a reference solution. The result is
  scored on the original instance.
- 60 s vs 4.6 s on unrestricted p03q: +1.3% (s1) and +0.9% (s2), mostly through lower R/edge (0.092 vs 0.103).

| reference | s1 runs | s2 runs | unrestricted 4.6 s | 60 s |
|---|---|---|---|---|
| g4 **60 s** solution | **33.55 / 33.52** | **33.59 / 33.62** | s1 33.05–33.22, s2 33.36–33.39 | s1 33.57, s2 33.67 |
| another g4 4.6 s solution | 33.08 / 33.12 | 33.37 / 33.29 | same | same |

Given the good assignment, the order inside compartments is found in 4.6 s. Shrinking the search space alone does nothing. So the
assignment is what the long run improves.

## 4. New neighbourhoods (exact, validated)
Both moves are validated with GSCHK / XRCHK: every applied move is fully re-checked (permutation, windows, precedence, exact cost),
with 0 failures and 0 drift on all four families.

**(1)+(2) Generalized skip insertion for segments (`sol_pin_gskip.cpp`, `GSRATE`, `GSLM`, `GSD`).**
- The segment [a, a+L) moves by heat-bath to any destination in either direction.
- Free slots form a FIFO queue. An agent that cannot reach the front slot (pinned, at a window edge, or with a predecessor among the
  agents being jumped) stays in place, and the movers jump over it.
- Cost is exact: segment-vs-passed via prefix sums, plus each mover's jumps over blocked agents via running sums. Edge values are
  incremental.
- For L=1 it equals g4's skip insertion; with no blocked agents it equals linear insertion.

| variant vs g4 | Δ | se |
|---|---|---|
| GSRATE 32 (25% of L ≥ 2 insertions) | +0.056% | 0.028 |
| GSRATE 64 | −0.012% | |
| GSRATE 128 | +0.019% | |
| max L 3 | −0.015% | |
| max L 30 | −0.036% | |
| scan distance 60 | +0.051% | |
| scan distance 250 | −0.034% | |
| on top of skip rate 0 | +0.072% vs +0.077% without | |

**(3) Compartment-balanced exchange with re-insertion (`sol_pin_xr.cpp`, `XRRATE`).**
- Agent u from one compartment and w from the adjacent one swap compartments. Each is re-inserted at a heat-bath-chosen position in
  its new compartment.
- Edge, cost (exact pairwise order changes) and window/precedence ranges separate into a part depending only on w's slot and a part
  depending only on u's slot. So the joint heat-bath is an exact product of two O(compartment) scans, with "stay" included.

| variant vs g4 | Δ | se |
|---|---|---|
| rate 2% | −0.024% | 0.026 |
| rate 6% | +0.007% | |
| on top of skip 0 + swap share 24 | +0.070% / +0.095% vs +0.108–0.121% without | |

## 5. What helps (vs sol_g4, pinned selection set, 48 pairs)
| config | Δ | se | p03q |
|---|---|---|---|
| skip rate 26 (g4 uses 128 on these instances) | +0.040% | 0.033 | +0.18 |
| skip rate 0 | +0.077% | 0.034 | +0.34 |
| skip 0 + heat-bath swap share 24 (g4: 12) | +0.108 / +0.121% | 0.045 / 0.044 | +0.42 / +0.44 |
| + cross-compartment swap candidates at 1.5T | +0.155% | 0.044 | +0.57 |
| **+ at 2T decaying to T at el=0.9 (chosen)** | **+0.204%** (seeds 1–3), +0.089% (seeds 4–6) | 0.051 / 0.031 | +0.66 / +0.36 |
| + at 3T decaying | +0.146% | 0.047 | +0.52 |
| **chosen config, fresh instances 5–8 × seeds 11–13** (p03q, p16q) | **+0.271%** | **0.073** | **+0.57** (p16q −0.03) |

- p07q and p20q are ≈ 0 for everything; p20q is solved (identical scores).
- The final gate is therefore n ≥ 150. Without it, the gate also fired by chance on proxies p07_s2 and p20_s2, which have 2–3
  accidental l=r agents.

**On top of sol_mid** (A = sol_mid from claude/fleet-mid, B = sol_mid plus my additions via env vars, 48 pairs):
- two-temperature swaps: −0.009% ± 0.026;
- skip 0 + swap share 24: +0.036% ± 0.025;
- both: +0.015% ± 0.029.

sol_mid's gate covers p03q and p16q, and its warmer schedule already lets the assignment mix.

## 6. sol_pin.cpp
- sol_g4 plus 13 lines.
- Compartments are built from the raw input windows (l = r).
- Gate `pinF`: ≥ 2% pinned agents, n ≥ 150, and at least 2 compartments. When it fires: skip rate 0, swap share 24, and in the
  heat-bath swap every candidate in another compartment has its dF scaled by 1/xkC, with xkC = 2 → 1 linearly to el = 0.9.
- Env `PINF`, `XK`, `XKD`, `PHS`, `SKIPRATE` override.

Validity and neutrality:
- Byte-identical to sol_g4 at fixed MAXIT on unpinned instances (p02, p03, p20, c450_t99 checked). The gate is off on all 50 proxies,
  including p07_s2 and p20_s2, which were checked with MAXIT.
- zero_or_invalid = 0 on pinned (inst3: the gate fires on all 24, total 743.998), tight 16, small 49, and every A/B run (about 650
  runs).
- Samples s1 + s2 = 14.2551175793. Compiles with MinGW g++ 13.2.
- CPU 4.56–4.57 s user at N=400–500.

## 7. Negatives and next steps
- **Negative:** both new neighbourhoods, and every gskip/XR setting tried.
- **Redundant:** my positive config, once sol_mid is merged.
- If more is wanted on test 3 siblings, the target is the assignment itself:
  - a slower or hotter schedule for compartment-changing moves *within* sol_mid's schedule (e.g. XK on cross swaps with a later
    decay);
  - or a dedicated assignment phase (e.g. anneal on a coarse "agent→compartment" model with estimated edge values), then refine.
- The freezing experiment (`freeze.py`) is a cheap oracle for testing any such idea: it gives the size of the prize (≈ +1.3% on
  p03q_s1).
- Housekeeping: a first A/B attempt, before the pair.sh fix, wrote its outputs to `/A` and `/B` at the filesystem root of this
  container. Removing them was blocked by a safety check, so they are still there. They hold only `.out`/`.pts` files.
