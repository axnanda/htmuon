# fleet/v3: proxy-v3 generator search for the judge's loose tests 2/6/10/19/23 (WORK IN PROGRESS)

Split with syn (claude/fleet-sa2 fleet/syn):
- syn: row/column-additive S/R, discrete value grids, S-R correlation.
- loo (this directory): low-rank/cluster structure, heavy-tailed/skewed O/pin, planted route, symmetric S, and the
  hypothesis-agnostic harness.

## Harness
`fit.py NAME --extra "knobs" [--per "T:knobs"] [--tests ...] [--controls ...] [--iseeds] [--rseeds] [--tl1]`
1. Generates instances with `gen6.py` (v2 spec of each test + knobs).
2. Runs the four judge-measured solvers concurrently on cores 0-3: sol, d1 at its judge CPU time (D1MS), submit7 and g4.
   With `--tl1` it also runs g4 at TL=1.0.
3. Compares with the judge (`judge.py`), per test:
   - (a) g4 score and S/edge, R/edge buckets;
   - (b) lineage d_X = 100 ln(X/g4), with z against one-instance/one-run noise estimated from the samples;
   - (c) the 1.0 → 4.6 s gain (when the judge value is known).
`gen6.py` = v2's gen5 + marginal-preserving latent structure (`lr`, `cl`, `sym`, `ad`, `plant`, `plantr`, R-side
variants, `cSR`, `OP=pow`): the latent Gaussian is mapped through each test's own S/R marginal, so v2's marginals stay
exact.

## Results so far (targets 2/6/10/19/23; 2 instance seeds × 2 run seeds; lineage chi² over the 15 target terms)
| structure | chi² lineage (b) | chi² (a) | d1 vs g4 (2/6/10/19/23), judge ≈ +0.03/+0.37/+0.01/+0.08/+0.02 |
|---|---|---|---|
| v2 (none) | ≈ 407 | ≈ 4 | −0.76 / −1.17 / −1.81 / −1.35 / −1.88 |
| cl=8:0.5 | 327 | 43 (S/edge falls below the bucket) | −0.85 / −1.65 / −1.77 / −1.03 / −1.49 |
| lr=2:0.5 | 476 | 632 | −0.52 / −1.23 / −1.99 / −0.85 / −1.43 |
| sym=0.7 | 245 | 8 | −0.66 / −1.04 / −2.03 / −0.67 / −1.73 |
| plant=1.0:1 (hidden-order route) | 180 | 7 | −0.48 / −1.16 / −2.40 / −0.63 / −2.16 |
| plant=1.5:1 / 2.0:1 / 1.0:3 | 241 / 322 / 253 | 19 / 40 / 65 | similar |
| OP=pow:3 | 448 | 85 | −0.81 / −1.04 / −2.55 / −0.68 / −1.55 |
| Rcl=8:0.5 | 345 | 38 | −0.75 / −1.72 / −1.97 / −0.63 / −2.12 |
| Rsym=0.7 | 263 | 2 | −0.78 / −0.89 / −2.34 / −0.83 / −1.72 |
| Rplant=1.0:1 (lower R along the hidden route) | 358 | 6 | −0.74 / −1.38 / −2.65 / −0.84 / −1.95 |
| plant=1.0:1 + Rplant=1.0:1 | 385 | 34 | −0.82 / −1.26 / −2.34 / −0.66 / −1.31 |
| plant 3-4 + lowered S marginal (tests 6, 19) | 84-643 | > 800 (g4 leaves the route; S/edge 66-76 vs bucket 79-81) | ≈ −1 |

- Controls 1/11/15 match (|z| ≤ 1.6); 14 is partly off (sol z −3.2, s7 −2.2).
- None of these structures brings d1 level with g4. On the judge, d1 ≈ g4 on all five targets.
- The judge's short-time profile matches v2 (syn: 0.2 s probe), but its 4.6 s solver differences vanish. This points to
  saturation of the judge instances before 4.6 s. Target (c) (judge g4 at TL=1.0) will test it directly; that list was
  requested from the coordinator.
