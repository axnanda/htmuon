#!/bin/bash
# usage: exact_all.sh BIN_A BIN_B MAXIT SEEDS CORES -> compares outputs at fixed MAXIT on all 50 proxies
A=$(readlink -f $1); B=$(readlink -f $2); M=$3; SEEDS=$4; CORES=${5:-2,3}
OUT=/tmp/claude-0/s/171399615621/scratchpad/exact_$$; mkdir -p $OUT
jobs=""; for f in proxy/inst/*.txt; do for s in $SEEDS; do jobs="$jobs $f:$s"; done; done
printf "%s\n" $jobs | taskset -c $CORES xargs -P 2 -I{} bash -c 'f=$(echo {} | cut -d: -f1); s=$(echo {} | cut -d: -f2); b=$(basename $f .txt); MAXIT='$M' SEED=$s '$A' < $f > '$OUT'/$b.$s.A 2>/dev/null; MAXIT='$M' SEED=$s '$B' < $f > '$OUT'/$b.$s.B 2>/dev/null'
same=0; diff=0; for x in $OUT/*.A; do y=${x%.A}.B; if cmp -s $x $y; then same=$((same+1)); else diff=$((diff+1)); echo "DIFF $(basename $x .A)"; fi; done
echo "identical $same / $((same+diff)) at MAXIT=$M seeds=$SEEDS"
