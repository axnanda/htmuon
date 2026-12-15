# bb1 — budget-bound regime: family, study, and a constrained search (`sol_bb1.cpp`)

**Bottom line.**
1. When Cost ≤ B binds the way the judge's tests 12/25 suggest (minimum feasible cost 0.97–0.998·B), sol_g4 is **already near its own
   optimum**. Its final orders cannot be improved by local or compound moves (single insertions, cost-compensated pairs, or an exact
   bounded-displacement DP with K ≤ 12). 65× more time gains only +0.1…+0.8%. Fixed multipliers and other wall, temperature, glue or quench
   settings do not help. **The budget is not where the missing points on 9/12/22/25 hide.**
2. The decoded judge diagnostics show that tests **9 and 22 are not budget-bound at all**. Their implied Cost/B is 0.906–0.934 (9) and
   0.891–0.929 (22). Tests **12 and 25 are reproduced almost exactly by gen3 with local precedence span 0.3**: 27.56 vs judge 27.52, and
   27.86 vs judge 27.76. On those proxies g4 is converged (300 s: +0.24%, −0.01%).
3. There is one regime where g4 is clearly weak: an **extremely tight budget, with minimum feasible cost/B ≥ 0.9995** (I call it the
   "cliff"). There, 65× more annealing gains nothing, but an exact Lagrangian bounded-displacement DP finds much better orders.
   `sol_bb1.cpp` adds this as a gated mode:
   - selection set: **+1.15% ± 0.28** (16 instances × 4 seeds, 47/64 wins);
   - fresh instances and seeds: **+0.81% ± 0.24** (24 × 2, 31/48 wins);
   - by tightness: 0.999 about +0.0…0.2%; 0.9995 about +0.7…0.9%; 0.9998 about +1.7…1.9% (up to +4…10% on single instances).
   - On the 50 proxies and on my 0.97–0.998 family it behaves exactly like g4 (proxies −0.009% ± 0.020, n = 150).

   No preliminary judge test seems to be in the cliff regime (μ at half time is ≤ 11 on every judge-like proxy). So the expected change
   on the current judge is about 0. It is insurance for final-set siblings with near-exact budgets.

## 1. Judge decode: what Cost/B do our judge solutions have?
From r3's channel (S/edge, R/edge), probe mean Q, and N:
`points = 100·(Q+G)/U·exp(−C/B)·exp(−0.002E)` ⇒ C/B.

| test | judge pts | S/edge | R/edge | Smith/B | implied Cost/B | verdict |
|---|---|---|---|---|---|---|
| 9  | 29.26 | ≤71 (a=0) | 0.10 | 0.906 | **0.906–0.934** (S/edge 67.6–71) | budget does NOT bind; solution sits near the *unconstrained* minimum cost |
| 22 | 29.76 | ≤71 | 0.08 | 0.891 | **0.891–0.929** | same |
| 12 | 27.52 | 80 (79–81) | 0.20 | 0.976 | ≈ Smith/B (S/edge ≈ 81) | budget-bound (cost at the minimum) |
| 25 | 27.76 | 80 | 0.18 | 0.988 | ≈ Smith/B | budget-bound |
| 13 | 25.38 | 55 | 0.35 | 0.613 | 0.66 | not budget-bound |

Proxy refits (generator `gen_bb.py` = `proxy/gen3.py` + options; g4 at 4.6 s, seed 1):
- **12/25 → gen3 with `span=0.3`, everything else as in `proxy/mk.sh`.**

  | proxy | pts | S/edge | R/edge | minC/B | judge |
  |---|---|---|---|---|---|
  | p12 span 0.3 | 27.56 | 81.1 | 0.169 | 0.993 | 27.52 (S 80, R 0.20) |
  | p25 span 0.3 | 27.86 | 80.8 | 0.150 | 0.995 | 27.76 (S 80, R 0.18) |

  With span 0.15 / 0.2 the proxies score 25.4–26.7 (too hard). 300 s runs: p12 +0.24%, p25 −0.01%.
