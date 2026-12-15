#!/bin/bash
# runtr.sh OUTDIR TAG "inst..." : runs ./sol_lam with TRACE=200 (env passed through), one process per core, 4 at a time
OUT=$1; TAG=$2; shift 2; mkdir -p $OUT
H=/home/user/htmuon/cf2291A
i=0
for f in $1; do
  c=$((i % 4))
  (TRACE=${TRACE:-200} taskset -c $c $H/sol_lam < $H/proxy/inst/$f.txt > $OUT/${f}_$TAG.out 2> $OUT/${f}_$TAG.tr; $H/scorer $H/proxy/inst/$f.txt $OUT/${f}_$TAG.out | tail -1 > $OUT/${f}_$TAG.pts) &
  i=$((i+1))
  if [ $((i % 4)) -eq 0 ]; then wait; fi
done
wait
