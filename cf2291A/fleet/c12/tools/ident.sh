#!/bin/bash
# ident.sh CAND_BIN : byte-identity vs base at MAXIT=300000 SEED=37 on all 68 stand-ins (+ class fresh), 4 parallel
W=/tmp/claude-0/s/785866145111/scratchpad/w; cd $W
C=$1; mkdir -p idt/all
for f in /home/user/htmuon/cf2291A/fleet/ref/inst/*.xz; do b=$(basename $f .xz); [ -f idt/all/$b ] || xz -dc $f > idt/all/$b; done
ls idt/all/*.txt fresh/*.txt | xargs -P 4 -I{} bash -c 'b=$(basename {} .txt); MAXIT=300000 SEED=37 '$W'/bin/base < {} > idt/$b.base; MAXIT=300000 SEED=37 '$C' < {} > idt/$b.cand; if cmp -s idt/$b.base idt/$b.cand; then echo "SAME $b"; else echo "DIFF $b $('$W'/bin/scorer {} idt/$b.base | grep points | cut -d" " -f2) $('$W'/bin/scorer {} idt/$b.cand | grep points | cut -d" " -f2)"; fi' | sort > idt/report.txt
grep -c SAME idt/report.txt; grep DIFF idt/report.txt