- **9/22**:
  - budget tightness, narrow windows and local precedence do not reproduce "S ≤ 71, R ≈ 0.10, C/B ≤ 0.93".
  - Partly additive S (`S=add0.4`: S = 0.4·(a_i+b_j)/2 + 0.6·U) gives S 71 / R 0.086, but C/B 0.98.
  - Adding log-uniform O and pin (`P=logu`, a steeper cost landscape) gives **S 70.4 / R 0.095 / C/B 0.951 / 28.85 pts**.
    That is the closest match, not a fit.
  - 300 s headroom on this instance is +0.83% (log-uniform O/pin alone: +0.17%), an ordinary amount. So even if 9/22 look like this,
    no unusual search gap is visible.

## 2. The family (`fam/`, 12 instances, N = 400–500, min feasible cost / B = 0.97–0.998)
Built from `gen_bb.py`, with B = ceil(mc / target). Here mc is the best of 2×10 s cost-only phase-0 runs (`mincost.sh`, stable to ~1e-4).
Structures: rho only (loose), test-9-like, test-12-like, narrow windows, local precedence with span 0.06/0.15/0.3, windows + span.
Table and regeneration: `fam/README.md`, `mkfam.sh`.

sol_g4 at 4.6 s (3 seeds):
- at 0.97 and 0.99, S/edge is 85–91 on loose structures and 80–82 on narrow windows;
- at 0.998, c450 gives **S 79.5 / R 0.18**, the judge's 12/25 signature;
- with local precedence (M = 11N, span 0.15–0.3), S is 75–81 and R 0.14–0.21, identical at 0.97 and 0.99, i.e. precedence-bound, not
  budget-bound;
- at exactly 1.0 (B = the estimated minimum), g4 returns **invalid orders on 4 of 8** instances, and S ≈ 50 on the rest.

## 3. Study of sol_g4's budget handling (μ, relaxed wall, phase 0)
μ is adapted every 256 iterations so that the slack stays at 3–10 T/μ. Bw relaxes the wall by up to min(5%, 50T/μ)·B, and the best is
recorded only when feasible. Phase 0 is a cost-only anneal, used only if the start is over B.

All of the following are on the 12-instance family, seed 1. g4 totals for seeds 1–3 are 343.95 / 344.04 / 344.16.

| variant | total | note |
|---|---|---|
| fixed μ = 1 / 2 / 4 / 8 / 16 (`MUFIX`, `MU0` in `sol_bb1_exp.cpp`) | 332.3 / 333.2 / 338.1 / 338.7 / 332.4 | all worse. Adaptive μ ≈ best fixed μ per instance, and +6% at 0.998 |
| acceptance targets ×2/3, ×1/2, A1 = 0.002 | 343.38 / 342.37 / 343.56 | not too hot |
| glue off / AQF = 0.10 / AQM = 0.5 | 343.76 / 344.01 / 344.37 | noise |
| WALL = 0 (hard wall) / 10 / 200 | 344.13 / 344.11 / 344.19 | wall width irrelevant |

More checks:
- **Infeasible states just above B.** Each was capped at C = B and compared with the recorded best. They are at most 0.1% better early
  and not better later, so repair-and-record would harvest nothing (`sol_bb1dbg.cpp`, not committed: it is sol_bb1 plus counters).
- **Local optimality of g4's final orders** (`pairs.cpp`, `bsdp.cpp`):
  - 0 improving feasible insertions;
  - 0–22 improving insertions that are blocked by the budget;
  - **0 improving pairs** (blocked move + disjoint cost-reducing compensator);
  - an exact Lagrangian BS(K) DP gains 0–0.05% for K ≤ 12.
- **Headroom: g4 at 300 s vs mean of 3 seeds at 4.6 s.**
  - a450_t99 +0.77, b400_t97 +0.64, b400_t99 +0.54, c450_t97 +0.33, c450_t99 +0.38, **c450_t998 +0.14**, e440_t97 +0.63, e440_t99 +0.43,
    g500_t99 +0.56, i450_t99 +0.11 (%).
  - The j420 and k479 300 s runs were cut by the 30-min limit on background tasks and are missing.
  - The tighter the budget, the *less* headroom there is.

## 4. The cliff regime and `sol_bb1.cpp`
g4 against tightness (c450 structure):

