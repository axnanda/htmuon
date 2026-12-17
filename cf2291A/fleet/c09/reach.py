import sys, numpy as np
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
    return dict(n=n,L0=L0,B=B,Q=np.array(Q),O=np.array(O),PI=np.array(PI),PO=np.array(PO),S=S,R=R,E=E,lo=np.array(lo),hi=np.array(hi))
inst=load(sys.argv[1]); order=[int(x)-1 for x in open(sys.argv[2]).read().split()]
n=inst['n']; pos=np.empty(n,int); pos[order]=np.arange(1,n+1)
succ=[[] for _ in range(n)]; pred=[[] for _ in range(n)]
for u,v in inst['E']: succ[u].append(v); pred[v].append(u)
lo,hi=inst['lo'].copy(),inst['hi'].copy()
# tighten windows by precedence counts (like solver)
import collections
indeg=[len(pred[i]) for i in range(n)]; topo=[i for i in range(n) if indeg[i]==0]
for u in topo:
    for v in succ[u]:
        indeg[v]-=1
        if indeg[v]==0: topo.append(v)
for v in topo:
    for u in pred[v]: lo[v]=max(lo[v],lo[u]+1)
for u in reversed(topo):
    for v in succ[u]: hi[u]=min(hi[u],hi[v]-1)
full=(inst['lo']==1)&(inst['hi']==n)
reachR=[];reachL=[]
for a in range(1,n+1):
    x=order[a-1]; sx=set(succ[x]); px=set(pred[x])
    q=a
    while q<n:
        m=order[q]  # position q+1
        if m in sx or lo[m]>q: break   # m would shift from q+1 to q
        q+=1
    q=min(q,hi[x]); reachR.append(q-a)
    q=a
    while q>1:
        m=order[q-2]  # position q-1
        if m in px or hi[m]<q: break
        q-=1
    q=max(q,lo[x]); reachL.append(a-q)
reachR=np.array(reachR); reachL=np.array(reachL)
sl=np.array([pos[i]-lo[i] for i in range(n)]); sr=np.array([hi[i]-pos[i] for i in range(n)])
print('n=%d M=%d full=%.2f  wall(sl==0 or sr==0)=%.3f  median window width(eff)=%d  reachR med %d mean %.1f  reachL med %d mean %.1f  reach0 both=%.3f'%(n,len(inst['E']),full.mean(),np.mean((sl==0)|(sr==0)),np.median(hi-lo+1),np.median(reachR),reachR.mean(),np.median(reachL),reachL.mean(),np.mean((reachR==0)&(reachL==0))))
# edge values along order
S=inst['S'];R=inst['R']
s=np.array([S[order[k],order[k+1]] for k in range(n-1)]); r=np.array([R[order[k],order[k+1]] for k in range(n-1)])
print(' S/edge %.2f  R/edge %.4f  S<50 frac %.3f  R>0.5 frac %.3f'%(s.mean(),r.mean(),np.mean(s<50),np.mean(r>0.5)))
# best possible successor per agent among window-compatible, precedence-ok agents
