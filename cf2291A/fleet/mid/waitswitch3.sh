#!/bin/bash
cd /home/user/htmuon/cf2291A/fleet/mid
until [ $(ls runs/fg4_k13 2>/dev/null | grep -c pts) -ge 32 ]; do sleep 1; done
pkill -f "queue.sh q14.txt"; sleep 0.5; pkill -f "screen.sh"; pkill -f "benchp.sh"; sleep 0.5; pkill -f "xargs -P"; pkill -f "fleet/mid/mid_v"; pkill -f "fleet/mid/sol_mid_c2"; pkill -f "fleet/mid/g4bin"; sleep 1
for d in runs/*_k*; do [ -d $d ] || continue; case $d in runs/g4*) continue;; esac; need=32; case $d in runs/p[ab]*) need=8;; esac; [ $(ls $d | grep -c pts) -lt $need ] && rm -rf $d; done
./queue.sh q15.txt > runs/q15.log 2>&1
