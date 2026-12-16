#!/usr/bin/env python3
# Variance decomposition for the variant pool (V2.tsv: tags V<k>_sd<r>, instances vNN_sM) and pool-vs-seed comparison.
# Per family: y = log(score); two-way layout instance x variant with R seeds per cell.
#   sigma_e^2 (seed noise) = pooled within-cell variance; variant main effects b_v; interaction MS -> sigma_ab^2.
# Pool comparison per instance: E[max over 8 variants, 1 seed each] (averaged over seed index r) vs
# E[max of 8 seeds of V0] (nonparametric from seedA's 10 seeds of the identical baseline at the same MAXIT).
import sys, re, math, collections
from math import comb
V2=sys.argv[1]; SA=sys.argv[2]
JUDGE=[47.869,43.641,34.712,32.928,29.897,38.387,32.104,39.836,29.340,37.503,46.852,27.534,25.420,46.807,44.335,
       36.070,33.202,29.918,40.147,29.281,41.174,29.688,35.923,47.637,27.773]
y=collections.defaultdict(lambda: collections.defaultdict(dict))  # y[inst][v][r]
for l in open(V2):
    f=l.split('\t'); m=re.fullmatch(r'V(\d+)_sd(\d+)',f[0])
    if m and float(f[2])>0: y[f[1].replace('.txt','')][int(m.group(1))][int(m.group(2))]=100*math.log(float(f[2]))
sa=collections.defaultdict(dict)
for l in open(SA):
    f=l.split('\t'); m=re.fullmatch(r'sd(\d+)',f[0])
    if m: sa[f[1].replace('.txt','')][int(m.group(1))]=100*math.log(float(f[2]))
fam=collections.defaultdict(list)
for inst in y: fam[int(inst[1:3])].append(inst)
def emax(xs,k):
    xs=sorted(xs); n=len(xs); return sum(xs[i-1]*comb(i-1,k-1) for i in range(k,n+1))/comb(n,k)
allV=sorted({v for i in y for v in y[i]})
print('per family (log-score %): seed sd, interaction sd (instance x variant, seed noise removed), variant main effects vs V0')
glob_e=[];glob_ab=[];rows=[]
mainacc=collections.defaultdict(list); poolg=[]; seedg=[]; pts_pool=0; pts_seed=0
for t in sorted(fam):
    insts=sorted(fam[t]); I=len(insts); V=allV; R=min(len(y[i][v]) for i in insts for v in V)
    cell={(i,v):sum(y[i][v].values())/len(y[i][v]) for i in insts for v in V}
    sse=sum((x-cell[(i,v)])**2 for i in insts for v in V for x in y[i][v].values()); dfe=sum(len(y[i][v])-1 for i in insts for v in V)
    se2=sse/dfe
    gi={i:sum(cell[(i,v)] for v in V)/len(V) for i in insts}; gv={v:sum(cell[(i,v)] for i in insts)/I for v in V}; g=sum(gi.values())/I
    ssab=R*sum((cell[(i,v)]-gi[i]-gv[v]+g)**2 for i in insts for v in V); dfab=(I-1)*(len(V)-1)
    msab=ssab/dfab; sab2=max(0.0,(msab-se2)/R)
    glob_e.append(se2); glob_ab.append(sab2)
    main={v:gv[v]-gv[0] for v in V}
    for v in V: mainacc[v].append(main[v])
    # pool vs seeds, per instance
    pg=[];sg=[]
    for i in insts:
        rs=sorted(set.intersection(*[set(y[i][v]) for v in V]))
        pool=sum(max(y[i][v][r] for v in V) for r in rs)/len(rs)
        base=sum(sa[i].values())/len(sa[i])
        pg.append(pool-base); sg.append(emax(list(sa[i].values()),8)-base)
    poolg.append(sum(pg)/len(pg)); seedg.append(sum(sg)/len(sg))
    pts_pool+=JUDGE[t-1]*poolg[-1]/100; pts_seed+=JUDGE[t-1]*seedg[-1]/100
    print(f"t{t:02d} seed sd {math.sqrt(se2):.3f}  interaction sd {math.sqrt(sab2):.3f} (MSab/MSe {msab/se2:.2f}, df {dfab})  "
          +' '.join(f"V{v}:{main[v]:+.3f}" for v in V if v)+f"   pool8 {poolg[-1]:+.3f}  seeds8 {seedg[-1]:+.3f}")
print(f"\npooled: seed sd {math.sqrt(sum(glob_e)/len(glob_e)):.3f}%, interaction sd {math.sqrt(sum(glob_ab)/len(glob_ab)):.3f}%")
print('variant main effects (mean over families, % log score; +-se):')
for v in allV:
    if v==0: continue
    xs=mainacc[v]; m=sum(xs)/len(xs); se=math.sqrt(sum((x-m)**2 for x in xs)/(len(xs)-1)/len(xs))
    print(f"  V{v}: {m:+.3f} +- {se:.3f}  (min {min(xs):+.3f}, max {max(xs):+.3f})")
print(f"E[max] gain over the baseline mean, mean over families: pool of 8 variants x 1 seed {sum(poolg)/len(poolg):+.3f}%  vs 8 seeds of V0 {sum(seedg)/len(seedg):+.3f}%")
print(f"in judge points over these {len(fam)} families: pool8 {pts_pool:.3f}  seeds8 {pts_seed:.3f}")
