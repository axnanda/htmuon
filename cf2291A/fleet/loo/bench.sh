#!/bin/bash
# usage: bench.sh BIN OUTDIR SEED "ENV=.. ENV2=.." [files...]   (runs on cores $CORES with P parallel)
# default files: loose proxies (tests 1 2 6 10 11 14 15 19 23 24), instance seeds 1..3
H=/home/user/htmuon/cf2291A
BIN=$(readlink -f $1); OUT=$2; SEED=$3; ENVS="$4"; shift 4
mkdir -p $OUT; OUT=$(readlink -f $OUT)
FILES="$@"
if [ -z "$FILES" ]; then FILES=$(for t in 01 02 06 10 11 14 15 19 23 24; do for s in ${ISEEDS:-1 2 3}; do echo $H/proxy/inst/p${t}_s$s.txt; done; done); fi
printf "%s\n" $FILES | taskset -c ${CORES:-1,2,3} xargs -P ${P:-3} -I{} bash -c 'b=$(basename {} .txt); env SEED='$SEED' '"$ENVS"' '"$BIN"' < {} > '"$OUT"'/$b.out 2>/dev/null; '"$H"'/scorer {} '"$OUT"'/$b.out | tail -1 | sed "s/points: //" > '"$OUT"'/$b.pts'
bad=0; for f in $FILES; do b=$(basename $f .txt); v=$(cat $OUT/$b.pts); [ "$v" = "0.0000000000" -o -z "$v" ] && bad=$((bad+1)); done
echo "$OUT bad=$bad"
