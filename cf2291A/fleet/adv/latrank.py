#!/usr/bin/env python3
# latrank.py IN OUT K NOISE [seed]: give S a rank-K latent structure while keeping its exact marginal distribution
# (values are the original off-diagonal S values re-assigned by the rank of X Y^T + NOISE*eps), so mean S, S>90 share,
# zero share and every quantile are unchanged; R, O/pin, windows, precedence, B unchanged.
import sys, numpy as np
inp,out=sys.argv[1:3]; K=int(sys.argv[3]); nz=float(sys.argv[4]); seed=int(sys.argv[5]) if len(sys.argv)>5 else 1
rng=np.random.default_rng(seed); tok=open(inp).read().split(); n=int(tok[0]); p=3+4*n
head=tok[:p]; S=np.array(tok[p:p+n*n],dtype=float).reshape(n,n); rest=tok[p+n*n:]
off=~np.eye(n,dtype=bool)
Z=rng.normal(size=(n,K))@rng.normal(size=(n,K)).T/np.sqrt(K)+nz*rng.normal(size=(n,n))
vals=np.sort(S[off]); order=np.argsort(Z[off],kind='stable'); newv=np.empty_like(vals); newv[order]=vals
S2=np.zeros((n,n)); S2[off]=newv
with open(out,'w') as f:
    f.write(' '.join(head[:3])+'\n')
    for i in range(n): f.write(' '.join(head[3+4*i:3+4*i+4])+'\n')
    np.savetxt(f,S2,fmt='%.3f')
    R=np.array(rest[:n*n],dtype=float).reshape(n,n); np.savetxt(f,R,fmt='%.3f')
    f.write(' '.join(rest[n*n:])+'\n')
