#!/bin/bash
# wait for the baseline batch, then run jobs_x1 on core 0; a second worker on cores 1-3 starts when the long batch is done
cd /home/user/htmuon/cf2291A/fleet/gap60
while pgrep -f "xargs -P 1 -L 1 ./run1.sh" > /dev/null; do sleep 5; done
taskset -c 0 xargs -P 1 -L 1 ./runx.sh < jobs_x1.txt &
while pgrep -f "xargs -P 3 -L 1 ./run1.sh" > /dev/null; do sleep 5; done
taskset -c 1,2,3 xargs -P 3 -L 1 ./runx.sh < jobs_x1.txt &
wait
