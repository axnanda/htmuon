#!/usr/bin/env python3
# cls.py: per-agent class attribution of the long-run edge gain (agent = source and target of edges: each edge value split half/half)
import sys, os, glob, math, numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import inst as IN
H='/home/user/htmuon/cf2291A'
def sols(d,name):
    out={}
    for f in sorted(glob.glob(f'{d}/{name}_*.out')):
        if not os.path.exists(f[:-4]+'.pts') or os.path.getsize(f[:-4]+'.pts')==0: continue
        out[int(f.rsplit('_',1)[1][:-4])]=IN.readperm(f)
    return out
tests='01 02 03 06 10 11 14 15 19 21 23 24'.split()
tot=dict(); cnt=dict()
def add(k,v,c):
    tot[k]=tot.get(k,0)+v; cnt[k]=cnt.get(k,0)+c
for t in tests:
    for s in (1,2):
        name=f'p{t}_s{s}'; I=IN.load(f'{H}/proxy2/inst/{name}.txt'); n=I.n
        PS=sols('r/s46',name); PL=sols('r/l60',name)
        if not PS or not PL: continue
        G0=np.mean([IN.evalp(I,p)['G'] for p in PL.values()]); QG=I.Qsum+G0
        Vm=I.S/QG-0.002*I.R
        def agentval(p):
            a=np.zeros(n); ev=Vm[p[:-1],p[1:]]
            np.add.at(a,p[:-1],ev/2); np.add.at(a,p[1:],ev/2); return a
        aS=np.mean([agentval(p) for p in PS.values()],axis=0); aL=np.mean([agentval(p) for p in PL.values()],axis=0)
        d=100*(aL-aS)
        full=(I.lo<=1)&(I.hi>=n); narrow=~full
        add('full',d[full].sum(),full.sum()); add('narrow',d[narrow].sum(),narrow.sum())
        # precedence degree
        deg=np.zeros(n,int)
        for u,v in I.prec: deg[u]+=1; deg[v]+=1
        add('prec0',d[deg==0].sum(),(deg==0).sum()); add('prec1+',d[deg>0].sum(),(deg>0).sum())
        # Smith key extremes: rank quintiles
        q=(I.srank*5)//n
        for k in range(5): add(f'smithQ{k}',d[q==k].sum(),(q==k).sum())
        # agent 'goodness': mean of its top-5 out values + top-5 in values -> quintiles
        top=np.sort(Vm,axis=1)[:,-5:].mean(1)+np.sort(Vm,axis=0)[-5:,:].mean(0)
        gq=np.argsort(np.argsort(top))*5//n
        for k in range(5): add(f'goodQ{k}',d[gq==k].sum(),(gq==k).sum())
        # displacement S vs L by class
print(f"{'class':10s} {'sum dF%':>9s} {'agents':>7s} {'per 100 agents':>15s}")
for k in tot: print(f"{k:10s} {tot[k]:+9.3f} {cnt[k]:7d} {100*tot[k]/cnt[k]:+15.4f}")
