#!/bin/bash
SP=/tmp/claude-0/s/688924808105/scratchpad; tl=$1; v=$2; t=$3; s=$4
f=$SP/b3/inst/p${t}_s1_$v.txt; o=$SP/b3/out/p${t}_${v}_${tl}_$s.out
TL=$tl SEED=$s $SP/bin2/merge < $f > $o 2>/dev/null
echo "$t,$v,$tl,$s,$(/home/user/htmuon/cf2291A/scorer $f $o | tail -1 | sed 's/points: //')"
