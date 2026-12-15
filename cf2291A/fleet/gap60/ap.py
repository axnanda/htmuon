#!/usr/bin/env python3
# ap.py: assignment (AP) relaxation of the edge part; overlap of AP edges with short/long solutions; AP gap per solution
import sys, os, glob, itertools, math, numpy as np
from scipy.optimize import linear_sum_assignment
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import inst as IN
H='/home/user/htmuon/cf2291A'
def sols(d,name):
    out={}
    for f in sorted(glob.glob(f'{d}/{name}_*.out')):
        if not os.path.exists(f[:-4]+'.pts') or os.path.getsize(f[:-4]+'.pts')==0: continue
        sd=int(f.rsplit('_',1)[1][:-4]); out[sd]=IN.readperm(f)
    return out
def reach_matrix(I):
    n=I.n; R=np.zeros((n,n),dtype=bool)
    succ=[[] for _ in range(n)]
    for u,v in I.prec: succ[u].append(v)
    # topo
    indeg=np.zeros(n,int)
    for u,v in I.prec: indeg[v]+=1
    order=[i for i in range(n) if indeg[i]==0]; h=0
    while h<len(order):
        u=order[h]; h+=1
        for v in succ[u]:
            indeg[v]-=1
            if indeg[v]==0: order.append(v)
    for u in reversed(order):
        for v in succ[u]: R[u,v]=True; R[u]|=R[v]
    return R
def apsol(I,QG,band=None,pos=None):
    n=I.n; Vm=I.S/QG-0.002*I.R
    M=np.full((n+1,n+1),-1e3)
    M[:n,:n]=Vm
    np.fill_diagonal(M,-1e3)
    Rm=reach_matrix(I)
    M[:n,:n][Rm.T]=-1e3     # v before u required -> u->v impossible
    lo,hi=I.lo,I.hi
    ok=(hi[:,None]+1>=lo[None,:])&(lo[:,None]+1<=hi[None,:])
    M[:n,:n][~ok]=-1e3
    if band is not None:
        far=np.abs(pos[:,None]-pos[None,:])>band
        M[:n,:n][far]=-1e3
    M[n,:n]=np.where(lo==1,0.0,-1e3); M[:n,n]=np.where(hi==n,0.0,-1e3); M[n,n]=-1e3
    r,c=linear_sum_assignment(-M)
    val=M[r,c].sum()
    E={(int(a),int(b)) for a,b in zip(r,c) if a<n and b<n}
    # cycles count
    nxt=dict(zip(r.tolist(),c.tolist())); seen=set(); cyc=0
    for s in range(n+1):
        if s in seen: continue
        cyc+=1; x=s
        while x not in seen: seen.add(x); x=nxt[x]
    return val,E,cyc
tests=sys.argv[1].split(',') if len(sys.argv)>1 else '01 02 03 06 10 11 14 15 19 21 23 24'.split()
longd=sys.argv[2] if len(sys.argv)>2 else 'r/l60'
print(f"{'inst':8s} {'APval':>7s} {'cyc':>4s} | {'edgeS':>7s} {'edgeL':>7s} | {'ovAP_S':>6s} {'ovAP_L':>6s}")
for t in tests:
    for s in (1,2):
        name=f'p{t}_s{s}'; I=IN.load(f'{H}/proxy2/inst/{name}.txt'); n=I.n
        PS=sols('r/s46',name); PL=sols(longd,name)
        if not PS or not PL: continue
        G0=np.mean([IN.evalp(I,p)['G'] for p in PL.values()]); QG=I.Qsum+G0
        val,E,cyc=apsol(I,QG)
        Vm=I.S/QG-0.002*I.R
        def ev(p): return Vm[p[:-1],p[1:]].sum()
        def ov(p): return len(IN.edges(p)&E)/(n-1)
        eS=np.mean([ev(p) for p in PS.values()]); eL=np.mean([ev(p) for p in PL.values()])
        oS=np.mean([ov(p) for p in PS.values()]); oL=np.mean([ov(p) for p in PL.values()])
        print(f"{name:8s} {val:7.4f} {cyc:4d} | {eS:7.4f} {eL:7.4f} | {oS:6.3f} {oL:6.3f}   gapS {100*(val-eS):.3f}% gapL {100*(val-eL):.3f}%")