| min feasible / B | 0.99 | 0.998 | 0.999 | 0.9995 | 0.9998 | 1.0 |
|---|---|---|---|---|---|---|
| g4 points | 29.5 | 27.06 | 25.6 | 23.9 | 21.1–21.9 | invalid |

μ at half time is 3–5 at 0.99, 30–46 at 0.998, 80–105 at 0.999, 140–250 at 0.9995 and 530–760 at 0.9998. It is ≤ 11 on all 56
judge-like proxies.

**g4 at 300 s on the cliff gains ≈ 0.** Examples: b400_t9995 23.35 (4.6 s: 23.38 / 23.25), b400_t9998 21.20 (20.48 / 20.96). The
annealer is stuck: when the slack is smaller than the cost of any single move, only *combinations* of displacements fit.

**Bounded-displacement DP (Balas–Simonetti BS(K)).**
- Neighbourhood: all orders in which every agent moves less than K positions, i.e. exponentially many.
- Objective, maximised exactly: Σ edges (S/(Q+G₀) − 0.002R) − λ·Σ pin·T/B. T is exact because the DP state knows the set of placed
  agents. Windows and precedence are enforced in the DP.
- State: (first unplaced reference index, mask of the next K−1, last agent).
- Values live in a ring of K+1 layers; back-pointers are 1 byte. Each successor state has a unique predecessor, so transitions are
  plain stores.
- Cost per DP: K = 10 ≈ 12 ms, K = 12 ≈ 40–60 ms at N = 450.
- Validated against brute force: 0 mismatches over 24 instance/K combinations × 4 prices.
- λ is bisected geometrically, warm-started from μ.
- Effect when used offline on g4 outputs: +8…11% (b400_t9998), +2.6…3.0% (b400_t9995).

**sol_bb1 = sol_g4 plus three gated additions (+5.2 KB, total 63,543 bytes):**
1. **Decision at schedule 0.5.** It runs only if μ ≥ 60 (`BSGATE`), and only when runsLeft == 1 (n > 160), a feasible best exists and
   MAXIT is off. It first runs **one probe DP pass** (K = 10, ≤ 0.4 s) on the best order. If the probe improves F by more than 1e-4,
   the remaining anneal schedule is compressed to end 1.0 s before TL (`BSRES`). Otherwise the anneal simply continues.
2. **Final polish** with the reserved time: DP passes with bisected λ. When a pass finds nothing, K is increased 10 → 11 → 12. A
   duration guard (1.5 × the measured DP time) keeps it inside TL. Every DP result is re-validated by `evaluateOrder` and Cost ≤ B before
   acceptance.
3. **Phase-0 assist.** Only if phase 0 is still infeasible after 1 s, then every 0.5 s: cost-only DP passes (λ = 1e7) from phase 0's
   min-cost order, and phase 0 continues from the cheaper order.

Non-gated instances run exactly as sol_g4:
- byte-identical output at fixed MAXIT where phase 0 is not used;
- g4 itself is not deterministic under MAXIT once phase 0 runs, because its phase-0 temperature uses wall time.

**Numbers** (paired against sol_g4, same seed and same cores, P = 4 on 4 cores; tables in `tab_cliff.md`, `tab_conf.md`, `tab_fam.md`):

| set | instances × seeds | mean Δ log-points | se | wins |
|---|---|---|---|---|
| cliff selection set (`cliff/`, 0.999–0.9998, 8 structures) | 16 × 4 (s1–s4) | **+1.148%** | 0.283 | 47/64 |
| fresh confirmation set (`conf/`, 8 new bases incl. span-0.3 p12/p25 structures, N = 319–479) | 24 × 2 (s5–s6) | **+0.806%** | 0.239 | 31/48 |
| family 0.97–0.998 (`fam/`) | 12 × 3 | +0.012% | 0.029 | 19/36 |
| 50 judge-like proxies (`proxy/inst`) | 50 × 3 | −0.009% | 0.020 | 65/150 |

By tightness (confirmation / selection): 0.999 +0.02% / +0.23%; 0.9995 +0.66% / +0.87%; 0.9998 +1.74% / +1.94%.

