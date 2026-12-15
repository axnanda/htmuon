import sys, numpy as np
from scipy.optimize import linear_sum_assignment
inst=sys.argv[1]; sol=sys.argv[2]
tok=open(inst).read().split(); it=iter(tok)
N=int(next(it)); L0=int(next(it)); B=int(next(it))
A=np.array([[float(next(it)) for _ in range(4)] for _ in range(N)])
Q,O,pin,pout=A[:,0],A[:,1],A[:,2],A[:,3]
S=np.array([float(next(it)) for _ in range(N*N)]).reshape(N,N)
R=np.array([float(next(it)) for _ in range(N*N)]).reshape(N,N)
p=np.array([int(x)-1 for x in open(sol).read().split()]); pos=np.empty(N,int); pos[p]=np.arange(N)
G=S[p[:-1],p[1:]].sum(); w=1/(Q.sum()+G); lamR=0.002/w
comb=S-lamR*R
np.fill_diagonal(comb,-1e9)
# band defined by positions in the given solution
for wb in [10,20,30,50,100,1000]:
    M=comb.copy(); D=np.abs(pos[:,None]-pos[None,:]); M[D>wb]=-1e9
    # path: add dummy node N with zero edges
    M2=np.full((N+1,N+1),0.0); M2[:N,:N]=M; M2[N,N]=-1e9
    r,c=linear_sum_assignment(-M2)
    val=M2[r,c].sum()
    # count cycles
    succ=dict(zip(r,c)); seen=set(); cyc=0
    for s in range(N+1):
        if s in seen: continue
        cyc+=1; x=s
        while x not in seen: seen.add(x); x=succ[x]
    print(f"band {wb}: AP comb/edge {val/(N-1):.2f}, cycles {cyc}")
print(f"solution comb/edge {comb[p[:-1],p[1:]].mean():.2f}")
