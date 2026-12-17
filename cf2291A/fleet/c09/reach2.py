import sys, numpy as np, collections
def load(fn):
    t=open(fn).read().split(); it=iter(t)
    n=int(next(it)); next(it); next(it)
    for i in range(4*n): next(it)
    for _ in range(2*n*n): next(it)
    m=int(next(it)); E=[(int(next(it))-1,int(next(it))-1) for _ in range(m)]
    lo=[];hi=[]
    for i in range(n): lo.append(int(next(it)));hi.append(int(next(it)))
    return n,E,np.array(lo),np.array(hi)
n,E,lo,hi=load(sys.argv[1]); order=[int(x)-1 for x in open(sys.argv[2]).read().split()]
succ=[[] for _ in range(n)]; pred=[[] for _ in range(n)]
for u,v in E: succ[u].append(v); pred[v].append(u)
indeg=[len(pred[i]) for i in range(n)]; topo=[i for i in range(n) if indeg[i]==0]
for u in topo:
    for v in succ[u]:
        indeg[v]-=1
        if indeg[v]==0: topo.append(v)
for v in topo:
    for u in pred[v]: lo[v]=max(lo[v],lo[u]+1)
for u in reversed(topo):
    for v in succ[u]: hi[u]=min(hi[u],hi[v]-1)
cnt=collections.Counter()
for a in range(1,n+1):
    x=order[a-1]; sx=set(succ[x]); q=a; why='end'
    while True:
        if q>=n: why='end'; break
        if q>=hi[x]: why='own window'; break
        m=order[q]
        if m in sx: why='successor'; break
        if lo[m]>q: why='wall'; break
        q+=1
    cnt['R:'+why]+=1
    px=set(pred[x]); q=a
    while True:
        if q<=1: why='end'; break
        if q<=lo[x]: why='own window'; break
        m=order[q-2]
        if m in px: why='predecessor'; break
        if hi[m]<q: why='wall'; break
        q-=1
    cnt['L:'+why]+=1
print(sys.argv[1].split('/')[-1], ' '.join('%s=%.2f'%(k,v/n) for k,v in sorted(cnt.items())))
