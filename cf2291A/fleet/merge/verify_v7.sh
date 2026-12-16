#!/bin/bash
# verify_v7.sh [MAXIT] [SEED] : v7 with c6b off (TL6=0) == v5 on every local file; compact == readable; only sparse files change
# readable v6; v6 must equal v5 as is wherever sparseS is false (the set is gated on it). verify_v6q.sh covers the port itself.
cd "$(dirname "$0")"; C=$(readlink -f ../..); MX=${1:-1000000}; SD=${2:-23}; export MX SD
ALLF="$(ls $C/proxy/inst/*.txt $C/proxy2/inst/*.txt $C/proxy21/inst/*.txt $C/fleet/mid/pinst/p03q_s[1-4].txt $C/fleet/mid/pinst/p16q_s[1-4].txt $C/inst2/*.txt $C/inst3/*.txt $C/insts/*.txt $C/inst/*.txt inst13/*.txt inst13c/*.txt $C/s1.txt $C/s2.txt)"
one(){ f=$1; a=$(TL6=0 MAXIT=$MX SEED=$SD bin/v7full < $f | md5sum); b=$(MAXIT=$MX SEED=$SD bin/v5full < $f | md5sum)
  c=$(MAXIT=$MX SEED=$SD bin/v7full < $f | md5sum); d=$(MAXIT=$MX SEED=$SD bin/v7 < $f | md5sum)
  sp=$(VERB=1 MAXIT=1000 bin/v7full < $f 2>&1 >/dev/null | grep -o "sparse=[01]" | head -1)
  echo "$( [ "$a" = "$b" ] && echo same || echo DIFF ) $( [ "$c" = "$d" ] && echo csame || echo CDIFF ) $( [ "$c" = "$b" ] && echo v5eq || echo v5ne ) $sp $f"; }
export -f one
printf "%s\n" $ALLF | xargs -P 4 -I{} bash -c 'one {}' > runs/vv7.log
echo "v7 (TL6=0) vs v5: $(wc -l < runs/vv7.log) files, differ $(grep -c '^DIFF' runs/vv7.log); compact vs full differ $(grep -c CDIFF runs/vv7.log)"
echo "v7 as is differs from v5 on $(grep -c v5ne runs/vv7.log) files, of which sparse=1: $(grep v5ne runs/vv7.log | grep -c 'sparse=1'); non-sparse files that differ: $(grep v5ne runs/vv7.log | grep -vc 'sparse=1')"
