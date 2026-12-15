#!/bin/bash
# second chained warm start on one core for the tests that still improve
cd "$(dirname "$0")"; CORE=${CORE:-3}
for t in t10 t23 t13 t15; do
  python3 bestorders.py base46.csv long300_r1.csv long300_r2.csv long300_r3.csv > /dev/null
  o=/tmp/claude-0/s/780846748192/scratchpad/r3_$t.out
  INIT=$PWD/runs/best_$t.txt T0M=0.3 TL=300 SEED=3 taskset -c $CORE bin/sol_pxb < inst/$t.txt > $o 2>/dev/null
  sc=$(../../scorer inst/$t.txt $o); p=$(echo "$sc" | grep points | awk '{print $2}'); c=$(echo "$sc" | grep cost | awk '{print $2}')
  g=$(echo "$sc" | grep gain | awk '{print $2}'); r=$(echo "$sc" | grep risk | awk '{print $2}')
  echo "$t,3,$p,$c,$g,$r,$(cat $o | tr '\n' ' ' | sed 's/ *$//')" >> long300_r3.csv
done
