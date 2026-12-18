#!/bin/bash
# pairrun.sh BIN_A BIN_B seeds inst... : time-mode paired runs (A and B concurrently on 2 cores), score both, print 100 ln(B/A)
S=/tmp/claude-0/s/624953554141/scratchpad
A=$1; B=$2; SEEDS=$3; shift 3
for f in "$@"; do for sd in $SEEDS; do
  b=$(basename $f .txt)
  (SEED=$sd taskset -c 0 $A < $f > $S/b2out/A_${b}_$sd.txt 2>/dev/null) & (SEED=$sd taskset -c 1 $B < $f > $S/b2out/B_${b}_$sd.txt 2>/dev/null) &
  (SEED=$((sd+50)) taskset -c 2 $A < $f > $S/b2out/A_${b}_$((sd+50)).txt 2>/dev/null) & (SEED=$((sd+50)) taskset -c 3 $B < $f > $S/b2out/B_${b}_$((sd+50)).txt 2>/dev/null) &
  wait
  for s2 in $sd $((sd+50)); do
    pa=$($S/bin/scorer $f $S/b2out/A_${b}_$s2.txt 2>&1 | awk '/points/{print $2}'); pb=$($S/bin/scorer $f $S/b2out/B_${b}_$s2.txt 2>&1 | awk '/points/{print $2}')
    python3 -c "import math;print('$b seed $s2 A %.6f B %.6f gain%% %+.4f'%($pa,$pb,100*math.log($pb/$pa)))"
  done
done; done
