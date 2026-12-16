#!/bin/bash
# sol_merge v3 (claude/fleet-mid 9cdcb3e) on proxy v2.1 tests, instances s1 s2: 300 s, 60 s (seed 1), 8.8 s and 4.6 s (seeds 1 2)
# runs on cores ${CORES:-0,1,2} with P=${P:-3}; output runs/T<tl>_seed<s>/pNN_sK.{ord,pts}
cd "$(dirname "$0")"; H=$(cd ../.. && pwd); TESTS=${TESTS:-"05 18 21 08 12 25 09 22"}
J=runs/jobs.txt; : > $J
for tl in 300 60 8.8 4.6; do for t in $TESTS; do for k in 1 2; do
  for s in 1 2; do { [ $tl = 300 ] || [ $tl = 60 ]; } && [ $s = 2 ] && continue; echo "$tl $t $k $s" >> $J; done; done; done; done
cat $J | taskset -c ${CORES:-0,1,2} xargs -P ${P:-3} -L 1 bash -c 'tl=$0; t=$1; k=$2; s=$3; d=runs/T${tl}_seed$s; mkdir -p $d
  TL=$tl SEED=$s ./sol_merge.bin < '$H'/proxy21/inst/p${t}_s$k.txt > $d/p${t}_s$k.ord 2>/dev/null
  '$H'/scorer '$H'/proxy21/inst/p${t}_s$k.txt $d/p${t}_s$k.ord | tail -1 | sed "s/points: //" > $d/p${t}_s$k.pts'
echo "long runs done: $(ls runs/*/*.pts | wc -l) results, zero: $(cat runs/*/*.pts | grep -c '^0\.0')"
