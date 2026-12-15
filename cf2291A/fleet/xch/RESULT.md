# xch — full-range heat-bath block exchange (2026-12-15)

**Bottom line (neutral):** a vectorised, full-range heat-bath exchange of two equal-length blocks (L = 2..4 or 2..8, bonus
matrices, exact cost, window and precedence checks, drift-free) works and is as cheap as the other heat-bath moves
(~1,530 cycles per proposal). It does not improve `sol_g4` at equal time. The confirmation run on all 50 proxies with
fresh seeds 7–12 (300 pairs) gives **+0.014 % ± 0.018** (L ≤ 8, 5 % share). The hypothesis behind it does not hold:
long-range rearrangements are almost never accepted. Accepted exchanges move on average **4–16 positions** (within
insertion reach), and only ~3 % of them go farther than 60 positions. `sol_xch.cpp` defaults to exactly `sol_g4`.

## 1. What `sol_g4` has, and what it delivers (`g4x.cpp`, `XST=1`, seed 1, one run per proxy)

Proposal mix: heat-bath insertion 70 % (of which ~20 % of length-1 moves use the scalar "skip" insertion), heat-bath swap
12 %, Metropolis moves 18 % (neighbour-list block move, random adjacent-block exchange = rotation, 3-cycle, swap,
reversal).
- The **heat-bath swap is single-agent only** (L = 1). Its AVX2 scan uses V/VT, i.e. *with* the persistence bonus. Its
  range is the agent's own window (full range for the 80 % full-window agents), and partners must be able to move by the
  distance (sl/sr check).
- The **Metropolis moves score on raw W** without the bonus, as the coordinator suspected.

Per move type (net ΔF of the true objective over accepted moves, split at el = 0.5; nbL = new-best events after
el = 0.5):

| proxy | fastIns acc % / ΔF early / ΔF late / nbL | hbSwap acc % / early / late / nbL | skipIns acc % / early / late | Metropolis (5 types) acc % | their ΔF |
|---|---|---|---|---|---|
| p02 | 1.88 / +0.954 / +0.083 / 22 | 0.29 / +0.100 / −0.024 / 1 | 1.07 / −0.268 / −0.038 | 0.002–0.065 | ±0.01 |
| p06 | 2.22 / +1.109 / +0.040 / 46 | 0.53 / +0.169 / +0.006 / 1 | 1.33 / −0.183 / −0.032 | 0.001–0.065 | ±0.01 |
| p10 | 2.06 / +1.126 / +0.065 / 48 | 0.34 / +0.506 / −0.008 / 0 | 1.31 / −0.144 / −0.039 | 0.000–0.076 | ±0.04 |
| p15 | 2.16 / +1.140 / +0.033 / 33 | 0.35 / +0.052 / −0.008 / 1 | 1.25 / −0.290 / −0.010 | 0.000–0.071 | ±0.01 |
| p03 | 1.90 / +0.780 / +0.043 / 8 | 0.76 / +0.396 / −0.011 / 0 | 1.59 / −0.355 / −0.012 | 0.003–0.071 | ±0.02 |
| p17 | 2.14 / +0.489 / +0.004 / 13 | 0.81 / +0.485 / +0.024 / 2 | 1.80 / −0.371 / −0.012 | 0.003–0.078 | ±0.01 |

