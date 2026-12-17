#!/bin/bash
# oracle/run.sh inst seed arm : equal-iteration comparison (MAXIT), arm: base | chP_chA
cd /home/user/htmuon/cf2291A/fleet/lg2
i=$1; s=$2; arm=$3; mi=${MI:-15000000}
if [ $arm = base ]; then MAXIT=$mi SEED=$s ./r3cpu < inst/$i.txt > oracle/${i}_${s}_$arm.out 2>/dev/null
else P=${arm%_*}; A=${arm#*_}; CHSTAT=1 CHP=$P CHA=$A MAXIT=$mi SEED=$s ./r3ch < inst/$i.txt > oracle/${i}_${s}_$arm.out 2> oracle/${i}_${s}_$arm.err; fi
echo "$i $s $arm $(./scorer inst/$i.txt oracle/${i}_${s}_$arm.out | grep points | awk '{print $2}')" >> oracle/results.txt
