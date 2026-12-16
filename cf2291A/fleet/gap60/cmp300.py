#!/usr/bin/env python3
# cmp300.py: 300 s vs 60 s vs 4.6 s on s1 instances: F terms, overlaps, displacement
import sys, os, glob, itertools, math, numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import inst as IN
H='/home/user/htmuon/cf2291A'
def ok(f): return os.path.exists(f[:-4]+'.pts') and os.path.getsize(f[:-4]+'.pts')>0
rows=[]
print(f"{'inst':8s} {'dF60%':>6s} {'dF300%':>7s} {'300-60':>7s} | {'lnQG':>6s} {'-C/B':>6s} {'-RE':>6s} (300 vs 4.6) | {'ovSS':>5s} {'ovLL':>5s} {'ovTL':>5s} {'ovTS':>5s} | {'dpSS':>5s} {'dpLL':>5s} {'dpTL':>5s} {'dpTS':>5s}")
for f in sorted(glob.glob('r/l300/*_1.out')):
    if not ok(f): continue
    name=os.path.basename(f)[:-6]; I=IN.load(f'{H}/proxy2/inst/{name}.txt')
    T=IN.readperm(f); S=[IN.readperm(g) for g in sorted(glob.glob(f'r/s46/{name}_*.out')) if ok(g)]; L=[IN.readperm(g) for g in sorted(glob.glob(f'r/l60/{name}_*.out')) if ok(g)]
    eT=IN.evalp(I,T); eS=[IN.evalp(I,p) for p in S]; eL=[IN.evalp(I,p) for p in L]
    m=lambda e,k: np.mean([x[k] for x in e])
    d60=100*(m(eL,'F')-m(eS,'F')); d300=100*(eT['F']-m(eS,'F'))
    dq=100*(eT['lnQG']-m(eS,'lnQG')); dc=-100*(eT['cb']-m(eS,'cb')); dr=-100*(eT['re']-m(eS,'re'))
    ov=lambda a,b: IN.overlap(a,b); dp=lambda a,b: np.abs(IN.posof(a)-IN.posof(b)).mean()
    oSS=np.mean([ov(a,b) for a,b in itertools.combinations(S,2)]); oLL=ov(L[0],L[1]); oTL=np.mean([ov(T,b) for b in L]); oTS=np.mean([ov(T,b) for b in S])
    pSS=np.mean([dp(a,b) for a,b in itertools.combinations(S,2)]); pLL=dp(L[0],L[1]); pTL=np.mean([dp(T,b) for b in L]); pTS=np.mean([dp(T,b) for b in S])
    rows.append((d60,d300,d300-d60,dq,dc,dr,oSS,oLL,oTL,oTS,pSS,pLL,pTL,pTS))
    print(f"{name:8s} {d60:+6.3f} {d300:+7.3f} {d300-d60:+7.3f} | {dq:+6.3f} {dc:+6.3f} {dr:+6.3f}              | {oSS:5.3f} {oLL:5.3f} {oTL:5.3f} {oTS:5.3f} | {pSS:5.1f} {pLL:5.1f} {pTL:5.1f} {pTS:5.1f}")
if rows:
    a=np.array(rows); print('MEAN     '+' '.join(f"{x:+.3f}" for x in a.mean(0)))
