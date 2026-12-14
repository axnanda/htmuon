#!/bin/bash
# run.sh TAG BIN [SEEDS] [SETS] : env knobs pass through. Results in out/e1/<set>_<TAG>_s<seed>
H=/home/user/htmuon/cf2291A; TAG=$1; BIN=$2; SEEDS=${3:-"1 2"}; SETS=${4:-"big U"}
for sd in $SEEDS; do for st in $SETS; do
  if [ $st = U ]; then a=$(cat $H/out/d1/U.lst | sed "s# out/# $H/out/#g; s#^out/#$H/out/#"); else a=$st; fi
  SEED=$sd CORES=2,3 P=2 $H/benchp.sh $BIN $H/out/e1/${st}_${TAG}_s$sd $a | tail -1
done; done
