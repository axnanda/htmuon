#!/bin/bash
# chain3.sh (replaces chain2 from its verify step on; coordinator 04:53: gum after ld, before the remaining per-piece v3 queues):
# ld identity -> ld q4 (v3, v2.1, 13 extra) -> gum q4 (v2.1 100 + v3 100 jobs) -> 06 replication -> sparse queue.
cd "$(dirname "$0")"
while pgrep -f "verify_ld.sh" > /dev/null; do sleep 3; done
cat runs/verify_ld.out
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
until grep -q CCDONE runs/cc_gum.log; do sleep 3; done
./q4.sh runs/GUM21 runs/jobs_gum21.txt runs/arms_gum.txt
./q4.sh runs/GUM3 runs/jobs_gum3.txt runs/arms_gum.txt
echo "GUMDONE $(date -u +%H:%M:%S)"
./q4.sh runs/V3P_06rep runs/jobs_v3_06.txt runs/arms_v3_06.txt
echo "REP06DONE $(date -u +%H:%M:%S)"
./q4.sh runs/V3P_sparse runs/jobs_v3_sparse.txt runs/arms_v3_sparse.txt
echo "CHAIN3DONE $(date -u +%H:%M:%S)"
