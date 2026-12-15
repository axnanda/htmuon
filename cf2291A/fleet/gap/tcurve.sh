#!/bin/bash
# time curve on one core: sol_g4 at TL 18.4 and 73.6 s, seed 1, top-headroom tests
cd "$(dirname "$0")"; CORE=${CORE:-3}
for tl in 18.4 73.6; do for t in 10 06 23 15 13 02; do
  o=/tmp/claude-0/s/780846748192/scratchpad/tc_${t}_${tl}.out
  TL=$tl SEED=1 taskset -c $CORE ../../sol_g4 < inst/t$t.txt > $o 2>/dev/null
  echo "t$t,$tl,$(../../scorer inst/t$t.txt $o | grep points | awk '{print $2}')" >> tcurve.csv
done; done
