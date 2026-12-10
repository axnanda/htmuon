# tune — rigorous hyper-parameter optimisation (agent log)

Branch `claude/cf2291a-tune`. Machine: 4 vCPU Xeon (Sapphire Rapids) 2.3 GHz, 15 GB.

## Current status (top section = what to merge / how to reproduce)

*Work in progress — nothing to merge yet.* Factorial screening of 19 knobs is running.

### Tools (all in `cf2291A/tune/`) — usable by every agent as a regression test

* `tune/th.py` — harness library + CLI. Every solver run is a cached job `(binary sha, env, instance, seed, TL)` in
  `tune/db/results.jsonl` (committed: it is the evidence base). Jobs run on 4 pinned cores (`taskset`), the order is shuffled
  inside blocks `(seed, instance)` so both sides of a comparison see the same machine conditions; the official scorer
  decides validity; `VERB=1` stderr gives the iteration count per run.
  * `python3 tune/th.py run SRC [--sets all|main,big,small,tight,pinned] [--seeds 1-3] [--env K=V,..] [--per]`
    per-set totals, single-seed SD, invalid count, max wall time.
  * `python3 tune/th.py ab BASE CAND [--sets all] [--seeds 1-4] [--ea K=V,..] [--eb K=V,..] [--tl 4.6]`
    interleaved A/B with paired per-instance statistics: total diff ± noise-SE (z), mean relative diff in %, breakdown by
    set / N class / family, the most negative and most positive instances, invalid counts, max wall time.
    `BASE`/`CAND` are source paths or `git:<ref>:<path>` (e.g. `git:origin/claude/cf2291a-simd:cf2291A/sol.cpp`).
* `tune/doe.py` — randomised 3-level factorial design over all knobs + regression analysis (see log).
* `tune/ksol.cpp` — baseline `sol.cpp` + extra knobs `SKIPLO`/`SKIPHI` (hop rate without/with narrow windows) and
  `LENP=p1:p2` (segment-length distribution in 1/256). Bit-identical to `sol.cpp` at defaults (checked with `MAXIT`).

## Log (append-only)

### 2026-12-10 — machine check, baseline, harness

* **Throughput on this container fluctuates by ±20 % from run to run** (identical deterministic `MAXIT=3000000` run on
  f0_n500: 1.41 s … 2.15 s; iteration counts at fixed TL vary 3.0–4.8 M). Running 1, 3 or 4 processes makes no systematic
  difference, pinning neither — it is host noise. Consequences: (1) never compare runs made at different times — interleave;
  (2) iteration counts are recorded for every run; (3) quality noise at N=500 is dominated by trajectory chaos anyway
  (same seed, different timing: sd ≈ 0.3 % of the points at TL=2).
* **`MAXIT` is not deterministic on instances whose EDF start is over budget** (phase 0 runs): the phase-0 temperature is
  wall-clock driven (`fmod(t − P0_START, cyc)`), so identical `SEED`/`MAXIT` give different results (g6_n200: 30.921 /
  30.910; rebuild counts 60 / 47). Affected standard instances: all of families 3 and 6–9 (f3_*, g3_*, f6_*, g6_*, s3_*,
  s6_n45/60/140, s2_n10, t7/t8/t9 except N=8). On the others `MAXIT` is deterministic (verified by md5 of the output).
* Baseline (`sol.cpp` @ 1d7191c, TL=4.6, P=4, seeds 1–3, 0 invalid, max wall 4.61 s):

  | set | mean total | single-seed sd | per-seed totals |
  |---|---|---|---|
  | main | 1954.795 | 0.41 (0.021 %) | 1954.40 1954.95 1955.04 |
  | big | 966.267 | 0.37 (0.039 %) | 965.84 966.59 966.36 |
  | small | 1662.190 | 0.19 (0.011 %) | 1662.47 1662.19 1661.91 |
  | tight | 348.605 | 0.02 (0.006 %) | 348.63 348.60 348.58 |
  | pinned | 742.491 | 0.11 (0.015 %) | 742.38 742.56 742.53 |

  Where the noise (= non-convergence) is: every instance with N ≤ 30 and most with N ≤ 60 return the *same* value for all
  seeds; the tight set is deterministic except t8_n200/n500; family 10 (all windows ±2) is deterministic at every N.
  The seed-to-seed sd is concentrated in families 0, 1, 2, 6 and 11/12 at N ≥ 120 (largest: g6_n400 0.59 %, g6_n500 0.54 %,
  g0_n500 0.47 %, s0_n140 0.37 %, g6_n200 0.32 %). Tuning can only show up there (or on instances where the solver
  converges to a consistently sub-optimal order, which needs an external reference).
