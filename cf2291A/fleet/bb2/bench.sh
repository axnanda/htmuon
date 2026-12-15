#!/bin/bash
# paired time-based benchmark g4 vs bb2 (run from cf2291A/)
CORES=${CORES:-1,2,3}; P=${P:-3}
CP=$(cat fleet/bb2/cset.txt)
run(){ # tag seed files...
  tag=$1; s=$2; shift 2
  for v in g4 bb2; do CORES=$CORES P=$P SEED=$s ./benchp.sh ./sol_$v fleet/bb2/runs/t_${v}_${tag}_s$s "$@" | tail -1; done
}
for s in 1 2 3 4 5; do run c $s $CP; done
for s in 1 2 3; do run tight $s tight; run pinned $s pinned; done
for s in 1 2 3; do run all $s $(ls proxy/inst/*.txt); done
echo DONE
