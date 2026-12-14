#!/bin/bash
# p0.sh BIN : phase-0 success over seeds on exact-min chain instances (TL=1.5), prints fails and phase0 times
BIN=$1; cd /home/user/htmuon/cf2291A; fails=0; tot=0
for f in out/diag/inst/c_longchain_b100_n{80,150,300,500} out/diag/inst/c_chain_b100_n{80,150,300,500} out/diag/inst/c_chain_b1005_n{300,500}; do
 line="$(basename $f)"
 for sd in ${SEEDS:-1 2 3 4 5 6}; do t=$(SEED=$sd TL=${TLX:-1.5} VERB=1 taskset -c ${CORE:-2} $BIN < $f.txt 2>&1 >/dev/null | grep "phase0 done" | sed 's/phase0 done at //; s/s iters.*//'); tot=$((tot+1)); [ -z "$t" ] && { t=FAIL; fails=$((fails+1)); }; line="$line $t"; done; echo "$line"; done
echo "fails=$fails of $tot"
