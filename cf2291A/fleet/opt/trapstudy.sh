#!/bin/bash
# sparse trap study (family 10 parameters of proxy v2.1, scaled): per N, 30 instances; annealer k=3000 sweeps (4 seeds) and
# k=45000 (1 seed); exact optimum by dpx; every run below the optimum is classified by trapmoves (stalled vs optimum).
# rows (traps.csv): N,inst,k,seed,points,opt,gap%   classification lines (trapclass.txt): N inst k seed <trapmoves output>
cd "$(dirname "$0")"; D=runs/traps; mkdir -p $D
[ "$1" = "wait" ] && until [ "$(wc -l < long3600.csv)" -ge 4 ]; do sleep 15; done
for N in ${NS:-12 16 20 24}; do M=$(( (546 * N + 250) / 500 ))
 for s in $(seq 1 ${NI:-30}); do f=$D/n${N}_i$s.txt; python3 bin/gen5.py $f $N $M 0.80 0.613 0.630 S=sparse:0.8:0:100 Q0=1 R=band:0.04:0.96 seed=$((6000+s)) >/dev/null
  best=-1
  for kk in "3000 1" "3000 2" "3000 3" "3000 4" "45000 1"; do set -- $kk
   MAXIT=$(($1 * N)) SEED=$2 ADAN=1 GSN=1 RUNS=1 bin/sol_merge3_rec < $f > $f.k$1s$2 2>/dev/null; p=$(../../scorer $f $f.k$1s$2 | awk '/^points/{print $2}')
   if awk -v a=$p -v b=$best 'BEGIN{exit !(a>b)}'; then best=$p; cp $f.k$1s$2 $f.best; fi; done
  r=$(bin/dpx $f $f.best $f.opt); opt=$(echo $r | awk '{print $4}')
  for kk in "3000 1" "3000 2" "3000 3" "3000 4" "45000 1"; do set -- $kk
   p=$(../../scorer $f $f.k$1s$2 | awk '/^points/{print $2}'); gap=$(awk -v a=$p -v b=$opt 'BEGIN{printf "%.6f", 100*(1-a/b)}')
   echo "$N,$s,$1,$2,$p,$opt,$gap" >> $D/traps.csv
   if awk -v g=$gap 'BEGIN{exit !(g>1e-7)}'; then echo "$N $s $1 $2 $(bin/trapmoves $f $f.k$1s$2 $f.opt)" >> $D/trapclass.txt; fi; done; done; done
echo done >> $D/traps.csv
