#!/bin/bash
# ab_env.sh TAG "ENV" "SEEDS" [BIN] [SET] : run BIN (default ../../sol_g4) with ENV on SET (loose | all | file list) for each
# run seed, compare paired with sol_g4 baseline runs of the same seed (cached in $S/base_<set>_<seed>), print the pooled
# mean of 100*ln(new/base), its standard error and per-test means.
H=/home/user/htmuon/cf2291A; S=${S:-/tmp/claude-0/s/887862325672/scratchpad/scan}; mkdir -p "$S"
TAG=$1; ENVS=$2; SEEDS=$3; BIN=$(readlink -f ${4:-$H/sol_g4}); SET=${5:-loose}
case $SET in
 loose) FILES=$(for t in 01 02 06 10 11 14 15 19 23; do echo $H/proxy/inst/p${t}_s1.txt $H/proxy/inst/p${t}_s2.txt; done);;
 all) FILES=$(ls $H/proxy/inst/*.txt);;
 *) FILES=$SET; SET=custom;;
esac
NF=$(echo $FILES | wc -w)
for sd in $SEEDS; do
  BD=$S/base_${SET}_$sd
  if [ ! -d $BD ] || [ $(ls $BD/*.pts 2>/dev/null | wc -l) -lt $NF ]; then
    (cd $H && SEED=$sd P=4 ./benchp.sh $H/sol_g4 $BD $FILES > /dev/null < /dev/null)
  fi
  (cd $H && env $ENVS SEED=$sd P=4 ./benchp.sh $BIN $S/${TAG}_${SET}_$sd $FILES > /dev/null < /dev/null)
done
python3 - "$S" "$TAG" "$SET" "$SEEDS" $FILES <<'PY'
import sys,math,os,statistics as st
S,tag,SET,seeds=sys.argv[1],sys.argv[2],sys.argv[3],sys.argv[4].split(); files=[os.path.basename(f)[:-4] for f in sys.argv[5:]]
d=[];per={};bad=0
for sd in seeds:
    for b in files:
        a=float(open(f'{S}/base_{SET}_{sd}/{b}.pts').read()); x=float(open(f'{S}/{tag}_{SET}_{sd}/{b}.pts').read())
        if x<=0: bad+=1; continue
        v=100*math.log(x/a); d.append(v); per.setdefault(b[1:3],[]).append(v)
m=st.mean(d); se=st.stdev(d)/len(d)**.5 if len(d)>1 else 0
print(f'{tag:22s} {SET} seeds={",".join(seeds)} n={len(d)} mean {m:+.3f}% se {se:.3f} t={m/se if se>0 else 0:+.1f} wins {sum(x>0 for x in d)}/{len(d)} invalid {bad} | '+' '.join(f'{k}:{st.mean(v):+.2f}' for k,v in sorted(per.items())),flush=True)
PY
