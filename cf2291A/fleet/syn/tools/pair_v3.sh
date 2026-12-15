#!/bin/bash
# usage: pair.sh <inst> <seed> <TL> : runs merge3 and syn3s concurrently (2 procs), prints inst,seed,TL,merge_pts,syn_pts
f=$1; s=$2; tl=$3; D=/tmp/claude-0/s/688924808105/scratchpad/v3; C=/home/user/htmuon/cf2291A
t=$(basename $(dirname $f))_$(basename $f .txt)_${s}_$tl
SEED=$s TL=$tl $D/merge3 < $f > $D/pr/$t.m 2>/dev/null & SEED=$s TL=$tl $D/syn3s < $f > $D/pr/$t.s 2>/dev/null & wait
a=$($C/scorer $f $D/pr/$t.m | tail -1 | sed 's/points: //'); b=$($C/scorer $f $D/pr/$t.s | tail -1 | sed 's/points: //')
echo "$(basename $(dirname $f))/$(basename $f .txt),$s,$tl,$a,$b"
