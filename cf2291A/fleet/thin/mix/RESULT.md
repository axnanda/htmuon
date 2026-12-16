# fleet/thin/mix — move-mix reallocation study on sol_merge v3: NULL (the mix is on a flat optimum)

**Question (parent, after brief 2):** what is the marginal value of each move type per CPU second at the judge's operating point? Can a static or a two-phase reallocation of the move mix beat sol_merge v3?

**Answer: no.** Neither candidate beats sol_merge v3 on fresh seeds with the real controller:

| candidate | judge-equivalent TL, 128 pairs | 95 % interval | half budget, 64 pairs |
|---|---|---|---|
| best static mix | −0.010 ± 0.017 % | −0.04 to +0.02 % | −0.016 ± 0.025 % |
| best two-phase mix | −0.002 ± 0.021 % | −0.04 to +0.04 % | −0.011 ± 0.029 % |

Both pass all gates. **Neither should be submitted.**

Behind that, under temperature replay (no controller confound):
- No single-type reallocation from ×0.25 to ×2 of any move type, and no two-phase split at el = 0.6, changed the score by a replicable amount.
- Every screened cell stayed within ±0.12 % at 32 pairs.
- The apparent winners of the first screen did not replicate on fresh instance seeds.

At the current mix, the marginal value per CPU second is equal across move types to within noise, which is what an optimum looks like. This holds even for heat-bath swaps: they accept only 0.25 % of scans but use about 20 % of CPU, yet cutting them to a quarter or doubling them changes nothing. This agrees with worker tune's narrower screen (claude/fleet-tune: PHB/PHS/PCY/PLQ/LENMAX ±2 steps, under the controller, at ≤ 4.6 s), where every mix knob had effects ≤ 0.1 %.

## Setup

- **Base:** `sol_merge_full.cpp` / `sol_merge.cpp` v3 (claude/fleet-mid 9cdcb3e). `compact.py` reproduces `sol_merge.cpp` byte for byte from the readable build.
- **Study knobs** (`mkmix.py`, all env-gated; unset gives byte-identical output to v3 at fixed MAXIT, checked on 4 files):
  - `TDUMP` writes the controller's temperature trajectory: mean log(Tad/base) in 64 schedule bins, before the quench.
  - `TREPLAY` replays that trajectory open-loop for N ≥ 200 (log-linear between bin centres). The final quench and the restore of the best order are applied as usual.
  - `AOUT` writes per-bin iterations and accepted moves.
  - `MIXE` / `MIXL` / `MIXES`: weights for heat-bath insertion len 1 / len 2–3 / the long-segment draw / heat-bath swap / exact Metropolis moves. They multiply the base probabilities and are renormalised. MIXL takes over after el ≥ MIXES.
  - `TFREQL`: pickCut frequency after MIXES.
  - With all weights 1, the move-type selection frequencies match the base exactly.
  - The categories are defined at **selection**. pickCut then turns many short selections into longer segments, which is why the profile in `../RESULT.md` showed "long" insertions at 14–16 % of CPU while the long draw itself is only 2.5–5 % of selections. pickCut frequency (TFREQ 56 → 14/28/100) was screened as a sixth knob.
- **Instances:** proxy v2.1, built with pxb's `specs_v21.txt` (copied to `../specs_v21.txt`) and bb2's `fleet/pv2/mk.sh`.
  - Loose tests: 01 02 06 10 11 13 14 15 19 23. Mid tests: 03 04 08 16 17 21.
  - Instance seeds 1–2 for the screen, 3–4 for round 2 and the closed-loop pre-test, and 21–24 (never used before) for the confirmation.
- **Pairs:** A and B run at the same time on separate pinned cores, two pairs at a time, with the core order alternated per pair, the same file and the same solver seed (`prun.py`). The statistic is 100·ln(B/A) with its se (`ana.py`).
- **Operating point "J" (judge-equivalent):**
  - The container was restarted mid-study onto a 2.3 GHz Xeon, 1.18–1.33× faster per second on the same files (mean ≈ 1.26).
  - So J = TL 8.8 on the old 2.1 GHz container (the first 238 screen pairs) and TL 7.0 on the new one (everything after). Both correspond to the judge's 4.6 s.
  - "H" (half budget) = TL 3.65 on the new container, i.e. 4.6 on the old one.

