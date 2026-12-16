# fleet/gap60 — what does a 60 s run find that a 4.6 s run does not?

## Bottom line
- **The slow variable is the coarse arrangement: which agents sit together, at a scale of about 20–40 positions.**
  - It is not the cost/ordering. Cost excess and displacement from Smith order are unchanged between 4.6 s and 60 s.
  - It is not any class of agents. No position range, Smith-rank range, window type or precedence degree stands out.
  - It is the loose/mid-test analogue of the compartment assignment found on pinned tests.
- **Given the coarse arrangement, the 4.6 s annealer reaches 60 s quality**, even with a quarter of the iterations:
  - inside a ±15–20 position box around any finished solution, it re-finds that solution;
  - a bonus on a random 50% of the 60 s solution's edges reproduces its full quality.
- **The arrangement is a correlated grouping, not a set of per-agent positions.**
  - Positional consensus (median position over 6 runs) is harmful as a guide.
  - Edge consensus from independent runs carries the missing information: the union of 6 runs' edges as a soft bonus gives +0.29 ± 0.07. But the opinions cost more than they give inside 4.6 s (best split −0.06 ± 0.05).
- **Can it be found in 4.6 s? Only a small part.** Cheap transformations of objective or dynamics are flat or negative:
  edge-value floor, far moves at another temperature, temperature level, schedule warps.
  The one cheap positive is a within-run *thermal candidate set*: edges seen often during the quasi-equilibrium phase (el 0.05–0.35) get a frequency-weighted bonus afterwards.
- **Solver: `cf2291A/sol_gap60.cpp` = sol_merge + thermal candidate set, gated to the loose family (`looseF`).**
  - Time-based paired A/B vs sol_merge on fresh seeds: **+0.101 ± 0.021% (240 pairs, 144 wins, 0 invalid)** at TL 4.6.
  - At TL 8.8, the judge-equivalent time: **+0.146 ± 0.029% (120 pairs, 77 wins)**.
  - All of it is on loose tests: 10 +0.34, 23 +0.20, 06 +0.08, 15 +0.05, 02 −0.03, 14 −0.03. That is roughly +0.2 judge points.
  - Every other instance is byte-identical to sol_merge at fixed MAXIT.
  - 61,833 bytes, CPU 4.60–4.61 s, compiles with MinGW, 0 invalid on tight/pinned/small and all 100 v2 files.

## Setup
- Instances: proxy v2 (`claude/fleet-bb2` `fleet/pv2/mk.sh`), tests 01 02 03 06 10 11 14 15 19 21 23 24, instance seeds 1 and 2: 24 files.
- Solver: `sol_merge` in its readable form.
  - `fleet/gap60/sol_merge_full.cpp` is from `claude/fleet-mid`.
  - `mkgx.py` derives the diagnostic builds `gx*.cpp` from it. Every hook is off by default, and the default output is
    byte-identical to `sol_merge.cpp` at fixed MAXIT (checked on p02, p03, p10, p13, p21, p24).
- Reference runs:
  - 4.6 s: run seeds 1–6.
  - 60 s: run seeds 1–2, snapshots of the current state every 5% of the schedule.
  - Long runs: 3 processes on 3 cores; short runs on the 4th.
- Restriction experiments (`runx.sh`):
  - Deterministic at **MAXIT = that file's 4.6 s iteration count** (mean over the 6 short runs, `iters46.txt`), so VM speed drift plays no role.
  - Run seeds 21 (and 22). Each is compared with a plain run at the same MAXIT and seed: mean of 100·ln(cfg/plain) ± se.
  - L = 60 s seed-1 solution; S = 4.6 s seed-1 solution (control guide).
  - S1 happens to be 0.12 ± 0.06% below the mean of seeds 2–6. That does not affect the L-vs-S comparisons at equal k.

