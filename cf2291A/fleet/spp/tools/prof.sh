#!/bin/bash
# prof.sh BIN TAG inst... : sampling-profile each instance (time-based default TL), 4 at a time pinned to cores 0..3
S=/tmp/claude-0/s/624953554141/scratchpad
BIN=$1; TAG=$2; shift 2
i=0
for f in "$@"; do
  b=$(basename $f .txt)
  core=$((i%4))
  ( SPROF_OUT=$S/prof/${TAG}_$b.sprof LD_PRELOAD=$S/bin/sprof.so taskset -c $core $BIN < $f > $S/prof/${TAG}_$b.out ) &
  i=$((i+1))
  if [ $((i%4)) -eq 0 ]; then wait; fi
done
wait