## Replay validation

The replayed T/base trajectory matches the controller's (for example 0.200 vs 0.201 at el 0.1, 0.192 vs 0.193 at el 0.5). Without the controller's feedback, though, individual runs drift more: at a mismatched TL, one run froze to 0.05 % acceptance while a repeat stayed near 0.8 %.

Replay of each file's own dump vs the live controller, J, 32 pairs:

| | all | loose | mid |
|---|---|---|---|
| replay vs controller | −0.083 ± 0.042 | −0.125 ± 0.059 | −0.012 ± 0.052 |

Acceptance per iteration is 0.94× under replay. Replay is therefore a slightly worse but common reference for both arms. Deliverables were judged closed-loop only.

## Static screen (replay, J, instance seeds 1–2, 32 pairs per cell, % of log score)

| knob | ×0.25 | ×0.5 | ×2 |
|---|---|---|---|
| heat-bath len 1 | −0.110 ± 0.048 | +0.113 ± 0.049 | +0.027 ± 0.039 |
| heat-bath len 2–3 | −0.064 ± 0.050 | −0.032 ± 0.039 | +0.061 ± 0.043 |
| long-segment draw | −0.024 ± 0.028 | +0.026 ± 0.036 | +0.093 ± 0.044 |
| heat-bath swap | +0.024 ± 0.037 | +0.012 ± 0.037 | −0.024 ± 0.031 |
| exact moves | +0.033 ± 0.044 | −0.009 ± 0.036 | −0.023 ± 0.059 |
| pickCut frequency (14 / 28 / 100 %) | −0.044 ± 0.043 | −0.003 ± 0.037 | +0.007 ± 0.035 |

- **Null reference.** Mid tests have no exact moves (PHB + PHS = 100), so the mid half of the exact-move cells compares identical laws: +0.057 ± 0.031, −0.005 ± 0.037, −0.011 ± 0.040. Deviations up to 2 se are noise at this cell size.
- **Acceptance per iteration (B/A at the same T):**
  - len-1 ×0.5: 0.84; len-1 ×2: 1.14
  - swap ×2: 0.91; swap ×0.25: 1.12
  - long ×2: 0.98
  - Under the live controller each of these would shift T, which is the confound that replay removes.

## Round 2 (replay, J, fresh instance seeds 3–4, 32 pairs per cell)

Static cells:

| static cell | all | loose | mid |
|---|---|---|---|
| len-1 ×0.5 (replicating +0.113) | −0.031 ± 0.048 | | |
| long ×2 (replicating +0.093) | −0.025 ± 0.042 | | |
| len-1 ×0.5 + long ×2 | +0.027 ± 0.048 | +0.093 | −0.083 |
| len-1 ×0.5 + long ×4 | **+0.057 ± 0.035** | +0.104 ± 0.049 | −0.021 |

Two-phase cells, switch at el = 0.6:

| two-phase cell | all | loose | mid |
|---|---|---|---|
| (len-1 ×0.5, long ×2) early only | −0.001 ± 0.042 | | |
| (len-1 ×0.5, long ×2) late only | −0.061 ± 0.029 | | |
| long ×4 early, ×0.5 late | **+0.041 ± 0.036** | +0.025 | +0.066 |
| (len-1 ×0.5, long ×2) early, (len-1 ×0.5, long ×0.5) late | −0.061 ± 0.032 | −0.145 ± 0.038 | +0.079 |
| swaps ×0.25 early, ×2 late | −0.027 ± 0.046 | | −0.166 ± 0.073 |
| swaps ×2 early, ×0.25 late | +0.040 ± 0.041 | | |

The one robust effect is negative: cutting long draws late, together with fewer length-1 moves, hurts loose tests. That fits the other workers' finding that long relocations matter while the layout is fluid, but adding long moves early does not gain either.

