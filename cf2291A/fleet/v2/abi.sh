#!/bin/bash
# abi.sh TAG BIN_A BIN_B "SEEDS" files... : interleaved paired A/B (A and B of the same (file, seed) run at the same time,
# 2 pairs in parallel = 4 processes). Env per side: ENVA, ENVB. Results: $S/abi_TAG/results.txt (file seed ptsA ptsB).
# Prints pooled mean of 100*ln(B/A) with se, and the same per family (loose = tests 01 02 06 10 11 14 15 19 23 24 13,
# mid = everything else) and per test.
H=/home/user/htmuon/cf2291A; S=${S:-/tmp/claude-0/s/887862325672/scratchpad/v2}
TAG=$1; A=$(readlink -f $2); Bb=$(readlink -f $3); SEEDS=$4; shift 4
D=$S/abi_$TAG; mkdir -p $D; : > $D/jobs.txt
for sd in $SEEDS; do for f in "$@"; do echo "$sd $(readlink -f $f)" >> $D/jobs.txt; done; done
run_pair(){ sd=$1; f=$2; b=$(basename $f .txt)
  ( env $ENVA SEED=$sd $A < $f > $D/${b}_${sd}_A.out 2>/dev/null ) &
  ( env $ENVB SEED=$sd $Bb < $f > $D/${b}_${sd}_B.out 2>/dev/null ) &
  wait
  pa=$($H/scorer $f $D/${b}_${sd}_A.out | tail -1 | sed 's/points: //'); pb=$($H/scorer $f $D/${b}_${sd}_B.out | tail -1 | sed 's/points: //')
  echo "$b $sd $pa $pb"; }
export -f run_pair; export A Bb D H ENVA ENVB
xargs -P 2 -L 1 bash -c 'run_pair $0 $1' < $D/jobs.txt > $D/results.txt
python3 - $D/results.txt "$TAG" <<'PY'
import sys,math,statistics as st
d=[];fam={'loose':[],'mid':[]};per={};bad=0
L={'01','02','06','10','11','14','15','19','23','24','13'}
for line in open(sys.argv[1]):
    b,sd,pa,pb=line.split(); pa=float(pa); pb=float(pb)
    if pa<=0 or pb<=0: bad+=1; continue
    v=100*math.log(pb/pa); d.append(v); t=b[1:3]; per.setdefault(t,[]).append(v); fam['loose' if t in L else 'mid'].append(v)
def f(x):
    if len(x)<2: return 'n/a'
    m=st.mean(x); se=st.stdev(x)/len(x)**.5; return f'{m:+.3f}% se {se:.3f} (t {m/se:+.1f}, n {len(x)})'
print(f'{sys.argv[2]}: all {f(d)} | loose {f(fam["loose"])} | mid {f(fam["mid"])} | invalid {bad}')
print('   '+' '.join(f'{k}:{st.mean(v):+.2f}' for k,v in sorted(per.items())),flush=True)
PY
