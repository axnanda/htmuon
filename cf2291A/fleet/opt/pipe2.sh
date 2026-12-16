#!/bin/bash
# (1) after the container restart at 00:34 killed the first 1 h runs: 1 h runs on 3 cores (loose/mid stand-ins 14, 06, 03),
# then 4.6/8.8 s baselines, pool of 6 x 300 s per instance (all 4), recombination (EB bonus on pool union) vs chained control.
cd "$(dirname "$0")"
L3="inst/v21_14_s1.txt inst/v21_06_s1.txt inst/v21_03_s1.txt"; L="inst/v21_14_s1.txt inst/v21_06_s1.txt inst/v21_10_s1.txt inst/v21_03_s1.txt"
python3 ../rev/multi.py long3600.csv bin/sol_merge3 TL=3600 1 3 $L3
python3 ../rev/multi.py base46.csv bin/sol_merge3 TL=4.6 1-4 3 $L
python3 ../rev/multi.py base88.csv bin/sol_merge3 TL=8.8 1-4 3 $L
SCR=/tmp/claude-0/s/780846748192/scratchpad/optpool python3 ../rev/multi.py pool300.csv bin/sol_merge3 TL=300 11-16 3 $L
python3 pool2eb.py pool300.csv > pool2eb.log
SCR=/tmp/claude-0/s/780846748192/scratchpad/optrec python3 ../gap/multi2.py rec300.csv bin/sol_merge3_rec "TL=300,EBK=0.3,EB=$PWD/runs/eb_{inst}.txt,INIT=$PWD/runs/init_{inst}.txt" 21 3 $L
SCR=/tmp/claude-0/s/780846748192/scratchpad/optchn python3 ../gap/multi2.py chain300.csv bin/sol_merge3_rec "TL=300,T0M=0.3,INIT=$PWD/runs/init_{inst}.txt" 22 3 $L
echo done > pipe2.done
