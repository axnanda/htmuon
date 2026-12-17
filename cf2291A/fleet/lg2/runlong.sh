#!/bin/bash
# usage: runlong.sh inst seed TL outdir   (snapshot build: dumps 200 snapshots of the current state to outdir/inst_seed.snap)
i=$1; s=$2; tl=$3; d=$4
cd /home/user/htmuon/cf2291A/fleet/lg2
TIMEFORMAT="%U %S %R"
{ time env TL=$tl SEED=$s SNAPN=200 SNAPF=$d/${i}_${s}.snap ./r3snap < inst/$i.txt > $d/${i}_${s}.out 2> $d/${i}_${s}.err ; } 2> $d/${i}_${s}.time
./scorer inst/$i.txt $d/${i}_${s}.out > $d/${i}_${s}.score 2>&1
