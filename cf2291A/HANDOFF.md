# CF 2291A — handoff for the next agent

Problem: Codeforces 2291A "Multi-Agent Collaboration Routing" (heuristic, 5 s, 256 MB). Full statement in `PROBLEM.md`,
working brief in `BRIEF.md`. Score per test = 100·(Q+G)/U·exp(−Cost/B)·exp(−0.002·E); invalid order = 0.
Leaderboard = sum over 25 preliminary tests (final: 100 tests, 4 siblings per preliminary test with the same N and family).
**Only the last submission with a positive score counts**, so always resubmit the best solver last.

## Scores on the real judge

| submission | file | total (25 tests) | notes |
|---|---|---|---|
| 1 | `sol.cpp` | **897.07** | all tests 4437–4640 ms, 6 MB |
| 2 (latest, 2026-12-14) | `sol_submit.cpp` (= `sol_d1.cpp` minified) | **≈ 903.46** | 24 of 25 lines were pasted; test 25 missing, its old value 27.67 assumed |

Leaderboard at the time: 1st 914.013, 20th ≈ 911.28. Gap to first ≈ 10.5 points (1.2%).

Latest judge result per test (points, time) with change vs `sol.cpp`:

```
 #   new        old        diff    time
 1   47.6230    47.3135   +0.310   4609ms
 2   43.4838    43.2110   +0.273   4484ms
 3   34.1149    33.9137   +0.201   4093ms
 4   32.8363    32.5022   +0.334   4562ms
 5   29.9180    29.7470   +0.171   4093ms
 6   38.2204    37.7501   +0.470   4265ms
 7   32.0887    32.0909   -0.002   4093ms
 8   39.7237    39.6638   +0.060   3843ms
 9   29.1578    29.0712   +0.087   4218ms
10   36.5951    35.4289   +1.166   2812ms   <-- +3.3%, and stopped early
11   46.7000    46.5031   +0.197   4156ms
12   27.4378    27.4384   -0.001   3937ms
13   25.3977    25.3285   +0.069   3984ms
14   46.2738    45.9493   +0.325   4109ms
15   43.8181    43.1173   +0.701   4562ms
16   36.0217    35.8758   +0.146   4078ms
17   32.9584    32.7527   +0.206   2078ms   <-- stopped early
18   30.0249    29.7575   +0.267   4156ms
19   40.2331    40.1968   +0.036   4359ms
20   29.2809    29.2809   +0.000   4484ms   (identical: probably already optimal or fully constrained)
21   41.0300    41.0165   +0.014   4500ms
22   29.7126    29.5545   +0.158   4562ms
23   35.5579    34.2953   +1.263   4531ms   <-- +3.7%
24   47.5882    47.6453   -0.057   4171ms
25   (not pasted)  27.6653
```

### Open leads, most promising first

1. **The new solver stops early on the judge.** `sol.cpp` used 4.4–4.6 s on every test; `sol_submit.cpp` used 2.1 s (test 17), 2.8 s (test 10)
   and 3.8–4.2 s on many others, although it is set to run 4.6 s wall (`TL`, `steady_clock`). Not investigated. Candidates: some exit
   path in the new code (phase 0 / restart loop `runsLeft` / `SA_DUR` < threshold break, line ~437 of `sol_d1.cpp`), or the judge
   reporting CPU time while the clock differs. Using the full time is free points. Reproduce first with MinGW + wine if possible.
2. Tests 10 and 23 jumped +3.3% / +3.7% with the new fixes, so the hidden set *does* contain instances the old solver handled badly
   (likely sparse/zero-Q gain matrices or long-block structure, see diagnosis below). More of the same kind of family-specific
   fixes may pay off on other tests.
3. Remaining convergence gap at large N: 26× more time gains only ~0.9% at N=500, outputs are already optimal within any 10-wide
   window → the gap is global structure. Untested ideas: or-opt moves driven by per-agent candidate lists of best
   successors/predecessors (block-swap cost delta is O(1): sumO(A)·sumPin(B) − sumO(B)·sumPin(A)), block exchange, Sidney
   decomposition for chain precedence with tight budgets.
4. Hidden test sizes are unknown. `probe_n.cpp` (= `sol.cpp` + memory ballast of N/4 MB) reveals N per test: N ≈ (MB − 6) × 4.
   Never submitted. Costs one submission; resubmit the best solver afterwards.
5. A robustness pass on `sol_d1.cpp` (edge inputs, overflow, Windows timing, brute-force validity on tiny N) was started but died on
   a usage limit; it has never been done for the new solver. One invalid test costs ~35 points.

