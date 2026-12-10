#!/bin/bash
# usage: cmpd.sh DIR1 DIR2 ... : per-instance points table across result directories + totals
printf "%-12s" inst; for t in "$@"; do printf "%12s" $(basename $t); done; echo
for f in $1/*.pts; do b=$(basename $f .pts); printf "%-12s" $b; for t in "$@"; do printf "%12.4f" $(cat $t/$b.pts 2>/dev/null || echo 0); done; echo; done
printf "%-12s" TOTAL; for t in "$@"; do printf "%12.3f" $(cat $t/*.pts | paste -sd+ | bc -l); done; echo
