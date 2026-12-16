#!/bin/bash
# after3.sh: after chain3: replication of scan on/off on v3 family 13 (24 jobs; scan read -0.04 +- 0.01 there in the per-piece run).
cd "$(dirname "$0")"
until grep -q CHAIN3DONE runs/chain3.log 2>/dev/null; do sleep 5; done
./q4.sh runs/V3P_13rep runs/jobs_v3_13.txt runs/arms_v3_13.txt
echo "REP13DONE $(date -u +%H:%M:%S)"
