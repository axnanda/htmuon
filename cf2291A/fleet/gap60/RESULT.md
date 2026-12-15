# fleet/gap60 — what does a 60 s run find that a 4.6 s run does not?

Status: diagnostic complete (sections 1–2). Solver work in progress (section 3).

## Bottom line (diagnostic)
- **The slow variable is the coarse arrangement: which agents sit together, at a scale of about 20–40 positions.**
  - It is not the cost/ordering. Cost excess and displacement from Smith order are unchanged between 4.6 s and 60 s.
  - It is not any class of agents. No position range, Smith-rank range, window type or precedence degree stands out.
  - It is the loose/mid-test analogue of the compartment assignment found on pinned tests.
- **Given the coarse arrangement, the 4.6 s annealer reaches 60 s quality**, even with a quarter of the iterations:
  - inside a ±15–20 position box around any finished solution, it re-finds that solution;
  - a bonus on a random 50% of the 60 s solution's edges reproduces its full quality.
- **The arrangement is a correlated grouping, not a set of per-agent positions.**
  - Edge consensus from independent 4.6 s runs carries part of the missing information: +0.13 to +0.21%, about half the gap.
  - Positional consensus (median position over 6 runs) is harmful as a guide.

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

## 3. Getting the coarse arrangement early (in progress)
| idea (MAXIT screen, seed 21, 16 pairs) | result vs plain |
|---|---|
| floor on bad edge values in V (quantile 0.05–0.25 of the current path) during el 0.05–0.6, T frozen to stop the controller from cooling to 0.03·base | −0.64 .. −0.87 (the frozen-T control alone: −0.51 ± 0.22; so the floor itself is −0.13 .. −0.36) |
| far candidates (>15 positions) at 2× T in all heat-bath scans | −0.02 ± 0.04 |
| far candidates at 0.5× T | −0.15 ± 0.06 |
| far (>30) at 1.5× T | −0.08 ± 0.08 |
