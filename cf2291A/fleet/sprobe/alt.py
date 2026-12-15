#!/usr/bin/env python3
"""alt.py IN OUT MODE [seed] : rewrite the S/R matrices or O/pin of a proxy instance under an alternative generative
hypothesis, keeping N, windows, precedence, Q and B (B is rescaled to keep Smith/B for O/pin modes).
MODE: sym (S <- (S+S^T)/2 rescaled to the same mean/sd) | latent:K (S = rank-K latent-feature model, same mean/sd)
      | addS:W (S = W*(a_i+b_j)/2 + (1-W)*S, same mean) | addR:W (same for R) | corr:C (R re-drawn with corr(S,R)~C)
      | logu (O, pin log-uniform; B rescaled to keep Smith/B) | blockS:G (sparse S: zeros unless agents' groups match, G groups)"""
import sys, numpy as np
inp,out,mode=sys.argv[1:4]; seed=int(sys.argv[4]) if len(sys.argv)>4 else 1
rng=np.random.default_rng(seed)
tok=open(inp).read().split(); n=int(tok[0]); L0=int(tok[1]); B=int(tok[2]); p=3
A=np.array(tok[p:p+4*n],dtype=float).reshape(n,4); p+=4*n
S=np.array(tok[p:p+n*n],dtype=float).reshape(n,n); p+=n*n
R=np.array(tok[p:p+n*n],dtype=float).reshape(n,n); p+=n*n
rest=tok[p:]
off=~np.eye(n,dtype=bool)
def match(X,ref):  # same mean/sd as ref (off-diagonal), clipped to ref's range
    x=X[off]; r=ref[off]; Y=(X-x.mean())/x.std()*r.std()+r.mean(); return np.clip(Y,r.min(),r.max())
O=A[:,1].astype(np.int64); P=A[:,2].astype(np.int64)
def smith_cost(O,P,PO):
    k=np.argsort((O+1e-9)/P,kind='stable'); o=O[k]; T=L0+np.cumsum(o)-o; return int(np.sum(P[k]*T)+np.sum(PO[k]*o))
if mode=='sym': S=match((S+S.T)/2,S)
elif mode.startswith('latent:'):
    K=int(mode.split(':')[1]); X=rng.normal(size=(n,K)); Y=rng.normal(size=(n,K)); S=match(X@Y.T+0.5*rng.normal(size=(n,n)),S)
elif mode.startswith('addS:'):
    w=float(mode.split(':')[1]); a=rng.uniform(0,100,n); b=rng.uniform(0,100,n); S=match(w*(a[:,None]+b[None,:])/2+(1-w)*S,S)
elif mode.startswith('addR:'):
    w=float(mode.split(':')[1]); a=rng.uniform(0,1,n); b=rng.uniform(0,1,n); R=match(w*(a[:,None]+b[None,:])/2+(1-w)*R,R)
elif mode.startswith('corr:'):
    c=float(mode.split(':')[1]); zS=(S-S[off].mean())/S[off].std(); R=match(c*zS+np.sqrt(1-c*c)*rng.normal(size=(n,n)),R)
elif mode=='logu':
    sm0=smith_cost(O,P,A[:,3].astype(np.int64)); rho=sm0/B
    O=np.minimum(50000,np.exp(rng.uniform(0,np.log(50001),n))).astype(np.int64); P=np.minimum(10000,np.exp(rng.uniform(0,np.log(10001),n))).astype(np.int64)
    A[:,1]=O; A[:,2]=P; B=int(smith_cost(O,P,A[:,3].astype(np.int64))/rho)
elif mode.startswith('blockS:'):
    G=int(mode.split(':')[1]); g=rng.integers(0,G,n); h=rng.integers(0,G,n); keep=(g[:,None]==h[None,:])|(rng.uniform(size=(n,n))<0.02)
    nz=S[off&(S>0)]; S=np.where(keep,rng.choice(nz,size=(n,n)) if len(nz) else rng.uniform(0,100,(n,n)),0.0)
else: raise SystemExit('bad mode')
np.fill_diagonal(S,0); np.fill_diagonal(R,0)
with open(out,'w') as f:
    f.write(f"{n} {L0} {B}\n")
    for i in range(n): f.write(f"{A[i,0]:.3f} {int(A[i,1])} {int(A[i,2])} {int(A[i,3])}\n")
    np.savetxt(f,S,fmt='%.3f'); np.savetxt(f,R,fmt='%.3f')
    f.write(' '.join(rest)+'\n')
