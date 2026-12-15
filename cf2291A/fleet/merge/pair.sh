#!/bin/bash
# pair.sh OUTDIR SEEDS BIN_A BIN_B files... : (method from fleet/loo) A and B on the same file at the same time on neighbouring
# cores (A on 0/2, B on 1/3), two files at a time; removes VM speed drift from the paired difference.
H=/home/user/htmuon/cf2291A
OUT=$(readlink -f $1); SEEDS="$2"; BA=$(readlink -f $3); BB=$(readlink -f $4); shift 4
mkdir -p $OUT/A $OUT/B
jobs=(); for sd in $SEEDS; do for f in "$@"; do jobs+=("$sd $f"); done; done
run1(){ local slot=$1 sd=$2 f=$3; local tag=$(basename $(dirname $(dirname $f))); case $tag in proxy) tag=;; proxy2) tag=v2;; *) tag=${tag:0:3};; esac; local b=$(basename $f .txt)_$sd$tag; local ca=$((2*slot)) cb=$((2*slot+1))
  [ -s $OUT/B/$b.pts ] && [ -s $OUT/A/$b.pts ] && return
  ( SEED=$sd taskset -c $ca $BA < $f > $OUT/A/$b.out 2>/dev/null; $H/scorer $f $OUT/A/$b.out | tail -1 | sed "s/points: //" > $OUT/A/$b.pts ) &
  ( SEED=$sd taskset -c $cb $BB < $f > $OUT/B/$b.out 2>/dev/null; $H/scorer $f $OUT/B/$b.out | tail -1 | sed "s/points: //" > $OUT/B/$b.pts ) &
  wait; }
i=0; n=${#jobs[@]}
while [ $i -lt $n ]; do run1 0 ${jobs[$i]} & if [ $((i+1)) -lt $n ]; then run1 1 ${jobs[$((i+1))]} & fi; wait; i=$((i+2)); done
echo "pair done $OUT"
