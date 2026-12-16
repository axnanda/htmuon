#!/bin/bash
# chain4.sh (replaces chain3 from the end of its LD21 queue; 06 replication moved ahead of gum so the gapsym decision is known
# before the final candidate is built and gated): LD13 -> 06 replication -> gum factorial (fin/ld/gum/ldgum; v2.1 100 + v3 100)
# -> sparse queue -> 13 scan replication.
cd "$(dirname "$0")"
while pgrep -f "q4.sh runs/LD21" > /dev/null; do sleep 3; done
echo "LDDONE $(date -u +%H:%M:%S)"
./q4.sh runs/LD3 runs/jobs_ld13.txt runs/arms_ld.txt
echo "LD13DONE $(date -u +%H:%M:%S)"
./q4.sh runs/V3P_06rep runs/jobs_v3_06.txt runs/arms_v3_06.txt
echo "REP06DONE $(date -u +%H:%M:%S)"
./q4.sh runs/GUM21 runs/jobs_gum21.txt runs/arms_gum.txt
./q4.sh runs/GUM3 runs/jobs_gum3.txt runs/arms_gum.txt
echo "GUMDONE $(date -u +%H:%M:%S)"
./q4.sh runs/V3P_sparse runs/jobs_v3_sparse.txt runs/arms_v3_sparse.txt
echo "SPARSEDONE $(date -u +%H:%M:%S)"
./q4.sh runs/V3P_13rep runs/jobs_v3_13.txt runs/arms_v3_13.txt
echo "CHAIN4DONE $(date -u +%H:%M:%S)"
