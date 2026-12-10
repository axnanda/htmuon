#!/bin/bash
# usage: cmp.sh tag1 tag2 ... : per-instance table + totals
printf "%-10s" inst; for t in "$@"; do printf "%10s" $t; done; echo
for f in out/$1/*.pts; do b=$(basename $f .pts); printf "%-10s" $b; for t in "$@"; do printf "%10.4f" $(cat out/$t/$b.pts); done; echo; done
printf "%-10s" TOTAL; for t in "$@"; do printf "%10.3f" $(cat out/$t/*.pts | paste -sd+ | bc -l); done; echo
