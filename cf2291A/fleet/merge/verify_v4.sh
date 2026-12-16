#!/bin/bash
# verify_v4.sh [MAXIT] [SEED] : v4 (= v3 without gls and px13) must equal the v3 readable build with those two switched off by
# their knobs (GQD=0 DCB=0) on every local file at a fixed MAXIT; compact v4 == readable v4.
cd "$(dirname "$0")"; C=$(readlink -f ../..); MX=${1:-1000000}; SD=${2:-13}; export MX SD
ALLF="$(ls $C/proxy/inst/*.txt $C/proxy2/inst/*.txt $C/fleet/mid/pinst/p03q_s[1-4].txt $C/fleet/mid/pinst/p16q_s[1-4].txt $C/inst2/*.txt $C/inst3/*.txt $C/insts/*.txt $C/inst/*.txt inst13/*.txt inst13c/*.txt $C/s1.txt $C/s2.txt)"
one(){ f=$1; a=$(MAXIT=$MX SEED=$SD bin/v4full < $f | md5sum); b=$(GQD=0 DCB=0 MAXIT=$MX SEED=$SD bin/v3full < $f | md5sum); c=$(MAXIT=$MX SEED=$SD bin/v4 < $f | md5sum)
  echo "$( [ "$a" = "$b" ] && echo same || echo DIFF ) $( [ "$a" = "$c" ] && echo csame || echo CDIFF ) $f"; }
export -f one
printf "%s\n" $ALLF | xargs -P 4 -I{} bash -c 'one {}' > runs/vv4.log
echo "v4 vs v3(GQD=0 DCB=0): $(wc -l < runs/vv4.log) files, differ $(grep -c '^DIFF' runs/vv4.log); compact vs full differ $(grep -c CDIFF runs/vv4.log)"
