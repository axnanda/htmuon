#!/bin/bash
cd /tmp/claude-0/s/746816549530/scratchpad/w
f=$1; tl=$2; sd=$3; b=$(basename $f .txt)
TL=$tl SEED=$sd ./cand2_ship < $f > vshort/${b}_${tl}_$sd.out
echo "$b $tl $sd $(./sc $f vshort/${b}_${tl}_$sd.out | awk '{print $1, $5}')"
