#!/bin/bash
# guidejob.sh INST SEED TAG GUIDEFILE "ENV..." -> runs/guide/<inst>_<tag>_S<seed>.out
cd /home/user/htmuon/cf2291A/fleet/lg1
i=$1; s=$2; tag=$3; g=$4; ev=$5
o=runs/guide/${i}_${tag}_S${s}
env SEED=$s GUIDE=$g $ev ./bin/r3guide < inst/$i.txt > $o.tmp && mv $o.tmp $o.out
