#!/bin/bash
cd /home/user/htmuon/cf2291A
MID=$(ls inst/*_n30.txt inst/*_n60.txt inst/*_n120.txt inst/*_n200.txt)
for s in $1; do for c in d: adaAll:ADAN=0 ada100:ADAN=100 notour:TOURN=200; do name=${c%%:*}; envs=${c#*:}
  r1=$(env $envs SEED=$s CORES=0,1 P=2 ./benchp.sh out/m1/m1 out/m1/r_small_${name}_s$s small | tail -1)
  r2=$(env $envs SEED=$s CORES=0,1 P=2 ./benchp.sh out/m1/m1 out/m1/r_mid_${name}_s$s $MID | tail -1)
  echo "s$s $name small ${r1#* } | mid ${r2#* }"; done; done
