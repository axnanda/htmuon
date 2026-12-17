#!/bin/bash
# usage: bench.sh BIN OUTDIR [instances...]; env passed through. prints "inst points"
# dev-only helper (single seed, my own stand-ins): NOT a referee measurement
BIN=$1; OUT=$2; shift 2; mkdir -p $OUT
SC=${SC:-$(dirname "$(readlink -f "$0")")/scorer}   # build: g++ -O2 -o scorer ../../local_scorer.cpp
for f in "$@"; do echo $f; done | xargs -P ${P:-4} -I{} sh -c "b=\$(basename {} .txt); $BIN < {} > $OUT/\$b.out 2> $OUT/\$b.err; echo \$b \$($SC {} $OUT/\$b.out | tail -1 | cut -d' ' -f2)" | sort