- Probe evidence for grids (passed to syn): the probed fraction of S entries equal to exactly 0 is quantized by the
  judge's timer (about 0.39% steps).
  - Tests 2, 6, 14: two steps above the floor, about 0.8% zeros (consistent with integer-valued S: 1/101 ≈ 1%).
  - Test 19: one step.
  - Tests 1, 11, 15: at the floor (continuous).

## Saturation check: g4 gain from TL=1.0 to 4.6 s (local, targets 2/6/10/19/23)
| structure | 2 | 6 | 10 | 19 | 23 |
|---|---|---|---|---|---|
| v2 | +0.81 | +1.17 | +2.17 | +0.66 | +1.57 |
| cl=8:0.5 | +0.93 | +1.42 | +2.59 | +0.66 | +1.93 |
| lr=2:0.5 | +0.60 | +1.32 | +2.49 | +0.98 | +3.03 |
| sym=0.7 | +1.39 | +1.63 | +2.59 | +0.86 | +1.89 |
| plant=1.0:1 | +0.87 | +1.62 | +2.45 | +0.60 | +2.15 |
| plant=2.0:1 | +0.73 | +1.46 | +2.28 | +0.48 | +1.46 |
| OP=pow:3 | +0.89 | +1.37 | +2.16 | +1.00 | +2.25 |

None of my structures saturates. If the judge's 1.0 s list shows small gains on these tests, the mechanism is outside
low-rank/cluster/symmetric/planted/skewed-cost structure.

## Robustness of sol_loo's cost schedule under these structures (vs g4, gated tests 02/06/10/23, 16 pairs each)
- sym=0.7: +0.15 ± 0.10
- plant=1.0:1: +0.22 ± 0.10
- lr=2:0.5: +0.27 ± 0.08
- cl=8:0.5: −0.01 ± 0.10
- pooled: about +0.16 ± 0.05, the same as on v1 and v2.

## Update: judge lists, judge-equivalent time, and a candidate for the lowS family (6/19)
- `judge.py` now uses the three g4 judge runs (runs 2-3 only for tests 2 and 23, where run 1 exited early), the judge
  g4 TL=1.0 list and submit7.
- `fit.py --tlscale 1.9` is the judge-equivalent time (bb2 timecal: the judge is about 1.9× faster).
- `--floor 0.3` adds a judge single-run noise floor to every z.

**v2 with the 3-run means and the noise floor:**
- Lineage χ² 63.0 / 27 terms at scale 1.9, and 62.9 at scale 1.0. Time scaling matters little.
- Controls 1/11/14/15 fit, tests 10 and 23 fit, test 2 is mild.
- The lowS family carries 49 of the 63: test 6 (all three solvers about 1.3-1.5% too far behind g4) and test 19 (sol).

**Candidate for 6/19:** `S=pow:95:2.33 R=band:0.02:0.98 clc=4:0.6`.
- What it is: pxb's corrected tail plus 4 pure-interaction latent clusters, with a double-centred, variance-normalised
  block matrix, so there are no row/column main effects.
- Probe statistics (pxb `stats.py`):
  - additive share 0.6-0.7× iid (judge: < 1.5×);
  - latent singular share 26× iid (F_L = 1);
  - t90 1.2-1.7%;
  - so b = 5, the judge's reading.
- Caveat: corr(S_ij, S_ji) ≈ 0.46. sprobe2's symmetry field will test it.

| model (tests 6, 19; scale 1.9; 8 samples per test) | chi² lineage (6 terms) | chi² g4/buckets | chi² time |
|---|---|---|---|
| v2 | 46.8 | 0.1 | 0.1 |
| **95U^2.33 + clc=4:0.6** | **19.0** | 1.9 | 0.1 |

