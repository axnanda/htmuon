# fleet/rev — fresh-eyes audit of sol_g4 (key: rev)

**Bottom line.** No modelling error and no unused degree of freedom: sol_g4 is exactly optimal on every one of 5,300
brute-forced instances with N ≤ 11. Beyond N = 11, a new exact checker (`dpexact`) found two rare search traps at
N = 16–20 on adversarial instances. `sol_rev.cpp` fixes both: 1152/1152 certified optimal, against 1147/1152 for sol_g4. It changes
**nothing** on judge-like inputs: byte-identical to sol_g4 for N ≥ 200, and byte-identical decisions on the p07/p20/p24
proxies in MAXIT mode. So it is a robustness option, not a score gain. Small tests: 20 behaves as solved, 7 and 24 do not,
but only ≈0.02 and ≈0.09 points per test are recoverable and restart allocation is flat. Clock: correct. Starvation costs
≈0.2 points per submission; the only remedy is a longer wall cap, which is not worth its risk without a probe (design below).
Side finding for the budget-bound effort: proxies with B ≈ 1.002 × constrained-minimum cost reproduce the judge's
per-edge S and R for tests 12 and 25. The current proxies do not.

## 1. Statement re-derived (independently of all notes)

* log Points = ln(100/U) + ln(Q+G) − Cost/B − 0.002·E, with U = Q + 100(N−1) and Q constant. Cost = L0·Σpin + Σpout·O (both
  constant) + Σ_{i before j} O_i·pin_j. The objective of sol_g4 (`scoreOf`) is exactly this. The constants are
  included in curC, so Cost/B and the budget check are exact 64-bit integers (max Cost ≈ 1.3e14, no overflow).
* G and E use only the N−1 adjacent pairs (an open path): no first or last terms, no wrap-around. The sentinel rows are
  zero, which is correct. Budget equality: Cost == B is valid, and the solver tests `curC <= B` everywhere (verified on
  instances where every feasible order has Cost == B).
* Output: N integers, any whitespace. The only freedom is the permutation; nothing else in the statement or scorer can
  be exploited. U == 0 only when N = 1 and Q = 0 (handled). Q+G == 0: every order scores 0 (handled, log(1e-9)).
* Parser: ints stop at non-digits; reals accept `d`, `d.`, `d.ddd`; `\r` counts as whitespace. Storing S/R as float
  changes points by < 1e-7 relative (G error ≤ 2e-3 at N = 500).
* Window tightening (ancestor/descendant counts, propagation along edges) is implied by the constraints, so no feasible
  order is excluded. `evaluateOrder` checking direct predecessors only is sufficient (transitive reduction).

## 2. Brute force N ≤ 11 (tools: `brute.cpp`, `small_cmp.py`)

Exhaustive DFS over all permutations, checked against the original (untightened) windows, precedence and exact budget,
scored like `local_scorer.cpp`. Families: gen 0–12; `p` (gen3.py with random M, windows, rho, kappa, S/R types);
`u` (unconstrained, gen3.py with full windows, M = 0); `z` (adversarial: S/R ties, zero O, Q = 0, pinned agents,
B = cost of a hidden order, +0..3, ×1–1.5, or 1e15).

| run | instances | with ≥ 2 feasible orders | sol_g4 gap > 1e-9 rel. | invalid |
|---|---|---|---|---|
| N = 2..9, 16 families × 40 seeds, TL = 0.2 | 5120 | 2525 | **0** | 0 |
| N = 10 (u,z,p,0,2,5,6 × 20) + N = 11 (u,z,p,0,6 × 8), TL = 0.3 | 180 | 173 | **0** | 0 |

Gen families 4, 7, 9 have exactly one feasible order at N ≤ 9, so they are uninformative there; they are covered by §3.

## 3. Exact certification N = 12..20 (tool: `dpexact.cpp`; plus Lagrangian `dpbound.cpp` and `dplabel.cpp`)

