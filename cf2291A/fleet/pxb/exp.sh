#!/bin/bash
# exp.sh NAME "SEEDS" N M full rho kappa [gen4 key=val ...]
# generates $G/NAME_s<seed>.txt with gen4.py, runs sol_g4 (env BIN, default ../../sol_g4; P procs, default 4) and prints results
D=$(dirname $(readlink -f $0)); H=$D/../..
G=${G:-/tmp/claude-0/s/887862325672/scratchpad/g}; mkdir -p $G
NAME=$1; SEEDS=$2; shift 2
FILES=""
for s in $SEEDS; do f=$G/${NAME}_s$s.txt; [ -f $f ] || python3 $D/gen4.py $f "$@" seed=$s > $G/${NAME}_s$s.gen; FILES="$FILES $f"; done
for s in $SEEDS; do cat $G/${NAME}_s$s.gen | sed "s|$G/||"; done
$D/runset.sh ${BIN:-$H/sol_g4} $G/out_${OUTTAG:-g4} ${P:-4} $FILES | awk '{print; p+=$3; cb+=$5; s+=$7; r+=$9; n++} END {printf "MEAN %s pts %.3f C/B %.4f S/e %.2f R/e %.4f\n", "'$NAME'", p/n, cb/n, s/n, r/n}'
