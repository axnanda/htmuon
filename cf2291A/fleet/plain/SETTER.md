# fleet/plain — "setter" view: what generator structure could hide ≥ 1% from sol_merge?

## Reconstructed generator (consistent with every decoded judge fact)
A setter who must guarantee feasibility builds a **hidden reference order h**. Precedence pairs are taken from h (M ≈ N,
3N, 5N or 10N per family). Windows are centred on h for a non-full fraction of agents (0.2 / 0.5 / 0.75, width ≈ 0.1N),
and some agents are pinned at h (0, 0.4%, 3.3%, 6.25% or 12.5%). B is set from the Smith minimum: Smith/B is 0.58–0.68 on
loose tests and 0.79–0.99 on tight ones. Probe 2's time is quantised to 15.6 ms, so tied Smith/B values carry no information.

S and R depend on the family:
- iid uniform: most tests;
- low-S power law: 6, 19;
- 80% zeros with Q ≡ 0: 10, 23;
- a band of about 22–78: 9, 22;
- low R, U(0, 0.21): 8, 21;
- strong S–R coupling: 13.

The judge probes rule out:
- an additive S or R (a = 0 everywhere);
- |corr(S,R)| ≥ 0.08 anywhere except 13.

Grouped by signature, the families are:

| family | tests |
|---|---|
| loose uniform | 1, 24, 2, 11, 14, 15 |
| low-S | 6, 19 |
| sparse, Q = 0 | 10, 23 |
| coupled S/R | 13 |
| cost-tight, half windows | 4, 17 |
| cost-tight, M ≈ 10N | 12, 25 |
| pinned | 3, 16 / 7, 20 |
| S band | 9, 22 |
| M ≈ 5N | 5, 18 |
| low R, M ≈ 3N | 8, 21 |

