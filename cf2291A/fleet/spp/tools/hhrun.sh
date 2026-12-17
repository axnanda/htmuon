#!/bin/bash
# hhrun.sh BIN inst... : time-based runs, print harvest per-call cycles per arm and the loop-share saving
S=/tmp/claude-0/s/624953554141/scratchpad
i=0
BIN=$1; shift; for f in "$@"; do
  b=$(basename $f .txt)
  ( SEED=5 taskset -c $((i%4)) $BIN < $f 2>&1 >/dev/null | awk -v f=$b '/^AB /{la=$2+$3} /^HH/{a=$2/$4; b=$3/$5; nc=$4+$5} END{printf "%-7s hH old %4.0f kcyc/call new %4.0f  x%.2f  calls %4d  old share of loop %.2f%%  saving %.2f%%\n", f, a/1e3, b/1e3, a/b, nc, 100*a*nc/la, 100*(a-b)*nc/la}' ) &
  i=$((i+1)); if [ $((i%4)) -eq 0 ]; then wait; fi
done; wait