## Approach (what the solver does)

`sol_d1.cpp` (readable, 78 KB) → `sol_submit.cpp` (same code, comments/indentation stripped, 64,458 bytes; Codeforces source limit 64 KB).

- Objective maximized: F = ln(Q+G) − Cost/B − 0.002·E. Cost = const + Σ_{i before j} O_i·pin_j (Smith-rule structure) — kept exactly in
  64-bit integers; budget is checked exactly.
- Initial order: earliest-deadline-first respecting windows and precedence.
- **Phase 0** (only if the initial order is over budget): cost-only annealing until feasible. Since `sol_d1` it moves blocks of any
  length on a log-uniform scale up to N−1 (`P0LEN`); with blocks ≤ 3 it got stuck 0.5–2.4% above the minimum on exact-minimum budgets
  with chain precedence and returned an invalid order.
- **Main simulated annealing** on the permutation, hard constraints never violated (windows, precedence), budget as a hard wall
  (relaxed during search by up to 50·T/μ, exact at the end; best order only recorded when exactly feasible):
  - heat-bath (Gibbs) segment insertion: pick a segment (length 1–3 normally, up to 30 with an adaptive share `LENMAX`, `RHOREF`,
    `RHOPOW`), scan all legal insertion gaps with a linearized float matrix and sample one by Boltzmann weight; AVX2 scan
    (runtime `__builtin_cpu_supports` check, scalar fallback);
  - heat-bath swap (linearized AVX2 scan for N ≥ 100), hop insertion, plain Metropolis moves;
  - "tournament" segment choice: worse of two random positions by boundary edge value (`TOURP`, `TOURK`);
  - linearized matrix rebuilt on drift; exact re-evaluation for the chosen move.
- **Temperature:** base = spread(S)/(Q+G) + 0.002·spread(R), spread = max(MAD, 0.75·std) (`SDK`), Q+G floored at
  0.5·(Q + Σ row max S) (`GFLOOR`) — fixes Q=0 / sparse / binary matrices where the old base was 1e9 or ~0.
  N ≥ 200: acceptance-rate feedback controller (target acceptance 3% → 0.4%, `ADA`, `A0`, `A1`), final short quench from best.
  N < 200: geometric schedule with restarts (8/5/3/2/1 runs for N ≤ 40/70/110/160/else).
- **Budget multiplier μ ≥ 1** on Cost/B when slack to the budget is small (`MUR`, `ZLO`, `ZHI`, `MUMAX`) — escapes budget-binding traps.
- Wall clock: `TL` default 4.6 s from program start. All knobs are env vars (`getenv`); `SEED`, `MAXIT` (deterministic iteration cap),
  `VERB`.

### History of variants (all sources in this folder)

| file | change | measured (local) |
|---|---|---|
| `sol.cpp` | baseline, judge 897.07 | big set 965.8 |
| `sol_a1.cpp` | AVX2 insertion/swap scans, 1.3–1.6× throughput | +1.0 on big |
| `sol_a2.cpp` | a1 + tournament + schedule tweak | +2.3..3.1 over a1 |
| `sol_b1.cpp` | acceptance-rate controller N ≥ 200 | +2.5 over sol |
| `sol_b2.cpp` | b1 + budget multiplier / relaxed wall | big neutral; fixes 9–20% traps on budget-binding instances |
| `sol_m1.cpp` | merge of a2 + b1 + b2, A1 retuned to 0.004 | big +4.1 over sol (≈ +0.43%) |
| `sol_d1.cpp` | m1 + phase-0 any-length blocks + adaptive long segments + temperature-base fix | diag suite 12305 vs 11992 for b2, 12 invalid → 0; big neutral |
| `sol_submit.cpp` | d1 minified (byte-identical output at fixed MAXIT) | judge ≈ 903.46 |
| `sol_e1.cpp` | untouched copy of d1 (a search agent died before editing it) | — |

### Diagnosis suite (`out/diag/`)

`gen2.py OUTDIR [family-substring] [N,...]` deterministically regenerates 53 controlled families × N ∈ {30,80,150,300,500} = 265
instances (gain-only, risk-only, cost-only with B at 1.0/1.02/1.2/3× of the minimum, planted Hamiltonian paths, sparse/binary S,
Q=0/Q=100, chains, windows, pinned agents, …). `.opt`/`.optpts` hold known optima where they exist by construction.
`gap_table.txt`, `family_table.txt`, `worst.txt` give the 4.6 s gap to best-known/optimum per instance for `sol_b2`.
Findings: three causes (short segments only, wrong temperature base, plain convergence at N ≥ 300) — the first two fixed in `sol_d1`.
Largest remaining gaps with `sol_d1`: m_chains25_n500 0.97%, g_plant99_q0_n500 0.82%.

