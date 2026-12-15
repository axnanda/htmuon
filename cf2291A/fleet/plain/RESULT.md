# fleet/plain — penalty-based O(1)-move simulated annealing (independent attempt)

**Verdict: negative.** A cheap-move Metropolis annealer, written before reading sol_merge, loses to sol_merge by
**−2.90% ± 0.43** (TL 4.6, 24 pairs) and **−2.7%** (TL 8.8) on the 12 loose proxy-v2 tests. It also loses at every run time
up to 60 s: my 60 s result is below sol_merge's 1.2 s result on both tested files. It is not competitive on any loose or
constrained test. A hybrid (my SA for the fluid phase, then sol_merge's refinement) is **not indicated**, because sol_merge
makes more accepted medium-range relocations per CPU second than my SA does, including early in the run (numbers below).

## What I built (`cf2291A/sol_plain.cpp`, 29.9 KB, compiles with g++ and x86_64-w64-mingw32-g++ 13)
- State: `perm[0..N+1]` with sentinels, `pos`, double prefix sums `PO/PP` (exact: all values < 2^53), per-position windows
  `LLp/RRp`, prefix count of non-full-window agents. Float matrix `W = S/(Q+G) − 0.002R`, rebuilt when G drifts 0.1%.
- One general move: **block swap** `[i,j)↔[j,k)`. Insert is a block swap with one block of length 1; a segment move has a block
  of length 2–6. ΔW needs 6 lookups and ΔCost = O(M)·pin(A) − O(A)·pin(M) is O(1) via prefix sums. There is also a separate
  point swap. Accepting a move updates the state in O(|k−i|).
- Proposals: 80% **targeted** (pick x, pick y from x's top-8 successors or predecessors, ranked by W minus the cost of moving x
  or y from its Smith rank next to the other; x lands next to y or y next to x). The other 20% are random distance d (mix of
  U[1,4], log-uniform [1,64] and log-uniform [1,N]), split insert 55%, swap 25%, segment 20%.
- Constraints are **penalties**: number of violated precedence edges (O(deg) over the smaller block), window distance
  (O(block) loop, skipped when the block has no non-full agent), and budget overflow. Weights grow geometrically up to 85%
  of the schedule: λP 0.01→1, λW 0.003→0.3, λB 2→2000 (per unit of Cost/B over B). Early reject: when the state has no
  violations, penalty deltas are ≥ 0, so a move that fails the threshold on its base delta is rejected before any penalty
  is computed.
- Temperature: geometric from 0.5·base to 0.05·base, where base = mean|S−S̄|/(Q+0.85·100(N−1)) + 0.002·mean|R−R̄| (data-derived).
  The Metropolis test is `Δ ≥ T·ln u` with a 64K ln-table and xorshift64.
- Validity: feasible fallback from modified-deadline EDF list scheduling that prefers the smallest Smith key whenever an
  EDF feasibility check of the remainder passes. Best state is recorded only when it is fully feasible (exact long-double
  check). Brute force for N ≤ 8.
- Speed: **18–21M proposals/s at N=500** (32M/s with untargeted proposals only).
- Gates: 0 invalid on tight (16), pinned (24) and small (49) at TL=1; samples 14.0714859 + 0.1836316 = 14.2551176.

## Results (proxy v2 from claude/fleet-bb2 `fleet/pv2/mk.sh`; A = sol_merge from claude/fleet-mid, B = plain; paired concurrent runs on separate pinned cores; `pair.sh`)

### Loose tests. TL 4.6 uses seeds s1 and s2. TL 8.8 uses s1 and s2; for s1 the penalty defaults were identical but the
### code was before the (unused, PSCAN=0) scan branch.
| test | N | merge 4.6 | plain 4.6 | diff 4.6 | merge 8.8 | plain 8.8 | diff 8.8 |
|---|---|---|---|---|---|---|---|
| p01 | 319 | 48.291 | 47.320 | -2.03% | 48.351 | 47.591 | -1.58% |
| p02 | 400 | 43.739 | 42.765 | -2.25% | 43.786 | 42.860 | -2.14% |
| p03 | 500 | 34.708 | 33.435 | -3.74% | 34.904 | 33.689 | -3.54% |
| p06 | 500 | 38.321 | 37.023 | -3.45% | 38.465 | 37.150 | -3.48% |
| p10 | 500 | 36.702 | 34.382 | -6.55% | 37.094 | 34.677 | -6.74% |
| p11 | 254 | 46.785 | 46.104 | -1.47% | 46.825 | 46.233 | -1.27% |
| p14 | 383 | 46.752 | 45.803 | -2.05% | 46.833 | 45.859 | -2.10% |
| p15 | 479 | 44.427 | 43.402 | -2.33% | 44.515 | 43.475 | -2.36% |
| p19 | 319 | 39.945 | 38.933 | -2.57% | 40.000 | 39.145 | -2.16% |
| p21 | 358 | 40.869 | 40.583 | -0.70% | 40.858 | 40.625 | -0.57% |
| p23 | 500 | 36.045 | 33.543 | -7.20% | 36.171 | 33.968 | -6.28% |
| p24 | 127 | 47.275 | 47.073 | -0.43% | 47.343 | 47.146 | -0.42% |

Means: TL 4.6: −2.90% ± 0.43 (n=24). TL 8.8: s1 −2.76% ± 0.55, s2 −2.69% ± 0.63. The gap shrinks with N: about −0.4% at
N=127, −0.6 to −1.5% at 254–358, and −3.5 to −7% at N=500. It is worst on the sparse-S tests p10 and p23.

### Constrained and pinned tests (TL 4.6, s1)
With soft penalties from the start (λP0=3e-4, λW0=1e-4), the dense-precedence tests **fail**: p05 −46%, p12 −41%, p18 −47%,
p25 −44%. The SA strands with ~5 violated edges that no single move repairs, so only the fallback order is returned.
p20 is −14%. With the final medium start (λP0=0.01, λW0=0.003) nothing fails. Against effectively hard penalties
(λP0=3, λW0=1) the medium start is **+0.09% ± 0.08** over 13 tests, i.e. neutral. **Soft walls buy nothing measurable in
this framework.**
The other constrained tests against merge (soft start, s1): p04 −1.4, p07 −0.4, p08 −0.8, p09 −1.6, p13 −1.7, p16 −1.0,
p17 −1.7, p22 −1.8%. With the medium start, totals over the 13 tests are 397.25 for plain vs 402.03 for merge (≈ −1.2%).

### Convergence (s1, single runs)
| TL s | 1.2 | 2.4 | 4.6 | 8.8 | 20 | 60 |
|---|---|---|---|---|---|---|
| merge p06 | 37.946 | 38.166 | 38.270 | 38.441 | 38.461 | 38.504 |
| plain p06 | 36.481 | 36.700 | 36.723 | 37.038 | 37.457 | 37.429 |
| merge p10 | 36.762 | 37.244 | 37.244 | 37.384 | 37.299 | 37.481 |
| plain p10 | 34.147 | 34.060 | 34.935 | 34.993 | 35.809 | 36.182 |

Plain at 60 s is below merge at 1.2 s on both files. Earlier on p06 merge gave 37.00 at TL 0.3 and 37.53 at TL 0.6, so plain at
60 s (37.4–37.7 over several schedules) ≈ merge at about 0.6 s, a time-efficiency ratio of about 100×.

### Move economy at TL 4.6 (s1; merge from an instrumented copy that counts heat-bath accepts with |Δpos| > 15)
| | merge scans | merge acc/s | merge far15/s | plain proposals | plain acc/s | plain far15/s |
|---|---|---|---|---|---|---|
| p03 | 23.0M | 98.7k | 18.4k | 93.6M | 14.9k | 5.7k |
| p06 | 16.0M | 44.7k | 22.8k | 97.1M | 19.0k | 14.0k |
| p10 | 13.7M | 36.9k | 21.2k | 89.1M | 5.6k | 3.9k |
| p23 | 14.1M | 36.9k | 21.1k | 82.1M | 4.0k | 3.0k |

The premise that O(1) proposals give more events per second is false here. The scan prices ~50 gaps for ~250 ns (cumulative
cost, sequential access) and puts the agent in a thermally good gap. One Metropolis proposal costs ~50 ns for one gap.
Hitting a specific good (agent, gap) pair at random takes ~1/(N·range), so the scan makes **2–9× more accepted moves and
1.6–7× more accepted relocations beyond 15 positions per CPU second**, at the same number of evaluated gaps per second.

### Other variants tried (p03 and p06, s1, TL 4.6)
- Untargeted random-distance proposals only (32M/s): p03 33.2, p06 36.2 (−4..−5% vs merge). The best temperature range was
  T0/T1 = 4e-4/4e-5 (0.5/0.05 of base). Hotter (3e-3→1e-5) and colder (3e-4→2e-6) were both worse. The run freezes
  between about 3e-4 and 1e-4.
- Targeted proposals (top-8 by W minus Smith-displacement cost): +2% (p03 33.9, p06 36.9). The PT 0.5 vs 0.8 difference is
  within noise.
- **Greedy best-insertion scan** (`PSCAN`, ±60 gaps with soft walls, take the best gap, Metropolis on its Δ): **worse** at every
  temperature tried. PSCAN=1: p03 32.3, p06 36.4. At A0/A1 = 0.15/0.015 the results were 31.5/34.7, at 0.05/0.005 30.4/33.2,
  at 0.5/0.01 32.3/36.1. Mixed 50% with targeted Metropolis, it is still worse. Taking the arg-max gap quenches each agent
  into its locally best spot and glasses the layout. **Boltzmann sampling over the gaps (merge's heat-bath) is the essential
  ingredient, not only scanning.**
- From merge's final p06 order at constant T: at T=1e-4 or below, my moves cannot improve it and accept almost nothing (frozen).
  At 2e-4 it decays to F−0.04 in 1.5 s, and at 3e-4 it melts. Merge's order is a better frozen state, not one my
  dynamics can reach.

## Where plain is competitive
Nowhere. The closest cases are small N, where Metropolis gets many proposals per agent: p24 (N=127) −0.4%, p07 (127, pinned)
−0.4%, p21 (358) −0.6%. At N=500 it loses by 3.5–7%.

## Implication for the "contestants beat us at any run time" question
On proxy v2, textbook SA dynamics are dominated by our heat-bath at every run time I measured (1.2–60 s). This covers O(1)
random moves, neighbour-list targeted moves, greedy best-insertion, and soft penalties for precedence, windows and budget.
If 20 teams really reach 911–914, either they do something structurally different from these, or the judge tests contain
structure the proxies lack. A cheap-move engine is not the missing ingredient, and soft constraint handling is neutral
(+0.09% ± 0.08) or harmful (fails on dense precedence unless the start weights are high).

## Reproduce
```
git show origin/claude/fleet-bb2:cf2291A/fleet/pv2/{mk.sh,gen5.py,gen13.py,specs.txt} into a dir; OUT=<inst> mk.sh
g++ -O2 -std=gnu++20 -o plain sol_plain.cpp
fleet/plain/pair.sh OUTDIR 4.6 "01 02 03 06 10 11 14 15 19 21 23 24" "1 2" ./sol_merge ./plain   # (paths inside are for my scratch dir)
knobs: TL A0 A1 (or T0 T1) PT KN CW PINS PSWP LMAX DS DM DMAX LP0 LP1 LW0 LW1 LB0 LB1 PSCAN SD INIT VERB
```
