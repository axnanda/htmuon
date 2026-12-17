#!/bin/bash
# one.sh INST TL SEED TAG -> prints "TAG TL SEED points"
W=/tmp/claude-0/s/223411086695/scratchpad/c06
f=$1; tl=$2; sd=$3; tag=$4
o=$W/plant/out/${tag}_${tl}_${sd}.out
TL=$tl SEED=$sd $W/bin/base < $f > $o
p=$($W/bin/scorer $f $o | grep points | awk '{print $2}')
echo "$tag $tl $sd $p"
