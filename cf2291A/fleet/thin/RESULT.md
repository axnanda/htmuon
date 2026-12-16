# fleet/thin — brief 2 "exact thinned heat-bath": NO-GO (kill criterion met)

**Verdict.** The thinned heat-bath does not pay on this solver and these instances. No solver change is proposed.

- **Kill criterion met.** In shadow mode the skip fraction is far below the brief's go line (≥ 85 % at el = 0.2, 0.5, 0.8). For length 1 the whole-run average is 65–71 % with the optimistic bound and 46–55 % with the rigorous one; lengths 2 and 3 are lower. That is below the brief's kill line (70 %).
- **The bound is not the problem.** Among the cached bounds that are still valid it skips about 93 % of scans. What limits skipping is that agents' environments change too fast between two scans of the same agent.
- **Keeping the bounds current costs as much as it saves.** On loose tests every new gap falls inside the scan range of almost every agent, so each accepted move needs about 1,300–2,000 exact bound updates. That costs roughly the CPU that skipping would save, before counting the half of the CPU that this scheme does not touch at all (heat-bath swaps, long segments, exact moves).

Base: `sol_merge_full.cpp` v2 (claude/fleet-mid 90913ac, merged into this branch). Instances: proxy v2 (`fleet/pv2/mk.sh`, from claude/fleet-bb2), solver seed 1, normal TL 4.6 s iteration counts. Container: 4 × Xeon 2.1 GHz.

## Step 0: CPU share by move type

Method: `tools/mkprof2.py`, a SIGPROF sampling profiler. The current move type is stored in a variable that the signal handler reads, so the iteration count is unchanged (19.4 M vs 19.6 M uninstrumented). An earlier rdtsc version cost about 300 cycles per iteration on this VM and was dropped.

| move type | p01 (N=319) | p02 (400) | p06 (500) | accept rate per scan |
|---|---|---|---|---|
| heat-bath insertion, len 1 | 20.5 % | 20.7 % | 22.6 % | 2.7–3.4 % |
| heat-bath insertion, len 2–3 | 33.3 % | 29.6 % | 26.6 % | 1.6–1.8 % |
| heat-bath insertion, long (len > 3) | 14.0 % | 16.2 % | 15.9 % | 0.9 % |
| heat-bath swap | 16.7 % | 17.7 % | 21.8 % | 0.23–0.28 % |
| exact (Metropolis) moves, 5 kinds | 8.5 % | 8.1 % | 8.6 % | ≤ 0.06 % |
| rng / dispatch / controller | 7.2 % | 7.8 % | 5.4 % | |

Inside a len-1 scan the time splits as:

| part of a len-1 scan | share |
|---|---|
| rng + tournament | 4–7 % |
| pickCut | 12–20 % |
| precBounds | 3–9 % |
| the scan itself | 52–69 % |
| sampling | 5–8 % |
| applying the move | 4–7 % |

**Consequence:** length-1 insertion is under 50 % of CPU, so the shadow test had to cover lengths 2–3 as well (brief, step 0). Even a perfect thinning of lengths 1–3 leaves swaps, long segments and exact moves (about 47 % of CPU) untouched.

## Scan geometry (`tools/mkrange.py`, `tools/mkdist.py`; logs in `logs/`)

**The scan range is not "30–60 positions".** The tables below are for length-1 scans.

| | p01 | p06 | p03 (mid) | p12 (constrained) |
|---|---|---|---|---|
| mean legal gaps per side | 45 | 76 | 12 | 5 |
| sides with ≥ 64 legal gaps | 24 % | 43 % | 0.6 % | 0 % |
| sides with ≥ 128 legal gaps | 8 % | 20 % | 0 % | 0 % |

What stops the scan on each side (right / left):

| limit | p01 | p06 | p03 (mid) | p12 (constrained) |
|---|---|---|---|---|
| own precedence partner | 33 / 26 % | 29 / 31 % | 6 / 7 % | 78 / 74 % |
| end of the order | 18 / 19 % | 19 / 30 % | 1 / 4 % | 1 / 2 % |
| own window | 16 / 16 % | 16 / 16 % | 29 / 33 % | 9 / 12 % |
| third-party window wall | 33 / 39 % | 36 / 23 % | 63 / 57 % | 12 / 12 % |

