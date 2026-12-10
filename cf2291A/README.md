# Codeforces 2291A — Multi-Agent Collaboration Routing

- `PROBLEM.md` — statement, scoring, leaderboard snapshot.  `BRIEF.md` — fleet briefing: solver design, findings, protocols.
- `sol.cpp` — the submission (single file, C++17). Environment variables are tuning knobs only; the judge run uses defaults.
- `gen.cpp` — synthetic instance generator (`./gen seed N family`), families 0–12 are guesses at the hidden test families.
- `local_scorer.cpp` — the official local scorer from the problem materials.
- `mkinst.sh` — build everything and regenerate the standard instance sets.
- `benchp.sh BIN OUTDIR [set]` — benchmark; `cmpd.sh DIR…` — per-instance comparison; `stress.sh COUNT MAXN TL` — validity stress.

Build: `g++ -O2 -std=c++17 -o sol sol.cpp`
