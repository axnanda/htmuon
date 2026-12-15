#!/bin/bash
SP=/tmp/claude-0/s/688924808105/scratchpad
cd /home/user/htmuon/cf2291A
for seed in 1 2 3; do
  for set in L M; do
    lst=$SP/loose.lst; [ $set = M ] && lst=$SP/mid.lst
    [ -d $SP/g4_${set}_s$seed ] || P=4 SEED=$seed ./benchp.sh ./sol_g4 $SP/g4_${set}_s$seed $(cat $lst) | tail -1
    P=4 SEED=$seed ./benchp.sh fleet/sa2/sa_final $SP/sa_${set}_s$seed $(cat $lst) | tail -1
  done
done
