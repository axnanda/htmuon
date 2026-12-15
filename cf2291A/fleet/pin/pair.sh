#!/bin/bash
# (copied from branch claude/fleet-loo, fleet/loo/pair.sh; default file list changed to the pinned proxies)
# pair.sh OUTDIR SEEDS "BIN_A|ENV_A" "BIN_B|ENV_B" [files]
# runs A and B on the same file at the same time (A on core 0/2, B on core 1/3), two files at a time (4 cores).
H=/home/user/htmuon/cf2291A
mkdir -p "$1"; OUT=$(readlink -f $1); SEEDS="$2"; A="$3"; B="$4"; shift 4
mkdir -p $OUT/A $OUT/B
FILES="$@"; [ -z "$FILES" ] && FILES=$(for t in 03q 16q 07q 20q; do for s in ${ISEEDS:-1 2 3 4}; do echo $H/fleet/pin/inst/p${t}_s$s.txt; done; done)
BA=${A%%|*}; EA=${A#*|}; BB=${B%%|*}; EB=${B#*|}
jobs=()
for sd in $SEEDS; do for f in $FILES; do jobs+=("$sd $f"); done; done
run1(){ # slot sd file
  local slot=$1 sd=$2 f=$3; b=$(basename $f .txt)_$sd
  ca=$((2*slot)); cb=$((2*slot+1))
  ( env SEED=$sd $EA taskset -c $ca $BA < $f > $OUT/A/$b.out 2>/dev/null; $H/scorer $f $OUT/A/$b.out | tail -1 | sed "s/points: //" > $OUT/A/$b.pts ) &
  ( env SEED=$sd $EB taskset -c $cb $BB < $f > $OUT/B/$b.out 2>/dev/null; $H/scorer $f $OUT/B/$b.out | tail -1 | sed "s/points: //" > $OUT/B/$b.pts ) &
  wait
}
i=0; n=${#jobs[@]}
while [ $i -lt $n ]; do
  run1 0 ${jobs[$i]} & 
  if [ $((i+1)) -lt $n ]; then run1 1 ${jobs[$((i+1))]} & fi
  wait; i=$((i+2))
done
python3 - $OUT << 'PY'
import sys,os,math,collections
o=sys.argv[1];d=[];per=collections.defaultdict(list);bad=0
for f in sorted(os.listdir(o+'/A')):
    if not f.endswith('.pts'):continue
    a=float(open(o+'/A/'+f).read() or 0);b=float(open(o+'/B/'+f).read() or 0)
    if a<=0 or b<=0: bad+=1;continue
    v=100*math.log(b/a);d.append(v);per[f[1:3]].append(v)
m=sum(d)/len(d);sd=(sum((x-m)**2 for x in d)/(len(d)-1))**.5
print(f"{o}: n={len(d)} B vs A mean% {m:+.3f} se {sd/len(d)**.5:.3f} wins {sum(x>0 for x in d)}/{len(d)} bad={bad}")
print('  '+' '.join(f"{k}:{sum(v)/len(v):+.2f}" for k,v in sorted(per.items())))
PY
