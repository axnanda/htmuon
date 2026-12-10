#!/bin/bash
# runv.sh BIN OUTDIR FILES...  : like benchp.sh but keeps the solver's VERB=1 stderr in OUTDIR/<name>.err   (env P, TL, SEED, knobs)
H="$(dirname "$(readlink -f "$0")")/.."
BIN="$(readlink -f "$1")"; OUT="$2"; shift 2; mkdir -p "$OUT"; OUT="$(readlink -f "$OUT")"
printf "%s\n" "$@" | xargs -P ${P:-4} -I{} bash -c 'b=$(basename {} .txt); VERB=1 "'"$BIN"'" < {} > "'"$OUT"'"/$b.out 2> "'"$OUT"'"/$b.err; "'"$H"'"/scorer {} "'"$OUT"'"/$b.out | tail -1 | sed "s/points: //" > "'"$OUT"'"/$b.pts'
tot=0; bad=0; cnt=0
for f in "$@"; do b=$(basename $f .txt); v=$(cat "$OUT"/$b.pts); tot=$(echo "$tot + $v" | bc -l); cnt=$((cnt+1)); [ "$v" = "0.0000000000" ] && { bad=$((bad+1)); echo "ZERO/INVALID: $f"; }; done
echo "$(basename "$OUT") instances=$cnt total=$tot zero_or_invalid=$bad"
