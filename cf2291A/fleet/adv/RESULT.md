# adv — adversarial headroom search: judge-consistent instance families vs sol_merge 4.6 s

**Bottom line: no family I could construct that matches the judge observables gives any method ≥ 1.5 % over
sol_merge at 4.6 s.** The largest best-known gains are **+1.19 %** (test 6
stand-in, 300 s; only **+0.53 %** against local 8.8 s ≈ the judge's 4.6 s) and **+0.97 %** against 8.8 s (test 3, 300 s).
Summed over the twelve priority tests, the best-known gain over local 8.8 s is about **1.2 judge points** (single runs;
best-of includes some upward noise). Every structural hiding place I tried either is
found by the annealer itself (planted paths), or moves g4's own observables out of the judge's buckets (planting, narrow
posets), or leaves the same ≤ 0.5 % headroom as the stand-ins (alternative precedence generators). Exact and near-exact
methods are infeasible or worse than SA on every consistent constrained family.

Baseline: sol_merge v3 (claude/fleet-mid 9cdcb3e, 62,834 B), solver seed 1. "Best-known" = best of sol_merge v3 at 4.6,
8.8 (≈ judge 4.6 s after the 1.9× speed correction), 60 and 300 s plus extra 60 s seeds where run; one process per core,
never more processes than cores. g4 consistency checks use local sol_g4 at 4.6 s against the judge's g4 score, S/edge and
R/edge buckets (bb2 fleet/pv2 table; pxb standins.txt).

## 1. Hiding places tested

### 1a. Planted good path along the hidden order (pxb's `plant`: S ~ U(90,100), R ~ U(0,0.05) on hidden-order edges)

| family | hidden order | g4 4.6 s | sol_merge v3 4.6 s | consistent? |
|---|---|---|---|---|
| test 5 stand-in + all hidden edges planted | 36.091 | **36.091** (exact) | **36.091** (exact) | no: S/e 95 vs judge 81–83 |
| test 5 + 30 % planted | 20.61 | 30.56, S/e 85.2 | — | no: S/e above the bucket |
| test 6 (lowS, 80 % unconstrained agents) + all planted | 45.899 | **45.899** (exact) | — | no: S/e 95 vs 79–81 |
| test 6 + 50 % planted | 26.61 | 40.55, S/e 85.0 | — | no |

Planting is found exactly, even on the loose lowS family, and any planting strong enough to matter shows up in g4's own
S/edge. Not a hiding place.

### 1b. Small-width precedence (the "near-exactly solvable" hypothesis)

`gen6.py pmode=wchain:W`: the hidden order is split into W random chains, M = 2245 transitive chain edges, everything
else as the test-5 spec (N 450, full 0.25, Smith/B 0.961, κ 0.963). g4 4.6 s:

| W | 2 | 3 | 4 | 6 | 8 | 16 | judge |
|---|---|---|---|---|---|---|---|
| points | 21.50 | 24.14 | 25.32 | 27.17 | 28.05 | 29.82 | 29.86 |
| S/edge | 63.6 | 70.7 | 72.8 | 77.4 | 78.9 | 83.3 | 81–83 |

At W = 2 g4 and sol_merge return the identical order (21.5016). A poset narrow enough for DP over antichains caps the
S/edge far below the judge's 81–83; only W ≥ 16 fits. The same holds for geometric ("near") precedence: span 0.05 gives a
width-12 poset and 25.5 points. **The judge's test-5 score itself rules out an exactly solvable test 5.**

**Boundary and exact-DP feasibility (bb2's question: does any consistent family have max antichain ≲ 15?).** More chain
counts, g4 4.6 s (seed 3 / seed 4): W = 10: 28.68 (−4 %); W = 12: 29.23 / 29.07 (−2.1 / −2.6 %, below the ±1 % fit
tolerance); W = 16: 29.82 / 29.74 (consistent). So the narrowest consistent chain family has width ≈ 14–16. Even
there an exact DP is out of reach. bb2's `width.cpp` (exact frontier = reachable placed sets per layer, after closure
and window tightening) exceeds **1 M states per layer at layer 18 (W = 16), at layer 22 (W = 12)** and at layer 17 on the
v2.1 stand-in v05_s1 (width 27), out of 450 layers. A beam over ideals (pxb `beam2`) on the 16-chain family gives
29.79 at K 20 000 (7.7 s) and 29.91 at K 100 000 (49 s), against sol_merge v3 29.89 at 4.6 s and 29.96 at 300 s. **No
test-5-consistent family is exactly solvable in 5 s, and the near-exact beam does not beat SA on it.**

Measured widths (max antichain, Dilworth; precedence only / with window-forced pairs) of the v2.1 stand-ins: 05 33/27,
18 35/31, 12 17/17, 25 25/24, 09 210/89, 22 234/100, 03 259/110, 16 89/42. Test 12 (width 17) is the one bb2 solved
exactly: optimum 0.18–0.23 % above g4.

### 1c. Other precedence generators, each calibrated to test 5's judge numbers (seed 3)

| family | g4 4.6 s (judge 29.86) | S/e, R/e | width (+win) | red. edges | sol_merge v3 4.6 → 8.8 / 60 / 300 s | best vs 4.6 s |
|---|---|---|---|---|---|---|
| stand-in, pairs span 0.22 (v2.1, s1/s2) | 29.83 | 83.0, 0.136 | 27 | 1331 | +0.13/+0.16/+0.08, +0.16/+0.18/+0.21 | +0.16, +0.21 |
| chain:5 span 0.22 | 29.63 | 82.2, 0.136 | 39 | 1184 | +0.08/+0.19/+0.20 | +0.20 |
| layer:20 | 29.63 | 82.1, 0.137 | 22 | 2245 (= M) | +0.23/+0.28/+0.45 | +0.45 |
| near, span 0.18 | 29.34 | 81.9, 0.146 | 24 | 1165 | +0.09/+0.40/+0.45 | +0.45 |
| 16 chains | 29.82 | 83.3, 0.140 | 16 | 434 | −0.11/+0.18/+0.23 | +0.23 |

Exact/near-exact on these: bb2's band DP exceeds 40 M states at position 31 on layer:20 (max active 51); pxb's beam over
ideals reaches 29.50 (K 3000, 0.8 s) and 29.82 (K 20000, 6.9 s) on v05_s1, below sol_merge's 29.94 at 4.6 s.

### 1d. Latent S structure (the ambiguous latent bit on tests 3, 5, 12, 6, 19)

`latrank.py`: S values are re-assigned by the rank of a rank-3 latent score X·Yᵀ/√3 + noise·ε, so the marginal (mean S,
S>90 share, zero share, every quantile) is exactly the stand-in's. Top residual singular value 7–30× iid (flagged by the
probe's latent bit).

| test | variant | g4 4.6 s (judge g4) | S/e (judge) | sol_merge v3 best vs 4.6 s (vs 8.8 s) | same for the plain stand-in |
|---|---|---|---|---|---|
| 5 | latent, noise 1.5 (s1) | 29.83 (29.86) | 83.7 (81–83) | +0.28 (+0.27) | +0.16 (+0.03) |
| 3 | latent, noise 1.5 (s1) | 34.37 (34.60) | 86.3 (85–87) | +0.94 (+0.59) | +0.74 (+0.97) |
| 6 | latent, noise 1.5 (s1) | 38.56 (38.08–38.39) | 81.1 (79–81) | +1.03 (+0.53) | +1.19 (+0.53) |
| 19 | latent, noise 1.5 (s1) | 40.21 (40.20) | 81.8 (79–81) | +0.31 (+0.11) | +0.40 (+0.18) |

Moderate latent structure is consistent with every observable except the latent bit itself (and that bit is ambiguous
on 3, 5, 12, 6, 19). It does not open headroom: the gains are the same as on the plain stand-ins. A strong latent
structure (noise 0.5) is inconsistent on 6/19: g4 drops to S/e 74.5–74.9 (37.16 / 38.81 points).

## 2. Per test: best-known vs sol_merge v3 at 4.6 s

Judge = sol_sprobe (merge v1 + probe, TL 4.40, 22:45 run). Plausible family = proxy v2.1 (pxb specs_v21.txt).
Gains in % of points, best-known (max over sol_merge v3 at 4.6 / 8.8 / 60 / 300 s) minus sol_merge v3 at 4.6 s; in
brackets the same against local 8.8 s, the judge-equivalent of 4.6 s.

| test | judge | plausible family: best-known vs 4.6 s (vs 8.8 s) | most optimistic consistent family found | its best-known vs 4.6 s (vs 8.8 s) |
|---|---|---|---|---|
| 5 | 29.90 | +0.16, +0.21 (+0.03, +0.05) | layer:20 / near-0.18 precedence | +0.45 (+0.22 / +0.36) |
| 18 | 29.92 | +0.33, +0.43 (+0.20, +0.33) | same generator class as 5 | — |
| 12 | 27.53 | exact optimum +0.18 / +0.23 over g4 4.6 s (bb2 band DP); beam K=10 000 +0.20 mean (pxb) | narrower than width 17 → lower score (§1b) | — |
| 25 | 27.77 | beam ≈ 0.0 mean of 4 (pxb); g4 300 s +0.45 (bb2) | — | — |
| 9 | 29.34 | +0.57 (+0.38) | — | — |
| 22 | 29.69 | +0.74 (+0.30) | — | — |
| 3 | 34.71 | +0.74, +0.79 (+0.97, +0.69); four extra 60 s seeds on s1: 34.96–35.13 | latent S | +0.94 (+0.59) |
| 16 | 36.07 | +0.46, +0.08 (+0.06, +0.13) | — | — |
| 4 | 32.93 | +0.46 (+0.23) | — | — |
| 17 | 33.20 | +0.62 (+0.42) | — | — |
| 6 | 38.39 | +1.19 (+0.53) | latent S | +1.03 (+0.53) |
| 19 | 40.15 | +0.40 (+0.18) | latent S | +0.31 (+0.11) |

Where it is: tests 6 and 3 are the only ones near 1 %, and both are time-sensitive in the ordinary way. Test 6 gains
+0.66 % from 4.6 to 8.8 s alone. Test 3 is the pinned-compartment family (the slow variable is the agent → compartment
assignment, fleet/pin). Neither has a structure that a different method could exploit beyond running the same search
longer.

## 3. What would discriminate, if pxb wants a channel

No channel is needed for headroom: no candidate family survived. For model validation only, two cheap statistics
separate the precedence generators that the planned Cb/Wb buckets cannot (all calibrated to test 5, same M = 2245):

| generator | transitive-reduction edges / M | comparable share of the closure | width (+windows) |
|---|---|---|---|
| pairs, span 0.22 (v2.1) | 0.59 | 0.77 | 27 |
| chain:5, span 0.22 | 0.53 | 0.77 | 39 |
| near, span 0.18 | 0.52 | 0.77 | 24 |
| layer:20 | 1.00 | 0.87 | 22 |
| 16 chains | 0.19 | 0.06 | 16 |

They tell layer- or chain-decomposition generators apart from random pairs. Since none of them changes the headroom
(+0.20…+0.45 %), this is low priority. The latent bit (already in sprobe3/4) likewise changes nothing about headroom.

## 4. Caveats

* Best-known is a lower bound on the optimum: sol_merge's own long runs plus, where cited, exact DP (12) and beam
  (12, 25, 5). A family on which SA is systematically stuck would need an exact method to expose it. On every
  judge-consistent constrained family, exact DP is out of reach (band DP > 40 M states; small-width posets are
  inconsistent, §1b). The one exactly solved consistent family (12) has 0.2 %.
* Single seed per configuration. The 4.6 s baseline has ±0.2–0.3 % run-to-run noise, so "best of four time limits"
  is biased upward by roughly that much.

## Files

* `gen6.py` — gen5 + `plant`, `plantS`, `plantR`, `pmode=wchain:W`, `hid=FILE` (dumps the hidden order).
* `latrank.py` — marginal-preserving latent-S transform. `alt.py` — pxb's alternative-structure rewriter (copy).
* `pstat.py` — poset width / longest chain / comparable share / transitive-reduction size.
* `mkv21.sh` + `specs_v21.txt` — proxy v2.1 (pxb) instance builder. `run.py`, `summ.py` — pinned runner and summary.
* `band.cpp` (bb2), `beam2.cpp` (pxb), `sol_merge_v3.cpp` (claude/fleet-mid 9cdcb3e) — copies used for the runs.
