#!/usr/bin/env python3
"""bypos.py: dF long-short by position decile (pairing via edges, cost via per-agent excess), displacement distribution."""
import sys,os,numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from ana import *
from cmp import orders
from agents import excess_cost_per_agent
fams=sys.argv[1:] or ['p01','p11','p24','p16']
for fam in fams:
    acc=[]
    for s in [1,2,3,4]:
        if not os.path.exists(f'inst/{fam}_s{s}.txt'): continue
        I=load(f'inst/{fam}_s{s}.txt'); od=orders(fam,s); n=I['n']
        L=[o for t,o in od if t[0]=='L']; S=[o for t,o in od if t[0]=='S']
        if not L: continue
        QG=I['Qs']+np.mean([evaluate(I,o)['G'] for o in S])
        def prof(o):
            e=evaluate(I,o); ex=excess_cost_per_agent(I,o)[o]   # by position
            g=np.add.reduceat(100*e['s']/QG,np.arange(0,n-1,(n-1)//10+1))  # 10 bins over edges
            r=np.add.reduceat(-100*0.002*e['r'],np.arange(0,n-1,(n-1)//10+1))
            c=np.add.reduceat(-100*ex,np.arange(0,n,n//10+ (n%10>0)))
            return g,r,c
        PL=[prof(o) for o in L]; PS=[prof(o) for o in S]
        d=[np.mean([p[k] for p in PL],0)-np.mean([p[k] for p in PS],0) for k in range(3)]
        acc.append(d)
        smp=smith_rank(I)
        qL=np.percentile(np.concatenate([np.abs(pos_of(o)-smp) for o in L]),[25,50,75,90,99])
        qS=np.percentile(np.concatenate([np.abs(pos_of(o)-smp) for o in S]),[25,50,75,90,99])
        print(f'{fam}_s{s} |pos-smith| quantiles 25/50/75/90/99: long {"/".join(f"{x:.0f}" for x in qL)} short {"/".join(f"{x:.0f}" for x in qS)}')
    if not acc: continue
    d=np.mean(acc,0)
    print(f'{fam} ({len(acc)} inst) dF% long-short by position decile:')
    for nm,k in [('G',0),('E',1),('C',2)]:
        print(f'   {nm}: '+' '.join(f'{x:+.3f}' for x in d[k])+f'   sum {d[k].sum():+.3f}')
