#!/usr/bin/env python3
# cover.py: coverage of L (60 s) edges by candidate sets: union of 6 short runs vs static top-k successors within a Smith-rank band
import sys, os, numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import inst as IN
H='/home/user/htmuon/cf2291A'
tests='01 02 03 06 10 11 14 15 19 21 23 24'.split()
res={}
for t in tests:
    for s in (1,2):
        name=f'p{t}_s{s}'; I=IN.load(f'{H}/proxy2/inst/{name}.txt'); n=I.n
        L=[IN.readperm(f'r/l60/{name}_{sd}.out') for sd in (1,2)]
        G0=IN.evalp(I,L[0])['G']; Vm=I.S/(I.Qsum+G0)-0.002*I.R; np.fill_diagonal(Vm,-1)
        EL=[IN.edges(p) for p in L]
        U=set()
        for sd in range(1,7): U|=IN.edges(IN.readperm(f'r/s46/{name}_{sd}.out'))
        def cov(C): return np.mean([len(C&e)/(n-1) for e in EL]), len(C)/(n-1)
        res.setdefault('union6',[]).append(cov(U))
        sr=I.srank
        for k in (2,3,5):
            for band in (40,80,10**6):
                C=set()
                for u in range(n):
                    ok=np.abs(sr-sr[u])<=band; ok[u]=False
                    vals=np.where(ok,Vm[u],-9); top=np.argsort(-vals)[:k]
                    for v in top: C.add((u,int(v)))
                res.setdefault(f'top{k}_b{band if band<10**6 else "inf"}',[]).append(cov(C))
for k,v in res.items():
    a=np.array(v); print(f"{k:14s} coverage of 60 s edges {a[:,0].mean():.3f}  set size/(n-1) {a[:,1].mean():.2f}")
