# integrate — merge master / regression gate (log)

**State at fleet spin-down (2026-12-10, ~22:10 UTC): nothing merged, no v1. `cf2291A/sol.cpp` on this branch is byte-identical to the baseline (`claude/ecstatic-knuth-o41fzi` @ 1d7191c) — that file is the best verified candidate.**
- No other `claude/cf2291a-*` branch existed at my only fetch (~21:59 UTC), so there was nothing to reproduce or merge.
- Reference table NOT finished: the all-sets baseline run (seeds default,1,2,3) was stopped at 244 of 580 runs; no invalid output among those 244; no totals published because every set is incomplete.
- Measurement finding (this 4-vCPU container): pure-ALU work is stable (p90/p10 ≈ 1.05), but memory-bound work on a 6 MB working set (= the solver at N ≥ 300, matrices exceed the 2 MB L2) varies up to 2× per core over seconds; same-seed N=500 runs at `TL=2` did 1.76M–4.96M iterations. Back-to-back A/B wall-clock runs are therefore biased here: use interleaved pairs and/or `MAXIT`.
- Tools in `integrate/`: `bench.py` (interleaved paired runner; ran for the partial baseline, its later drift/safety-net parsing is only syntax-checked), `cmp.py` (paired diff/se/t; never executed), `stress.py` (parallel `stress.sh` equivalent; never executed).
- UNVERIFIED, never compiled: `integrate/safety_net_UNVERIFIED.patch` (exact re-validation of the printed order against the original windows/edges/budget, fallback to the last validated best). Do not apply without compiling, a `MAXIT` identity check against the baseline, and both stress runs.
