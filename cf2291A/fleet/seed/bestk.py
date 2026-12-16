#!/usr/bin/env python3
# Best-of-k analysis of fixed-MAXIT seed runs.  Input: run.py TSVs with tags sd<seed>, instance names vNN_sM.txt.
# Per instance: mean, sd over seeds; per test: pooled within-instance sd (% of mean) and expected best-of-k gain
#   nonparametric (order statistics without replacement) for k <= #seeds, normal approximation sd*e_k for all k;
# converted to judge points with the judge per-test score (sol_sprobe 22:45 run, merge v1 at TL 4.40).
import sys, re, math, collections
from math import comb
JUDGE=[47.869,43.641,34.712,32.928,29.897,38.387,32.104,39.836,29.340,37.503,46.852,27.534,25.420,46.807,44.335,
       36.070,33.202,29.918,40.147,29.281,41.174,29.688,35.923,47.637,27.773]
KS=[5,10,20,40,80]
def ek(k):  # E[max of k iid N(0,1)] by numerical integration
    import math
    lo,hi,N=-8.0,8.0,16000; h=(hi-lo)/N; s=0.0
    for i in range(N+1):
        x=lo+i*h; phi=math.exp(-x*x/2)/math.sqrt(2*math.pi); Phi=0.5*(1+math.erf(x/math.sqrt(2)))
        w=(0.5 if i in (0,N) else 1.0); s+=w*x*k*phi*Phi**(k-1)
    return s*h
EK={k:ek(k) for k in KS}
d=collections.defaultdict(dict)
for fn in sys.argv[1:]:
    for l in open(fn):
        f=l.rstrip('\n').split('\t')
        if len(f)<3 or not re.fullmatch(r'sd\d+',f[0]): continue
        d[f[1].replace('.txt','')][int(f[0][2:])]=float(f[2])
def emax_np(xs,k):
    xs=sorted(xs); n=len(xs)
    if k>n: return None
    return sum(xs[i-1]*comb(i-1,k-1) for i in range(k,n+1))/comb(n,k)
tests=collections.defaultdict(list)
for inst,r in d.items(): tests[int(inst[1:3])].append((inst,r))
tot={k:0.0 for k in KS}; totnp={k:0.0 for k in KS}
print('test  n  seeds  mean     sd%   [inst sd%]         best-of-k gain, % (normal approx)                 judge pts gained (normal)          nonparam % (k<=seeds)')
for t in sorted(tests):
    insts=tests[t]; rel=[]; ns=[]; means=[]
    npg={k:[] for k in KS}
    for inst,r in insts:
        xs=list(r.values()); m=sum(xs)/len(xs); sd=math.sqrt(sum((x-m)**2 for x in xs)/(len(xs)-1)) if len(xs)>1 else 0
        rel.append(100*sd/m); ns.append(len(xs)); means.append(m)
        for k in KS:
            e=emax_np(xs,k)
            if e is not None: npg[k].append(100*(e-m)/m)
    sdp=math.sqrt(sum(x*x for x in rel)/len(rel))   # pooled relative sd (%)
    g={k:sdp*EK[k] for k in KS}; J=JUDGE[t-1]
    for k in KS: tot[k]+=J*g[k]/100
    for k in KS:
        if npg[k]: totnp[k]+=J*(sum(npg[k])/len(npg[k]))/100
    print(f"{t:4d} {len(insts):2d} {min(ns):3d}-{max(ns):<3d} {sum(means)/len(means):7.3f} {sdp:6.3f}  [{' '.join(f'{x:.3f}' for x in rel)}]  "
          +' '.join(f"k{k}:{g[k]:.2f}" for k in KS)+'   '+' '.join(f"{J*g[k]/100:.3f}" for k in KS)
          +'   '+' '.join(f"k{k}:{sum(npg[k])/len(npg[k]):.2f}" for k in KS if npg[k]))
print('TOTAL judge points (normal approx):',' '.join(f"k{k}: {tot[k]:.2f}" for k in KS))
print('TOTAL judge points (nonparametric, k<=seeds):',' '.join(f"k{k}: {totnp[k]:.2f}" for k in KS if totnp[k]>0))
print('e_k:',' '.join(f"{k}:{EK[k]:.3f}" for k in KS))
