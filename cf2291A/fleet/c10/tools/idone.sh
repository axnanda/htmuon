#!/bin/bash
# idone.sh FILE : base vs cand2 at MAXIT=300000 SEED=37; prints status line
cd /tmp/claude-0/s/746816549530/scratchpad/w
f=$1; b=$(basename $f .txt)
MAXIT=300000 SEED=37 ./base < $f > idc/$b.b; MAXIT=300000 SEED=37 ./cand2 < $f > idc/$b.c
vb=$(./sc $f idc/$b.b); vc=$(./sc $f idc/$b.c)
if cmp -s idc/$b.b idc/$b.c; then s=SAME; else s=DIFF; fi
echo "$s $b base $(echo $vb | cut -d' ' -f1) cand $(echo $vc | cut -d' ' -f1) valid $(echo $vc | cut -d' ' -f5)"