`dpexact` is a DP over (subset, last) whose labels hold the exact (Cost, G, E). A label is dominated when it has
C ≤, G ≥ and −C/B − 0.002E ≥ another label's; this is valid because future terms depend only on the subset and the last
agent. It prunes with an optimistic completion bound against the solver's score (Σ max in-S, Σ min in-R, Smith cost of
the rest). The output is either a certificate that no order beats the solver's, or the better order. It runs in
≤ 1 s at N = 20. It was validated on 192 checks against brute force (N = 6–10): weak orders were flagged with the true
optimum, and optima were certified.

| sweep (16 families, N = 14/16/18/20, 6 instances each) | sol_g4 optimal | sol_rev optimal |
|---|---|---|
| TL = 1.0, SEED = 1 / 2 / 3 | 382 / 383 / 382 of 384 | **384 / 384 / 384** |

The TL = 0.5 sweep (480 instances, N = 12–20) gave 477/480. Its three failures were z_16_3, z_18_4 and z_20_1; at
TL = 4.6 the first two are optimal in 3/3 seeds. Failures of sol_g4 (instances kept in `cases/`):

* **(a) Budget equal to the unconstrained minimum cost, with tiny cost violations** (`z_20_1`: 10 agents with O = 0
  form a tie group; many swaps cost ΔC ≈ 17 on B = 1.65e9). The relaxed budget wall
  (B + min(0.05, 50·T/μ)·B, still ≈ +3300 at μ = 1e4) lets the walker live just outside the feasible set, so a feasible
  best is recorded only rarely. For N < 200 there is no exact-wall final phase; the N ≥ 200 quench has one.
  Optimum 24.0562. sol_g4 at TL 4.6: 24.06 / 23.59 / 21.88; at TL 1: 22.49 / 23.59 / 22.58 / 23.59.
  WALL=0 or MUR=0: 24.0562 in 4/4 runs.
* **(b) Two-block exchange past narrow windows** (`f2_18_3`, gen family 2, N = 18). The trapped and optimal orders
  differ by swapping blocks (7,10) at positions 2–3 and (9,18) at 14–15. Insertion is blocked by the windows of the
  agents in between, and the 3-move swap path needs precedence-violating intermediate states. sol_g4 reaches the
  optimum (31.2093) in 2 of 4 seeds even at TL 4.6; otherwise it stays at 30.7401 (−1.5%).

## 4. `sol_rev.cpp` = sol_g4 + two changes, both active only for N < 200

1. **Exact-wall final phase** (env `FQ`, default 1; `FQMU`, default 1). For the last `qFrac` = 10% of each restart run:
   if over budget, continue from the best feasible order; set the wall to B exactly and μ to 1. This mirrors what the
   N ≥ 200 quench already does (`if(ada&&qDone)w=B`).
2. **Equal-length non-adjacent block exchange** (env `PBX`, default 10 for N < 200, else 0). It takes 10 of the 20 points of
   the 3-cycle share in the Metropolis mix. It swaps blocks [a,a+L) and [b,b+L) for L = 2..3, so the agents in between
   keep their positions. ΔC = O_B·P_M + O_B·P_A + O_M·P_A − O_A·P_M − O_A·P_B − O_M·P_B, with 3–4 boundary edges.
   Checks: windows of both blocks; successors of A-agents in [a+L,b+L); predecessors of B-agents in [a,b).

Gates, all passed: 60,824 bytes; compiles with x86_64-w64-mingw32-g++ 13.2 `-O2 -std=c++20` (clock code untouched; no
wine available to run it); samples 14.0714859355 + 0.1836316438 = 14.2551175793; zero_or_invalid = 0 on tight, pinned,
small and all 50 proxies; stress 600 × N ≤ 14 and 200 × N ≤ 130: 0 bad. VERB state checks: drift 0, layout mismatches 0.
Byte-identical to sol_g4 under MAXIT for N = 200/254/400/450/500 proxies. The FQ part alone is also byte-identical on
p07/p20/p24 under MAXIT, because the budget does not bind at the end of those runs.

