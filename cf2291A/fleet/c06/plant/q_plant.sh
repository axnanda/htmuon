#!/bin/bash
W=/tmp/claude-0/s/223411086695/scratchpad/c06
cd $W
while pgrep -f "plant/q_pi.sh" > /dev/null; do sleep 2; done
declare -A SRC=( [p06_s1]=inst/p06_s1.txt [p06_s3]=inst/p06_s3.txt [p19_s1]=inst/p19_s1.txt [p19_s2]=inst/p19_s2.txt [p10_s1]=inst_all/p10_s1.txt [p23_s1]=inst_all/p23_s1.txt [p04_s1]=inst_all/p04_s1.txt [p17_s1]=inst_all/p17_s1.txt )
declare -A SPAN=( [p06_s1]=0.5 [p06_s3]=0.5 [p19_s1]=0.4 [p19_s2]=0.4 [p10_s1]=1.0 [p23_s1]=1.0 [p04_s1]=1.0 [p17_s1]=1.0 )
for b in "${!SRC[@]}"; do for k in 1 2; do python3 plant/plant2.py ${SRC[$b]} plant/pistar/$b.out plant/planted/${b}_k$k.txt ${SPAN[$b]} $k; done; done > plant/plant.log 2>&1
# pi* score on its planted instances (must be valid there)
for b in "${!SRC[@]}"; do for k in 1 2; do echo "$b k$k $($W/bin/scorer plant/planted/${b}_k$k.txt plant/pistar/$b.out | tr '\n' ' ')"; done; done > plant/pistar_check.log
# quick runs: unconstrained 4.75 x2, planted 4.75 x2
( for b in "${!SRC[@]}"; do for sd in 1 2; do echo "plant/u/${b}_u.txt 4.75 $sd ${b}_u"; done; for k in 1 2; do for sd in 1 2; do echo "plant/planted/${b}_k$k.txt 4.75 $sd ${b}_k$k"; done; done; done ) | xargs -P 4 -L 1 plant/one.sh > plant/res475.txt 2>&1
# 60 s runs on planted
( for b in "${!SRC[@]}"; do for k in 1 2; do for sd in 1 2; do echo "plant/planted/${b}_k$k.txt 60 $sd ${b}_k$k"; done; done; done ) | xargs -P 4 -L 1 plant/one.sh > plant/res60.txt 2>&1