These cliff and confirmation rows are from the final committed file. An earlier version (end-of-run rescue instead of the phase-0
assist) gave +1.08% ± 0.27 and +0.59% ± 0.20, the same within noise.

The largest single-instance gain is b400_t9998 at +7.3% (2 seeds: +6…10%). B1_t9998 is bimodal for both solvers (g4 seeds 22.05 /
20.37), depending on which min-cost basin phase 0 lands in. It measured −2.1% with the earlier version and +3.8% with the final one.

**Exact-min budgets** (B = best of 2×10 s cost-only runs, 8 instances): g4 is invalid on 4, bb1 on 3 (h420 is rescued). The other
three stay 1.4e-6…1.7e-6 above B: the phase-0 order is already a BS(12) local minimum of cost.

**Validity gates.** `zero_or_invalid=0` on:
- tight 16, pinned 24, small 49;
- proxies 150 runs, family 36, cliff 64, confirmation 48.

Also:
- samples s1 + s2 = 14.2551175793;
- compiles with `x86_64-w64-mingw32-g++` 13.2 (`-O2 -std=c++20`);
- size 63,543 bytes (under 64,000);
- CPU time on the largest gated instances (N = 479–500) is 4.03–4.37 s user;
- extra memory when gated: 30 MB;
- **ASan/UBSan stress**: both new paths forced on (polish gate 0, probe always commits, phase-0 assist after 5 ms, no n > 160 restriction)
  on 300 random `gen` instances with n ≤ 40 at TL = 0.3, and on 60 instances with n ≤ 60 or 100–300 at TL = 2 (polish executed on all
  60). Result: 0 invalid, 0 sanitizer reports.

## 5. What failed or is negative
- Fixed or alternative Lagrange multipliers, temperature targets, quench, glue and wall settings in the 0.97–0.998 regime (section 3).
- Feasibility repair of near-boundary infeasible states, and cost-compensated pair moves: there is nothing to harvest.
- The BS-DP polish in the realistic regime (≤ 0.998): ≤ 0.05%. Not worth its time, so it is gated off there.
- Starting the DP at K = 8 is clearly worse than K = 10 (+0.69% vs +1.1% on the selection set). Decision time and reserve variants
  (0.35/0.5; 0.5/0.8/1.0/1.2/1.6 s) are within noise.
- The rescue fixes only 1 of 4 exact-min invalid cases.

## 6. What I would do next
- **Fleet:** replace p12/p25 in `proxy/mk.sh` with `span=0.3`, which is judge-faithful. g4 is converged there, so search improvements
  will not move 12/25. Look for the 9/22 generator: structured or additive S plus a steeper cost, now that C/B can be derived from the
  r3 channel.
- **Cliff mode:**
  - try two phase-0 basins (two independent phase-0 runs, polishing the better one), because of the bimodality;
  - use the 0.2–0.6 s left after the polish converges at K = 12, e.g. by perturbing and re-polishing;
  - try K = 12 from the start when N ≤ 450.
- **Submission:** sol_bb1 can replace g4 at no expected cost on the 25 preliminary tests. It differs only when μ ≥ 60 at half time or
  phase 0 runs longer than 1 s, and it is insurance for final-set siblings with near-exact budgets.

## Files
- `../../sol_bb1.cpp`: the solver.
- `sol_bb1_exp.cpp`: the experiment version with knobs `MU0`, `MUFIX`, `GLUE`, `GBM`, `FU`, `BSMODE`.
- `gen_bb.py` (generator), `mkbase.sh`, `calib.sh`, `mincost.sh`, `setB.py`, `mkfam.sh`, `mkcliff.sh`: instance generation and budget
  calibration. Instances are git-ignored and regenerable; B can differ by about 1e-4 because the min-cost estimate is timed.
- `an.cpp` (S/edge, R/edge, Cost/B, points), `pairs.cpp` (insertion and compensated-pair optimality), `bsdp.cpp` (offline BS(K)
  Lagrangian DP plus brute-force self-test via `bf`), `tab.py` / `tab2.py` / `cmp300.sh`: tools.
