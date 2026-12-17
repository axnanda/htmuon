import numpy as np, sys
from scipy.optimize import linear_sum_assignment
sys.path.insert(0,'/tmp/claude-0/s/498143886067/scratchpad')
from anal import load, terms
def score(I,order):
    C,G,E,P=terms(I,order); return np.log(P) if C<=I['B'] else -1e9
def valid(I,order):
    n=I['n']; pos=np.empty(n,int); pos[order]=np.arange(1,n+1)
    if np.any(pos<I['lo']) or np.any(pos>I['hi']): return False
    for u,v in I['E']:
        if pos[u]>=pos[v]: return False
    return True
def lap_step(I,order,P,rng=None):
    n=I['n']; order=order.copy(); pos=np.empty(n,int); pos[order]=np.arange(1,n+1)
    C,G,E,_=terms(I,order); den=I['Q'].sum()+G; w=I['S']/den-0.002*I['R']; B=I['B']
    P=np.array(sorted(P)); A=order[P-1]   # positions 1-based
    fixed=np.ones(n+2,bool); fixed[P]=False
    # prefix sums of fixed O and pin by position
    Ofix=np.zeros(n+2); Pfix=np.zeros(n+2)
    for x in range(1,n+1):
        Ofix[x]=Ofix[x-1]+(I['O'][order[x-1]] if fixed[x] else 0); Pfix[x]=Pfix[x-1]+(I['pin'][order[x-1]] if fixed[x] else 0)
    totP=Pfix[n]
    K=len(P); M=np.full((K,K),-1e9)
    for ia,a in enumerate(A):
        for jx,x in enumerate(P):
            if x<I['lo'][a] or x>I['hi'][a]: continue
            v=0.0
            if x>1: v+=w[order[x-2],a]
            if x<n: v+=w[a,order[x]]
            # linear cost vs fixed agents
            c=I['pin'][a]*(I['L0']+Ofix[x-1])+I['O'][a]*(totP-Pfix[x])
            M[ia,jx]=v-c/B
    r,c=linear_sum_assignment(-M)
    if np.any(M[r,c]<-1e8): return order,0
    new=order.copy()
    for ia,jx in zip(r,c): new[P[jx]-1]=A[ia]
    if not valid(I,new): return order,-1
    s0=score(I,order); s1=score(I,new)
    return (new,s1-s0) if s1>s0 else (order,s1-s0)
if __name__=="__main__":
    I=load(sys.argv[1]); n=I['n']
    order=np.array([int(x)-1 for x in open(sys.argv[2]).read().split()])
    full=(I['lo']==1)&(I['hi']==n)
    pos=np.empty(n,int); pos[order]=np.arange(1,n+1)
    # (1) isolated free slots
    isf=np.zeros(n+2,bool)
    for x in range(1,n+1): isf[x]=full[order[x-1]]
    P=[x for x in range(1,n+1) if isf[x] and not isf[x-1] and not isf[x+1]]
    o2,d=lap_step(I,order,P)
    print("free isolated slots %d: gain %+.4f%%"%(len(P),100*d))
    rng=np.random.default_rng(1); tot=0; cur=order.copy(); imp=0
    for t in range(int(sys.argv[3]) if len(sys.argv)>3 else 20):
        # random non-adjacent positions ~ n/3
        cand=rng.permutation(np.arange(1,n+1)); used=np.zeros(n+2,bool); P=[]
        for x in cand:
            if not used[x-1] and not used[x+1] and not used[x]: P.append(x); used[x]=True
            if len(P)>=n//3: break
        cur,d=lap_step(I,cur,P)
        if d>0: tot+=d; imp+=1
    print("random k=n/3 LAP rounds: improved %d, total gain %+.4f%%"%(imp,100*tot))
