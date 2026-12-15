#!/bin/bash
# bench_b.sh SEEDS... : paired sol_g4 vs sol_merge on the 50 proxies (p01..p25 x s1,s2) + pinned mid proxies (p03q,p16q x s1-4)
cd "$(dirname "$0")"; C=$(readlink -f ../..)
FILES="$(ls $C/proxy/inst/p*_s[12].txt) $(ls $C/fleet/mid/pinst/p03q_s[1234].txt $C/fleet/mid/pinst/p16q_s[1234].txt)"
for sd in "$@"; do
  for b in sol_g4 sol_merge; do P=4 SEED=$sd $C/benchp.sh bin/$b runs/${b}_k$sd $FILES | tail -1; done
done