Measured on judge-like inputs (paired, 3 seeds, TL 4.6). FQ alone vs g4 on p07/p20/p24 × 10: +0.017% ± 0.010. This is
**noise**: decisions are provably identical, yet it shows 2.3 se on p24. Treat 2.5 se claims with care and confirm on
fresh seeds. PBX = 10 vs 0 on p07/p24 × 10: +0.016% ± 0.015 (n.s.). p20 values unchanged. Regression sets, FQ-only build vs g4
(2 seeds): tight 348.80 vs 348.77, small 1662.23 vs 1662.30, pinned 743.49 vs 743.63. Final build, 1 seed: tight
348.79, pinned 743.51, small 1662.37. These differences are run-to-run noise. Under MAXIT the FQ part is byte-identical
to g4 on every set instance checked with N < 200: s0_n140, s1_n90, s1_n140, c11_n80_1, and the exact-minimum-budget
t7_n50, t8_n50, t9_n20_1 and t9_n100_1. Above N = 200 the code is identical.

**Recommendation:** optional. Expected judge change is ≈ 0 on the 25 known tests. It hardens the 15 final tests with
N < 200 (siblings of 7, 20, 24) against both trap classes at zero measured cost. If adopted, the minified build must be
re-verified as usual.

## 5. Small judge tests 7, 20, 24 (proxies: 10 instances each, `sm/`, built with proxy/gen3.py using mk.sh parameters)

* **Judge history contradicts "identical across submissions" for test 24:** sol.cpp 47.6453, d1 47.5882, submit7 47.749,
  probe (0.2 s) 47.425, g4 ≈ 47.7. Test 7: 32.0909 / 32.0887 / 32.092 / 32.076 (nearly stable). Test 20: 29.2809 in every run.
* **p20 (N = 63): behaves as solved.** All 10 instances give identical values across 9 runs each: 3 seeds of g4, 3 of
  rev, 3 of rev+PBX, plus TL 1.0. 30 s runs on 4 instances reproduce the value to 1e-7. This matches the judge. It is not
  a proof: subset DP stops at N ≈ 20.
* **p07 / p24 (N = 127): not solved.** Seed spread per instance ≈ 0.05–0.1% (p07) and 0.1–0.3% (p24). A 40 s run beats the
  mean of 12 runs at 4.6 s by +0.03..+0.12% (p07) and +0.10..+0.30% (p24), about the same as the best of 12 short runs.
  That is ≈ 0.02 and ≈ 0.09 points per test, ≈ 0.5 points over their 10 final tests.
* **Restart allocation is not a lever:** RUNS=1 vs default 2: +0.001% ± 0.018; RUNS=4 vs 2: −0.021% ± 0.012 (20 instances × 3 seeds).

## 6. Clock and judge starvation (unchanged in sol_rev)

`now() = max(cpu, wall − WALL0 − 1.0)`; stop at now() − T_START ≥ 4.6. CPU time is process-wide kernel+user
(GetProcessTimes, 15.6 ms ticks, or CLOCK_PROCESS_CPUTIME_ID). WALL0 is a static initialiser, i.e. it starts before main.
The clock is checked every 256 iterations, and assignment() has its own deadline. Phase 0, the restarts and the quench are
all fractions of the same clock, so a starved run compresses its schedule and still finishes it. Unstarved runs stop at
≈ 4.6 s CPU (judge shows 4.44–4.64 s); starved runs stop at wall 5.6 s, which the judge has accepted. No defect found.

* Measured cost of starvation (8 large proxies × 2 seeds): 2.2 s CPU −0.32% ± 0.12; 3.4 s −0.13% ± 0.07 vs 4.6 s.
  At ≈ 3 starved tests per run this is **≈ 0.2 points per submission**. Raising TL from 4.6 to 4.8 s CPU would gain
  ≈ +0.01%, which is not worth any risk.
* The time can be recovered only by stretching the wall cap. The judge's real-time limit is unknown, and a killed test
  costs 30–48 points. Break-even needs P(kill) ≲ 0.3–0.5%, which cannot be claimed. **Safest: keep 5.6 s.**
