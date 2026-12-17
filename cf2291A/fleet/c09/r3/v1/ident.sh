#!/bin/bash
# ident.sh FILE : run r3 and its reference at MAXIT=300000 SEED=37, print verdict
f=$1; b=$(basename $f .txt); D=/tmp/claude-0/s/229912178612/scratchpad/c09/r3
case $b in p03_*) ref=sol_c03;; p06_*|p19_*) ref=sol_c06;; p12_*|p25_*|p08_*|p21_*) ref=sol_c12i;; *) ref=r2bin;; esac
MAXIT=300000 SEED=37 $D/sol_final_r3 < $f > $D/ident/r3_$b.out 2>/dev/null; r1=$?
MAXIT=300000 SEED=37 $D/$ref < $f > $D/ident/ref_$b.out 2>/dev/null; r2=$?
if cmp -s $D/ident/r3_$b.out $D/ident/ref_$b.out; then v=IDENT; else v=DIFF; fi
p=$($D/../bin/scorer $f $D/ident/r3_$b.out | grep points | awk '{print $2}')
echo "$b $ref $v rc=$r1/$r2 pts=$p"
