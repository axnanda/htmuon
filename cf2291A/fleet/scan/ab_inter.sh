#!/bin/bash
# ab_inter.sh BIN_A BIN_B "SEEDS" files... : interleaved paired A/B. For every (file, seed) A and B run at the same time
# (2 pairs in parallel = 4 processes on 4 cores), so machine-speed drift hits both sides equally.
# Prints the pooled mean of 100*ln(B/A), its se and per-test means. Env for both sides: ENVA, ENVB (e.g. ENVB="SCANDEF=0").
H=/home/user/htmuon/cf2291A; S=${S:-/tmp/claude-0/s/887862325672/scratchpad/inter}; mkdir -p $S
A=$(readlink -f $1); Bb=$(readlink -f $2); SEEDS=$3; shift 3
JOBS=$S/jobs.txt; : > $JOBS
for sd in $SEEDS; do for f in "$@"; do echo "$sd $(readlink -f $f)" >> $JOBS; done; done
run_pair(){ sd=$1; f=$2; b=$(basename $f .txt)
  ( env $ENVA SEED=$sd $A < $f > $S/${b}_${sd}_A.out 2>/dev/null ) &
  ( env $ENVB SEED=$sd $Bb < $f > $S/${b}_${sd}_B.out 2>/dev/null ) &
  wait
  pa=$($H/scorer $f $S/${b}_${sd}_A.out | tail -1 | sed 's/points: //'); pb=$($H/scorer $f $S/${b}_${sd}_B.out | tail -1 | sed 's/points: //')
  echo "$b $sd $pa $pb"; }
export -f run_pair; export A Bb S H ENVA ENVB
cat $JOBS | xargs -P 2 -L 1 bash -c 'run_pair $0 $1' > $S/results.txt
python3 - $S/results.txt <<'PY'
import sys,math,statistics as st
d=[];per={};bad=0
for line in open(sys.argv[1]):
    b,sd,pa,pb=line.split(); pa=float(pa); pb=float(pb)
    if pa<=0 or pb<=0: bad+=1; continue
    v=100*math.log(pb/pa); d.append(v); per.setdefault(b[1:3],[]).append(v)
m=st.mean(d); se=st.stdev(d)/len(d)**.5
print(f'B vs A: n={len(d)} mean {m:+.3f}% se {se:.3f} t={m/se:+.1f} wins {sum(x>0 for x in d)}/{len(d)} invalid {bad} | '+' '.join(f'{k}:{st.mean(v):+.2f}' for k,v in sorted(per.items())))
PY
