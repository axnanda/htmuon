#!/bin/bash
cd /home/user/htmuon/cf2291A
BIN=$1; TAG=$2; SEEDS=$3; SET=$4; shift 4
for s in $SEEDS; do env "$@" SEED=$s CORES=0,1 P=2 ./benchp.sh $BIN out/m2/r/${TAG}_s$s $(ls out/m2/$SET/*.txt); done
