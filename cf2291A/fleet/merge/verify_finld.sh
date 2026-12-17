#!/bin/bash
# verify_finld.sh [MAXIT] [SEED] : the same checks as verify_ld.sh on the binaries of the file pushed as cf2291A/sol_final.cpp (sol_final 878a446 + tuneld):
# (a) LD=0 equals sol_final on every local file; (b) compact == readable as is; (c) as is it differs from sol_final only where ld=1;
# (d) on ld files it equals tune's v5knob2 run with the port5ld.json env (tune's measured arm).
cd "$(dirname "$0")"; C=$(readlink -f ../..); MX=${1:-1000000}; SD=${2:-37}; export MX SD
ALLF="$(ls $C/proxy/inst/*.txt $C/proxy2/inst/*.txt $C/proxy21/inst/*.txt $C/proxy3/inst/*.txt $C/fleet/mid/pinst/p03q_s[1-4].txt $C/fleet/mid/pinst/p16q_s[1-4].txt $C/inst2/*.txt $C/inst3/*.txt $C/insts/*.txt $C/inst/*.txt inst13/*.txt inst13c/*.txt instclc/*.txt $C/s1.txt $C/s2.txt 2>/dev/null)"
one(){ f=$1; F=$(MAXIT=$MX SEED=$SD bin/sol_final_full < $f | md5sum)
  a=$(LD=0 MAXIT=$MX SEED=$SD bin/finld_full < $f | md5sum); c=$(MAXIT=$MX SEED=$SD bin/finld_full < $f | md5sum); d=$(MAXIT=$MX SEED=$SD bin/finld < $f | md5sum)
  g=$(VERB=1 MAXIT=1000 bin/finld_full < $f 2>&1 >/dev/null | grep -o "ld=[01]" | head -1)
  k=-; if [ "$g" = "ld=1" ]; then k=$(A0=0.045 A1=0.00499931 AHI=1.77828 AHI1=22.2333 BASEM=1.08123 GFLOOR=0.457305 ZHI=9.66913 CUT=10.5923 LENMAX=27 GTHR=0.343 GEND=0.11371 PHB=68 PCY=23 PLONG=14 DS=12 TRYMAXF=1.10621 EDGEF=1.15609 MAXIT=$MX SEED=$SD bin/v5knob2 < $f | md5sum); [ "$k" = "$c" ] && k=knobeq || k=KNOBNE; fi
  echo "$( [ "$a" = "$F" ] && echo same || echo DIFF ) $( [ "$c" = "$d" ] && echo csame || echo CDIFF ) $( [ "$c" = "$F" ] && echo fineq || echo finne ) $g $k $f"; }
export -f one
printf "%s\n" $ALLF | xargs -P 4 -I{} bash -c 'one {}' > runs/vfinld.log
echo "ld (LD=0) vs sol_final: $(wc -l < runs/vfinld.log) files, differ $(grep -c '^DIFF' runs/vfinld.log); compact vs full differ $(grep -c CDIFF runs/vfinld.log)"
echo "ld as is differs from sol_final on $(grep -c finne runs/vfinld.log) files: $(grep finne runs/vfinld.log | grep -c 'ld=1') with ld=1, $(grep finne runs/vfinld.log | grep -vc 'ld=1') other; ld=1 files $(grep -c 'ld=1' runs/vfinld.log)"
echo "ld=1 files vs tune's v5knob2 + ld env: equal $(grep -c knobeq runs/vfinld.log), differ $(grep -c KNOBNE runs/vfinld.log)"
