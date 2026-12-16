#!/bin/bash
# N-scaling bracket (fam 01 loose-uniform, orig and unconstrained 'none'): per instance, short runs (k=45000 sweeps, 4 seeds),
# long runs (k=450000, 2 seeds), best-known = max of all, lagt3 upper bound. Rows: N inst variant kind seed points
cd "$(dirname "$0")"; D=runs/scal; mkdir -p $D
for N in ${NS:-40 80 160}; do M=$(( (312 * N + 159) / 319 )); K=$((100 * N)); [ $N -le 80 ] && K=$((250 * N))
 for s in 1 2 3; do f=$D/f01_n${N}_s$s; python3 bin/gen5.py $f.orig.txt $N $M 0.80 0.578 0.612 seed=$((4000+s)) >/dev/null; python3 strip.py $f.orig.txt $f.none.txt both
  for v in orig none; do g=$f.$v.txt; best=0
   for kk in "45000 1" "45000 2" "45000 3" "45000 4" "450000 1" "450000 2"; do set -- $kk
    MAXIT=$(($1 * N)) SEED=$2 ADAN=1 GSN=1 RUNS=1 bin/sol_merge3_rec < $g > $g.o 2>/dev/null; p=$(../../scorer $g $g.o | awk '/^points/{print $2}')
    echo "$N $s $v k$1 $2 $p" >> $D/runs.txt; if awk -v a=$p -v b=$best 'BEGIN{exit !(a>b)}'; then best=$p; cp $g.o $g.bk; fi; done
   echo "$N $s $v $(DEFL=0.5 PAT=60 TH0=0.5 bin/lagt3 $g $g.bk $K 500 2>$g.lag3 | awk '{print $9, $11, $12, $13}')" >> $D/bounds.txt; done; done; done
