#!/usr/bin/env python3
# snap.py: time course. For each instance: F(el) of the current state (snapshots every 5%) for short seeds and long seed 1,
# and edge overlap of each snapshot with its own run's final output.
import sys, os, glob, math, numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import inst as IN
H='/home/user/htmuon/cf2291A'
tests=sys.argv[1].split(',') if len(sys.argv)>1 and sys.argv[1]!='all' else '01 02 03 06 10 11 14 15 19 21 23 24'.split()
K=20
accS=np.zeros(K);accL=np.zeros(K);ovS=np.zeros(K);ovL=np.zeros(K);c=0;ovSL=np.zeros(K)
for t in tests:
    for s in (1,2):
        name=f'p{t}_s{s}'; I=IN.load(f'{H}/proxy2/inst/{name}.txt'); n=I.n
        def curve(d,sd):
            fin=f'{d}/{name}_{sd}.out'
            if not os.path.exists(f'{d}/{name}_{sd}.pts'): return None
            pf=IN.readperm(fin); Ff=IN.evalp(I,pf)['F']
            F=[];O=[];P=[]
            for k in range(K):
                fn=f'{d}/snap/{name}_{sd}_{k:03d}.txt'
                if not os.path.exists(fn): return None
                p=IN.readperm(fn,n); e=IN.evalp(I,p); F.append(e['F']); O.append(IN.overlap(p,pf)); P.append(p)
            return np.array(F),np.array(O),Ff,P
        L=curve('r/l60',1)
        Ss=[curve('r/s46',sd) for sd in (1,2,3,4)]; Ss=[x for x in Ss if x is not None]
        if L is None or not Ss: continue
        c+=1
        accL+=100*(L[0]-L[2]); accS+=np.mean([100*(x[0]-x[2]) for x in Ss],axis=0)
        ovL+=L[1]; ovS+=np.mean([x[1] for x in Ss],axis=0)
        # overlap of short snapshot k with LONG final
        pfL=IN.readperm(f'r/l60/{name}_1.out')
        ovSL+=np.mean([[IN.overlap(x[3][k],pfL) for k in range(K)] for x in Ss],axis=0)
        # F gap at same el, relative to short final mean
        fS=np.mean([x[2] for x in Ss])
        print(f"{name}: long-short F at el=.1..1 (vs short final): "+' '.join(f"{100*(L[0][k]-np.mean([x[0][k] for x in Ss])):+.2f}" for k in range(1,K,2))+f" | final {100*(L[2]-fS):+.2f}")
print(f"instances {c}")
print("el:          "+' '.join(f"{k/K:5.2f}" for k in range(K)))
print("F-Ffin short "+' '.join(f"{x/c:+5.2f}" for x in accS))
print("F-Ffin long  "+' '.join(f"{x/c:+5.2f}" for x in accL))
print("ov->fin short"+' '.join(f"{x/c:5.2f}" for x in ovS))
print("ov->fin long "+' '.join(f"{x/c:5.2f}" for x in ovL))
print("ov short->Lfin"+' '.join(f"{x/c:5.2f}" for x in ovSL))
