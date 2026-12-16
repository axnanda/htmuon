#!/bin/bash
# runs after the 1-hour runs: baselines, pool of 8 x 300 s, recombination vs chained control
cd "$(dirname "$0")"
until [ "$(wc -l < long3600.csv)" -ge 4 ]; do sleep 20; done
L="inst/v21_14_s1.txt inst/v21_06_s1.txt inst/v21_10_s1.txt inst/v21_03_s1.txt"
python3 ../rev/multi.py base46.csv bin/sol_merge3 TL=4.6 1-4 3 $L
python3 ../rev/multi.py base88.csv bin/sol_merge3 TL=8.8 1-4 3 $L
SCR=/tmp/claude-0/s/780846748192/scratchpad/optpool python3 ../rev/multi.py pool300.csv bin/sol_merge3 TL=300 11-18 3 $L
python3 pool2eb.py pool300.csv > pool2eb.log
SCR=/tmp/claude-0/s/780846748192/scratchpad/optrec python3 ../gap/multi2.py rec300.csv bin/sol_merge3_rec "TL=300,EBK=0.3,EB=$PWD/runs/eb_{inst}.txt,INIT=$PWD/runs/init_{inst}.txt" 21 3 $L
SCR=/tmp/claude-0/s/780846748192/scratchpad/optchn python3 ../gap/multi2.py chain300.csv bin/sol_merge3_rec "TL=300,T0M=0.3,INIT=$PWD/runs/init_{inst}.txt" 22 3 $L
echo done > after1h.done