Same two tests, 4 samples each:
| model | chi² lineage | chi² g4/buckets | probe |
|---|---|---|---|
| 95U^2.33 + clc=8:0.5 | 35.1 | 41 | |
| 95U^2.33 + clc=16:0.5 | 62.8 | 78 | |
| 95U^2.33 + clb=4:0.6 (asymmetric bipartite clusters, symS 0) | 36.4 | 15 | |
| 95U^2.33 + sym=0.5 | 65.5 | 92 | |
| 100U^2.5 + clc or cl | | fits | t90 4% with F_L reads b = 7, inconsistent |
| cl=8:0.5 (with main effects) | | | additive 25× iid, refuted by sprobe1 |

## Re-measure at judge-equivalent time (TL 8.74 for both sides, concurrent pairs vs g4)
| solver | lowS candidate (tests 6 and 19, 8 instances × 2 seeds) | v2 gated loose (02 06 10 14 15 23, 2 instances × 2 seeds) |
|---|---|---|
| sol_loo (cost-weight schedule; gated on 6, not 19) | +0.019 ± 0.037 (t6 +0.04, t19 +0.00 = same code path) | +0.122 ± 0.054 (at 4.6 s: +0.150 ± 0.046) |
| sol_merge v3 (claude/fleet-mid @9cdcb3e) | **+0.174 ± 0.037** (t6 +0.24, t19 +0.11) | **+0.553 ± 0.117** (10 +1.29, 23 +1.23, 06 +0.46, 14 +0.21, 15 +0.10, 02 +0.01) |

- On the structure that better reproduces the judge's lineage response on test 6, loo's schedule is worth about 0 there.
  This matches syn's "refinements tuned on v2 transfer at about 25%".
- The merge keeps a clear gain on the candidate.

## Two-community candidate and the headroom question (coordinator's questions 1-3)
`gen6.py` gained `rank=1`: the latent maps to the target marginal by ranks, so marginals stay exact for any structure.
`labels=FILE` writes the cluster labels.

**Best probe-consistent model for 6/19:** `S=pow:95:2.33 R=band:0.02:0.98 clc=2:0.7 rank=1`.
- Structure: two latent communities. Pairs within a community get a high gain latent, pairs across get a low one.
- Probe statistics:
  - additive share 0.3-0.5× iid;
  - latent singular share 50-79×;
  - t90 2.3%;
  - so sprobe1 b = 5, the judge's reading.
  - corr(S_ij, S_ji) ≈ 0.63; sprobe2 will test this.
- Fit: TL scale 1.9, 8 samples per test.

| model | chi² lineage (6 terms) | chi² g4/buckets | chi² time |
|---|---|---|---|
| v2 | 46.8 | 0.1 | 0.1 |
| clc=4:0.6, rank=1 | 30.1 | 69.7 | 0.3 |
| **clc=2:0.7, rank=1** | **14.6** | **0.7** | **0.1** |

Solver gaps vs g4 under the two-community model (judge in brackets):
- t6: sol −1.94 (−1.15), d1 −0.80 (+0.09), s7 −0.69 (+0.30).
- t19: sol −1.00 (−0.15), d1 −0.38 (−0.06), s7 −0.21 (−0.37).
- (3) Ceiling signature: this is the closest to "every generation scores the same" so far. Test 19 is nearly there; test 6
  still spreads.

**(1) Long-run headroom** (sol_merge v3, 8.74 s → 60 s, 4 instances per test):
- candidate: t6 +0.36%, t19 +0.10%;
- v2: t6 +0.23%, t19 +0.17%.
- No larger than iid.

**(2) Cluster-aware oracle** (`sol_orc.cpp` = sol_loo + β·base edge bonus for pairs within the same true community, until
0.8 of the schedule; `run_orc.sh`; 16 concurrent pairs at 8.74 s vs the same binary without oracle):
- β = 0.2: +0.08 ± 0.07;
- β = 0.5: −0.06 ± 0.05;
- β = 1.0: −0.53 ± 0.12.
- Even perfect knowledge of the latent communities is worth nothing to the annealer. There is no exploitable headroom in
  this structure, so a blind spectral-recovery version was not built.
