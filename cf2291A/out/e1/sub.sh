#!/bin/bash
# sub.sh TAG BIN [SEEDS] : U n500 subset (14 inst), prints per-seed totals
H=/home/user/htmuon/cf2291A; TAG=$1; BIN=$2; SEEDS=${3:-"1 2"}
a=$(tr ' ' '\n' < $H/out/d1/U.lst | grep n500 | sed "s#^out/#$H/out/#")
for sd in $SEEDS; do SEED=$sd CORES=2,3 P=2 $H/benchp.sh $BIN $H/out/e1/sub/${TAG}_s$sd $a | tail -1; done
