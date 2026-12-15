#!/bin/bash
# ilst.sh TAG "ENV" : run ILS from fixed starts for TL=1.5, print mean % gain over start
S=/tmp/claude-0/s/762452622791/scratchpad; H=/home/user/htmuon/cf2291A
mkdir -p $S/ilsr/$1
for t in 02 06 10 14 15 23; do echo $t; done | taskset -c 1,2,3 xargs -P 3 -I{} bash -c 'f='$H'/proxy/inst/p{}_s1.txt; env START='$S'/st/p{}_s1.out TL=1.5 '"$2"' '$H'/sol_loo < $f > '$S'/ilsr/'$1'/p{}.out 2>/dev/null; a=$('$H'/scorer $f '$S'/st/p{}_s1.out|tail -1|cut -d" " -f2); b=$('$H'/scorer $f '$S'/ilsr/'$1'/p{}.out|tail -1|cut -d" " -f2); python3 -c "import math;print(\"{}\",round(100*math.log($b/$a),3))"' | sort > $S/ilsr/$1/res.txt
python3 -c "
import sys;v=[float(l.split()[1]) for l in open('$S/ilsr/$1/res.txt')];print('$1','$2','mean %+.3f'%(sum(v)/len(v)),' '.join('%+.2f'%x for x in v))"
