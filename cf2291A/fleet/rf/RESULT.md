# fleet/rf — rejection-free levers on top of sol_spd2 (result: both negative, nothing adopted)

**Deliverable:** `cf2291A/sol_rf.cpp` is **byte-identical to `sol_spd2.cpp`**: neither lever pays, so nothing was
adopted. The best exact variant of lever 2 (`patches/r4.py`, it generates the variant from sol_spd2.cpp) is kept for
the record.

| lever | what was measured | outcome |
|---|---|---|
| 1. mobile filter (skip / redirect segment starts with no legal destination) | how often a fast insertion draw has *no legal destination at all* | only **1.4-2.1%** of draws; the "no-candidate third" (30-45%) is energetic, not structural. Ceiling < 1% of time; not implemented |
| 2. version-stamped exact cache (skip re-scans of unchanged neighbourhoods) | 4 implementations (r1-r4), exactness, fixed-MAXIT and fixed-time throughput, hit rates | exact (r4: 18/18 + 50/50 byte-identical) but **0.87-0.90x** throughput; see the fixed-time table below |
| 2'. geometric waiting time (n-fold way over all agents) | invalidation and validity rates | infeasible here: most entries go stale between two visits (valid on only 17-57% of draws), T moves every iteration |

**Fixed-time A/B of r4 vs sol_spd2 (old proxies and proxy v2): running, numbers to follow in this file.**

## Lever 1: which draws have no legal destination

Instrumented build `instr_empty.cpp` (sol_spd2 + counters; first ~1.9M fast insertion draws, seed 1). For every fast
insertion draw it counts the *legal* destinations (precedence window and run-length/slack limits, both orientations,
the in-place reversal) independently of energy, and classifies draws with no candidate above the cut (nc==0) as
*structural* (no legal destination) or *energetic* (legal destinations exist, all below the cut -14T).

| test | structural-empty | energetic-empty | len 1: legal dest. | len>10: share of draws, structural-empty |
|---|---|---|---|---|
| p02 (loose) | 1.5% | 45.3% | 119 | 28%, 4.8% |
| p10 (loose) | 1.4% | 35.6% | 127 | 28%, 4.5% |
| p03 | 1.6% | 41.0% | 42 | 3.8%, 36.7% |
| p05 (constrained) | 1.7% | 33.5% | 32 | 2.9%, 47.5% |
| p12 (constrained) | 2.1% | 29.6% | 24 | 1.9%, 61.7% |

- Structural blocking exists, but only for long segments on constrained tests (37-62% of len>10 draws), and those are
  2-4% of the draws there. Overall it is 1.4-2.1% of fast insertion draws, which are themselves ~64% of iterations.
  Such a draw is already cheap (precBounds runs, the scans exit at once), so a per-agent mobile flag (or redirecting
  the blocked draw to the heat-bath swap) can save well under 1% of time and would change the move mix. Not built.
- The empty third is energetic: the segment has 24-127 legal destinations (len 1) and every one is more than 14T
  worse. A flag for *that* needs the energies, i.e. lever 2. (spd2 already showed that a cheap optimistic bound proves
  emptiness for only 1.8-4.6% of draws, because per-row maxima are far above the cut.)

## Lever 2: version-stamped exact cache of the insertion scan

### Design (exact)
- A per-position stamp `modIt[x]` is written in `setPos` (every position write) with the current iteration number;
  a global stamp `lastGlob` is set on rebuildV, on a mu change and on an invV/glue/fast change.
- Key = (first agent of the segment, len), hashed into a 4096-entry table; the entry also records the position a,
  the iteration it was scanned, the read window [lo,hi] (both scan ranges plus the in-place slot) and the cut used.
- A draw hits when key and a match, the entry is newer than `lastGlob`, `cut >= stored cut` (T has not risen since,
  so the stored list is a superset of the current one) and no stamp in [lo,hi] is newer than the entry (AVX2 max over
  the window). The stored candidates are then filtered with the current cut and the current budget test.
- Budget: when the budget can bind, the scans run without the budget filter and every candidate is stored with its
  exact test value and the kernel it came from, so the budget test is re-applied exactly as the kernel would. When the
  budget provably cannot reject anything (slack above the largest possible cost increase of this segment), the scans
  run exactly as in sol_spd2 and the list is stored verbatim (r3/r4).
- The scans draw no random numbers, so a hit gives exactly the candidate list a fresh scan would give: the trajectory
  is identical at fixed MAXIT and the sampling distribution is untouched.

### Variants and exactness (byte-identical output vs sol_spd2 at MAXIT 1M)
| variant | change | exact | throughput at fixed MAXIT |
|---|---|---|---|
| r1 | first version: loose cut -20T, list inside the table entry, scalar stamp max, invalidate on every miss | 18/18 | 0.77x |
| r2 | cut -14T, 32-byte header table + separate payload, AVX2 stamp max | 18/18 | ~0.91x |
| r3 | r2 + budget-free fast path (no re-filter, verbatim lists) | **13/18** (bug) | - |
| r4 | r3 fixed: a verbatim budget-free entry hits only on a budget-free draw | **18/18, 50/50** | **0.868x / 0.899x** (two runs) |
| r4, cache off (`CACHE=0`) | scaffolding only: stamps, test-value stores, restructured loop | 18/18 | 0.962x |

