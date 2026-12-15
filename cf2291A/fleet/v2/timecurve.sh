#!/bin/bash
# timecurve.sh : sol_g4 at TL 1.15 / 18.4 on all v2 loose+mid files (4.6 s run exists), 60 s on the s1 files. SEED=1.
H=/home/user/htmuon/cf2291A; S=/tmp/claude-0/s/887862325672/scratchpad/v2
V=""; V1=""; for t in 01 02 06 10 11 14 15 19 23 03 04 08 17 21; do V1="$V1 $S/inst/p${t}_s1.txt"; for s in 1 2 3 4; do V="$V $S/inst/p${t}_s$s.txt"; done; done
cd $H
TL=1.15 SEED=1 P=4 ./benchp.sh $S/bin/sol_g4 $S/g4_115_1 $V | tail -1
TL=18.4 SEED=1 P=4 ./benchp.sh $S/bin/sol_g4 $S/g4_184_1 $V | tail -1
TL=60 SEED=1 P=4 ./benchp.sh $S/bin/sol_g4 $S/g4_60_1 $V1 | tail -1
