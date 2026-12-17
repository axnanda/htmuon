#!/bin/bash
# longjob.sh INST SEED TL  -> runs/long/<inst>_L<seed>_T<TL>.out (+ .time: user sys wall)
cd /home/user/htmuon/cf2291A/fleet/lg1
i=$1; s=$2; tl=$3
o=runs/long/${i}_L${s}_T${tl}
t0=$(date +%s.%N)
{ TIMEFORMAT='%U %S %R'; time env TL=$tl SEED=$s ./bin/r3long < inst/$i.txt > $o.tmp ; } 2> $o.time && mv $o.tmp $o.out
