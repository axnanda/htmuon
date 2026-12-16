#!/bin/bash
# sparse tests 10/23 (proxy v2.1 instances s1 s2): DAG-chain starts and multi-seed sol_merge at 8.8 s, 4 cores
cd "$(dirname "$0")"; H=$(cd ../.. && pwd); W=run; mkdir -p $W/out
python3 - <<'PY'
import sys; sys.path.insert(0,'../basin'); from inst import *; from seed import repair
import subprocess
for t in (10,23):
    for k in (1,2):
        b=f'p{t}_s{k}'; I=Inst(f'../../proxy21/inst/{b}.txt')
        for Wd in (20,40):
            subprocess.run(['./dagc.bin',f'../../proxy21/inst/{b}.txt',str(Wd),'43000',f'run/{b}_dag{Wd}.raw'],capture_output=True)
            r=repair(I,read_order(f'run/{b}_dag{Wd}.raw')); write_order(f'run/{b}_dag{Wd}.ord',r)
PY
J=$W/jobs.txt; : > $J
for t in 10 23; do for k in 1 2; do b=p${t}_s$k
  for s in 3 4 5 6 7 8; do echo "$b none 0 $s" >> $J; done
  for c in dag20 dag40; do for e in 0 0.3 0.5; do for s in 1 2; do echo "$b $c $e $s" >> $J; done; done; done
  for e in 0.5; do for s in 1 2; do echo "$b best $e $s" >> $J; done; done
done; done
echo "$(wc -l < $J) jobs"
cat $J | taskset -c 0,1,2,3 xargs -P 4 -L 1 bash -c 'b=$0; c=$1; e=$2; s=$3; o='$W'/out/${b}_${c}_e${e}_s$s
  if [ $c = none ]; then TL=8.8 SEED=$s ./msx.bin < '$H'/proxy21/inst/$b.txt > $o.ord 2>/dev/null
  elif [ $c = best ]; then INIT=../hr21/runs/T1200_seed1/$b.ord ELOFF=$e TL=8.8 SEED=$s ./msx.bin < '$H'/proxy21/inst/$b.txt > $o.ord 2>$o.err
  else INIT='$W'/${b}_$c.ord ELOFF=$e TL=8.8 SEED=$s ./msx.bin < '$H'/proxy21/inst/$b.txt > $o.ord 2>$o.err; fi
  '$H'/scorer '$H'/proxy21/inst/$b.txt $o.ord | tail -1 | sed "s/points: //" > $o.pts'
echo "done: $(ls $W/out/*.pts | wc -l) results, zero $(cat $W/out/*.pts | grep -c "^0\.0")"
