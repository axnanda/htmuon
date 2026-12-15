#!/usr/bin/env python3
# cmp2.py: where the long-run F gain sits: edge-value quantiles, successor/predecessor ranks, position deciles, agent classes
import sys, os, glob, itertools, math, numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import inst as IN
H='/home/user/htmuon/cf2291A'
def sols(d,name):
    out={}
    for f in sorted(glob.glob(f'{d}/{name}_*.out')):
        if not os.path.exists(f[:-4]+'.pts') or os.path.getsize(f[:-4]+'.pts')==0: continue
        sd=int(f.rsplit('_',1)[1][:-4]); out[sd]=IN.readperm(f)
    return out
tests=sys.argv[1].split(',') if len(sys.argv)>1 and sys.argv[1]!='all' else '01 02 03 06 10 11 14 15 19 21 23 24'.split()
longd=sys.argv[2] if len(sys.argv)>2 else 'r/l60'
shortd=sys.argv[3] if len(sys.argv)>3 else 'r/s46'
NQ=10
acc=dict(q=np.zeros(NQ),pd=np.zeros(NQ),sr=np.zeros(NQ),ag_full=np.zeros(2),ag_O=np.zeros(5),ag_pin=np.zeros(5),ag_k=np.zeros(5))
rk_tab=[]; cnt=0
for t in tests:
    for s in (1,2):
        name=f'p{t}_s{s}'; I=IN.load(f'{H}/proxy2/inst/{name}.txt'); n=I.n
        PS=sols(shortd,name); PL=sols(longd,name)
        if not PS or not PL: continue
        cnt+=1
        G0=np.mean([IN.evalp(I,p)['G'] for p in PL.values()])
        QG=I.Qsum+G0
        Vm=I.S/QG-0.002*I.R; np.fill_diagonal(Vm,-1e9)
        # successor rank: rank of chosen w in row u (1=best); predecessor rank in column
        order_row=np.argsort(-Vm,axis=1); rrow=np.empty_like(order_row); 
        for u in range(n): rrow[u,order_row[u]]=np.arange(1,n+1)
        order_col=np.argsort(-Vm,axis=0); rcol=np.empty_like(order_col)
        for w in range(n): rcol[order_col[:,w],w]=np.arange(1,n+1)
        def edgevals(p): return Vm[p[:-1],p[1:]]
        def stats(P):
            q=np.mean([np.sort(edgevals(p)) for p in P.values()],axis=0)  # mean quantile function
            # per position decile edge value sum
            pd=np.mean([np.array([edgevals(p)[int(i*(n-1)/NQ):int((i+1)*(n-1)/NQ)].sum() for i in range(NQ)]) for p in P.values()],axis=0)
            # per Smith-rank decile of source agent: out-edge value sum
            sr=np.zeros(NQ)
            for p in P.values():
                ev=edgevals(p); src=p[:-1]; d=(I.srank[src]*NQ)//n
                sr+=np.bincount(d,weights=ev,minlength=NQ)
            sr/=len(P)
            rs=np.mean([[np.mean(rrow[p[:-1],p[1:]]==1),np.mean(rrow[p[:-1],p[1:]]<=3),np.mean(rrow[p[:-1],p[1:]]<=10),np.median(rrow[p[:-1],p[1:]]),
                         np.mean(rcol[p[:-1],p[1:]]==1),np.mean((rrow[p[:-1],p[1:]]==1)&(rcol[p[:-1],p[1:]]==1))] for p in P.values()],axis=0)
            return q,pd,sr,rs
        qS,pdS,srS,rsS=stats(PS); qL,pdL,srL,rsL=stats(PL)
        dq=qL-qS
        # quantile decile bins of the sorted edge values (low = worst edges)
        b=[dq[int(i*(n-1)/NQ):int((i+1)*(n-1)/NQ)].sum() for i in range(NQ)]
        acc['q']+=np.array(b)*100; acc['pd']+=(pdL-pdS)*100; acc['sr']+=(srL-srS)*100
        rk_tab.append((name,rsS,rsL))
print(f"instances {cnt}; all values = sum over instances of 100*dF (F% units), long - short")
print("edge-value quantile deciles (worst..best):", ' '.join(f"{x:+.3f}" for x in acc['q']), " total", f"{acc['q'].sum():+.3f}")
print("position deciles (start..end):          ", ' '.join(f"{x:+.3f}" for x in acc['pd']))
print("Smith-rank deciles of source agent:     ", ' '.join(f"{x:+.3f}" for x in acc['sr']))
print("succ rank stats: frac rank1, <=3, <=10, median rank, frac pred-rank1, frac mutual-best (short -> long)")
for name,a,b in rk_tab: print(f"{name:8s} "+' '.join(f"{x:.3f}->{y:.3f}" for x,y in zip(a,b)))
