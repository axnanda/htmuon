#!/bin/bash
# runprobe.sh OUTDIR "inst1 inst2 ..." : one probe per core (max 4 parallel), env passed through (PT0 PT1 PNL PUP PIT ...)
OUT=$1; shift; mkdir -p $OUT
H=/home/user/htmuon/cf2291A
i=0
for f in $1; do
  c=$((i % 4))
  (PROBE=1 PFILE=$OUT/$f.bin taskset -c $c ./probe < $H/proxy/inst/$f.txt > /dev/null 2> $OUT/$f.log) &
  i=$((i+1))
  if [ $((i % 4)) -eq 0 ]; then wait; fi
done
wait
