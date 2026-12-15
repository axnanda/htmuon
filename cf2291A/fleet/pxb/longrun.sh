#!/bin/bash
# longrun.sh TL SEED OUTDIR inst...   : runs sol_g4 (or $BIN) with TL on each instance in parallel (one process per instance!)
H=/home/user/htmuon/cf2291A; BIN=${BIN:-$H/sol_g4}; TLV=$1; SD=$2; OD=$3; shift 3; mkdir -p $OD
for f in "$@"; do b=$(basename $f .txt); (SEED=$SD TL=$TLV $BIN < $f > $OD/${b}_${TLV}_$SD.out 2>/dev/null; $H/scorer $f $OD/${b}_${TLV}_$SD.out > $OD/${b}_${TLV}_$SD.sc) & done; wait
for f in "$@"; do b=$(basename $f .txt); n=$(head -1 $f | awk '{print $1}'); awk -v n=$n -v name=${b}_${TLV}_$SD '/cost:/{c=$2;bb=$4}/gain:/{g=$2}/risk:/{r=$2}/points:/{p=$2}END{printf "%s pts %.3f C/B %.4f S/e %.2f R/e %.4f\n",name,p,c/bb,g/(n-1),r/(n-1)}' $OD/${b}_${TLV}_$SD.sc; done
