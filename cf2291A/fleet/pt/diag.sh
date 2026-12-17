#!/bin/bash
# diag.sh OUTDIR "ENV" INST... : VERB traces of the tempering solver (4 at a time, one per core), PT/SAWO summary lines.
D=$(dirname "$(readlink -f "$0")"); O=$1; E=$2; shift 2; mkdir -p $O
i=0; for f in "$@"; do b=$(basename $f .txt); ( env $E VERB=1 SEED=7 taskset -c $((i%4)) $D/pt < $f > $O/$b.out 2> $O/$b.err ) & i=$((i+1)); [ $((i%4)) = 0 ] && wait; done; wait
for f in "$@"; do b=$(basename $f .txt); echo "== $b [$E] $(grep -h "iters=" $O/$b.err | sed 's/.*pts=/pts=/')"; grep -h -A5 "^PT K" $O/$b.err; grep -h "SAWO cycle" $O/$b.err; done
