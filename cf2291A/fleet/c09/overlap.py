import sys, numpy as np
def load(fn):
    t=open(fn).read().split(); it=iter(t)
    n=int(next(it)); next(it); next(it)
    for i in range(4*n): next(it)
    for _ in range(2*n*n): next(it)
    m=int(next(it)); E=[(int(next(it))-1,int(next(it))-1) for _ in range(m)]
    lo=[];hi=[]
    for i in range(n): lo.append(int(next(it)));hi.append(int(next(it)))
    return n,E,np.array(lo),np.array(hi)
n,E,lo,hi=load(sys.argv[1])
succ=[[] for _ in range(n)]; pred=[[] for _ in range(n)]
for u,v in E: succ[u].append(v); pred[v].append(u)
indeg=[len(pred[i]) for i in range(n)]; topo=[i for i in range(n) if indeg[i]==0]
for u in topo:
    for v in succ[u]:
        indeg[v]-=1
        if indeg[v]==0: topo.append(v)
reach=np.zeros((n,n),bool)
for u in reversed(topo):
    for v in succ[u]: reach[u]|=reach[v]; reach[u,v]=True
anc=reach.T
lo=lo.copy(); hi=hi.copy()
for v in topo:
    lo[v]=max(lo[v],anc[v].sum()+1)
    for u in pred[v]: lo[v]=max(lo[v],lo[u]+1)
for u in reversed(topo):
    hi[u]=min(hi[u],n-reach[u].sum())
    for v in succ[u]: hi[u]=min(hi[u],hi[v]-1)
cnt=np.zeros(n+2,int)
for i in range(n): cnt[lo[i]]+=1; cnt[hi[i]+1]-=1
ov=np.cumsum(cnt)[1:n+1]
w=hi-lo+1
print('%s maxOverlap %d meanOverlap %.1f  tightened width: median %d mean %.1f max %d  closure density %.3f'%(sys.argv[1].split('/')[-1],ov.max(),ov.mean(),np.median(w),w.mean(),w.max(),reach.sum()/(n*(n-1)/2)))
