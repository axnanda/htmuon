#!/bin/bash
# prun.sh CORE INST ENV... : run sop3 with env on core, print score + ILS stats
c=$1; f=$2; shift 2
o=$(mktemp -p . o_XXXX)
env "$@" SEED=${SEED:-1} VERB=1 taskset -c $c ${BIN:-./sop3} < inst/$f.txt > $o 2>$o.err
echo "$f $* | $(./scorer inst/$f.txt $o | tail -1) | $(grep 'ILS end' $o.err | sed 's/ILS end: //')"
rm -f $o $o.err
