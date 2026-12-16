#!/bin/bash
# (b) recombination of SHORT runs on stand-ins 03 and 06: pool of 6 x 4.6 s (seeds 41-46) and 6 x 9 s (seeds 61-66);
# union of their edges as an edge bonus (weight = share of the pool, EBK x base) + best pool order as start, then one more
# short run (4.6 / 9 / 18 s) -- total time vs single runs of the same total length (curve*.csv) and vs the 300 s pool.
cd "$(dirname "$0")"; until [ -f curve.done ]; do sleep 15; done
L="inst/v21_03_s1.txt inst/v21_06_s1.txt"; SCR=/tmp/claude-0/s/780846748192/scratchpad/optrb; export SCR
python3 ../rev/multi.py rpool46.csv bin/sol_merge3 TL=4.6 41-46 1 $L; python3 pool2eb2.py rpool46.csv 46 > rpool46.log
python3 ../rev/multi.py rpool9.csv bin/sol_merge3 TL=9 61-66 1 $L; python3 pool2eb2.py rpool9.csv 9 > rpool9.log
for tag in 46 9; do for k in 0.3 1.0; do for t in 4.6 9 18; do
  python3 ../gap/multi2.py rec_p${tag}_k${k}_t$t.csv bin/sol_merge3_rec "TL=$t,EBK=$k,EB=$PWD/runs/eb${tag}_{inst}.txt,INIT=$PWD/runs/init${tag}_{inst}.txt" 71-73 1 $L; done; done; done
for tag in 46 9; do python3 ../gap/multi2.py chn_p${tag}_t9.csv bin/sol_merge3_rec "TL=9,T0M=0.3,INIT=$PWD/runs/init${tag}_{inst}.txt" 71-73 1 $L; done
echo done > recomb.done
