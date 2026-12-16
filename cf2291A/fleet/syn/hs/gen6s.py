#!/usr/bin/env python3
"""gen6s.py (syn) = loo's gen6.py (claude/fleet-loo 8a49286, fleet/v3/gen6.py) + two "pipeline stage" structures:
   clp=K:A  cyclic pipeline: stage labels c_i in 0..K-1, block matrix = cyclic shift (stage k -> k+1 mod K high),
            double-centred and variance-normalised like clc (no main effects; corr(S_ij,S_ji) < 0 for K >= 3)
   cll=K:A  linear layered pipeline (k -> k+1 for k < K-1). NOTE: the double-centring + row/column normalisation turns
            it into exactly the cyclic matrix (checked for K=4), so cll == clp; kept only for the record.
   rankU=1  map the latent through its exact empirical CDF instead of Phi (exact marginals for non-Gaussian latents)
 Everything else is unchanged from gen6.py (see its docstring below)."""
"""gen6.py (proxy v3 harness, loo) = gen5.py + marginal-preserving latent structure for S and R.
New keys (all default off; with none set the model equals gen5, RNG stream differs):
  S-latent z (unit variance) = sum of components, then u=Phi(z), S = quantile of the S marginal at u (unif/band/pow/sparse/lowS):
   lr=R:A   rank-R latent factors, variance share A       cl=K:A   K random clusters, block means, share A
   clc=K:A  clusters with double-centred, variance-normalised block matrix (no row/column main effects)
   sym=A    symmetric component (corr(z_ij,z_ji)=A)        ad=A     additive row+column effects, share A
   plant=G:K  +G latent shift on pairs (h_k,h_k+d), 1<=d<=K along the hidden order (after normalisation)
   plantr=G:K same along an independent random order
  R-latent: Rlr Rcl Rsym Rad Rplant (same syntax; Rplant applies -G), cSR=C  corr of R latent with S latent
  OP=pow:K  O=50000*U^K, pin=1+9999*U^K (skewed costs)
gen5.py (proxy v2) = fleet/pxb/gen4.py (by pxb) + pin=FRAC, S=pow:C:K, S=sparse:Z:LO:HI, R=pow... (bb2/pv2 additions).
gen4.py: proxy generator with structural knobs (extends ../../proxy/gen3.py; defaults reproduce gen3's model, not its RNG stream).
usage: gen4.py OUT.txt N M fullFrac rho kappa [key=value ...]
 rho   : unconstrained Smith minimum cost / B
 kappa : cost(hidden order) / B   (hidden order = Smith order with log-normal key noise, bisected to this cost)
keys (default):
 seed=1
 S=unif     unif | band:LO:HI (U(LO,HI)) | beta:K (100*Beta(K,K)) | add:W (W*(a_i+b_j)/2+(1-W)*U(0,100))
            | corr:C (Gaussian copula, corr(S,R)~C) | lowS | sparse
 R=unif     unif | low (U(0,0.21)) | band:LO:HI | beta:K
 Q0=0       1: all Q=0
 OP=unif    unif | logu (log-uniform O in [1,50000], pin in [1,10000]) | corr:C (pin ~ O correlation)
 span=1.0   precedence pairs (a before b in hidden order) with distance d in [1, max(1,span*N)]
 pmode=pairs   pairs | chain:L (paths of L hidden-order-increasing steps, step U(1,span*N))
            | near (d ~ geometric with mean span*N) | layer:K (hidden order cut into blocks of K, edges block t -> t+1)
 wfrac=0.1  windows: l=pos+1-int(U(0,w+1)), r=pos+1+int(U(0,w+1)), w=wfrac*N   (wdist=u2)
 wdist=u2   u2 | exp (one-sided extents exponential with mean w/2) | pow:P (extent = w*U^P, mean w/(P+1))
 npin=0     number of agents pinned (l=r=hidden position), chosen among the non-full ones
 pin=0      same as a fraction of N (npin=round(pin*N)); used when npin is 0
 S=pow:C:K  S = C*U^K (lowS = pow:100:2.5);  S=sparse:Z:LO:HI  S = 0 w.p. Z else U(LO,HI)
 wcen=hid   hid (windows around hidden position) | smith (around Smith rank, then hidden order repaired to fit)
 hnoise=-1  if >=0: use this fixed noise sd instead of bisecting kappa
"""
import sys, numpy as np
from math import erf, sqrt
a=sys.argv; out=a[1]; N=int(a[2]); M=int(a[3]); full=float(a[4]); rho=float(a[5]); kappa=float(a[6])
kw=dict(S='unif',R='unif',Q0='0',span='1.0',seed='1',wfrac='0.1',OP='unif',pmode='pairs',wdist='u2',npin='0',pin='0',wcen='hid',hnoise='-1')
for x in a[7:]: k,v=x.split('=',1); kw[k]=v
if int(kw['npin'])==0 and float(kw['pin'])>0: kw['npin']=str(int(round(float(kw['pin'])*N)))
rng=np.random.default_rng(int(kw['seed'])*7919+N+100003)
def Phi(z): return 0.5*(1+np.vectorize(erf)(np.asarray(z)/sqrt(2)))
L0=int(rng.integers(1,200001))
Q=np.zeros(N) if kw['Q0']=='1' else rng.uniform(0,100,N)
op=kw['OP']
if op=='unif':
    O=rng.integers(0,50001,N); pin=rng.integers(1,10001,N)