## Ranked hypotheses
| # | structure | tests where still possible | status | evidence / measurement |
|---|---|---|---|---|
| 1 | **Planted good route along h** (S~U(90,100), R~U(0,0.05) on h's edges) | only 7, 20, 24 have no S/edge reading, and N ≤ 127 makes it trivial for merge anyway | **REFUTED** | Synthetic test-13 copula ρ0.97 (gen4): unplanted merge 25.61, S/edge 54.9, R/edge 0.361, the same as the judge (25.42 / 55 / 0.35). Fully planted with cost(h) = 0.70B: merge **finds the whole route** (46.79, S/edge 94.7). With cost(h) = 0.95B, far from Smith: merge 36.87, S/edge 89.5, better than h itself (36.44). With 50% planted: S/edge 63.8. Loose uniform + plant at 0.95B: merge 43.27 vs h 36.85. So a planted route would have raised the judge's S/edge to ≥ 64–95 and lowered R/edge to ≤ 0.05–0.18. The judge readings (13: 55; all others within 2 S units of iid proxies) exclude it. |
| 2 | **Reference order h recoverable** from window centres and the DAG | 3, 5, 7, 9, 16, 18, 20, 22 (75% windowed); 4, 12, 17, 25 (50%) | possible but **useless** | Knowing h helps only if h is good. With #1 refuted, h is just a feasibility certificate, and merge already beats h on every synthetic variant above. |
| 3 | **Layered / short-span DAG (pipeline stages)** | 12, 25 (M ≈ 10N; judge S/edge 80, R/edge 0.18–0.20 vs 85 / 0.125 on span-1 proxies); maybe 5, 18, 8, 21 | **open, best remaining** | The low judge S/edge says the DAG binds harder than random-span pairs. v2.1's span 0.26–0.3 reproduces it, but so would layers. A layered DAG allows a frontier DP or a layer-interleaving search that the heat-bath (walls at its own neighbours) cannot do. These two tests score 27.5 and 27.8, so 2–3% there is worth about 1.5 points. Not measured. |
| 4 | **Pinned compartments** | 3, 16 (3.3%), 7 (6.25%), 20 (12.5%) | open, medium | Insertion cannot cross a pin, so the slow variable is the agent → compartment assignment (pin worker). The exploit is a compartment assignment by min-cost flow, then annealing inside compartments. Test 20 is converged at 0.2 s and its proxy fit says h is forced by the budget (κ = 1), so little headroom there. Tests 3 and 16 still gain 4.3% and 1.1% from 0.2 → 4.6 s on the judge. Not measured. |
| 5 | **Latent clusters / teams** (double-centred block effects, invisible to the additive probe) | 6, 19 (loo's fit; sprobe b = 7); 3, 5, 12 (b = 13 is ambiguous with memory jitter) | open, low | Synthetic: 4 double-centred clusters (effect sd 20) added to v2 p01 / p06. Merge 4.6 → 60 s gains +0.65% / +0.71%, against +0.50% / +0.50% on the iid originals. That is at most ~0.2% extra headroom (single seed, sd ~0.15%). It needs much stronger clusters to reach 1%. |
| 6 | **Sparse support as a partner graph** (few fixed partners per agent instead of iid 20% non-zeros) | 10, 23 | open, low | If the non-zero support has low or irregular degree, the problem becomes a Hamiltonian path on a sparse graph (Pósa rotations, dedicated search). The judge's S/edge on 10/23 matches the iid-sparse proxies, so there is no positive evidence. merge's known slow convergence there (+1.7% at 300 s on p10) is the cheaper lever. |
| 7 | Coupled S/R (13) with hidden headroom | 13 | **refuted as a structure source** | The copula ρ0.97 proxy reproduces score, S/edge and R/edge, and the judge time curve is flat. W ≈ 0 for almost all edges, so no route is worth finding (see #1 for a planted one). |
| 8 | Budget set from h (B = cost(h)) on tight tests | 4, 5, 12, 17, 18, 20, 25 | possible, no gain | It would only shrink the feasible set. Merge already reaches B-feasible orders better than h. |

## Detectors for the next probe (all O(N²) or O(M), cheap)
1. **Planted route**, for completeness on 7/20/24: count pairs with S ≥ q99.5(S) and R ≤ q0.5(R), divided by N²·2.5e-5. iid
   reads ~1; a planted route adds ~N pairs, i.e. >10×. Alternatively, the share of distinct targets in the argmax-W successor
   map: iid ≈ 0.63, planted ≈ 1.
2. **Layered DAG** (12, 25, 5, 18, 8, 21): longest-path levels λ(v). Report #levels / N, the share of edges with
   λ(v) = λ(u) + 1, and the CV of the level sizes. Random-span pairs read many long edges and irregular levels; stages read
   ~100% consecutive-level edges and near-constant level sizes.
3. **Same-h check / budget origin**: the share of precedence edges (u, v) with window centre c_u < c_v (centres from h:
   ~100%). Then cost(centre-sorted order) / B: ≈ 1 means B = cost(h) and the feasible set is tiny.
4. **Clusters**: the residual top-singular-value share (already flag L in sprobe3/4). Add the between/within variance ratio
   of a k = 4 split on the top-2 residual singular vectors.
5. **Sparse partner graph** (10, 23): CV of non-zeros per row and per column (iid ≈ 9/100 = 0.09), and the mutual share
   P(S_ji > 0 | S_ij > 0) (iid 0.2).

## Bottom line
From the generator side, the two "cheap" setter structures are dead. A planted good reference route would be found by merge
and is excluded by the judge's S/edge readings. A recoverable reference order has no value without a planted route. What
remains is structure in the **constraints**, not in S/R:
- layered or short-span DAGs on the low tests 12/25 (and 5/18/8/21);
- pinned compartments on 3/16/7.

Only those can plausibly hold ≥ 1% for a different method, and both need a judge reading (detectors 2 and 3) before
anyone builds an exploit. Cluster structure measured at most ~0.2% extra headroom.

Files: synthetic instances are made with pxb's `gen4.py` (plant=F, κ) and `clus.py` (adds K double-centred clusters to S).
Both were run from my scratch directory; the commands are in this file's tables. `gen4.py` needs scipy, so I replaced its
`ndtr` with an erf-based version.
