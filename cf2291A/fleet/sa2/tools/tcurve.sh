#!/bin/bash
SP=/tmp/claude-0/s/688924808105/scratchpad
cd /home/user/htmuon/cf2291A
FILES=$(for f in $(cat $SP/loose.lst $SP/mid.lst); do echo $f; done | grep _s1)
for tl in 1 18 60; do
  for arm in g4 sa; do
    BIN=./sol_g4; [ $arm = sa ] && BIN=fleet/sa2/sa_final
    TL=$tl P=4 SEED=1 ./benchp.sh $BIN $SP/tc_${arm}_$tl $FILES | tail -1
  done
done
echo TCURVE_DONE
