import sys, numpy as np
from scipy.optimize import linear_sum_assignment
inst=sys.argv[1]; sol=sys.argv[2]
tok=open(inst).read().split(); it=iter(tok)
N=int(next(it)); L0=int(next(it)); B=int(next(it))
A=np.array([[float(next(it)) for _ in range(4)] for _ in range(N)])
Q,O,pin,pout=A[:,0],A[:,1],A[:,2],A[:,3]
S=np.array([float(next(it)) for _ in range(N*N)]).reshape(N,N)
R=np.array([float(next(it)) for _ in range(N*N)]).reshape(N,N)
p=np.array([int(x)-1 for x in open(sol).read().split()])
G=S[p[:-1],p[1:]].sum(); w=1/(Q.sum()+G); lamR=0.002/w
comb=S-lamR*R; np.fill_diagonal(comb,-1e9)
M=np.zeros((N+1,N+1)); M[:N,:N]=comb; M[N,N]=-1e9
r,c=linear_sum_assignment(-M); succ=np.empty(N+1,int); succ[r]=c
print("AP value/edge", M[r,c].sum()/(N-1))
def cycles(succ):
    cid=-np.ones(N+1,int); k=0
    for s in range(N+1):
        if cid[s]>=0: continue
        x=s
        while cid[x]<0: cid[x]=k; x=succ[x]
        k+=1
    return cid,k
cid,k=cycles(succ)
while k>1:
    sizes=np.bincount(cid); big=np.argmax(sizes)
    a_nodes=np.where(cid==big)[0]; b_nodes=np.where(cid!=big)[0]
    # gain of swapping successors of a (in big) and b (other)
    gain=M[a_nodes[:,None],succ[b_nodes][None,:]]+M[b_nodes[None,:],succ[a_nodes][:,None]]-M[a_nodes,succ[a_nodes]][:,None]-M[b_nodes,succ[b_nodes]][None,:]
    i,j=np.unravel_index(np.argmax(gain),gain.shape); a=a_nodes[i]; b=b_nodes[j]
    succ[a],succ[b]=succ[b],succ[a]
    cid,k=cycles(succ)
# path from dummy
path=[]; x=succ[N]
while x!=N: path.append(x); x=succ[x]
path=np.array(path)
print("patched path comb/edge", comb[path[:-1],path[1:]].mean(), "len", len(path))
np.savetxt(sys.argv[3], (path+1)[None,:], fmt='%d')