**Acceptance ratios for retargeting the controller** (B/A per iteration, by schedule eighth):
- len-1 ×0.5 + long ×4: a steady 0.82–0.92 (loose and mid), so A0 and A1 were scaled by 0.85.
- long ×4 early / ×0.5 late: drifts from 0.97 to 0.54 on loose tests, so it was not retargeted.

## Closed-loop (live controller), A = sol_merge v3 compact, B = candidate compact

Pre-test on instance seeds 1–4, solver seeds 301–304, J, 64 pairs each:

| candidate | result |
|---|---|
| static, len-1 ×0.5 + long ×4 | −0.032 ± 0.029 |
| same, with A0/A1 × 0.85 | −0.020 ± 0.025 |
| two-phase, long ×4 / ×0.5 at 0.6 | −0.026 ± 0.029 |

The retargeted static mix was the better static variant, so it went to the confirmation.

**Confirmation** on fresh instance seeds 21–24, solver seeds 501–502 (J) and 601 (H):

| candidate | J, all (128 pairs) | J, loose | J, mid | H, all (64 pairs) |
|---|---|---|---|---|
| static: len-1 ×0.5, long ×4, A0/A1 ×0.85 | **−0.010 ± 0.017** | −0.005 ± 0.023 | −0.017 ± 0.024 | −0.016 ± 0.025 |
| two-phase: long ×4 for el < 0.6, ×0.5 after | **−0.002 ± 0.021** | −0.002 ± 0.030 | −0.002 ± 0.025 | −0.011 ± 0.029 |

## Gates (`gates.sh`, both candidates)

| gate | static | two-phase |
|---|---|---|
| size | 63,300 bytes | 63,379 bytes |
| MinGW g++ 13 `-O2 -std=gnu++20` | PE32+ built | PE32+ built |
| tight / pinned / small | 0 invalid (348.80 / 743.68 / 1662.42) | 0 invalid (348.83 / 743.36 / 1662.27) |
| samples | 14.2551175793 | 14.2551175793 |
| CPU (4 N=500 / N=450 files) | 4.60–4.61 s | 4.60–4.61 s |
| peak RSS | 14–15 MB | 14–15 MB |

They are valid builds, but there is no reason to upload either.

## What this means for the fleet

- **The move mix is not a lever at the judge's operating point.** Reallocation from ×0.25 to ×2, static or two-phase, is worth less than about 0.04 %.
- **Equal marginal value per CPU second is the optimum condition, and it holds.** So nobody should spend more time on PHB/PHS/PLQ/TFREQ-style tuning.
- **Swaps look wasteful but are not.** At 0.25 % acceptance and about 20 % of CPU, cutting them to a quarter or doubling them is neutral both under replay and in tune's screen. Their few accepted moves must be worth as much per CPU second as the other moves' many.
- **Use temperature replay with care.** It is the right tool for diagnosing confounds (it showed that the screen's apparent winners shifted acceptance by up to 16 %), but it loses about 0.08 % on its own and makes single runs drift. Deliverables have to be confirmed closed-loop.

## Files

- `mkmix.py`: study knobs on `sol_merge_full.cpp`.
- `mkdeliv.py`: bakes a mix (optionally two-phase and retargeted) into the readable build.
  - Static candidate: `python3 mkdeliv.py ../../../sol_merge_full.cpp OUT "0.5,1,4,1,1" - - 0.85 0.85`
  - Two-phase candidate: `... "1,1,4,1,1" "1,1,0.5,1,1" 0.6`
  - Then run `fleet/merge/compact.py`.
- `prun.py` (concurrent pair runner), `ana.py` (paired statistics by class), `accr.py` (acceptance ratio by schedule eighth), `genjobs.py` / `genconf.py` (job lists), `dumps.sh` (baseline TDUMP per file), `gates.sh`.
- Results: `res_s1.jsonl` (static screen + replay validation), `res_r2.jsonl` (round 2), `res_cl1.jsonl` (closed-loop pre-test), `res_conf.jsonl` (confirmation).
