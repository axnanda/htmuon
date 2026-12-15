#!/bin/bash
# run1.sh BIN INST OUTFILE -> prints "name pts C/B S/edge R/edge"   (env passes through: TL, SEED, ...)
H=/home/user/htmuon/cf2291A
BIN=$1; I=$2; O=$3
$BIN < $I > $O 2>/dev/null
$H/scorer $I $O | awk -v n=$(head -c 20 $I | awk '{print $1}') -v name=$(basename $I .txt) '
/cost:/ {c=$2; b=$4}
/gain:/ {g=$2}
/risk:/ {r=$2}
/points:/ {p=$2}
END {printf "%s pts %.3f C/B %.4f S/e %.2f R/e %.4f\n", name, p, c/b, g/(n-1), r/(n-1)}'
