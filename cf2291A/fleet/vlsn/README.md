# fleet/vlsn

Engine-tournament entry: very large-scale neighbourhoods searched exactly (dynasearch, assignment, block reordering).
See NOTES.md (method) and RESULT.md (numbers, when written).

Rebuild the candidate:
```
git show origin/claude/fleet-mid:cf2291A/sol_final_full.cpp > sol_final_full.cpp
python3 mkeng.py            # -> vlsn_eng.cpp (readable sol_final + vlsn_mod.inc + hooks; CPU-only clock for benches)
g++ -O2 -std=c++20 -o veng vlsn_eng.cpp
```
