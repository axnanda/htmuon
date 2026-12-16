#!/bin/bash
# verify_v8.sh [MAXIT] [SEED] : v8 candidate (v7 + gapsym). With the gate forced open (GSYM=1) it must equal v7 on every local file;
# compact == readable; as is it may differ from v7 only where corr(S_ij,S_ji) > 0.3 and gap60 would fire (looseF).
cd "$(dirname "$0")"; C=$(readlink -f ../..); MX=${1:-1000000}; SD=${2:-37}; export MX SD
ALLF="$(ls $C/proxy/inst/*.txt $C/proxy2/inst/*.txt $C/proxy21/inst/*.txt $C/fleet/mid/pinst/p03q_s[1-4].txt $C/fleet/mid/pinst/p16q_s[1-4].txt $C/inst2/*.txt $C/inst3/*.txt $C/insts/*.txt $C/inst/*.txt inst13/*.txt inst13c/*.txt instclc/*.txt $C/s1.txt $C/s2.txt)"
one(){ f=$1; a=$(GSYM=1 MAXIT=$MX SEED=$SD bin/v8cfull < $f | md5sum); b=$(MAXIT=$MX SEED=$SD bin/v7full < $f | md5sum)
  c=$(MAXIT=$MX SEED=$SD bin/v8cfull < $f | md5sum); d=$(MAXIT=$MX SEED=$SD bin/v8c < $f | md5sum)
  g=$(VERB=1 MAXIT=1000 bin/v8cfull < $f 2>&1 >/dev/null | grep -o "gap60ok=[01]" | head -1)
  echo "$( [ "$a" = "$b" ] && echo same || echo DIFF ) $( [ "$c" = "$d" ] && echo csame || echo CDIFF ) $( [ "$c" = "$b" ] && echo v7eq || echo v7ne ) $g $f"; }
export -f one
printf "%s\n" $ALLF | xargs -P 4 -I{} bash -c 'one {}' > runs/vv8.log
echo "v8 (GSYM=1) vs v7: $(wc -l < runs/vv8.log) files, differ $(grep -c '^DIFF' runs/vv8.log); compact vs full differ $(grep -c CDIFF runs/vv8.log)"
echo "v8 as is differs from v7 on $(grep -c v7ne runs/vv8.log) files: $(grep v7ne runs/vv8.log | grep -c 'gap60ok=0') with the gate closed, $(grep v7ne runs/vv8.log | grep -vc 'gap60ok=0') other"