## 1. Structure: 60 s vs 4.6 s (`cmp1.py`, `cmp2.py`, `cls.py`, `cons.py`, `edgediff.py`, `snap.py`, `snap2.py`)
| quantity | 4.6 s | 60 s |
|---|---|---|
| F difference (24 files) | | **+0.46%** = ln(Q+G) +0.19, risk +0.26, cost +0.01 |
| edge overlap within the same length | S–S 0.448 | L–L 0.572 (S–L 0.496) |
| mean position displacement within the same length | S–S 24.1 | L–L 19.5 (S–L 22.7) |
| agents displaced >15 / >30 / >60 positions | S–S 0.39 / 0.24 / 0.11 | L–L 0.30 / 0.18 / 0.09 (S–L 0.37 / 0.22 / 0.10) |

- **All of the gain is edge quality.**
  - S and R split it in proportion to their variances in v = S/(Q+G) − 0.002·R: about 1:2 expected, 0.19:0.26 observed. So it is "better edges", nothing S- or R-specific.
  - Cost excess over Smith is unchanged: +0.010 vs +0.009 B on average. Tests 10, 23 and 24 even pay more cost in the long run.
- **No localisation.** Per-decile sums over 24 files (F% units):
  - position deciles: 1.6 1.2 1.4 1.2 0.2 0.5 0.6 1.7 1.9 1.3;
  - Smith-rank deciles of the source agent: 1.1 1.3 1.4 0.9 0.4 1.9 1.1 1.1 1.4 1.1.
  - Each per-decile value has about ±1.7 noise. Agent classes per 100 agents: full window 0.15 vs narrow 0.11; no precedence 0.16 vs some 0.13; Smith quintiles 0.10–0.18; edge-potential quintiles 0.09–0.22.
- **Edge-value quantiles.** The sorted edge values improve everywhere. The worst decile carries 26% of the edge gain (+3.0 of 11.7); the best decile carries 2%.
  Rank-1 successor share is 0.17 → 0.17, top-3 0.40 → 0.42, top-10 0.76 → 0.78.
- **Edges only the 60 s run has** (vs 3 short seeds, about 600 per file):
  - they are better by +0.25e-4 each, which is the whole gap;
  - their Smith-rank gap is the same as that of the edges only the short run has (57 vs 55; shared edges 40);
  - **their two endpoints sit a median 38 positions apart in the 4.6 s solution** (mean 60; 76% more than 15 apart, 57% more than 30).
  - Far-moved agents move individually: only 15–17% keep their successor within ±3.
- **Time course** (snapshots, current state at equal schedule fraction el):
  - At el = 0.05 the state already holds 30% of the final edges, and these are shared by all runs.
  - 60 s minus 4.6 s, at equal el: −0.03 at 0.1–0.25, +0.18 at 0.5, +0.30 at 0.75, +0.47 final. The long run's advantage builds steadily over el 0.3–1.
  - At el = 0.5, 27% of the 60 s run's agents are still more than 15 positions from their final place, vs 20% for the 4.6 s run. The long run keeps relocating agents longer.
- **Assignment relaxation (AP) of the edge part.** It is 6–15% above the solutions and shares only 16–24% of edges with either. It is not informative here; cost and windows dominate it.
- **Temperature.** The acceptance-rate controller keeps T/base nearly constant from el 0.05 to 0.85 (p02 ≈ 0.15, p10 ≈ 0.27, p03 ≈ 0.22) while the acceptance rate falls 3% → 0.6%.
  The run is in effect *aging at a fixed temperature*, followed by a quench. A 60 s run ages 13× longer.

### 1b. 300 s (seed 1 on the s1 files of 01 02 03 06 10 11; the other six 300 s runs were lost to a worker restart)
| file | 60 s vs 4.6 s | 300 s vs 4.6 s | 300 vs 60 | edge overlap S–S / L–L / T–L / T–S | mean displacement S–S / L–L / T–L / T–S |
|---|---|---|---|---|---|
| p01_s1 | +0.31 | +0.25 | −0.07 | 0.45 / 0.59 / 0.57 / 0.51 | 18.6 / 11.5 / 13.3 / 16.4 |
| p02_s1 | +0.27 | +0.42 | +0.15 | 0.46 / 0.55 / 0.66 / 0.52 | 22.9 / 20.2 / 15.5 / 21.0 |
| p03_s1 | +0.53 | +0.97 | +0.45 | 0.40 / 0.48 / 0.52 / 0.44 | 18.6 / 16.1 / 15.5 / 16.3 |
| p06_s1 | +0.68 | +0.83 | +0.15 | 0.44 / 0.58 / 0.60 / 0.50 | 27.5 / 20.4 / 21.4 / 25.6 |
| p10_s1 | +0.65 | +1.02 | +0.37 | 0.42 / 0.51 / 0.53 / 0.44 | 39.7 / 37.0 / 35.7 / 37.7 |
| p11_s1 | +0.20 | +0.21 | +0.01 | 0.55 / 0.73 / 0.73 / 0.59 | 11.9 / 6.1 / 7.7 / 11.0 |
| mean | +0.44 | **+0.62** | +0.18 | 0.45 / 0.57 / **0.60** / 0.50 | 23.2 / 18.6 / 18.2 / 21.4 |

