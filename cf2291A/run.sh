#!/bin/bash
# usage: run.sh BIN TAG [instances...]  (env passes through) ; prints per-instance points and total
BIN=$1; TAG=$2; shift 2; mkdir -p out/$TAG
FILES="$@"; [ -z "$FILES" ] && FILES=$(ls inst/*.txt)
for f in $FILES; do echo $f; done | xargs -P 4 -I{} bash -c 'b=$(basename {} .txt); '$BIN' < {} > out/'$TAG'/$b.out 2> out/'$TAG'/$b.err; ./scorer {} out/'$TAG'/$b.out | tail -1 | sed "s/points: //" > out/'$TAG'/$b.pts'
tot=0; for f in $FILES; do b=$(basename $f .txt); tot=$(echo "$tot + $(cat out/$TAG/$b.pts)" | bc -l); done; echo "$TAG total $tot"
