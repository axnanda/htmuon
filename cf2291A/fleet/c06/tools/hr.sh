#!/bin/bash
# hr.sh INST TL SEED -> writes hr/<inst>_<TL>_<seed>.out and prints a row
W=/tmp/claude-0/s/223411086695/scratchpad/c06
i=$1; tl=$2; sd=$3; b=$(basename $i .txt)
o=$W/hr/${b}_${tl}_${sd}.out
t0=$(date +%s.%N)
env TL=$tl SEED=$sd $W/bin/base < $i > $o
t1=$(date +%s.%N)
r=$($W/bin/scorer $i $o | tr '\n' ' ')
echo "$b $tl $sd $(echo "$t1 - $t0" | bc) $r"
