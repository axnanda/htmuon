#!/bin/bash
cd /home/user/htmuon/cf2291A/fleet/gap60
while pgrep -f "xargs -P 1 -L 1 ./runx.sh" > /dev/null; do sleep 5; done
taskset -c 0 xargs -P 1 -L 1 ./runx.sh < jobs_x3.txt &
while pgrep -f "xargs -P 3 -L 1 ./runx.sh" > /dev/null; do sleep 5; done
taskset -c 1,2,3 xargs -P 3 -L 1 ./runx.sh < jobs_x3.txt &
wait