(S = 4.6 s, L = 60 s, T = 300 s.)
- The 300 s gain over 4.6 s is again all edges: ln(Q+G) +0.28, risk +0.36, cost −0.03.
- The 300 s solution is closer to the 60 s solutions than they are to each other: the runs converge on one coarse structure.
- **A ±20 box around the 300 s solution reproduces it bit-identically on all 6 files, at 4.6 s-equivalent iterations**
  (+0.28 / +0.38 / +1.14 / +0.64 / +0.83 / +0.00% vs plain). So the 300 s advantage, too, is the coarse arrangement alone.

## 2. Restriction experiments (`runx.sh`, `cmpx.py`; MAXIT-equal, mean % vs plain ± se, n pairs)
| guide information given to a 4.6 s-equivalent run | with L (60 s) | with S (4.6 s, control) | L − S |
|---|---|---|---|
| box ±15 positions around the guide (48) | **+0.416 ± 0.053** | −0.155 ± 0.039 | 0.57 |
| box ±15, a quarter of the iterations (24) | +0.401 ± 0.067 | | |
| box ±20 (24) | +0.394 ± 0.068 | −0.186 ± 0.055 | 0.58 |
| box ±25 (24) | +0.371 ± 0.068 | −0.189 ± 0.057 | 0.56 |
| box ±30 (24) | +0.305 ± 0.070 | −0.239 ± 0.069 | 0.54 |
| box ±40 (48) | +0.205 ± 0.059 | −0.298 ± 0.043 | 0.50 |
| box ±100 (48) | −0.024 ± 0.037 | −0.202 ± 0.041 | 0.18 |
| bonus 0.3·base on all guide edges (48) | +0.437 ± 0.055 | −0.110 ± 0.033 | 0.55 |
| bonus on a random 50% of guide edges (24) | +0.393 ± 0.059 | −0.088 ± 0.036 | 0.48 |
| bonus on a random 25% of guide edges (24) | +0.206 ± 0.042 | −0.041 ± 0.039 | 0.25 |
| first half of positions pinned to the guide (48) | +0.221 ± 0.035 | −0.202 ± 0.054 | 0.42 |
| second half pinned (48) | +0.209 ± 0.037 | −0.107 ± 0.028 | 0.32 |

**How few guide edges suffice, and does it matter which?** Bonus 0.3·base on a subset of the 60 s solution's edges, mean % vs plain.
"Far" means the two endpoints sit more than 15 positions apart in the 4.6 s solution S1; 36.8% of the 60 s edges are far.

| subset of L's edges | n | result | closure |
|---|---|---|---|
| random 50% | 24 | +0.393 ± 0.059 | 0.99 |
| random 25% | 48 | +0.196 ± 0.032 | 0.48 |
| random 10% | 48 | +0.035 ± 0.037 | 0.08 |
| random 5% | 48 | −0.031 ± 0.030 | −0.08 |
| 10% of n−1 chosen among far edges | 48 | +0.007 ± 0.033 | 0.02 |
| 10% chosen among near edges | 48 | +0.023 ± 0.037 | 0.06 |
| 5% among far edges | 48 | −0.042 ± 0.035 | −0.10 |

