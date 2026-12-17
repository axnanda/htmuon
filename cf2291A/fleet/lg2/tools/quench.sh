#!/bin/bash
# quench.sh INST SNAPFILE OUTTAG "lines..." : quench snapshots (EL0=0.9 tail of the normal schedule, 0.5 s) and print el f_cur f_quench
cd /home/user/htmuon/cf2291A/fleet/lg2
inst=$1; snap=$2; tag=$3; lines=$4
mkdir -p q
for L in $lines; do
  awk -v L=$L 'NR==L{for(i=9;i<=NF;i++)printf "%s ",$i; print ""}' $snap > q/${tag}_$L.ord
  T=$(awk -v L=$L 'NR==L{print $2}' $snap); el=$(awk -v L=$L 'NR==L{print $1}' $snap); f=$(awk -v L=$L 'NR==L{print $3}' $snap)
  EMA0=0.6 TSET=$T EL0=0.9 INIT=q/${tag}_$L.ord TL=0.5 SEED=$((L+77)) ./r3splice < inst/$inst.txt > q/${tag}_$L.out 2>/dev/null
  pts=$(./scorer inst/$inst.txt q/${tag}_$L.out | grep points | awk '{print $2}')
  echo "$tag el $el f $f quenched_pts $pts"
done
