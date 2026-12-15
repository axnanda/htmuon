#!/bin/bash
# validity gates for a solver binary: tight, pinned, small sets (default TL), and the same with the mid gate forced on
H=/home/user/htmuon/cf2291A; BIN=$(readlink -f $1); OUT=$H/fleet/mid/runs/valid_$(basename $1)
for set in tight pinned small; do P=4 SEED=1 $H/benchp.sh $BIN ${OUT}_$set $set | tail -1; done
for set in tight pinned small; do MIDF=1 P=4 SEED=1 $H/benchp.sh $BIN ${OUT}_mid1_$set $set | tail -1; done
