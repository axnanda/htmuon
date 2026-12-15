#!/bin/bash
# coarse-order seeding experiment: tests $TESTS (instance s1), seeds from fleet/ub/longsol, g4s at TL=4.6, 4 cores
cd "$(dirname "$0")"; H=$(cd ../.. && pwd); W=${W:-${TMPDIR:-/tmp}/basin}; mkdir -p $W/seeds $W/out
TESTS=${TESTS:-"03 14 15 02 17 19"}; ELS=${ELS:-"0 0.3 0.5 0.7"}; SEEDS=${SEEDS:-"1 2"}; TLV=${TLV:-4.6}
J=$W/jobs.txt; : > $J
for t in $TESTS; do I=$H/proxy2/inst/p${t}_s1.txt; L=$H/fleet/ub/longsol/p${t}_s1
  for K in 16 32 64; do python3 seed.py $I ${L}_300s.ord $K smith $W/seeds/p${t}_c$K.ord >/dev/null; done
  python3 seed.py $I ${L}_4.6s_seed1.ord 32 smith $W/seeds/p${t}_b32.ord >/dev/null
  cp ${L}_300s.ord $W/seeds/p${t}_full300.ord; cp ${L}_4.6s_seed1.ord $W/seeds/p${t}_full46.ord
  for s in $SEEDS; do
    echo "$t none 0 $s" >> $J; echo "$t none 0.5 $s" >> $J
    for c in full300 c16 c32 c64 full46 b32; do for e in $ELS; do echo "$t $c $e $s" >> $J; done; done
  done
done
echo "$(wc -l < $J) jobs"
cat $J | taskset -c 0,1,2,3 xargs -P 4 -L 1 bash -c 't=$0; c=$1; e=$2; s=$3; o='$W'/out/p${t}_${c}_e${e}_s${s}
  if [ $c = none ]; then ELOFF=$e TL='$TLV' SEED=$s ./g4s < '$H'/proxy2/inst/p${t}_s1.txt > $o.ord 2>/dev/null
  else INIT='$W'/seeds/p${t}_$c.ord ELOFF=$e TL='$TLV' SEED=$s ./g4s < '$H'/proxy2/inst/p${t}_s1.txt > $o.ord 2>$o.err; fi
  '$H'/scorer '$H'/proxy2/inst/p${t}_s1.txt $o.ord | tail -1 | sed "s/points: //" > $o.pts'
echo done
