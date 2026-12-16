#!/bin/bash
# validity check of the time-indexed Lagrangian bound: UB >= exact optimum on small instances (all families, incl. zero-length agents)
D=/tmp/claude-0/s/780846748192/scratchpad/valb; mkdir -p $D
declare -A F=( [01]="319 312 0.80 0.578 0.612" [14]="383 370 0.80 0.609 0.612 OP=logu S=band:1:99 R=band:0.019:0.981" [06]="500 488 0.80 0.672 0.721 S=pow:95:2.333 span=0.2" [10]="500 546 0.80 0.613 0.630 S=sparse:0.8:0:100 Q0=1 R=band:0.04:0.96" [03]="500 469 0.25 0.848 0.850 pin=0.0333 OP=logu R=band:0.02:0.98" )
N=${N:-12}
for fam in 01 14 06 10 03; do set -- ${F[$fam]}; N0=$1; M0=$2; shift 2; M=$(( (M0 * N + N0 / 2) / N0 ))
 for s in 1 2 3 4 5; do f=$D/f${fam}_n${N}_s$s.txt; python3 bin/gen5.py $f $N $M "$@" seed=$((2000+s)) >/dev/null
  MAXIT=$((N*20000)) ADAN=1 GSN=1 RUNS=1 bin/sol_merge3_rec < $f > $f.out 2>/dev/null
  r=$(bin/dpexact $f $f.out); opt=$(echo $r | awk '{for(i=1;i<=NF;i++) if($i=="better") {print $(i+1); exit} print $2}')
  if echo "$r" | grep -q better; then echo "$r" | tr ' ' '\n' | awk 'f{print} /^order$/{f=1}' > /dev/null; fi
  for K in 150 3000; do for nb in 1 4; do ub=$(NBLK=$nb ${BIN:-bin/lagt2} $f $f.out $K 600 2>/dev/null | awk '{print $11}'); z=$(NBLK=$nb ${BIN:-bin/lagt2} $f $f.out $K 1 2>/dev/null | awk '{print $7}')
   echo "$fam $s K$K nb$nb Z$z opt $opt ub $ub $(awk -v a=$ub -v b=$opt 'BEGIN{print (a>=b-1e-6)?"OK":"INVALID", 100*(a/b-1)}')"; done; done; done; done