elif op=='logu':
    O=np.minimum(50000,np.exp(rng.uniform(0,np.log(50001),N)).astype(np.int64)); pin=np.minimum(10000,np.exp(rng.uniform(0,np.log(10001),N)).astype(np.int64))
elif op.startswith('corr:'):
    c=float(op.split(':')[1]); z1=rng.normal(size=N); z2=c*z1+np.sqrt(1-c*c)*rng.normal(size=N)
    O=(Phi(z1)*50000).astype(np.int64); pin=1+(Phi(z2)*9999).astype(np.int64)
elif op.startswith('pow:'):
    K_=float(op.split(':')[1]); O=(50000*rng.uniform(0,1,N)**K_).astype(np.int64); pin=1+(9999*rng.uniform(0,1,N)**K_).astype(np.int64)
else: raise SystemExit('bad OP')
pout=rng.integers(1,10001,N)
sm=kw['S']; rm=kw['R']
def comp(prefix,shape_n):
    # structured unit-variance Gaussian latent of shape (N,N)
    parts=[];share=0.0
    def get(k): return kw.get(prefix+k)
    if get('lr'):
        Rk,A=get('lr').split(':'); Rk=int(Rk); A=float(A); U_=rng.normal(size=(N,Rk)); W_=rng.normal(size=(N,Rk)); parts.append((A,U_@W_.T/np.sqrt(Rk))); share+=A
    if get('cl'):
        K_,A=get('cl').split(':'); K_=int(K_); A=float(A); c=rng.integers(0,K_,N); Mk=rng.normal(size=(K_,K_)); parts.append((A,Mk[c][:,c])); share+=A
    if get('clc'):
        # pure-interaction clusters: block matrix double-centred and row/column variance-normalised (no additive effects)
        K_,A=get('clc').split(':'); K_=int(K_); A=float(A); c=rng.integers(0,K_,N); Mk=rng.normal(size=(K_,K_))
        for _ in range(20):
            Mk=Mk-Mk.mean(1,keepdims=True); Mk=Mk-Mk.mean(0,keepdims=True)
            Mk=Mk/np.sqrt((Mk**2).mean(1,keepdims=True)); Mk=Mk/np.sqrt((Mk**2).mean(0,keepdims=True))
        parts.append((A,Mk[c][:,c])); share+=A
    if get('clb'):
        # bipartite clusters: independent labels for the predecessor (row) and successor (column) role; block matrix
        # double-centred and variance-normalised -> no main effects and no induced symmetry
        K_,A=get('clb').split(':'); K_=int(K_); A=float(A); c=rng.integers(0,K_,N); d_=rng.integers(0,K_,N); Mk=rng.normal(size=(K_,K_))
        for _ in range(20):
            Mk=Mk-Mk.mean(1,keepdims=True); Mk=Mk-Mk.mean(0,keepdims=True)
            Mk=Mk/np.sqrt((Mk**2).mean(1,keepdims=True)); Mk=Mk/np.sqrt((Mk**2).mean(0,keepdims=True))
        parts.append((A,Mk[c][:,d_])); share+=A
    for key_,cyc in (('clp',True),('cll',False)):
        if get(key_):
            K_,A=get(key_).split(':'); K_=int(K_); A=float(A); c=rng.integers(0,K_,N); Mk=np.zeros((K_,K_))
            for k in range(K_):
                if cyc or k<K_-1: Mk[k,(k+1)%K_]=1.0
            for _ in range(20):
                Mk=Mk-Mk.mean(1,keepdims=True); Mk=Mk-Mk.mean(0,keepdims=True)
                Mk=Mk/np.sqrt((Mk**2).mean(1,keepdims=True)); Mk=Mk/np.sqrt((Mk**2).mean(0,keepdims=True))
            parts.append((A,Mk[c][:,c])); share+=A
    if get('sym'):
        A=float(get('sym')); Y=rng.normal(size=(N,N)); Y=np.triu(Y,1); Y=Y+Y.T; np.fill_diagonal(Y,rng.normal(size=N)); parts.append((A,Y)); share+=A
    if get('ad'):
        A=float(get('ad')); xa=rng.normal(size=N); ya=rng.normal(size=N); parts.append((A,(xa[:,None]+ya[None,:])/np.sqrt(2))); share+=A
    if share>1: raise SystemExit('variance shares > 1')
    z=np.sqrt(1-share)*rng.normal(size=(N,N))
    for A,X in parts: z=z+np.sqrt(A)*X
    return z