**Far moves matter on loose N = 500 tests.** Share of the len-1 move probability by distance |q − a|:

| distance | p01 | p06 | p15 | p03 |
|---|---|---|---|---|
| < 32 | 67 % | 55 % | 46 % | 92 % |
| 32–63 | 24 % | 23 % | 21 % | 8 % |
| 64–127 | 8 % | 18 % | 21 % | 0.4 % |
| ≥ 128 | 0.4 % | 3.6 % | 12 % | 0 % |

The chosen-move distances match these weights. A distance cap would therefore change the chain on the big loose tests; it is not a near-exact speed-up.

**Move probability per scan.** For length 1: 60 % of scans have P(move) < 1e-4, 33–43 % have no candidate above −14T, and the mean P is 3.1–3.5 %. Lengths 2 and 3 have mean P of 0.8–2.6 %.

**Cost drift per event.** The pairwise term |O_x pin_y − O_y pin_x|/B/T has a mean of 0.12 (p01), 0.08 (p06) and 0.36 (p03). On loose tests 99 % of values are below 1.

## Step 1: shadow mode (`tools/mkshadow.py` + `tools/shadow_block.cpp`)

One cached bound per (first agent f, length L ∈ {1, 2, 3}). For L ≥ 2 the entry is keyed by its contents and covers both orientations plus the in-place reversal.

With g = the segment's removal value (recomputed exactly at every check) and z = dF + g:

```
S ≤ exp((M + drift + shift − g)/T) · A,   A = Σ_gaps exp((z − M)/Tref),   P(move) ≤ 1.02·S/(1+S)
```

- **Refresh at every full scan.** M = max(z over candidates, g + cut). A = Σ over candidates plus (legal gaps − candidates)·exp((g + cut − M)/Tref). Tref = 1.25·T.
  - The bound stays valid for any T ≤ Tref because z − M ≤ 0, so no reset is needed when T drops.
  - The factor 1.02 covers the quantization of exptab (±0.4 % per weight, ≤ 0.8 % on P).
