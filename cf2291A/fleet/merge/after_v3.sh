#!/bin/bash
# after_v3.sh: runs after bench_v3pieces.sh finishes: replication of loo/gap60 on v3 family 06 (symmetric S), 32 jobs.
cd "$(dirname "$0")"
until grep -q V3PDONE runs/bench_v3pieces.log; do sleep 5; done
./q4.sh runs/V3P_06rep runs/jobs_v3_06.txt runs/arms_v3_06.txt
echo REP06DONE
