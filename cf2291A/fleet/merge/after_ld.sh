#!/bin/bash
# after_ld.sh: after the v3 piece benchmark and the 06 replication: identity checks of the ld port (MAXIT 300000), then q4 of
# ld on vs off (LD=0 == sol_final) on the ld=1 files of proxy v3 (seeds 241, 242) and proxy v2.1 (seeds 221, 222).
cd "$(dirname "$0")"
until grep -q REP06DONE runs/after_v3.log 2>/dev/null; do sleep 5; done
./verify_ld.sh 300000 > runs/verify_ld.out 2>&1
C=$(readlink -f ../..)
: > runs/jobs_ld3.txt; : > runs/jobs_ld21.txt
for s in 241 242; do grep 'ld=1' runs/vld.log | awk '{print $NF}' | grep "/proxy3/inst/" | sed "s|$| $s|" >> runs/jobs_ld3.txt; done
for s in 221 222; do grep 'ld=1' runs/vld.log | awk '{print $NF}' | grep "/proxy21/inst/" | sed "s|$| $s|" >> runs/jobs_ld21.txt; done
./q4.sh runs/LD3 runs/jobs_ld3.txt runs/arms_ld.txt
./q4.sh runs/LD21 runs/jobs_ld21.txt runs/arms_ld.txt
echo LDDONE
