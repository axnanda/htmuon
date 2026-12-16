#!/bin/bash
# chain2.sh (coordinator 04:45: ld ahead of the per-piece v3 re-run): when the running scan queue ends -> ld identity checks
# (MAXIT 300000) -> q4 ld on/off on the ld=1 files of v3 (seeds 241 242) and v2.1 (221 222) -> 13 extra seeds on v3 (243 244)
# -> 06 replication of loo/gap60 -> the sparse queue of the per-piece run.
cd "$(dirname "$0")"
while pgrep -f "q4.sh runs/V3P_scan" > /dev/null; do sleep 3; done
echo "scan queue ended $(date -u +%H:%M:%S)"
./verify_ld.sh 300000 > runs/verify_ld.out 2>&1; cat runs/verify_ld.out
: > runs/jobs_ld3.txt; : > runs/jobs_ld21.txt; : > runs/jobs_ld13.txt
for s in 241 242; do grep 'ld=1' runs/vld.log | awk '{print $NF}' | grep "/proxy3/inst/" | sed "s|$| $s|" >> runs/jobs_ld3.txt; done
for s in 221 222; do grep 'ld=1' runs/vld.log | awk '{print $NF}' | grep "/proxy21/inst/" | sed "s|$| $s|" >> runs/jobs_ld21.txt; done
for s in 243 244; do grep 'ld=1' runs/vld.log | awk '{print $NF}' | grep "/proxy3/inst/p13_" | sed "s|$| $s|" >> runs/jobs_ld13.txt; done
wc -l runs/jobs_ld3.txt runs/jobs_ld21.txt runs/jobs_ld13.txt
./q4.sh runs/LD3 runs/jobs_ld3.txt runs/arms_ld.txt
./q4.sh runs/LD21 runs/jobs_ld21.txt runs/arms_ld.txt
echo "LDDONE $(date -u +%H:%M:%S)"
./q4.sh runs/LD3 runs/jobs_ld13.txt runs/arms_ld.txt
echo "LD13DONE $(date -u +%H:%M:%S)"
./q4.sh runs/V3P_06rep runs/jobs_v3_06.txt runs/arms_v3_06.txt
echo "REP06DONE $(date -u +%H:%M:%S)"
./q4.sh runs/V3P_sparse runs/jobs_v3_sparse.txt runs/arms_v3_sparse.txt
echo "CHAIN2DONE $(date -u +%H:%M:%S)"
