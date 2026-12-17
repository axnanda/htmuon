#!/bin/bash
f=$1; b=$(basename $f .txt); D=/tmp/claude-0/s/229912178612/scratchpad/c09/r3v2
case $b in p03_*) ref=sol_c03b;; p06_*|p19_*) ref=sol_c06;; p10_*|p23_*) ref=sol_c10;; p12_*|p25_*|p08_*|p21_*) ref=sol_c12i;; *) ref=r2bin;; esac
MAXIT=300000 SEED=37 $D/sol_final_r3 < $f > $D/ident/r3_$b.out 2>/dev/null; r1=$?
MAXIT=300000 SEED=37 $D/$ref < $f > $D/ident/ref_$b.out 2>/dev/null; r2=$?
MAXIT=300000 SEED=37 $D/r2bin < $f > $D/ident/r2_$b.out 2>/dev/null
if cmp -s $D/ident/r3_$b.out $D/ident/ref_$b.out; then v=IDENT; else v=DIFF; fi
if cmp -s $D/ident/r3_$b.out $D/ident/r2_$b.out; then w="r3==r2"; else w="r3!=r2"; fi
p=$($D/../bin/scorer $f $D/ident/r3_$b.out | grep points | awk '{print $2}')
echo "$b $ref $v $w rc=$r1/$r2 pts=$p"
