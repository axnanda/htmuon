#!/bin/bash
# Benchmark a solver binary over an instance set and print the total points.
# usage: benchp.sh BIN OUTDIR [SET | instance files...]
#   BIN     solver binary (reads instance on stdin, writes permutation on stdout)
#   OUTDIR  directory for per-instance .out / .pts files (created)
#   SET     one of: main (56) | big (28, N>=300 subset of main) | small (49) | tight (16) | pinned (24) | all
#           default: big.   Or pass explicit instance file paths.
# env:  P=<parallel processes, default 4>   CORES=<taskset cpu list, optional, e.g. "0,1">
#       everything else (TL, SEED, tuning knobs) is passed through to the solver.
# Timing matters: the solver is wall-clock limited (default 4.6 s), so never run more processes than free cores,
# and never run two benchmarks at the same time on the same cores.
H="$(dirname "$(readlink -f "$0")")"
BIN="$(readlink -f "$1")"; OUT="$2"; shift 2; mkdir -p "$OUT"; OUT="$(readlink -f "$OUT")"
SET="${1:-big}"
case "$SET" in
  main)   FILES=$(ls $H/inst/*.txt);;
  big)    FILES=$(ls $H/inst/*_n300.txt $H/inst/*_n400.txt $H/inst/*_n500.txt);;
  small)  FILES=$(ls $H/insts/*.txt);;
  tight)  FILES=$(ls $H/inst2/*.txt);;
  pinned) FILES=$(ls $H/inst3/*.txt);;
  all)    FILES=$(ls $H/inst/*.txt $H/insts/*.txt $H/inst2/*.txt $H/inst3/*.txt);;
  *)      FILES="$@";;
esac
RUN="xargs"; [ -n "$CORES" ] && RUN="taskset -c $CORES xargs"
printf "%s\n" $FILES | $RUN -P ${P:-4} -I{} bash -c 'b=$(basename {} .txt); "'"$BIN"'" < {} > "'"$OUT"'"/$b.out 2>/dev/null; "'"$H"'"/scorer {} "'"$OUT"'"/$b.out | tail -1 | sed "s/points: //" > "'"$OUT"'"/$b.pts'
tot=0; bad=0; cnt=0
for f in $FILES; do b=$(basename $f .txt); v=$(cat "$OUT"/$b.pts); tot=$(echo "$tot + $v" | bc -l); cnt=$((cnt+1)); [ "$v" = "0.0000000000" ] && { bad=$((bad+1)); echo "ZERO/INVALID: $f"; }; done
echo "$(basename "$OUT") instances=$cnt total=$tot zero_or_invalid=$bad"
