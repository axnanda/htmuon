# probe — log

## State at fleet spin-down (2026-12-10)

- **No probe files exist.** `cf2291A/probes/` and `PROBES.md` were not created; there is nothing on this branch for the human to submit.
- Work done before the stop order: read `BRIEF.md`, `PROBLEM.md`, `CHARTERS.md`, `gen.cpp`, `local_scorer.cpp`, most of `sol.cpp`; ran `./mkinst.sh` (built fine, 56/49/16/24 instances). No experiments, no measurements, no results.
- Nothing was designed, calibrated or tested for any visibility scenario (A time/memory, B per-test points, C total only).
- Open point for whoever resumes: before submitting any probe, the human should check the contest rules on deliberately extracting hidden-test information through time/memory/score side channels. I could not verify this from the container (no access to codeforces.com).