* If the information is wanted, a cheap probe: the best solver, unchanged, except that on test 20 only (N = 63, M = 78:
  solved in 0.2 s, identical every run) it sleeps with no CPU until wall X (e.g. 7.5 s) before printing. If accepted,
  the real-time limit is ≥ X even for an idle process; a starved process consumes CPU, so it is safer still. The wall
  slack could then go to about X − 1. If it is killed, resubmit the best solver. Value ≤ 0.2 points per run, so low priority.
* Rejected: raising process or thread priority to win CPU share. It takes CPU from other judge processes.

## 7. Side finding for the budget-bound tests (9, 12, 13, 20, 22, 25)

`tighten.py` makes a proxy variant with B' = (min cost under windows + precedence, found by g4 on an S=R=0 copy) × (1+δ).
On p12/p25 with δ = 0.002, g4 scores 26.7–27.6, with S/edge 79–80 and R/edge 0.15–0.19. This matches the judge's tests
12 and 25 (27.52 / 27.76; S/edge 80; R/edge 0.18–0.20). The current proxies score ≈ 29 with S/edge 84 and R/edge 0.13;
their B is already only 1.2% (p12) / 0.7% (p25) above the constrained minimum. So **judge tests 12 and 25 most likely
have budgets ≈ 0.2–0.4% above the constrained minimum cost: tune on such variants.** Tests 9 and 22 are not matched:
δ = 0.01 reproduces their score (29.2–29.7) but not their per-edge pattern (S/edge 85, R 0.14 vs judge ≤ 71, 0.08–0.10).
At δ = 0 (B exactly at the found minimum) results become fragile (seed spread up to 6%), and WALL=0 / MUR=0 change
scores by −1..+8%. At δ = 0.002, WALL=0 vs default: +0.043% ± 0.053 (8 instances × 3 seeds), not significant.

## What I would do next

1. Build a δ ≈ 0.002–0.004 proxy set for tests 12/25 (and 5, 18, 4, 17 with high rho) and run the budget-bound tuning
   there. The current proxies are too loose for those tests.
2. If small-N robustness matters for the final set, merge sol_rev's two N < 200 changes, then re-minify and re-verify.
3. Only if a submission is spare: the wall-limit probe of §6.

Files: `brute.cpp`, `dpexact.cpp` (+ `dpbound.cpp`, `dplabel.cpp`), `small_cmp.py`, `mid_exact.py`, `validate_exact.py`,
`multi.py`, `cmpcsv.py`, `tighten.py`, `stressb.sh`; logs `small_*.log`, `mid_*.log`, `mx_*.log`; per-run results `e*.csv`
(columns: instance, seed, points, cost, gain, risk, order); trap instances in `cases/`. Proxy copies in `sm/` are not
committed: regenerate them with gen3.py (mk.sh parameters, seeds 1–10) and tighten.py.

## Reproduce (from cf2291A/)
```
for b in brute dpexact dpbound dplabel; do g++ -O2 -std=c++20 -o fleet/rev/$b fleet/rev/$b.cpp; done
g++ -O2 -std=c++20 -o sol_rev sol_rev.cpp
python3 fleet/rev/small_cmp.py ./sol_g4 LOG 0.2 40 2,3,4,5,6,7,8,9            # brute-force campaign
python3 fleet/rev/mid_exact.py ./sol_rev LOG 1.0 6 14,16,18,20 0,1,2,3,4,5,6,7,8,9,10,11,12,p,u,z 4 1
mkdir -p fleet/rev/sm; for s in $(seq 1 10); do                                # small-test proxies
  python3 proxy/gen3.py fleet/rev/sm/p07_s$s.txt 127 156 0.25 0.891 0.963 seed=$s
  python3 proxy/gen3.py fleet/rev/sm/p20_s$s.txt 63 78 0.25 0.938 1.000 seed=$s
  python3 proxy/gen3.py fleet/rev/sm/p24_s$s.txt 127 175 0.80 0.578 0.660 seed=$s; done
python3 fleet/rev/tighten.py proxy/inst/p12_s1.txt fleet/rev/sm/p12t2_s1.txt 0.002   # tight-budget variant
python3 fleet/rev/multi.py OUT.csv ./sol_g4 - 1-3 4 fleet/rev/sm/p24_s*.txt        # multi-seed runs
```
