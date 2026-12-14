#!/bin/bash
# usage: pair.sh SET "seeds" name=bin:ENV... ; prints totals per config per seed (back-to-back, interleaved)
cd /home/user/htmuon/cf2291A
SET=$1; SEEDS=$2; shift 2
for s in $SEEDS; do for c in "$@"; do name=${c%%=*}; rest=${c#*=}; bin=${rest%%:*}; envs=${rest#*:}; [ "$envs" = "$rest" ] && envs=""
  r=$(env $envs SEED=$s CORES=0,1 P=2 ./benchp.sh out/m1/$bin out/m1/r_${SET}_${name}_s$s $SET | tail -1)
  echo "s$s $name $r" | sed 's/instances=[0-9]* //'; done; done
