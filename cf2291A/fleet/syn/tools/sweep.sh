#!/bin/bash
# usage: sweep.sh NAME "gen13x args"   -> 4 instances, 4 lineage solvers concurrent (seed 1), summary vs judge
SP=/tmp/claude-0/s/688924808105/scratchpad; NAME=$1; shift; ARGS="$*"
D=$SP/v3/$NAME; mkdir -p $D/inst
for s in 1 2 3 4; do python3 $SP/v3/gen13x.py $D/inst/p${T}_s$s.txt $ARGS seed=$s > /dev/null & done; wait
cd /home/user/htmuon/cf2291A && python3 $SP/val/run4.py sol,d1,s7,g4 1 $D $D/inst/*.txt > /dev/null 2>&1
python3 $SP/v3/summ.py $D $T "$ARGS"
