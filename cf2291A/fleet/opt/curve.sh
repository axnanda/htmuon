#!/bin/bash
# (a) time curve on stand-ins 03 and 06: TL = 18, 37, 75, 150 s, seeds 1-3, one core (4.6/8.8/300/3600 s come from the pipeline)
cd "$(dirname "$0")"
for t in 18 37 75 150; do SCR=/tmp/claude-0/s/780846748192/scratchpad/optcurve python3 ../rev/multi.py curve$t.csv bin/sol_merge3 TL=$t 1-3 1 inst/v21_03_s1.txt inst/v21_06_s1.txt; done
echo done > curve.done
