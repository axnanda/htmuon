#!/bin/bash
# unconstrained loose-uniform (fam 01, windows+precedence stripped) at N=40/80: annealer best of 2 (k=45000 sweeps) vs time-indexed bound
D=/tmp/claude-0/s/780846748192/scratchpad/midn; mkdir -p $D
for N in ${NS:-40 80}; do M=$(( (312 * N + 159) / 319 )); for s in 1 2; do
  f=$D/f01_n${N}_s$s.txt; g=$D/f01_n${N}_s${s}_none.txt; python3 bin/gen5.py $f $N $M 0.80 0.578 0.612 seed=$((3000+s)) >/dev/null; python3 strip.py $f $g both
  best=0; for rs in 1 2; do MAXIT=$((N*45000)) SEED=$rs ADAN=1 GSN=1 RUNS=1 bin/sol_merge3_rec < $g > $g.o$rs 2>/dev/null; p=$(../../scorer $g $g.o$rs | awk '/^points/{print $2}')
    if awk -v a=$p -v b=$best 'BEGIN{exit !(a>b)}'; then best=$p; cp $g.o$rs $g.out; fi; echo "N$N s$s rs$rs $p"; done
  echo "N$N s$s BOUND $(bin/lagt2 $g $g.out $((250*N)) 1500 2>$g.lag | awk '{print $9, $10, $11, $12}')"; done; done
