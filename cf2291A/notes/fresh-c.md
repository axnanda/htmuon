# fresh-c — clean-room ILS / Or-opt solver (log)

## Status at fleet spin-down (2026-12-10)
- Stopped by the coordinator's stop order before any solver code was written. **Nothing is merge-ready.**
- Done so far: read `PROBLEM.md` and BRIEF §1/§2/§5 only; ran `./mkinst.sh` (build + instance sets OK).
- No benchmarks were run, no numbers exist. `cf2291A/fresh-c/sol.cpp` does not exist yet.
- Planned (not implemented): ILS on Or-opt / segment-insertion moves with neighbour lists and don't-look bits,
  O(1) cost deltas via prefix sums of `O` and `pin`, window/precedence-respecting perturbations, elite restarts.
