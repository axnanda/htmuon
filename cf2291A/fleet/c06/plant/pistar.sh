#!/bin/bash
W=/tmp/claude-0/s/223411086695/scratchpad/c06
f=$1; b=$(basename $f _u.txt)
TL=300 SEED=7 $W/bin/base < $f > $W/plant/pistar/$b.out
echo "$b $($W/bin/scorer $f $W/plant/pistar/$b.out | grep points)"
