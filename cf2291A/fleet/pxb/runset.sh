#!/bin/bash
# runset.sh BIN OUTDIR P files...  -> runs in parallel (P procs) and prints table sorted by name
H=/home/user/htmuon/cf2291A; D=$(dirname $(readlink -f $0))
BIN=$(readlink -f $1); OUT=$2; P=$3; shift 3; mkdir -p $OUT
printf "%s\n" "$@" | xargs -P $P -I{} bash -c "$D/run1.sh $BIN {} $OUT/\$(basename {} .txt).out > $OUT/\$(basename {} .txt).res"
for f in "$@"; do cat $OUT/$(basename $f .txt).res; done
