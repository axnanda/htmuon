#!/bin/bash
# instjob.sh INST SEED TL -> runs/inst/<inst>_I<seed>_T<TL>.{out,st}
cd /home/user/htmuon/cf2291A/fleet/lg1
i=$1; s=$2; tl=$3
o=runs/inst/${i}_I${s}_T${tl}
{ TIMEFORMAT='%U %S %R'; time env TL=$tl SEED=$s STATS=$o.st ./bin/r3inst < inst/$i.txt > $o.tmp ; } 2> $o.time && mv $o.tmp $o.out
