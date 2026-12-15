#!/usr/bin/env python3
# Poset structure of an instance: precedence closure (+ window-forced pairs hi_a < lo_b after tightening), longest chain,
# width (max antichain = N - max matching in the comparability bipartite graph, Dilworth), transitive-reduction size.
import sys, numpy as np
from scipy.sparse import csr_matrix
from scipy.sparse.csgraph import maximum_bipartite_matching
def read(fn):
    t=open(fn).read().split(); p=0
    def nx():
        nonlocal p; p+=1; return t[p-1]
    n=int(nx()); nx(); nx()
    for _ in range(4*n): nx()
    p+=2*n*n
    m=int(nx()); E=[(int(nx())-1,int(nx())-1) for _ in range(m)]
    lo=[0]*n; hi=[0]*n
    for i in range(n): lo[i]=int(nx()); hi[i]=int(nx())
    return n,E,lo,hi
for fn in sys.argv[1:]:
    n,E,lo,hi=read(fn)
    succ=[[] for _ in range(n)]; pred=[[] for _ in range(n)]
    for u,v in E: succ[u].append(v); pred[v].append(u)
    deg=[len(pred[i]) for i in range(n)]; order=[i for i in range(n) if deg[i]==0]
    for h in range(n):
        for v in succ[order[h]]:
            deg[v]-=1
            if deg[v]==0: order.append(v)
    reach=[0]*n
    for u in reversed(order):
        r=0
        for v in succ[u]: r|=reach[v]|(1<<v)
        reach[u]=r
    anc=[0]*n
    for v in order:
        a=0
        for u in pred[v]: a|=anc[u]|(1<<u)
        anc[v]=a
    # window tightening as in the solvers
    lo=lo[:]; hi=hi[:]
    for v in order:
        lo[v]=max(lo[v],bin(anc[v]).count('1')+1)
        for u in pred[v]: lo[v]=max(lo[v],lo[u]+1)
    for u in reversed(order):
        hi[u]=min(hi[u],n-bin(reach[u]).count('1'))
        for v in succ[u]: hi[u]=min(hi[u],hi[v]-1)
    red=sum(1 for u in range(n) for v in succ[u] if not any((reach[w]>>v)&1 for w in succ[u] if w!=v))
    # longest chain (nodes)
    L=[1]*n
    for v in order:
        for u in pred[v]: L[v]=max(L[v],L[u]+1)
    def width(cl):
        rows=[];cols=[]
        for u in range(n):
            x=cl[u]
            while x:
                b=x&-x; v=b.bit_length()-1; rows.append(u); cols.append(v); x^=b
        A=csr_matrix((np.ones(len(rows)),(rows,cols)),shape=(n,n))
        mt=maximum_bipartite_matching(A,perm_type='column')
        return n-int(np.sum(mt>=0)), len(rows)
    wP,cP=width(reach)
    # add window-forced pairs: hi[a] < lo[b] => a before b (then close transitively)
    ordr=sorted(range(n),key=lambda i:lo[i])
    cl=reach[:]
    for a in range(n):
        m=0
        for b in range(n):
            if hi[a]<lo[b]: m|=1<<b
        cl[a]|=m
    wW,cW=width(cl)
    meanw=np.mean([hi[i]-lo[i]+1 for i in range(n)])
    print(f"{fn.split('/')[-1]:16s} n={n} M={len(E)} red={red} longest={max(L)} ({max(L)/n:.3f}N) width(prec)={wP} comparable(prec)={cP/(n*(n-1)/2):.3f} width(prec+win)={wW} comparable(+win)={cW/(n*(n-1)/2):.3f} meanTightWin={meanw:.1f} ({meanw/n:.3f}N)",flush=True)
