#!/usr/bin/env python3
# cons.py: does a consensus of K short runs approximate the long-run structure better than a single short run?
import sys, os, glob, math, numpy as np, itertools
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
R=[]
for t in tests:
    for s in (1,2):
        name=f'p{t}_s{s}'; I=IN.load(f'{H}/proxy2/inst/{name}.txt'); n=I.n
        PS=sols('r/s46',name); PL=sols('r/l60',name)
        if len(PS)<6 or len(PL)<2: continue
        posS=np.array([IN.posof(p) for p in PS.values()]); posL=np.array([IN.posof(p) for p in PL.values()])
        med=np.median(posS,axis=0)
        d1=np.mean([np.abs(posS[i]-posL[j]).mean() for i in range(len(posS)) for j in range(len(posL))])
        dm=np.mean([np.abs(med-posL[j]).mean() for j in range(len(posL))])
        dLL=np.abs(posL[0]-posL[1]).mean()
        # edge consensus: edges in >=k of 6 short runs; precision (fraction in long runs) and coverage
        cnt={}
        for p in PS.values():
            for e in IN.edges(p): cnt[e]=cnt.get(e,0)+1
        EL=[IN.edges(p) for p in PL.values()]
        row=[name,d1,dm,dLL]
        for k in (1,2,3,4,5,6):
            Ek={e for e,c in cnt.items() if c>=k}
            prec=np.mean([len(Ek&e)/max(1,len(Ek)) for e in EL]); size=len(Ek)/(n-1)
            row+= [size,prec]
        R.append(row)
print("name      disp(S,L) disp(median6S,L) disp(L,L) | edges in >=k of 6 short runs: size/(n-1), fraction present in a 60 s run")
for r in R:
    print(f"{r[0]:8s} {r[1]:6.1f} {r[2]:6.1f} {r[3]:6.1f} | "+' '.join(f"k{k}:{r[4+2*(k-1)]:.2f}/{r[5+2*(k-1)]:.2f}" for k in range(1,7)))
a=np.array([r[1:] for r in R]); print('MEAN     '+f"{a[:,0].mean():6.1f} {a[:,1].mean():6.1f} {a[:,2].mean():6.1f} | "+' '.join(f"k{k}:{a[:,3+2*(k-1)].mean():.2f}/{a[:,4+2*(k-1)].mean():.2f}" for k in range(1,7)))
