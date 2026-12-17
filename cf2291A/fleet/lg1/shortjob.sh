#!/bin/bash
# shortjob.sh INST SEED  -> runs/short/<inst>_S<seed>.out (TL 4.75, CPU clock)
cd /home/user/htmuon/cf2291A/fleet/lg1
i=$1; s=$2
o=runs/short/${i}_S${s}
{ TIMEFORMAT='%U %S %R'; time env SEED=$s ./bin/r3cpu < inst/$i.txt > $o.tmp ; } 2> $o.time && mv $o.tmp $o.out