- The response is a threshold: nothing at 5–10%, half the gap at 25%, the whole gap at 50%.
- Long-range pairings are no more informative than random ones. So there is no small set of key long-range pairings (no "~50 specific pairs").
- The 60 s basin is specified only collectively. Below about a quarter of its adjacencies the run falls into a basin of its own.

**The box result relative to its own guide** (does the run re-find the guide's quality?):

| box | with L | with S |
|---|---|---|
| ±15 | −0.001 ± 0.002 (39/48 bit-identical) | −0.002 ± 0.005 (30/48) |
| ±20 | −0.013 | −0.022 |
| ±25 | −0.035 | −0.025 |
| ±30 | −0.10 | −0.075 |
| ±40 | −0.21 | −0.15 |

- Up to ±20–25, the annealer solves the box. Beyond that, box restriction also costs search dynamics: the S box at ±40/±100 ends 0.15/0.05 below its centre.

**Consensus of independent 4.6 s runs** (6 seeds; seed 1 is S). The median position is closer to L (17.2) than the second 60 s run is (19.5).

| consensus guide | result vs plain |
|---|---|
| box around median-position order ±15 | **−3.9 ± 0.8** |
| box ±25 | −1.6 ± 0.4 |
| box ±40 | −0.60 ± 0.17 |
| edge bonus 0.3·base, edges in all 6 runs (17% of n−1) | +0.02 ± 0.04 |
| edges in ≥ 4 of 6 (53%) | +0.15 ± 0.05 |
| edges in ≥ 3 of 6 (82%) | +0.11 ± 0.06 |
| edges in ≥ 2 of 6 (134%) | **+0.21 ± 0.07** |
| edges common to seeds 1 and 2 (37%) | +0.13 ± 0.05 |
| edges in ≥ 2 of seeds 1–3 | +0.03 ± 0.05 |

## 3. Getting the coarse arrangement early: designs tried
MAXIT screens (deterministic, equal iterations), mean % vs plain ± se. Seed 21 unless stated; n = pairs.
| idea | knob (gx*.cpp) | result |
|---|---|---|
| floor on bad edge values in V (quantile q of the current path's edges, q = 0.05/0.1/0.25, el 0.05–0.6), T frozen so the controller does not cool to 0.03·base | FLQ, TFZA/B | −0.64 / −0.65 / −0.72 (16); the frozen-T control alone is −0.51, so the floor itself is −0.13 .. −0.21 |
| far candidates (>15 positions) at 2× T in every heat-bath scan | TFAR=2 | −0.02 ± 0.04 (16) |
| far candidates at 0.5× T / far (>30) at 1.5× T | TFAR | −0.15 ± 0.06 / −0.08 ± 0.08 |
| acceptance target ×0.6 / 0.8 / 1.25, ×1.5 only for el < 0.4 | ASC | −0.26 / −0.09 / −0.07 / −0.10 (24 each) |
| controller frozen from el 0.05 at ×1.0 / 0.95 / 0.9 / 0.8 of its T | TFZM | −0.47 / −0.24 / −0.33 / −0.70 (24) |
| schedule warp: first 30% of the schedule in 10/15/20/40% of the time | WTW | −0.12 / −0.11 / −0.12 / −0.09 (24) |
| **independent opinions inside the budget**: k short anneals, then the union of their edges as a bonus in the final run | runx + EDGEF | 2×⅓ + ⅓: −0.16 ± 0.03; 2×0.1 + 0.8: −0.27; 3×0.1 + 0.7: −0.06 ± 0.05 (seed 22: −0.11 ± 0.06); 4×0.1 + 0.6: −0.07; 2×0.2 + 0.6: −0.28 |
| the same union from 6 full 4.6 s runs (not affordable; information content) | EDGEF | **+0.29 ± 0.07** (weighted by count: +0.31) |
| **thermal candidate set**: edges seen in ≥ 5% of 60 samples during el 0.05–0.35, bonus 0.2·base·frequency until 0.87 | THW=0.35 THC=0.05 | **+0.057 ± 0.026 (43)**; loose large tests only: 10 +0.22, 14 +0.09, 15 +0.20, 23 +0.35, 02/06 ≈ 0; others ≈ 0 |
| thermal variants: THC 0.1 / THB 0.3 / both / window 0.30 / 0.40 | | +0.057 / +0.051 / +0.065 / +0.036 / +0.036 (42–43) |

- Fixed temperature levels and warps all lose: the acceptance-rate controller is at its optimum, and its adaptivity matters (p10 loses 1.5% when T is frozen 5% hot).
- Independent opinions carry the missing information: the union of 6 short runs covers 84% of the 60 s solution's edges at 2.8 candidates per agent, vs 54% for a static top-3 list within ±80 Smith ranks. Paying for them inside 4.6 s costs more than they give.
- The within-run thermal candidate set is the only cheap positive found. It helps the sparse-S and large loose tests.

## 4. Solver: `cf2291A/sol_gap60.cpp` (built by `fleet/gap60/mkgap.py` from `sol_merge.cpp`)
What it adds, only when `looseF` (merge's loose gate: n ≥ 350, ≥ 60% full windows, M ≤ 2n, Smith cost ≤ 0.75·B, corr(S,R) ≤ 0.15; on v2 that is tests 02 06 10 14 15 23):
- During el 0.05–0.35, sample the current path's n−1 edges every 0.5% of the schedule (60 samples) into a count matrix.
- From el 0.35 to 0.87, every edge seen in ≥ 5% of the samples gets bonus 0.2·base·(count/samples) in V/VT. These are the
  heat-bath value matrices, the same place as the g4 persistence bonus.
- Removed at 0.87, before the final phase; exact moves and the budget logic are untouched.
- Cost: 60 samples plus an n² pass per V rebuild, under 10 ms.

Why it is related to the diagnosis: on the time-insensitive quasi-equilibrium phase, the trajectory visits several coarse
arrangements. The frequency-weighted set of adjacencies it saw is a cheap, within-run version of the multi-run candidate set,
which carries the 60 s information (+0.29 when built from 6 independent runs). It keeps those adjacencies attractive while
the run ages. It recovers only a small part of the gap: about a fifth on loose tests, mostly the sparse-S ones.

**Paired, time-based A/B vs sol_merge.** A and B run on the same file with the same seed at the same time on neighbouring
cores (`pairab.sh`). Fresh solver seeds 61–75 were never used in screening. Files: v2 tests 02 06 10 14 15 23 × instance seeds 1–4 (s3/s4 never used before).

| batch | pairs | mean % ± se | wins | per test |
|---|---|---|---|---|
| seeds 61–65 | 120 | +0.102 ± 0.024 | 77 | 02 −0.05, 06 +0.14, 10 +0.29, 14 0.00, 15 +0.06, 23 +0.17 |
| seeds 71–75 (confirmation) | 120 | +0.099 ± 0.034 | 67 | 02 −0.01, 06 +0.03, 10 +0.39, 14 −0.07, 15 +0.04, 23 +0.22 |
| **pooled** | **240** | **+0.101 ± 0.021** | 144 | 02 −0.03, 06 +0.08, **10 +0.34**, 14 −0.03, 15 +0.05, **23 +0.20** |
| **TL 8.8 s** (≈ judge 4.6 s; the judge is about 1.9× faster), seeds 81–85 | 120 | **+0.146 ± 0.029** | 77 | 02 −0.02, 06 +0.15, 10 +0.33, 14 +0.01, 15 +0.08, 23 +0.33 |

Gates:
- byte-identical to sol_merge at fixed MAXIT on every non-loose v2 file checked (p01 p03 p05 p09 p11 p12 p13 p19 p21 p24);
- identical to the screened diagnostic build on the loose ones;
- `g++ -O2 -std=c++20` and `x86_64-w64-mingw32-g++ -O2 -std=c++20` (13.2) compile;
- 61,833 bytes;
- CPU user+sys 4.60–4.61 s at N = 479–500;
- samples 14.0714859355 + 0.1836316438 = 14.2551175793;
- zero_or_invalid = 0 on tight (16), pinned (24), small (49) and all 100 v2 files.

Outside the gate the mechanism does nothing (MAXIT screen, ungated diagnostic build, seed 21):
- mid/constrained tests 04 05 08 09 12 16 17 18 22 25: +0.020 ± 0.021 (20 pairs);
- mid 03/21: −0.009 ± 0.016 (8).
So the loose gate is the right scope.

Judge estimate if v2 carries over: 10 +0.12, 23 +0.07, 06 +0.03, 15 +0.02, 02/14 −0.03, i.e. **about +0.2 points**. A
merge candidate, not the jump to 911+.

## 5. Negative results (quantitative, for the fleet log)
- Box restriction is not a usable lever. Boxes beyond ±25 cost dynamics: the S box at ±40 ends 0.15% below its own centre.
  Positional consensus as a centre is −0.6 to −3.9%.
- Edge-value floor (relaxation that makes relocations cheap): −0.13 .. −0.21 relative to its frozen-T control.
  Without freezing T, the acceptance controller cools to 0.03·base.
- Heat-bath candidates far away (>15/30 positions) at 0.5/1.5/2× T: −0.15 / −0.08 / −0.02.
- Acceptance-target scale 0.6–1.5 and frozen T at any level (×0.8–1.0): all negative, down to −0.70.
  The controller holds T/base flat (aging at fixed T); its adaptivity matters.
- Schedule warps (formative phase compressed or stretched): −0.09 .. −0.12.
- Independent opinions inside the budget (k short anneals → union bonus → final anneal), five splits: −0.06 .. −0.28.
- Static banded candidate sets: coverage of 60 s edges only 41–65% vs 84% for the run union (not run as a solver: "candidate lists lose" already known).

## 6. What I would do next
1. **Thermal candidate set elsewhere.** Screen the same mechanism on the mid and constrained families (03 04 08 16 17 21 and
   05 09 12 18 22 25). In the MAXIT screens test 03 was +0.0..+0.2. A family gate with its own threshold/bonus may add a little more.
2. **Sparse-S specific tuning.** Tests 10 and 23 carry most of the gain and also the largest 60 s headroom (+1.2% / +0.65%).
   A second sampling window (e.g. 0.35–0.6, set refreshed) or a larger bonus may help there; THC 0.1 + THB 0.3 screened +0.35/+0.54 on 10/23.
3. The diagnosis says the remaining 0.35% on loose tests is a correlated grouping that independent runs agree on. Any future
   idea should be judged by whether it supplies that information more cheaply than 2–3 extra annealing runs. Coarse-move
   tricks, temperatures and relaxations of the objective did not.

## Files
- `RESULT.md`: this report.
- `sol_merge_full.cpp`: readable sol_merge, from `claude/fleet-mid`.
- `mkgx.py`: builds the diagnostic builds `gx*.cpp` (only the cumulative `gxa.cpp` is committed). Hooks:
  - GUIDE/RESTK/PINLO/PINHI/PINSET: windows from a guide order;
  - GEB/GEFRAC/GEEND/EDGEF: edge bonus;
  - SNAP/INIT/ELOFF/TAD0/MEMF: snapshots and resume;
  - LAMC/OUTCUR;
  - FLQ…: floor;
  - TFZA/TFZB/TFZM/TOA: temperature freeze and oscillation;
  - TFAR/FARD: far-move temperature;
  - ASC: acceptance-target scale;
  - WTW/WEW: schedule warp;
  - RELOC: relocation counters;
  - THW/THC/THB/THS/THE: thermal candidate set.
- `mkgap.py`: builds `cf2291A/sol_gap60.cpp` from `cf2291A/sol_merge.cpp`.
- Runners:
  - `run1.sh`: time-based reference runs;
  - `runx.sh`: MAXIT-equal restriction runs, with guide placeholders;
  - `pairab.sh`: concurrent paired A/B.
- Analysis:
  - `cmp1.py`, `cmp2.py`: structure and attribution;
  - `cls.py`, `disp.py`, `edgediff.py`, `cons.py`, `cover.py`, `ap.py`, `snap.py`, `snap2.py`;
  - `cmpx.py`: config vs plain at MAXIT;
  - `cmpab.py`: paired A/B;
  - `mkcons.py`, `mkce.py`: consensus guides.
- `inst.py`: loader and evaluator (numpy).
- `iters46.txt`: the 4.6 s iteration count per file.