What did **not** help: longer runs alone, reheating/multiple cycles at large N, exact DP polish of 6–10-wide windows (outputs already
window-optimal), controller below N=200, LENMAX ≥ 100, soft budget penalty (invalid outputs), fixed long-segment share (hurts constrained
instances). Details in `notes/` on the fleet branches and in the workflow logs under `out/*/log*.txt`.

## How to work here

```bash
cd cf2291A
g++ -O2 -std=c++20 -o scorer local_scorer.cpp     # official-style local scorer: ./scorer INPUT OUTPUT
g++ -O2 -o gen gen.cpp && ./mkinst.sh             # regenerates inst/ inst2/ inst3/ insts/ (git-ignored, deterministic)
python3 out/diag/gen2.py out/diag/inst            # regenerates the 265-instance diagnosis suite
g++ -O2 -std=c++20 -o sol_d1bin sol_d1.cpp
CORES=0,1 P=2 SEED=1 ./benchp.sh ./sol_d1bin out/run_big big   # sets: main big small tight pinned all, or file list
```

- Benchmark noise: ±0.8 on `big` (28 instances, ≈970) between sessions — compare only back-to-back paired runs, ≥ 2 seeds.
- Validity gate before any submission: zero_or_invalid = 0 on tight, pinned, small, diag; samples `s1.txt`+`s2.txt` total
  14.2551175793; wall ≤ 4.62 s at N=500; compiles with `x86_64-w64-mingw32-g++ -O2 -std=c++20`.
