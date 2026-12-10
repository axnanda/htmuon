# anneal — annealing dynamics (schedules, tempering, reheats, restarts, constructive starts)

Branch `claude/cf2291a-anneal`. Machine: 4-core Xeon 2.1 GHz container (numbers are machine-specific; compare only A/B pairs).

## Current best result / what to merge

**Nothing is merge-ready.** Work was stopped at the fleet spin-down before any solver experiment ran (charter not exhausted); see the checkpoint entry at the end of the log.

## Knobs added to `sol.cpp` (all default to baseline behaviour)

| knob | meaning |
|---|---|
| `SQ=q` | schedule shape: `T^-q` linear in elapsed fraction (0 = geometric, −1 = linear in T, 1 = linear in 1/T) |
| `KNOTS="e0:t0,e1:t1,…"` | piecewise-geometric schedule, `T/base = t_k` at elapsed fraction `e_k` (overrides `T0M/T1M/SQ`; non-monotone = reheats) |
| `TRACE=k` | every k time checks (256 iterations each) print interval statistics (mean/sd of F, acceptance, best) to stderr |

## Log (append-only)

### 2026-12-10 — start

* Read BRIEF/PROBLEM/CHARTERS/sol.cpp. Built with `./mkinst.sh`.

### 2026-12-10 — checkpoint at fleet spin-down (stopped early)

* Baseline here (P=4, TL=4.6, seeds 1/2): main 1954.14/1954.03 · small 1661.90/1662.08 · tight 348.59/348.62 · pinned 742.52/742.73, no zeros (`big` not run separately).
* `sol.cpp` changes are instrumentation only: `SQ`, `KNOTS` (suffix `!` on a knot = restore the best order there), `TRACE`, `MAXITRUNS`. Default path is bit-identical to baseline at `MAXIT=2000000 SEED=3` on f0_n500, s4_n45, c11_n80_1, t9_n100_1; not re-benchmarked at wall clock. The new knobs compile but were never exercised.
* Baseline finding: `MAXIT` is **not deterministic when phase 0 runs** (family 3, tight sets) — phase 0 cools on wall-clock cycles (3 baseline runs of f3_n300 gave 2 different outputs). On this branch phase 0 uses an iteration-based cycle when `MAXIT>0` (judge path untouched); f3_n300 then repeated identically in 2 runs.
* Tools: `anneal/ab.py` (paired A/B harness with per-N breakdown) — written, **never run**. `anneal/mkiters.sh` → `anneal/iters.tab` (baseline iterations per instance at TL=4.6 on this machine, for `ab.py --maxit`): the table has 149 rows for 145 instances and was not validated — regenerate before use.
* Hypotheses only (no data yet): a "good vs typical edge" barrier is ≈1.8·base, so T=0.15·base is frozen for barrier crossings at N=500 but still mobile at N=30 — the "T0×0.3 loses on every size" effect may have different causes by size (cost term per position scales ~1/N², gain ~1/N). Planned and not started: TRACE caloric curves, budget scaling with MAXIT, schedule shape, greedy tail, thermal cycling from best, parallel tempering, constructive starts.
