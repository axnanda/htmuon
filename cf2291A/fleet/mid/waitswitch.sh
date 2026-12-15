#!/bin/bash
# wait until a05a106 seed 2 complete, then stop q12 and start q13
cd /home/user/htmuon/cf2291A/fleet/mid
until [ $(ls runs/a05a106_k2 2>/dev/null | grep -c pts) -ge 32 ]; do sleep 2; done
pkill -f "queue.sh q12.txt"; sleep 0.5; pkill -f "screen.sh"; pkill -f "benchp.sh"; sleep 0.5; pkill -f "xargs -P"; pkill -f "fleet/mid/mid_v"; sleep 1
for d in runs/*_k*; do [ -d $d ] && [ $(ls $d | grep -c pts) -lt 32 ] && case $d in runs/g4*) ;; *) rm -rf $d;; esac; done
./queue.sh q13.txt > runs/q13.log 2>&1
