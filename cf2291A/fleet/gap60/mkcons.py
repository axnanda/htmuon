#!/usr/bin/env python3
# mkcons.py SRCDIR SEEDS OUTDIR: consensus order = agents by median position over runs, repaired to respect precedence (Kahn, smallest median first)
import sys, os, glob, numpy as np, heapq
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import inst as IN
H='/home/user/htmuon/cf2291A'
src,seeds,out=sys.argv[1],[int(x) for x in sys.argv[2].split(',')],sys.argv[3]
tests='01 02 03 06 10 11 14 15 19 21 23 24'.split()
for t in tests:
    for s in (1,2):
        name=f'p{t}_s{s}'; I=IN.load(f'{H}/proxy2/inst/{name}.txt'); n=I.n
        P=[IN.posof(IN.readperm(f'{src}/{name}_{sd}.out')) for sd in seeds]
        med=np.median(np.array(P),axis=0)+1e-6*np.mean(np.array(P),axis=0)
        succ=[[] for _ in range(n)]; indeg=np.zeros(n,int)
        for u,v in I.prec: succ[u].append(v); indeg[v]+=1
        h=[(med[i],i) for i in range(n) if indeg[i]==0]; heapq.heapify(h); order=[]
        while h:
            _,u=heapq.heappop(h); order.append(u)
            for v in succ[u]:
                indeg[v]-=1
                if indeg[v]==0: heapq.heappush(h,(med[v],v))
        open(f'{out}/{name}_1.out','w').write(' '.join(str(x+1) for x in order)+'\n')
print('ok')
