#!/bin/bash
cd /home/user/htmuon/cf2291A/fleet/gap60
while pgrep -f "sched_x6.sh" > /dev/null; do sleep 5; done
BINX=gx8 taskset -c 0,1,2,3 xargs -P 4 -L 1 ./runx.sh < jobs_x7.txt
