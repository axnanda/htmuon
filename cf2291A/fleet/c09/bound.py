import sys, numpy as np, math
from scipy.optimize import linear_sum_assignment
def load(fn):
    t=open(fn).read().split(); it=iter(t)
    n=int(next(it)); L0=int(next(it)); B=int(next(it))
    Q=[];O=[];PI=[];PO=[]
    for i in range(n): Q.append(float(next(it)));O.append(int(next(it)));PI.append(int(next(it)));PO.append(int(next(it)))
    S=np.array([float(next(it)) for _ in range(n*n)]).reshape(n,n)
    R=np.array([float(next(it)) for _ in range(n*n)]).reshape(n,n)
    m=int(next(it)); E=[(int(next(it))-1,int(next(it))-1) for _ in range(m)]
    lo=[];hi=[]
    for i in range(n): lo.append(int(next(it)));hi.append(int(next(it)))
    return n,L0,B,np.array(Q),np.array(O),np.array(PI),np.array(PO),S,R,E,np.array(lo),np.array(hi)
n,L0,B,Q,O,PI,PO,S,R,E,lo,hi=load(sys.argv[1])
order=[int(x)-1 for x in open(sys.argv[2]).read().split()]
# reachability
succ=[[] for _ in range(n)]
for u,v in E: succ[u].append(v)
indeg=np.zeros(n,int)
for u,v in E: indeg[v]+=1
topo=[i for i in range(n) if indeg[i]==0]
for u in topo:
    for v in succ[u]:
        indeg[v]-=1
        if indeg[v]==0: topo.append(v)
reach=np.zeros((n,n),bool)
for u in reversed(topo):
    for v in succ[u]: reach[u]|=reach[v]; reach[u,v]=True
anc=reach.T
lo=lo.copy();hi=hi.copy()
for v in topo:
    lo[v]=max(lo[v],anc[v].sum()+1)
    for u in np.nonzero(anc[v])[0]: pass
for v in topo:
    for u in [u for u in range(n) if False]: pass
# tighten like solver (counts only; sufficient for bound)
for u in reversed(topo): hi[u]=min(hi[u],n-reach[u].sum())
def cost(o):
    c=0;ctx=L0
    for a in o: c+=PI[a]*ctx+PO[a]*O[a]; ctx+=O[a]
    return c
G=sum(S[order[k],order[k+1]] for k in range(n-1)); Er=sum(R[order[k],order[k+1]] for k in range(n-1)); C=cost(order)
Qs=Q.sum(); f=math.log(Qs+G)-C/B-0.002*Er
sm=np.argsort(O/PI,kind='stable'); Cs=cost(sm)
# allowed successor matrix
allowed=np.ones((n,n),bool); np.fill_diagonal(allowed,False)
allowed&=~reach.T   # j can't precede... j->i reach means j before i: then i->j not allowed
# skip-free: if i reaches j via an intermediate, j can't be immediate successor
mid=(reach.astype(np.uint8)@reach.astype(np.uint8))>0
allowed&=~mid
allowed&=(hi[:,None]+1>=lo[None,:])&(lo[:,None]<hi[None,:])
best=-1e9
for G0 in [G*0.98,G,G*1.03,G*1.06,G*1.1]:
    w=S/(Qs+G0)-0.002*R
    W=np.full((n+1,n+1),-1e3); W[:n,:n]=np.where(allowed,w,-1e3)
    W[n,:n]=np.where(lo==1,0,-1e3); W[:n,n]=np.where(hi==n,0,-1e3)
    r,c=linear_sum_assignment(-W)
    val=W[r,c].sum()
    Gs=sum(S[i,j] for i,j in zip(r,c) if i<n and j<n); Es=sum(R[i,j] for i,j in zip(r,c) if i<n and j<n)
    ub=math.log(Qs+G0)-G0/(Qs+G0)+val-Cs/B
    best=max(best,-ub) if False else best
    print('G0=%.0f assignment: S/e %.2f R/e %.4f  UB %.5f  ours %.5f  gap %.3f%%'%(G0,Gs/(n-1),Es/(n-1),ub,f,100*(ub-f)))
print('ours: S/e %.2f R/e %.4f C/B %.4f smith/B %.4f'%(G/(n-1),Er/(n-1),C/B,Cs/B))
