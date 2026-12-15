#!/bin/bash
# run1.sh BIN INSTNAME SEED TL OUTDIR [snap]  -> OUTDIR/INST_sd.out/.pts (+ snapshots OUTDIR/snap/INST_sd_XXX.txt)
H=/home/user/htmuon/cf2291A
BIN=$1; I=$2; SD=$3; TLV=$4; OUT=$5; mkdir -p $OUT
f=$H/proxy2/inst/$I.txt; b=${I}_$SD
[ -s $OUT/$b.pts ] && exit 0
[ "$TLV" = 300 ] && [ -e /home/user/htmuon/cf2291A/fleet/gap60/HOLD300 ] && exit 0
if [ "$6" = snap ]; then mkdir -p $OUT/snap; export SNAP=$OUT/snap/$b; fi
SEED=$SD TL=$TLV $BIN < $f > $OUT/$b.out 2>/dev/null
$H/scorer $f $OUT/$b.out | tail -1 | sed "s/points: //" > $OUT/$b.pts
