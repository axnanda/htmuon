#!/bin/bash
# paired 4.6 s runs on one core: sol_gap with CW=1 (== g4), 0.7, 1.5 on loose tests, seeds 1-3
cd "$(dirname "$0")"; OUT=cwexp.csv; CORE=${CORE:-3}
for s in 1 2 3; do for t in 10 23 06 13 15 02; do for cw in 1 0.7 1.5; do
  o=/tmp/claude-0/s/780846748192/scratchpad/cw_${t}_${s}_${cw}.out
  CW=$cw SEED=$s taskset -c $CORE bin/sol_gap < inst/t$t.txt > $o 2>/dev/null
  p=$(../../scorer inst/t$t.txt $o | grep points | awk '{print $2}')
  echo "t$t,$s,$cw,$p" >> $OUT
done; done; done
