#!/usr/bin/env python3
"""mobility.py INST OUT : structure of the constraints around a solution: comparability (fraction of pairs ordered by the
transitive closure of the precedence DAG), per-agent free range in the solution (positions between the latest
predecessor and the earliest successor, intersected with the window), transitive-reduction size."""
import sys, numpy as np
inst,out=sys.argv[1:3]
tok=open(inst).read().split(); n=int(tok[0]); p=3+4*n+2*n*n
m=int(tok[p]); p+=1
E=[(int(tok[p+2*k])-1,int(tok[p+2*k+1])-1) for k in range(m)]; p+=2*m
lo=np.array([int(tok[p+2*i]) for i in range(n)]); hi=np.array([int(tok[p+2*i+1]) for i in range(n)])
order=[int(x)-1 for x in open(out).read().split()]; pos=np.empty(n,int); pos[order]=np.arange(1,n+1)
# closure via topological DP with python ints as bitsets
succ=[[] for _ in range(n)]; pred=[[] for _ in range(n)]
for u,v in E: succ[u].append(v); pred[v].append(u)
indeg=[len(pred[v]) for v in range(n)]; topo=[v for v in range(n) if indeg[v]==0]
for v in topo:
    for w in succ[v]:
        indeg[w]-=1
        if indeg[w]==0: topo.append(w)
reach=[0]*n
for v in reversed(topo):
    r=0
    for w in succ[v]: r|=reach[w]|(1<<w)
    reach[v]=r
comp=sum(bin(r).count('1') for r in reach)
red=0
for u in range(n):
    for v in succ[u]:
        # v is redundant if reachable via another successor
        if not any((reach[w]>>v)&1 for w in succ[u] if w!=v): red+=1
anc=[0]*n
for v in topo:
    a=0
    for u in pred[v]: a|=anc[u]|(1<<u)
    anc[v]=a
free=[]; wfree=[]
for i in range(n):
    lp=max([pos[u] for u in pred[i]],default=0); es=min([pos[w] for w in succ[i]],default=n+1)
    a=max(lp+1,lo[i]); b=min(es-1,hi[i]); free.append(b-a+1); wfree.append(hi[i]-lo[i]+1)
free=np.array(free)
print(f"n={n} M={m} closure pairs={comp} ({comp/(n*(n-1)/2):.3f} of all pairs) transitive reduction={red}")
print(f"free range in solution: mean {free.mean():.1f} median {np.median(free):.0f} p10 {np.percentile(free,10):.0f} p90 {np.percentile(free,90):.0f}; window width mean {np.mean(wfree):.1f}")
