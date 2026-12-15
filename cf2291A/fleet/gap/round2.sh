#!/bin/bash
# chained warm start from the best-known order of each test (runs/best_<t>.txt), moderate reheat, 300 s
cd "$(dirname "$0")"
python3 bestorders.py base46.csv long300_r1.csv > runs/best_r1.log
L=""; for t in 10 06 23 15 13 02 03 14 05 17 19 18 01 11 08 21 04 16 24 07 09 22 12 25; do L="$L inst/t$t.txt"; done
SCR=/tmp/claude-0/s/780846748192/scratchpad/gapruns2 python3 multi2.py long300_r2.csv bin/sol_pxb "TL=300,T0M=0.3,INIT=$PWD/runs/best_{inst}.txt" 2 3 $L > long300_r2.log 2>&1
