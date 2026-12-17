#!/bin/bash
# job.sh BIN INST SEED TAG [ENV...] -> runs/guide/<inst>_<tag>_S<seed>.out  (TL default 4.75 CPU)
cd /home/user/htmuon/cf2291A/fleet/lg1
b=$1; i=$2; s=$3; tag=$4; shift 4
o=runs/guide/${i}_${tag}_S${s}
env SEED=$s "$@" ./bin/$b < inst/$i.txt > $o.tmp && mv $o.tmp $o.out
