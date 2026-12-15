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
comb=S-lamR*R; np.fill_diagonal(comb,-1e9)
def evalp(path):
    T=L0+np.concatenate([[0],np.cumsum(O[path])[:-1]]); C=(pin[path]*T+pout[path]*O[path]).sum()
    g=S[path[:-1],path[1:]].sum(); e=R[path[:-1],path[1:]].sum()
    f=np.log(Q.sum()+g)-C/B-0.002*e
    return f, C/B, g/(N-1), e/(N-1), comb[path[:-1],path[1:]].mean()
print("ref  f=%.5f C/B=%.4f G/e=%.2f E/e=%.4f comb=%.2f"%evalp(p))
def cycles(succ):
    cid=-np.ones(N+1,int); k=0
    for s in range(N+1):
        if cid[s]>=0: continue
        x=s
        while cid[x]<0: cid[x]=k; x=succ[x]
        k+=1
    return cid,k
for wb in [3,5,8,12,20]:
    M=np.full((N+1,N+1),-1e9); D=pos[None,:]-pos[:,None]
    band=(np.abs(D)<=wb); M[:N,:N]=np.where(band,comb,-1e9)
    # dummy: start may go to the first few, last few to dummy
    M[N,:N]=np.where(pos<=wb,0,-1e9); M[:N,N]=np.where(pos>=N-1-wb,0,-1e9)
    r,c=linear_sum_assignment(-M); succ=np.empty(N+1,int); succ[r]=c
    cid,k=cycles(succ); k0=k
    while k>1:
        sizes=np.bincount(cid); big=cid[N]
        a_nodes=np.where(cid==big)[0]; b_nodes=np.where(cid!=big)[0]
        gain=M[a_nodes[:,None],succ[b_nodes][None,:]]+M[b_nodes[None,:],succ[a_nodes][:,None]]-M[a_nodes,succ[a_nodes]][:,None]-M[b_nodes,succ[b_nodes]][None,:]
        i,j=np.unravel_index(np.argmax(gain),gain.shape); a=a_nodes[i]; b=b_nodes[j]
        succ[a],succ[b]=succ[b],succ[a]; cid,k=cycles(succ)
    path=[]; x=succ[N]
    while x!=N: path.append(x); x=succ[x]
    path=np.array(path)
    print("band %2d cycles %3d: f=%.5f C/B=%.4f G/e=%.2f E/e=%.4f comb=%.2f"%((wb,k0)+evalp(path)))
    np.savetxt(sys.argv[3]+f".b{wb}", (path+1)[None,:], fmt='%d')
