#!/bin/bash
# regenerates cliff/ (selection set, 16) and conf/ (fresh confirmation set, 24): B = ceil(mincost / target), target 0.999..0.9998
# needs the bases of mkfam.sh (a450 b400 c450 e440 g500 j420 k479) in fam/base/
cd "$(dirname "$(readlink -f "$0")")"; mkdir -p cliff conf
for x in b400:0.999 b400:0.9995 b400:0.9998 c450:0.999 c450:0.9995 c450:0.9998 e440:0.999 e440:0.9995 \
         a450:0.9995 a450:0.9998 g500:0.9995 g500:0.9998 j420:0.9995 j420:0.9998 k479:0.9995 k479:0.9998; do
  b=${x%%:*}; t=${x##*:}; ./calib.sh $b $t ${b}_t${t/0./} && mv fam/${b}_t${t/0./}.txt cliff/; done
./mkbase.sh B1 400 410 0.25 0.906 1.0 seed=31 & ./mkbase.sh B2 450 4941 0.50 0.976 1.0 seed=32 &
./mkbase.sh B3 440 449 0.25 0.891 1.0 wfrac=0.03 seed=33 & ./mkbase.sh B4 450 4941 0.50 0.976 1.0 span=0.3 seed=34 & wait
./mkbase.sh B5 479 4960 0.50 0.988 1.0 span=0.3 seed=35 & ./mkbase.sh B6 319 312 0.80 0.578 0.627 seed=36 &
./mkbase.sh B7 440 449 0.25 0.891 1.0 seed=37 & ./mkbase.sh B8 450 2245 0.25 0.961 0.997 seed=38 & wait
for b in B1 B2 B3 B4 B5 B6 B7 B8; do for t in 0.999 0.9995 0.9998; do ./calib.sh $b $t ${b}_t${t/0./} && mv fam/${b}_t${t/0./}.txt conf/; done; done