zS=comp('',N)
zR=comp('R',N)
if 'cSR' in kw:
    c=float(kw['cSR']); zR=c*zS+np.sqrt(max(0.0,1-c*c))*zR
def Phi2(z):
    from math import erfc
    return 0.5*np.vectorize(erfc)(-z/np.sqrt(2))
def toS(u):
    if sm=='unif': return 100*u
    if sm=='lowS': return 100*u**2.5
    if sm=='sparse': return np.where(u<0.8,0.0,100*(u-0.8)/0.2)
    if sm.startswith('band:'): lo,hi=map(float,sm.split(':')[1:]); return lo+(hi-lo)*u
    if sm.startswith('pow:'): C_,K_=map(float,sm.split(':')[1:]); return C_*u**K_
    if sm.startswith('sparse:'): Z_,lo,hi=map(float,sm.split(':')[1:]); return np.where(u<Z_,0.0,lo+(hi-lo)*(u-Z_)/(1-Z_))
    raise SystemExit('bad S (gen6 supports unif lowS sparse band pow sparse:)')
def toR(u):
    if rm=='unif': return u
    if rm=='low': return 0.21*u
    if rm.startswith('band:'): lo,hi=map(float,rm.split(':')[1:]); return lo+(hi-lo)*u
    raise SystemExit('bad R (gen6 supports unif low band)')
S_lat_shift=np.zeros((N,N)); R_lat_shift=np.zeros((N,N))
PLANT=[]  # filled after the hidden order exists (needs hp); see below
def cost(order):
    o=O[order]; T=L0+np.cumsum(o)-o
    return int(np.sum(pin[order]*T)+np.sum(pout[order]*o))
key=(O+1e-9)/pin
smith=np.argsort(key,kind='stable'); cs=cost(smith); B=int(cs/rho)
z=rng.normal(0,1,N); target=kappa*B
rnd=rng.permutation(N)
def hid(s):
    if s>=49.9: return rnd
    return np.argsort(np.log(key+1e-12)+s*z,kind='stable')
hn=float(kw['hnoise'])
if hn>=0: hp=hid(hn)
elif cost(rnd)<=target: hp=rnd
else:
    lo,hi=0.0,50.0
    for _ in range(50):
        mid=(lo+hi)/2
        if cost(hid(mid))<=target: lo=mid
        else: hi=mid
    hp=hid(lo)
pos=np.empty(N,int); pos[hp]=np.arange(N)
# precedence
E_=set(); spanN=max(1,int(float(kw['span'])*N)); tries=0; pm=kw['pmode']
if pm=='pairs':
    while len(E_)<M and tries<M*50:
        tries+=1; x=int(rng.integers(0,N)); d=int(rng.integers(1,spanN+1)); y=x+d
        if y<N: E_.add((int(hp[x]),int(hp[y])))