- **Cost-weight changes** (invB, which loo's λ schedule changes) are covered by stored extremes of raw ct: shift = cpos·(ib_ref − ib) or cneg·(ib − ib_ref).
- **Cacheable only when the budget cannot exclude a gap:** overNow, or slackB ≥ the largest possible |ct|.
- **Every new adjacent pair is added exactly** to every live entry after every accepted move of every type. Destroyed gaps are never subtracted.
  - For a segment move, the new pairs are the closure at the old place, the two new boundaries, and the segment's internal pairs.
  - For a swap, the four new pairs.
  - For exact moves (a generic span), all pairs in the span.
- **Signed cost drift**, with c = (O(s)·PIN(e) − O(e)·PIN(s))·invB (derivation in `shadow_block.cpp`):
  - when a segment s moves in direction dir, entries outside the span get max(0, dir·c);
  - entries jumped over get max(0, −dir·c);
  - for swaps the corresponding pairwise form is used.
- **Invalidation:** the moved agents, the Hasse partners of moved agents (their legal range may grow), entries whose contents change, and every rebuildV (5 % marks, bonus refresh, invQG drift).
- **"rig" adds two invalidations:**
  - an entry limited by a third-party window wall dies when the wall agent lies in a move's span;
  - an entry limited by a wall or its own window dies when its agent is jumped over, because its absolute position shifts.

  "opt" ignores both. That is optimistic: those walls can vanish without being accounted for.

### Results

Whole run, with el = 0.2 / 0.5 / 0.8 in brackets. Violation mass is Σ max(0, P − U) / Σ P.

| proxy | length | skip, opt | skip, rig | violation mass, opt | violation mass, rig |
|---|---|---|---|---|---|
| p01 | 1 | 0.71 (0.48 / 0.74 / 0.86) | 0.55 (0.33 / 0.56 / 0.72) | 0.33 % | 0.00 % |
| p01 | 2 | 0.50 (0.25 / 0.49 / 0.69) | 0.38 | 0.33 % | 0.01 % |
| p01 | 3 | 0.45 (0.21 / 0.42 / 0.63) | 0.36 | 0.13 % | 0.01 % |
| p06 | 1 | 0.65 (0.44 / 0.67 / 0.84) | 0.46 (0.29 / 0.46 / 0.62) | 0.50 % | 0.01 % |
| p06 | 2 | 0.45 | 0.30 | 0.25 % | 0.02 % |
| p06 | 3 | 0.38 | 0.27 | 0.20 % | 0.01 % |
| p15 | 1 | 0.70 (0.56 / 0.72 / 0.83) | 0.46 (0.30 / 0.44 / 0.59) | 1.35 % | 0.00 % |
| p15 | 2 | 0.51 | 0.32 | 0.85 % | 0.01 % |
| p15 | 3 | 0.45 | 0.30 | 0.60 % | 0.01 % |
| p03 (mid) | 1 | 0.65 (0.44 / 0.71 / 0.85) | 0.55 (0.32 / 0.58 / 0.76) | 0.16 % | 0.01 % |
| p03 (mid) | 2 | 0.41 | 0.35 | 0.11 % | 0.02 % |
| p03 (mid) | 3 | 0.34 | 0.29 | 0.06 % | 0.01 % |

- Violation mass is below 2 % everywhere. The skip criterion fails at el = 0.2 and 0.5 for every proxy, length and variant.
- The near-zero violation mass of "rig" confirms the bound derivation, including the drift signs.

**Why skipping stays low.** Among valid entries the bound skips about 93 % of checks (p01, length 1, opt: 0.709 skip / 0.760 live). So the question is how many entries are still valid at the next check. Share of all checks that find a dead entry, p06:

| cause | len 1, opt | len 1, rig | len 2, opt | len 3, opt |
|---|---|---|---|---|
| agent (or segment member) moved | 11.9 % | 8.1 % | 13.4 % | 12.6 % |
| Hasse partner moved | 13.3 % | 9.1 % | 27.8 % | 34.7 % |
| segment contents changed | – | – | 2.2 % | 3.5 % |
| third-party wall agent moved | – | 13.9 % | – | – |
| jumped over while window/wall-limited | – | 18.1 % | – | – |
| epoch (rebuildV) | 0.2 % | 0.1 % | 0.2 % | 0.2 % |
| T > Tref | 0 % | 0 % | 0 % | 0 % |

- With N = 500 there are about 37 accepted moves between two length-1 scans of the same agent, and about 35 new gaps land in its range in that time.
- A refinement that extends the range instead of invalidating it (only the binding partner matters; re-add the gaps behind a vanished wall) could lift length 1 to about 0.75 and lengths 2–3 to about 0.6. That is still below 85 %, and it costs more updates.

## Cost side, the deciding fact

| | p01 | p06 | p15 | p03 |
|---|---|---|---|---|
| new adjacent pairs per accepted move | 4.75 | 5.17 | 5.02 | 3.59 |
| exact entry updates per accepted move (both sets) | 2,634 | 3,991 | 3,615 | 4,031* |
| CPU today per accepted move | 36 k cycles | 51 k cycles | | |

\* p03's figure has no range check. With one, mid and constrained tests would be cheap.

- **On loose tests a new gap lies inside nearly every agent's range** (ranges are long), so the update is O(N × lengths) per new pair.
- **Update cost.** A vectorized update needs about 2 gathers per 8 positions plus per-entry state; an estimated 2–3 cycles per entry gives about 15–22 k cycles per accepted move.
- **Saving.** With opt validity and 93 % tightness, skipping lengths 1–3 saves about 21 % of CPU. Minus check and refresh overhead (the exp per candidate on each refresh, the check on 48 % of iterations) that is about 14 %.
- **Net is negative.** This is before the swaps, long segments and exact moves (≈ 47 % of CPU), which the scheme cannot touch.
- **At best +0.03 %.** Even the most optimistic assumptions give at most a 1.1–1.15× speed-up. At the judge-equivalent TL the time curve is about 0.17–0.3 % per e-fold (60 s vs 4.6 s: +0.43 %, bb2), so that is ≤ +0.03 %. Not worth 2.5 KB of source or the risk of a biased chain.

## Alternatives the brief names, checked

- **n-fold way / rejection-free over agents.** Same O(N)-per-new-gap update. Exact totals also need the cost drift of the gaps a move shifts (a per-agent partial sum over a shifted position range), exact subtraction of destroyed gaps, and the non-uniform selection probability that tournament + pickCut induce. That selection probability depends on rank against random other positions, so it changes for all agents on every move. Infeasible here.
- **Cheap pre-filter on the removal gain g_x.** There is no rigorous form without per-(agent, gap) information.
  - The tightest cheap bound on the insertion value, (best possible predecessor + successor) − V[u][v], is about 16T above typical. Skipping on it would be useless.
  - An inexact pre-filter is a selection-bias change (like sol_n1 or a stronger tournament), and it is confounded by the acceptance controller. That is brief 1's question; the step-0 and P data above were sent to lam (TDUMP/TREPLAY).
- **Distance cap on the scan, near/far split with a lazy far tail.** On p06/p15 the far tail (≥ 64) holds 21–33 % of the length-1 move mass. A cap changes the chain. A lazy tail needs the same maintained per-agent bound.
- **Gap-centric heat-bath** (pick a bad gap, heat-bath over all agents). Not tried. Per element it needs the same 2 gathers, so it is not cheaper per scan; it would only be a different selection.

## What remains open (for whoever owns event rate)

- **Heat-bath swaps** take 17–22 % of CPU and accept only 0.23–0.28 % of scans. That is about 400 scans per accepted swap, against about 31 per accepted length-1 insertion. If brief 1's controller-deconfounded test (TREPLAY) shows that events are worth time, the move mix (pHS, the long-segment share) is the obvious first place to look. The old "move mix neutral" verdicts were made under the controller confound.
- **The acceptance controller holds T/base nearly flat** (0.13–0.20 on p01 and p06) while acceptance falls from 3.8 % to 0.5 %. The cooling happens through the target, not through T.

## Files

- `tools/mkprof2.py`: SIGPROF profiler by move type, with sub-phases of the length-1 scan.
- `tools/mkrange.py`: scan width and limit statistics, plus the distribution of P(move).
- `tools/mkdist.py`: move probability by distance.
- `tools/mkshadow.py` and `tools/shadow_block.cpp`: the shadow mode (opt and rig sets) with the invalidation breakdown.
- `logs/`: raw outputs of the runs above.

All tools are patch scripts against `sol_merge_full.cpp`. Usage: `python3 fleet/thin/tools/mkshadow.py sol_merge_full.cpp OUT.cpp`, build with `g++ -O2 -std=c++20`, then run `MAXIT=<normal iters> TL=1000 VERB=1 SEED=1 ./OUT < inst > out`. A shadow run takes about 35 s at N = 500 for a full 4.6 s iteration budget.

`fleet/pv2/` was copied unchanged from claude/fleet-bb2 230e701 (proxy v2 generator) for reproducibility.

## Follow-up: move-mix reallocation study (parent's request) — NULL, see `mix/RESULT.md`

Each move type (heat-bath len 1, len 2–3, long draw, swap, exact moves, pickCut frequency) was screened at ×0.25, ×0.5 and ×2, plus two-phase splits at el = 0.6. This was done on sol_merge v3, under temperature replay, at the judge-equivalent TL, on proxy v2.1 loose + mid tests. Nothing replicated. The best static mix and the best two-phase mix were then confirmed with the live controller on fresh seeds (128 pairs each):

| candidate | change vs sol_merge v3 |
|---|---|
| best static mix | −0.010 ± 0.017 % |
| best two-phase mix | −0.002 ± 0.021 % |

Both pass all gates. Neither is worth uploading. The current mix is on a flat optimum: the marginal value per CPU second is equal across move types to within noise.

## Follow-up: sparse tests 10/23 — restarts and exact re-linking at N = 500, both negative (see `sparse/RESULT.md`)

- **Restarts.** At the judge-equivalent budget (TL 4.0 on the current container), k independent anneals lose to one run: −0.52 % for 2 runs, −0.97 % for 3, and recombination variants −0.77 / −1.07 % (40 pairs each).
- **Exact ruin-and-recreate.** Ruining k agents and reinserting them by an exact subset DP escapes most of opt's 68 small traps (65/68 at k = 12). It finds nothing on sol_merge's N = 500 sparse outputs, windowed or global, with 6–12 agents.
- **Distance to the best-known orders.** They are about 290 of 500 agents away and share only about half of the adjacent pairs.

