#!/bin/bash
# run_orc.sh BETA : oracle (true labels) vs no-oracle, TL 8.74, concurrent pairs on 8 instances x 2 seeds
S=/tmp/claude-0/s/762452622791/scratchpad; B=$1; out=$S/orc/res_$B.txt; : > $out
jobs=(); for f in $S/orc/p*_s*.txt; do for sd in 911 912; do jobs+=("$f $sd"); done; done
run(){ f=$1; sd=$2; slot=$3; b=$(basename $f .txt)
  ( TL=8.74 SEED=$sd taskset -c $((2*slot)) $S/bin/orc < $f > $S/orc/${b}_${sd}_A.out 2>/dev/null ) &
  ( TL=8.74 SEED=$sd ORCB=$B ORCL=$S/orc/$b.lab taskset -c $((2*slot+1)) $S/bin/orc < $f > $S/orc/${b}_${sd}_B$B.out 2>/dev/null ) &
  wait
  a=$(/home/user/htmuon/cf2291A/scorer $f $S/orc/${b}_${sd}_A.out | tail -1 | cut -d' ' -f2); bb=$(/home/user/htmuon/cf2291A/scorer $f $S/orc/${b}_${sd}_B$B.out | tail -1 | cut -d' ' -f2)
  echo "$b $sd $a $bb" >> $out; }
i=0; while [ $i -lt ${#jobs[@]} ]; do run ${jobs[$i]} 0 & if [ $((i+1)) -lt ${#jobs[@]} ]; then run ${jobs[$((i+1))]} 1 & fi; wait; i=$((i+2)); done
python3 -c "
import math
v=[100*math.log(float(l.split()[3])/float(l.split()[2])) for l in open('$out')]
m=sum(v)/len(v); sd=(sum((x-m)**2 for x in v)/(len(v)-1))**.5
print('oracle beta=$B vs none: n=%d mean %+.3f%% se %.3f wins %d'%(len(v),m,sd/len(v)**.5,sum(x>0 for x in v)))"
