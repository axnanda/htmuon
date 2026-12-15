#!/bin/bash
# equal-time paired runs: g4 vs sol_cand configs on the six named loose proxies (both instance seeds)
L6=$(cat fleet/cand/l6.txt)
for s in 1 2 3; do
  CORES=0,1,2,3 P=4 SEED=$s ./benchp.sh ./sol_g4 fleet/cand/runs/g4_s$s $L6 | tail -1
  CANDK=8 CANDP0=0 CANDP1=1 CORES=0,1,2,3 P=4 SEED=$s ./benchp.sh ./sol_cand fleet/cand/runs/k8ramp_s$s $L6 | tail -1
  CANDK=4 CANDP0=0.5 CANDP1=0.5 CORES=0,1,2,3 P=4 SEED=$s ./benchp.sh ./sol_cand fleet/cand/runs/k4half_s$s $L6 | tail -1
done