18/18 = 9 proxies (p02 p03 p05 p06 p10 p12 p15 p17 p18) x seeds 1,2; 50/50 = all proxies, seed 1.
The r3 bug: a budget-free entry stores the list without per-candidate budget data, and it was reused on a later draw
where the budget could bind (5 of 18 runs diverged).

### Why it does not pay
Hit rates (r4 instrumentation `patches/r4i.py`, MAXIT 2M, share of fast insertion draws):

| test | hit | hit on an empty list | budget-free draws |
|---|---|---|---|
| p02 / p06 / p10 (loose) | 14.8 / 13.8 / 12.1% | 6.3 / 6.4 / 5.3% | 98 / 97 / 100% |
| p03 | 31.0% | 14.4% | 95% |
| p05 / p12 / p18 (constrained) | 41.1 / 32.5 / 38.5% | 15.8 / 12.1 / 16.7% | 24 / 1.4 / 37% |

Entry validity measured without table limits (`instr_cache2.cpp`): fast insertion len 1 / 2-3 / >3 = 16-19 / 22-24 /
20-24% on loose tests (p02 p06 p10 p15), 34-55 / 37-57 / 5-11% on p03 p17 p05 p12 p18; heat-bath swap 16-17% / 24-46%; skip insertion
9-10% / 16-39%. Most entries are invalidated before the same (agent, len) is drawn again: an accepted move rewrites
every position in its span, and the scan windows are long (24-127 legal destinations for len 1).

So a hit saves one short SIMD scan on 12-15% (loose) to 31-41% (constrained) of the insertion draws, and every draw
pays for it: a random access into the 128 KB header table, the stamp max over a window of up to ~130 positions,
filtering of the stored list on a hit, the store on a miss, plus the scaffolding on every position write and every
candidate (-3.8% with the cache switched off). In the r2 profile on p12 the lookup alone was ~6% of the time and
filtering ~7%. The scans being cached are already short and vectorised (sol_spd/spd2), so caching them costs more than
it saves.

A leaner "empty-only" flag (store only nc==0, skip the scan on a hit) would skip the scan on 5-6% of draws on the loose
tests and 12-17% on the constrained ones (3.4-4.1% / 7.6-10.5% of iterations); against the measured scaffolding cost plus a
lookup per draw this is negative on loose tests and at best a few percent on constrained ones. Not built, for the reason
below.

### Geometric waiting time (n-fold way) — infeasible here
A rejection-free scheme draws the waiting time from the total move probability of all (agent, len) keys and then a key
in proportion to its move probability. That needs every key's move probability to be current at every event:
- moves are only 2.0-2.6% of insertion draws (spd2), i.e. one event per ~40 draws, but one accepted move invalidates
  every key whose scan window overlaps its span: hundreds of keys (windows of 24-127 positions x the lengths in use);
  re-scanning them costs far more than the ~40 draws per event the plain sampler spends;
- the cached quantity cannot be the probability anyway: T changes every iteration (acceptance-rate controller), mu and
  glue change, so the probability must be recomputed from the cached dF list at every use (which is what r4 does);
- thinning with an upper bound for the stale keys (most of them, see the validity rates) would cut the scans per event
  from ~40 to ~30 at best, while every invalidation needs a Fenwick-tree update over ~N x L keys.
The crude non-exact version (sol_n1, priority restarts by stale move probability) was measured by the coordinator at
-0.05 +- 0.06%.

## Throughput is not where the score is
Fixed-time score barely moves with throughput: sol_spd gave 1.18x iterations for +0.051% (se 0.015), sol_spd2 1.047x
for +0.0006% (se 0.019). That is ~0.3% score per e-fold of iterations, so even a 2x faster sampler would be worth ~0.2%,
far below the +1% the fleet needs. The remaining gains have to come from what is sampled, not from sampling faster.

## Files (fleet/rf/)
- `patches/r1.py` .. `r4.py`: the cache variants (`python3 patches/r4.py ../../sol_spd2.cpp out.cpp`); `r4i.py`:
  hit-rate counters on top of the r4 output.
- `instr_empty.cpp` (lever 1 classification), `instr_cache.cpp`, `instr_cache2.cpp` (entry validity without table
  limits): sol_spd2 + counters, print with VERB=1.
- `bench_ft.py` (paired fixed-time A/B, same core, alternating order; records score, iterations and accepted moves;
  `PDIR=` for another instance directory, `FILES=p02,p12` to restrict), `ft_report.py`, `spd2.py`, `r4off.sh`.
- `runs/`: fixed-time TSVs and reports, exactness and instrumentation logs.
