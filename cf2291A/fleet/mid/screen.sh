#!/bin/bash
# screen.sh BIN SEEDS TAG "ENV1=.. ENV2=.." [FILESET]
# runs BIN with env on the mid fileset for each seed into runs/<TAG>_k<seed>; baseline dirs runs/base_<BINTAG>_k<seed> must exist for paired stats
H=/home/user/htmuon/cf2291A
BIN=$1; SEEDS=$2; TAG=$3; ENVS=$4; FS=${5:-mid}
case $FS in
  mid) FILES=$(for t in 03 04 08 16 17 21; do for s in 1 2 3 4; do echo $H/proxy/inst/p${t}_s$s.txt; done; done);;
  midf) FILES=$(for t in 03 04 08 16 17 21; do for s in 5 6 7 8; do echo $H/proxy/inst/p${t}_s$s.txt; done; done);;
  all) FILES=$(ls $H/proxy/inst/p*_s[1234].txt);;
  m32) FILES="$(for t in 03 04 08 16 17 21; do for s in 1 2 3 4; do echo $H/proxy/inst/p${t}_s$s.txt; done; done) $(ls $H/fleet/mid/pinst/p03q_s[1234].txt $H/fleet/mid/pinst/p16q_s[1234].txt)";;
  pin8) FILES="$(ls $H/fleet/mid/pinst/p03q_s[1234].txt $H/fleet/mid/pinst/p16q_s[1234].txt)";;
  m32f) FILES="$(for t in 03 04 08 16 17 21; do for s in 5 6 7 8; do echo $H/proxy/inst/p${t}_s$s.txt; done; done) $(ls $H/fleet/mid/pinst/p03q_s[5678].txt $H/fleet/mid/pinst/p16q_s[5678].txt)";;
  *) FILES=$FS;;
esac
for sd in $SEEDS; do
  env $ENVS SEED=$sd P=${P:-4} $H/benchp.sh $BIN $H/fleet/mid/runs/${TAG}_k$sd $FILES | tail -1
done
