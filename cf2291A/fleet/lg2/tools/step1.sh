#!/bin/bash
# step1.sh INSTNAME : all step-1 comparisons for one instance (needs long/INST_501.out, long/INST_502.out, short/INST_100{1..4}.out)
cd /home/user/htmuon/cf2291A/fleet/lg2
i=$1
echo "=== $i"
for f in long/${i}_50{1,2}.score short/${i}_100{1,2,3,4}.score; do echo -n "$(basename $f .score) "; grep points $f; done
echo "--- long501 vs short1001 (A=short B=long)"
./rl inst/$i.txt short/${i}_1001.out long/${i}_501.out 1
echo "--- long502 vs long501 (A=long501 B=long502)"
./rl inst/$i.txt long/${i}_501.out long/${i}_502.out 1 | tail -2
echo "--- short1002 vs short1001"
./rl inst/$i.txt short/${i}_1001.out short/${i}_1002.out 1 | tail -2
echo "--- long502 vs short1001"
./rl inst/$i.txt short/${i}_1001.out long/${i}_502.out 1 | sed -n 3p
./rl inst/$i.txt short/${i}_1001.out long/${i}_502.out 1 | tail -2
echo "--- displaced agents short1001 -> long501 (+long502)"
python3 tools/disp.py inst/$i.txt short/${i}_1001.out long/${i}_501.out long/${i}_502.out
echo "--- relinking short1001 -> long501: LIS single-insertion path"
./lis inst/$i.txt short/${i}_1001.out long/${i}_501.out
echo "--- relinking short1001 -> long501: block-join path"
./rl inst/$i.txt short/${i}_1001.out long/${i}_501.out 0 | tail -5
echo "--- reverse block-join long501 -> short1001"
./rl inst/$i.txt long/${i}_501.out short/${i}_1001.out 0 | tail -5
