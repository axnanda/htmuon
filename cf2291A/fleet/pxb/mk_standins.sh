#!/bin/bash
# mk_standins.sh [OUTDIR] : stand-ins for hidden tests 9, 22, 12, 25, 20 named like the proxies (qNN_s<seed>.txt)
# SEEDS env (default "1 2"). Drop-in replacements for proxy/inst/p09,p22,p12,p25,p20 (those are 1-2 points too easy).
D=$(dirname "$(readlink -f "$0")"); OUT=${1:-$D/inst}; mkdir -p "$OUT"
for s in ${SEEDS:-1 2}; do
python3 $D/gen4.py $OUT/q09_s$s.txt 400 410 0.25 0.906 0.93 S=band:22:78 seed=$s &
python3 $D/gen4.py $OUT/q22_s$s.txt 440 449 0.25 0.8905 0.91 S=band:22:78 seed=$s &
python3 $D/gen4.py $OUT/q12_s$s.txt 450 4941 0.5 0.976 0.98 span=0.26 R=band:0.03:0.97 seed=$s &
python3 $D/gen4.py $OUT/q25_s$s.txt 479 4960 0.5 0.988 0.988 span=0.3 R=band:0.03:0.97 hnoise=0 seed=$s &
wait
python3 $D/gen4.py $OUT/q20_s$s.txt 63 78 0.25 0.9375 1.0 npin=8 seed=$s
done