elif pm=='near':
    p=1.0/max(1.0,float(kw['span'])*N)
    while len(E_)<M and tries<M*50:
        tries+=1; x=int(rng.integers(0,N)); d=int(rng.geometric(p)); y=x+d
        if y<N: E_.add((int(hp[x]),int(hp[y])))
elif pm.startswith('chain:'):
    L=int(pm.split(':')[1])
    while len(E_)<M and tries<M*50:
        x=int(rng.integers(0,N))
        for _ in range(L):
            tries+=1; d=int(rng.integers(1,spanN+1)); y=x+d
            if y>=N or len(E_)>=M: break
            E_.add((int(hp[x]),int(hp[y]))); x=y
elif pm.startswith('layer:'):
    K=int(pm.split(':')[1])
    while len(E_)<M and tries<M*50:
        tries+=1; x=int(rng.integers(0,N)); t=x//K; y=(t+1)*K+int(rng.integers(0,K))
        if y<N: E_.add((int(hp[x]),int(hp[y])))
else: raise SystemExit('bad pmode')
# windows
w=float(kw['wfrac'])*N; wd=kw['wdist']
l=np.ones(N,int); r=np.full(N,N)
cen=pos.copy()
def ext():
    if wd=='u2': return int(rng.uniform(0,w+1))
    if wd=='exp': return int(rng.exponential(w/2))
    if wd.startswith('pow:'): P=float(wd.split(':')[1]); return int(w*(P+1)/2*rng.uniform()**P)
    raise SystemExit('bad wdist')
isfull=rng.uniform(0,1,N)<full
nonfull=np.flatnonzero(~isfull)
pinned=set(rng.choice(nonfull,size=min(int(kw['npin']),len(nonfull)),replace=False).tolist()) if int(kw['npin'])>0 else set()
for i in range(N):
    if not isfull[i]:
        if i in pinned: l[i]=r[i]=pos[i]+1
        else:
            l[i]=max(1,pos[i]+1-ext()); r[i]=min(N,pos[i]+1+ext())
def plant(spec,order,sign,target):
    G_,K_=spec.split(':'); G_=float(G_); K_=int(K_)
    for d in range(1,K_+1):
        a_=order[:-d]; b_=order[d:]; target[a_,b_]+=sign*G_
if kw.get('plant'): plant(kw['plant'],hp,+1,S_lat_shift)
if kw.get('plantr'): plant(kw['plantr'],rng.permutation(N),+1,S_lat_shift)
if kw.get('Rplant'): plant(kw['Rplant'],hp,-1,R_lat_shift)
def toU(z):
    # rankU=1 (syn): exact empirical-CDF transform, so the S/R marginal is exact even when the latent is non-Gaussian
    # (clp's two-valued block term is strongly skewed; Phi() would distort the marginal). Default: Phi, as in gen6.
    if kw.get('rankU','0')!='1': return Phi2(z)
    f=z.ravel(); r=np.empty(f.size); r[np.argsort(f,kind='stable')]=np.arange(f.size); return ((r+0.5)/f.size).reshape(z.shape)
S=toS(toU(zS+S_lat_shift)); R=toR(toU(zR+R_lat_shift))
S=np.clip(S,0,100); R=np.clip(R,0,1)
np.fill_diagonal(S,0); np.fill_diagonal(R,0)
with open(out,'w') as f:
    f.write(f"{N} {L0} {B}\n")
    for i in range(N): f.write(f"{Q[i]:.3f} {O[i]} {pin[i]} {pout[i]}\n")
    np.savetxt(f,S,fmt='%.3f'); np.savetxt(f,R,fmt='%.3f')
    f.write(f"{len(E_)}\n")
    for u,v in sorted(E_): f.write(f"{u+1} {v+1}\n")
    for i in range(N): f.write(f"{l[i]} {r[i]}\n")
mw=np.mean(r-l+1)/N
print(out,'smith/B=%.4f hidden/B=%.4f M=%d meanW/N=%.3f full=%.3f pinned=%d meanS=%.2f meanR=%.3f'%(cs/B,cost(hp)/B,len(E_),mw,np.mean((l==1)&(r==N)),int(np.sum(l==r)),S.sum()/(N*(N-1)),R.sum()/(N*(N-1))))