CPU share on p02: insertion 60 %, swap 13 %, skip-insertion 11 %, Metropolis 5.5 % in total. Essentially all late
improvement and new-best events come from the AVX2 insertion. The swap helps early and diffuses late. The Metropolis
moves are almost never accepted (≤ 0.08 %) and contribute nothing either way. (Net ΔF of a move type at temperature
includes its uphill moves; the sum over types is the run's total change.)

## 2. The block exchange (`sol_xch.cpp`, env `PXC` = share of proposals in %, `XLMIN`/`XLMAX` = block lengths, `XLATE` = start time)

Block A = [a, a+L) is chosen like the insertion segment (random start plus the same boundary-edge tournament). It is
exchanged with every B = [y, y+L) on either side, without shifting the agents in between:
- edge part = prevA→B.first + B.last→nextA + prevB→A.first + A.last→nextB − 4 old edges, from V/VT (bonus included).
  Adjacent blocks are handled separately (3 edges).
- cost part, exact from prefix sums for order X,M,Y → Y,M,X:
  ΔC = (O_M·p_X − O_X·p_M) + (O_Y·p_X − O_X·p_Y) + (O_Y·p_M − O_M·p_Y). It is evaluated in double inside the scan and
  recomputed in 64-bit for the chosen candidate.
- windows: A's agents give one interval for y. B's agents must be able to move by |y − a| (L vector compares on sl/sr).
- precedence: A's successors bound y from the right and its predecessors from the left. B's predecessors (right side) or
  successors (left side) are checked per candidate that passes the −14T cut, as in the swap.
- AVX2 scans `scanXcR`/`scanXcL`: 4 gathers per y like the swap scan; budget slack and cut masks; Boltzmann sampling with
  the null move (same `sampleHB`). The share is taken from the Metropolis moves (typ2 ∈ [82, 82 + PXC)).
- correctness: `VERB` drift check G 0.0000, E 0.00000, C 0 and layout mismatches 0 on p02, p15, p03, p12. The scalar and
  vector paths give the same acceptance statistics. Tight/pinned sets with the move on: 0 invalid. Samples
  14.2551175793. MinGW g++ 13 compiles.

Cost per exchange proposal (rdtsc): vector 1,515–1,546 cycles, scalar 2,251–2,581. Compare insertion 1,040–1,730, swap
~1,700, and the Metropolis moves it replaces ~450.

Acceptance (PXC = 10, L = 2..4, seed 1): p02 0.18 % (1,376 accepted, mean distance 15.0, 39 beyond 60 positions,
0 new-best events after el = 0.5); p15 0.18 % (16.4, 40 far, 0); p03 0.30 % (6.6, 3 far, 0); p12 0.27 % (3.7, 0 far, 0).

## 3. Paired results vs `sol_g4` (p02 p03 p06 p10 p15 p17 × instance seeds s1, s2 unless noted)

| test | pairs | xch vs g4 |
|---|---|---|
| equal iterations (`MAXIT` = 8 M), PXC 10, scalar, seeds 1–3 | 36 | +0.192 % ± 0.081 (24/36) |
| same, seeds 4–6 | 36 | −0.013 % ± 0.049 |
| equal iterations pooled seeds 1–6 | 72 | +0.089 % ± 0.049 |
| equal time, scalar PXC 10 / PXC 5, seeds 1–3 | 36 each | −0.030 ± 0.073 / +0.030 ± 0.062 |
| equal time, vector PXC 10, seeds 1–6 | 72 | +0.024 % ± 0.041 |
| equal time, vector PXC 5, seeds 1–6 | 72 | +0.053 % ± 0.055 |
| equal time, vector PXC 5, L = 2..8, seeds 1–6 | 72 | +0.073 % ± 0.049 (best on selection seeds) |
| equal time, vector PXC 10 only after el = 0.5, seeds 1–6 | 72 | +0.041 % ± 0.045 |
| control: insertion share 70 → 80 % instead of exchange (sol_g4 `PHB=80`), seeds 1–3 | 36 | −0.053 % ± 0.052 |
| **confirmation, all 50 proxies, fresh seeds 7–9** (L = 2..8, PXC 5) | 150 | +0.047 % ± 0.028 |
| **confirmation, all 50 proxies, fresh seeds 10–12** | 150 | −0.019 % ± 0.024 |
| **confirmation pooled, seeds 7–12** | **300** | **+0.014 % ± 0.018** (152/300) |
| — 80 %-full-window tests (01 02 06 10 11 13 14 15 19 23 24) | 132 | −0.004 % ± 0.038 |
| — other tests | 168 | +0.028 % ± 0.014 (2.0 se, not claimed) |

The early equal-iteration +0.19 % was a fluctuation. Every equal-time variant is within ~1.5 se of zero, and the
confirmation on fresh seeds is +0.014 % ± 0.018.

## 4. "Segment transfer with compensation" (unequal-length 2-exchange with small net shift) — not built

That move interpolates between insertion (net shift = block length) and this exchange (net shift 0). The data above says
the limiting factor is not the shift range. Exchanges can already reach any distance without shifting anything, and still
the accepted ones are short (mean 4–16 positions) and rare (0.18–0.30 %). They produce no late new bests.
Long-range improvements simply do not exist at the annealing temperatures in useful numbers, so a move that reaches them
at a different cost has nothing to find. A cheaper consequence of the measurements: the Metropolis moves (18 % of
proposals, ~5.5 % of CPU) are useless. But giving their share to insertions (`PHB=80`) was not better either
(−0.053 ± 0.052), so their cost is too small to matter.

## Files

`g4x.cpp` per-move-type instrumentation (`XST=1`), `stat/*.txt` its output · `xchp.cpp` rdtsc cost of the exchange
(`XSCAL=1` forces the scalar path) · `pair.py` pooled paired statistics · `../../sol_xch.cpp` the move (`PXC`, `XLMIN`,
`XLMAX`, `XLATE`; default off = byte-identical to `sol_g4` at fixed `MAXIT`; 68,988 bytes readable, over the 64 KB limit,
so it would need the scalar fallback removed or minification before submission).
