#!/bin/bash
# verify_v5.sh [MAXIT] [SEED] : v5 with its three new pieces switched off by knobs (GAP60=0 MIDW=0 TERMT=0) must equal v4 on every
# local file; compact v5 == readable v5; gap60 port check: spd2-based v1 pieces + gap60 == sol_gap60 on the loose files.
cd "$(dirname "$0")"; C=$(readlink -f ../..); MX=${1:-1000000}; SD=${2:-17}; export MX SD
ALLF="$(ls $C/proxy/inst/*.txt $C/proxy2/inst/*.txt $C/proxy21/inst/*.txt $C/fleet/mid/pinst/p03q_s[1-4].txt $C/fleet/mid/pinst/p16q_s[1-4].txt $C/inst2/*.txt $C/inst3/*.txt $C/insts/*.txt $C/inst/*.txt inst13/*.txt inst13c/*.txt $C/s1.txt $C/s2.txt)"
one(){ f=$1; a=$(GAP60=0 MIDW=0 TERMT=0 MAXIT=$MX SEED=$SD bin/v5full < $f | md5sum); b=$(MAXIT=$MX SEED=$SD bin/v4full < $f | md5sum)
  c=$(MAXIT=$MX SEED=$SD bin/v5full < $f | md5sum); d=$(MAXIT=$MX SEED=$SD bin/v5 < $f | md5sum)
  echo "$( [ "$a" = "$b" ] && echo same || echo DIFF ) $( [ "$c" = "$d" ] && echo csame || echo CDIFF ) $( [ "$b" = "$c" ] && echo v4eq || echo v4ne ) $f"; }
pt(){ f=$1; a=$(MAXIT=$MX SEED=$SD bin/ref_gap60v1 < $f | md5sum); b=$(MAXIT=$MX SEED=$SD bin/sol_gap60 < $f | md5sum); echo "$( [ "$a" = "$b" ] && echo psame || echo PDIFF ) $f"; }
export -f one pt
printf "%s\n" $ALLF | xargs -P 4 -I{} bash -c 'one {}' > runs/vv5.log
ls $C/proxy2/inst/p{02,06,10,14,15,23}_s[12].txt $C/proxy21/inst/p{02,06,10,14,15,23}_s[12].txt $C/proxy/inst/p{02,06,10,13,14,15,23}_s1.txt | xargs -P 4 -I{} bash -c 'pt {}' > runs/vv5p.log
echo "v5 (GAP60=0 MIDW=0 TERMT=0) vs v4: $(wc -l < runs/vv5.log) files, differ $(grep -c '^DIFF' runs/vv5.log); compact vs full differ $(grep -c CDIFF runs/vv5.log); files where v5 default != v4 (the new pieces act): $(grep -c v4ne runs/vv5.log)"
echo "gap60 port (spd2 + v1 pieces + gap60 vs sol_gap60): $(wc -l < runs/vv5p.log) loose files, differ $(grep -c PDIFF runs/vv5p.log)"
