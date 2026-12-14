#!/bin/bash
# one.sh BIN inst-basename... : prints pts (and opt) for diag instances on core 2
BIN=$1; shift; S=/tmp/claude-0/s/018152782287/scratchpad
for f in "$@"; do i=/home/user/htmuon/cf2291A/out/diag/inst/$f.txt; [ -f $i ] || i=/home/user/htmuon/cf2291A/$f.txt
 st=$(date +%s.%N); l=$(VERB=1 taskset -c ${CORE:-2} $BIN < $i 2>&1 >$S/o$$.out | grep -E "^n=|phase0|^iters=" | cut -c1-70 | tr '\n' ' '); en=$(date +%s.%N)
 echo "$f $(/home/user/htmuon/cf2291A/scorer $i $S/o$$.out | tail -1) opt=$(cat ${i%.txt}.optpts 2>/dev/null) wall=$(echo "$en - $st" | bc | cut -c1-5) | $l"; done
