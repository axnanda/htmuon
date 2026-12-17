#!/bin/bash
# gates_finld.sh : all gates on the file pushed as cf2291A/sol_final.cpp (sol_final 878a446 + tuneld), via gates_v.sh, plus
# ld coverage the standard set lacks (its stress sets stop at n = 130, and its forced gates switch ld off via MIDF=1):
# plain stress with n up to 500 (compact and readable) and the contention case on an ld-class n = 500 file.
cd "$(dirname "$0")"; C=$(readlink -f ../..); mkdir -p bin runs
S=alt/sol_final_ld.cpp; SF=alt/sol_final_ld_full.cpp   # the candidate (byte-identical to build/sol_final*.cpp from merge.py)
[ -x bin/finld ] || g++ -O2 -std=c++20 -o bin/finld $S; [ -x bin/finld_full ] || g++ -O2 -std=c++20 -o bin/finld_full $SF
SRC=$(readlink -f $S) BF=finld_full BC=finld GT=fld_ ./gates_v.sh
( ../mid/stressb.sh bin/finld 120 500 0.3 & ../mid/stressb.sh bin/finld_full 120 500 0.3 & wait ) 2>&1 | grep stress
f=$C/proxy3/inst/p06_s1.txt; echo "ld gate on the contention file: $(VERB=1 MAXIT=1000 bin/finld_full < $f 2>&1 >/dev/null | grep -o 'ld=[01]')"
for c in 1 2; do ( TIMEFORMAT='%U'; { time taskset -c 0 bin/finld < $f > runs/cgld_$c.out ; } 2> runs/cgld_$c.time ) & done; wait
for c in 1 2; do u=$(tail -1 runs/cgld_$c.time); v=$($C/scorer $f runs/cgld_$c.out | head -1); echo "contention (ld file p06 v3) copy $c: user ${u}s $v $(echo "$u >= 4.2" | bc -l | sed 's/1/PASS/;s/0/FAIL/') (min 4.2)"; done
echo GATESDONE
