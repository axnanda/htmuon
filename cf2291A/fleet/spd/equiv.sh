#!/bin/bash
# fixed-MAXIT statistical equivalence: equiv.sh BIN_A BIN_B MAXIT "SEEDS" CORES OUTDIR
A=$(readlink -f $1); B=$(readlink -f $2); M=$3; SEEDS=$4; CORES=$5; OUT=$6; mkdir -p $OUT
jobs=""; for f in proxy/inst/*.txt; do for s in $SEEDS; do jobs="$jobs $f:$s"; done; done
printf "%s\n" $jobs | taskset -c $CORES xargs -P 2 -I{} bash -c 'f=$(echo {} | cut -d: -f1); s=$(echo {} | cut -d: -f2); b=$(basename $f .txt); for t in A B; do bin='$A'; [ $t = B ] && bin='$B'; MAXIT='$M' SEED=$s $bin < $f > '$OUT'/$b.$s.$t.out 2>/dev/null; ./scorer $f '$OUT'/$b.$s.$t.out | tail -1 | sed "s/points: //" > '$OUT'/$b.$s.$t.pts; done'
python3 - "$OUT" << 'PY'
import sys,os,math,glob,collections
d=sys.argv[1];v=[];same=0;cls=collections.defaultdict(list)
for fa in sorted(glob.glob(d+'/*.A.pts')):
    fb=fa[:-6]+'.B.pts';a=float(open(fa).read());b=float(open(fb).read())
    if a<=0 or b<=0: print('ZERO',fa,a,b);continue
    oa=open(fa[:-4]+'.out').read();ob=open(fb[:-4]+'.out').read();same+=oa==ob
    x=100*math.log(b/a);v.append(x);cls[os.path.basename(fa)[1:3]].append(x)
m=sum(v)/len(v);sd=(sum((x-m)**2 for x in v)/(len(v)-1))**.5
dv=[x for x in v if x!=0]
print(f"pairs {len(v)} identical {same}  mean% {m:+.4f} se {sd/len(v)**.5:.4f}  divergent {len(dv)}: mean% {sum(dv)/max(1,len(dv)):+.4f}")
PY
