# fleet/thin/sparse — sparse tests 10/23: restarts and exact re-linking at N = 500 — both NEGATIVE

**Question (orchestrator):** opt found trap instances at N ≤ 24 on the sparse family (test 10/23 type), where the move set stalls 2–9 % below the optimum. Can restarts/recombination, or a global re-linking operator, recover the sparse headroom at N = 500 within the judge's time?

**Answer: no, on both counts.**

- **Restarts lose heavily at the judge-equivalent budget.** Splitting the time into k independent anneals costs far more than best-of-k recovers: −0.52 % for 2 runs, −0.97 % for 3.
- **Exact ruin-and-recreate finds nothing at N = 500.** Removing 6–12 agents and reinserting them optimally (exact subset DP under windows and precedence) escapes most of opt's small traps. It finds no improvement at all on sol_merge's N = 500 sparse outputs, whether the ruin is confined to a ±20–40-position window or grown along S-links over the whole order.
- **The headroom is global.** bb2's best-known orders differ from sol_merge's outputs in about 290 of 500 agents and share only about half of the adjacent pairs.

On these tests only more effective search time reaches the better basins. The cheap operators below do not.

## Restarts and recombination (N = 500)

Setup:
- TL 4.0 on the current 2.3 GHz container ≈ judge 4.6 s (judge ≈ 1.0–1.2× the old 2.1 GHz containers, and this one is ≈ 1.26× faster than those).
- 40 concurrent pinned pairs per cell: proxy v2.1 p10 and p23, instance seeds 1–16 and 21–24, solver seed 41.
- A = sol_merge v3 with one run. B = the same build with `RUNS=k` (`mkrs.py`): the bonus memory and schedule are reset per run (without the reset, runs 2..k get no bonus), and the global best is kept.

| B | all (40 pairs) | test 10 | test 23 | wins |
|---|---|---|---|---|
| 2 independent half-length anneals | −0.519 ± 0.071 % | −0.59 | −0.45 | 7/40 |
| 3 independent anneals | −0.970 ± 0.062 % | −0.91 | −1.03 | 0/40 |
| 2 runs, the second restarted from the best order at schedule fraction 0.5 | −0.772 ± 0.075 % | −0.72 | −0.83 | 1/40 |
| 3 runs, the last one from the best at 0.5 (recombination) | −1.068 ± 0.083 % | −1.09 | −1.13 | 1/40 |

opt's small-N result ("best of 4 short runs beats one long run") does not carry over. At N = 500 and this budget the time curve is steep (test 10 gains about 1.9 % from judge 1.0 s to 4.6 s). The run-to-run spread is too narrow for best-of-k to pay for runs of 1/k the length.

## Exact ruin-and-recreate on opt's 68 stalled orders (N = 12–24)

`rr.cpp`: ruin k agents and keep the others in their relative order. A subset DP then reinserts the k agents optimally. It works over states (kept agents placed, set of ruined agents placed, last agent), uses the solver's linearised objective, and enforces windows and precedence exactly. The result is re-scored exactly (budget included) and kept only if it improves (descent).

**Oracle check:** with the ruin set = the agents outside the LCS of stalled and optimal order (2–11 agents), the DP recovers the exact optimum on all 68 stalled orders.

Up to 2000 tries per order, descent:

| ruin of k agents | random ruin: reached optimum | median tries | S-related ruin (seed + order neighbours + S partners): reached optimum | median tries |
|---|---|---|---|---|
| 4 | – | – | 21/68 | 41 |
| 6 | 36/68 | 72 | 38/68 | 43 |
| 8 | 50/68 | 53 | 52/68 (48/68 with another seed) | 34 |
| 10 | 55/68 | 16 | 53/68 | 12 |
| 12 | – | – | 65/68 | 8 |

At this size a ruin of 8–12 agents is a third to half of the instance, so random ruins do as well as related ones. The small traps are escapable by large-neighbourhood moves, but the test cannot tell whether the operator would scale.

## The same operator at N = 500 (`rr500.cpp`)

Windowed version: ruin K agents inside [a − W, a + W] around a random centre. Agents outside the window keep their positions, so the cost terms are exact. "rel" ruins grow along S-links. The start orders are sol_merge v3 outputs at TL 4.0 (seed 77) on p10/p23 s1–s4.

| ruin | budget | improvements found |
|---|---|---|
| K = 8, W = 20, random | 2 s, ~1,500 tries per order | 0 on 8 of 8 orders |
| K = 8, W = 20, S-related | 2 s | 1 accept on 1 of 8 orders (+0.036 %, p23_s3); 0 on the rest |
| K = 10–12, W = 30–40, random or related (p10_s1) | 4 s | 0 |
| K = 6 / 8, whole order (W = N), S-related, exact reinsertion anywhere | 6 s, 9,500 / 2,000 tries | 0 on p10_s1 and p23_s1 |

On every try the DP returned the current arrangement as optimal. The operator itself works: on the solver's start order (13.5 points) it gains +87 % in one second with 251 accepted moves. Even a 0.2 s sol_merge output is exact-optimal for 8-agent ruins inside ±20-position windows.

This extends plain's audit (no improving single, block, reversal, exchange, 3-opt or double-relocation move) and bb2's exact 16-position window DP to exact 6–12-agent re-linking with free reinsertion.

**Distance to the best-known orders** (bb2, 60–1200 s runs; claude/fleet-bb2 efa74d1):

| order | sol_merge TL 4.0 | best-known | agents that must move (N − LCS) | shared adjacent pairs |
|---|---|---|---|---|
| p10_s1 | 37.257 | 37.663 (+1.09 %) | 294 | 249/499 |
| p10_s2 | 36.799 | 37.349 (+1.49 %) | 302 | 246/499 |
| p23_s1 | 36.035 | 36.351 (+0.88 %) | 289 | 280/499 |
| p23_s2 | 36.257 | 36.493 (+0.65 %) | 276 | 273/499 |

A better basin is more than half the order away. That is consistent with the fleet's earlier finding that two independent runs share only about 31 % of their edges.

## Implications

- **Drop restarts and recombination for sparse tests at the judge's budget.**
- **Drop ruin-and-recreate / ejection-chain polishing of annealed orders.** The small-N traps are not representative of the N = 500 situation, where the solution is locally exact for neighbourhoods far larger than any practical move.
- **What could still matter is the anneal itself:** time (the judge budget is fixed), or a different dynamic that keeps the layout fluid longer at the same cost. The move-mix study (`../mix/RESULT.md`) found the current mix flat, including more long or segment moves early.

## Files

- `mkrs.py`: restart-study knobs on `sol_merge_full.cpp` (RUNS reset, recombination start, schedule offset). Byte-identical when unset.
- `rr.cpp` + `rrbatch.py`: exact ruin-and-recreate on opt's trap set (claude/fleet-rev 821190e, `fleet/opt/sparse_traps/set`). Results in `rrres/`.
- `rr500.cpp`: windowed / global exact ruin-and-recreate on full-size orders.
- `res_rs.jsonl`: restart pairs.