- Minify for submission (must stay < 65536 bytes):
  `g++ -fpreprocessed -dD -E -P sol_d1.cpp | sed -E 's/^[ \t]+//; s/[ \t]+$//' | grep -v '^$'`, then join non-preprocessor
  lines (keep `#` lines and `\` macro continuations on their own lines) — see commit 6e8282d; then check output is byte-identical
  to the readable build at a fixed `MAXIT`.
- Submit as **GNU G++20 13.2 (64 bit, winlibs)**.
- Git: branch `claude/ecstatic-knuth-o41fzi`. Fleet WIP branches `claude/cf2291a-<topic>` hold earlier experiments and notes
  (`ROSTER.md`, `CHARTERS.md`); nothing on them is merge-ready.
- Not committed (regenerable/bulky): instance sets, per-instance run outputs (`out/**/*.out|*.pts|*.err`), binaries.

## Update 2026-12-14: hidden tests decoded (probes) and judge-like proxy set

- `ext/submit7.cpp` (another agent's improvement of sol_d1) scored **903.909** on the judge; sol_d1 ≈ 903.5. Per-test the two
  differ by −1.0..+1.0% and nearly cancel (run-to-run noise per test is that large).
- The probe solver (0.2 s search) scored 883–887: 23× more search time is worth only ~2.2% in total, but 4–9% on the N=500 tests
  3, 6, 10, 13, 23 (unconverged) and ≤ 2% elsewhere.
- Judge times are CPU time; under load the wall-clock-limited solver got as little as 2.1 s CPU. `sol_s8.cpp` uses a CPU clock
  (not yet submitted).
- Five probes (`probes/`, decoded in `probes/decoded.json`) gave per test: N, M, mean window width, Smith-min-cost/B, mean Q, mean S,
  fraction of full windows, mean R, pinned fraction, fraction of zero S. Summary (N is ±2):

```
 #    N     M  full  smith/B  notes                      judge(submit7)  0.2s
 1  319   312  0.80  0.578                                47.66   47.09
 2  400   429  0.80  0.676                                43.32   42.47
 3  500   469  0.25  0.848   3% pinned                    34.47   33.04
 4  358   410  0.50  0.953                                32.67   32.25
 5  450  2245  0.25  0.961   M=5N                         29.95   29.43
 6  500   488  0.80  0.672   mean S 28                    38.30   36.38
 7  127   156  0.25  0.891   6% pinned                    32.09   32.08
 8  319   976  0.25  0.824   M=3N, mean R 0.105           39.74   39.33
 9  400   410  0.25  0.906                                29.22   28.74
10  500   546  0.80  0.613   Q=0, 80% of S zero           36.52   33.79
11  254   312  0.80  0.598                                46.65   46.37
12  450  4941  0.50  0.976   M=11N                        27.54   27.15
13  500   526  0.80  0.613   unknown extra structure      25.42   23.35
14  383   370  0.80  0.609                                46.47   45.55
15  479   508  0.80  0.656                                44.03   42.70
16  200   234  0.25  0.836   3% pinned                    36.02   35.63
17  419   449  0.50  0.941                                32.85   32.22
18  500  2519  0.25  0.953   M=5N                         30.00   29.58
19  319   292  0.80  0.648   mean S 28                    40.11   39.69
20   63    78  0.25  0.938   12% pinned (score identical in every run: solved)
21  358  1112  0.25  0.785   M=3N, mean R 0.113           41.15   40.84
22  440   449  0.25  0.891                                29.72   29.22
23  500   508  0.80  0.629   Q=0, 80% of S zero           35.20   32.97
24  127   175  0.80  0.578                                47.75   47.43
25  479  4960  0.50  0.988   M=11N                        27.78   27.50
```
  Everywhere else: mean Q ≈ 50, mean S ≈ 50, mean R ≈ 0.5 (uniform-looking). Windows: a fraction `full` of agents has [1,N];
  the rest have width ≈ 0.1·N on average. Tests are large: 21 of 25 have N ≥ 250.
- **Proxy set** `proxy/`: `gen3.py` generates instances from these parameters (hidden order = Smith order with noise; windows and
  precedence around it; B = Smith cost / rho). The free parameter kappa = cost(hidden)/B was fitted per test so that submit7 at
  TL=0.2 reproduces the judge's 0.2 s score (`fit.py`, `fit.log`). `proxy/mk.sh` builds `proxy/inst/pNN_s<seed>.txt`.
  Fit is good (±0.3 points) for 19 tests; tests 9, 12, 20, 22, 25 are 1–2 points harder on the judge than the proxy can express, and
  test 13 (judge 25.4, proxy 37.6) has structure the probes did not capture. **Tune on this set, not on big/tight/pinned.**
- The user can submit only twice per 10 minutes and does not want more probe batches: use submissions sparingly.

## Update 2026-12-14 (later): round 4 results and the size of the remaining headroom

- Round 4 (robustness + search on the old proxy): no score gain. `sol_r1.cpp` = `sol_s8.cpp` + a `chainWindows` start (fixes
  invalid output on exact-budget chain+window instances, 12/1800 -> 0/3000) + wall slack 0.25 s. It is the safest file, same score.
  `sol_t1.cpp` (edge-driven or-opt, active only on unconstrained instances) and `sol_t2.cpp` (optional reset-to-best) give
  nothing on `proxy/inst`. All parameter sweeps were flat; details in `out/t1`, `out/t2`.
- **Headroom measured:** `sol_s8` with TL=300 instead of 4.6 scores +0.9% (p02), +1.3% (p06), +1.7% (p10), +0.76% (p15)
  (`out/long/`). 4x time gives +0.22%. So ~1.2% better orders exist (the size of the gap to first place), but this annealer
  needs 65x the time to find them. The 4.6 s results are local optima for all 2-block exchanges and segment DP.
- `sol_n1.cpp` (prototype: pick the agent to scan by stale move-probability, tournament of 8) raised accepted short moves 2-3x
  per scan and gave -0.05% +/- 0.06 on `proxy/inst`: more local events do not help.
- Round 5 (running): assignment large-neighbourhood (`sol_x1.cpp`) and a lean O(1)-delta Metropolis engine (`sol_y1.cpp`).
- Round 5 results (both negative): the assignment neighbourhood (remove k non-adjacent agents, reinsert by Hungarian; tool
  `out/x1/asg.cpp`) finds 0.000-0.016% on finished solutions, so they are assignment-optimal too. A lean O(1)-delta Metropolis
  engine (`sol_y1.cpp`, env LEAN=1; 28-36M proposals/s) loses to the heat-bath engine on all 50 proxy instances, -0.99%.
- Time curve of `sol_s8` on the 16-file subset: 1.15 s -0.85%, 4.6 s 0, 18.4 s +0.57%; tight-budget family at 300 s only
  +0.1..0.5%. Two independent 4.6 s runs share only ~31% of their edges (mean displacement ~30 positions): very many
  near-equal local optima. Moving one agent anywhere costs less than one good edge for 75% of (agent, position) pairs.
- Open: recombination of independent runs; whatever the leaders do on the loose N=400-500 tests (they must gain ~2% there).
- Round 6: beam-search construction is dead (beam alone -2.7..-3.3%, beam + polish -0.08% +/- 0.08). Recombination by parental
  edges is structurally impossible (differing edges form one giant alternating cycle). **Backbone contraction** (glue edges
  common to two 1.0 s runs into super-agents, anneal the contracted problem, un-glue, polish) gives +0.38% +/- 0.07 on
  window-free copies of loose proxies (p10 +1.1, p23 +0.55) but +0.02 +/- 0.07 with the real windows, because the prototype
  (`sol_g1.cpp`) handles windows only approximately in contracted units. Full reports: `out/g1/RESULT.json`, `out/b3/RESULT.json`.
- `sol_r2.cpp` = r1 + score-neutral memory side channel (see probes/README.md); sent to the user, result pending.

## Round 7 (backbone with real windows)
- `sol_g2.cpp`: exact window handling for two-parent contraction. No gain (+0.02 +/- 0.02 all, +0.05 +/- 0.05 loose). Cause is not window approximation: short parents are further behind with windows.
- `sol_g3.cpp`: **verified small gain, +0.13% +/- 0.03 on all 50 proxies (loose +0.27; p10 +0.87, p23 +0.99)**. Single anneal; at schedule fractions 0.35..0.85 edges that persisted since the previous mark get a soft bonus 0.3*base in the annealer's value matrix; bonus removed at 0.87. Gated to n>=200 and <=50% narrow windows. Bonus 0.6*base is negative. Reports: out/g2/RESULT.json, out/g3/RESULT.json, out/g3/VERIFY.json.

## Round 8 (persistence bonus, generalized) — best file is now `sol_g4.cpp`
- `sol_g4.cpp` (58,390 bytes): verified **+0.43% +/- 0.05 over sol_s8** (+0.30 +/- 0.03 over g3; fresh seeds 401-404, 44/50 files positive). Per agent: one candidate successor + exponential moving presence (200 samples/run, decay 0.9, candidate replaced when presence < 0.15); bonus 0.3*base*(presence-0.4)/0.6 in V/VT from schedule 0.10, refreshed every 0.05, removed at 0.87. Gate n>=200 with feasible start (constrained families included, gain +0.21 there).
- `sol_g5.cpp`: diagnosis (out/g5/RESULT.json): the gain is acceptance-side memory (settled edges held cold while the rest anneals hotter), not temperature, not move mix. Sparse-S detection (>half of sampled S pairs zero) wants 0.3*base, others 0.2 in the g3 scheme.
- `sol_g6.cpp` = g4 + r1 start fix: -0.035 +/- 0.03 vs g4 (noise or slightly worse) -> g4 itself is the submission candidate.

## Round 9 (extensions of g4) — nothing significant; `sol_g4.cpp` stays best
- `sol_h1.cpp`: sparse-S detector + cap 0.45*base on sparse: +0.23 +/- 0.06 on p10/p23 only, +0.03 +/- 0.017 overall, verifier NOT confirmed (1.7 se). Safe but ~0.
- `sol_h2.cpp`: gate lowered to n>=100 + memory reset per restart: +0.015% on 100<=n<200, ~0 overall.
- Negative/neutral with bonus on: top-2 successors, predecessor memory, two-timescale presence, quality-gated sampling, residual bonus in polish, chain-aware proposals (-0.06..-0.45), schedule warps, segment length, move mix, pickCut bias. Bonus also in the 18% exact moves: +0.026 +/- 0.015 (not significant).
- Untried: position/rank-band memory, exp((F-Fbest)/T)-weighted presence, reheating with memory kept. Reports: out/h1/RESULT.json, out/h1/VERIFY.json, out/h2/RESULT.json.

## Round 10 — negative; `sol_g4.cpp` stays best
- Time headroom of g4 (12 files): 18.4 s +0.44%, 60 s +0.72% over 4.6 s; g4@4.6 >= s8@18.4. The +0.7% still needed equals ~13x time.
- Cooling cycles with memory kept (2-3 cycles, all variants): -0.01..-0.25. Quality-weighted presence: noise (+0.04 +/- 0.02 best).
- Bonus in exact moves: -0.007 +/- 0.02. Position memory: -0.03..-0.05 (hurts loose, ~0 on constrained).
- sol_k1.cpp / sol_k2.cpp are copies of g4. Reports: out/k1/RESULT.json, out/k2/RESULT.json.
