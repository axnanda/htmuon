#!/bin/bash
cd /home/user/htmuon/cf2291A/fleet/mid
# wait for the currently running screen.sh (one TAG+seed) to finish, then stop q13 and start q14
cur=$(ps -ef | grep "screen.sh" | grep -v grep | head -1 | awk '{print $(NF-1)"_k"$(NF-2)}')
pid=$(pgrep -f "screen.sh" | head -1)
while kill -0 $pid 2>/dev/null; do sleep 1; done
pkill -f "queue.sh q13.txt"; sleep 0.5; pkill -f "screen.sh"; pkill -f "benchp.sh"; sleep 0.5; pkill -f "xargs -P"; pkill -f "fleet/mid/mid_v"; sleep 1
for d in runs/*_k*; do [ -d $d ] || continue; case $d in runs/g4*) continue;; esac; need=32; case $d in runs/p*) need=8;; esac; [ $(ls $d | grep -c pts) -lt $need ] && rm -rf $d; done
./queue.sh q14.txt > runs/q14.log 2>&1
