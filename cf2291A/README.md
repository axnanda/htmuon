# Codeforces 2291A — Multi-Agent Collaboration Routing

- `sol.cpp` — the submission (single file, C++17). Environment variables are tuning knobs only; the judge run uses defaults.
- `gen.cpp` — synthetic instance generator (`./gen seed N family`), families 0–12 are guesses at the hidden test families.
- `local_scorer.cpp` — the official local scorer from the problem materials.
- `run.sh BIN TAG [instances]` — run a binary over instances (4 in parallel) and total the points.
- `cmp.sh TAG...` — per-instance comparison table. `stress.sh COUNT MAXN TL` — validity stress test.

Build: `g++ -O2 -std=c++17 -o sol sol.cpp`
