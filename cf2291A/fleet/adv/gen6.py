#!/usr/bin/env python3
"""gen5.py (proxy v2) = fleet/pxb/gen4.py (by pxb) + pin=FRAC, S=pow:C:K, S=sparse:Z:LO:HI, R=pow... (bb2/pv2 additions).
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
kw=dict(S='unif',R='unif',Q0='0',span='1.0',seed='1',wfrac='0.1',OP='unif',pmode='pairs',wdist='u2',npin='0',pin='0',wcen='hid',hnoise='-1',plant='0',plantS='90:100',plantR='0:0.05',hid='',chainK='0')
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
else: raise SystemExit('bad OP')
pout=rng.integers(1,10001,N)
sm=kw['S']
R=rng.uniform(0,1,(N,N))
if sm=='unif': S=rng.uniform(0,100,(N,N))
elif sm=='lowS': S=100*rng.uniform(0,1,(N,N))**2.5
elif sm=='sparse': S=rng.uniform(0,100,(N,N)); S=np.where(rng.uniform(0,1,(N,N))<0.8,0.0,S)
elif sm.startswith('band:'): lo,hi=map(float,sm.split(':')[1:]); S=rng.uniform(lo,hi,(N,N))
elif sm.startswith('pow:'): C_,K_=map(float,sm.split(':')[1:]); S=C_*rng.uniform(0,1,(N,N))**K_
elif sm.startswith('sparse:'): Z_,lo,hi=map(float,sm.split(':')[1:]); S=rng.uniform(lo,hi,(N,N)); S=np.where(rng.uniform(0,1,(N,N))<Z_,0.0,S)
elif sm.startswith('beta:'): k=float(sm.split(':')[1]); S=100*rng.beta(k,k,(N,N))
elif sm.startswith('add:'):
    w=float(sm.split(':')[1]); av=rng.uniform(0,100,N); bv=rng.uniform(0,100,N)
    S=w*(av[:,None]+bv[None,:])/2+(1-w)*rng.uniform(0,100,(N,N))
elif sm.startswith('corr:'):
    c=float(sm.split(':')[1]); z1=rng.normal(size=(N,N)); z2=c*z1+np.sqrt(1-c*c)*rng.normal(size=(N,N))
    S=100*Phi(z1); R=Phi(z2)
else: raise SystemExit('bad S')
if kw['R']=='low': R=rng.uniform(0,0.21,(N,N))
elif kw['R'].startswith('band:'): rl,rh=map(float,kw['R'].split(':')[1:]); R=rng.uniform(rl,rh,(N,N))
elif kw['R'].startswith('add:'):
    rw=float(kw['R'].split(':')[1]); ra=rng.uniform(0,1,N); rb=rng.uniform(0,1,N); R=rw*(ra[:,None]+rb[None,:])/2+(1-rw)*rng.uniform(0,1,(N,N))
elif kw['R'].startswith('beta:'): rk=float(kw['R'].split(':')[1]); R=rng.beta(rk,rk,(N,N))
S=np.clip(S,0,100); R=np.clip(R,0,1)
np.fill_diagonal(S,0); np.fill_diagonal(R,0)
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
if float(kw['plant'])>0:  # planted good path along the hidden order on a fraction of hidden edges
    fr=float(kw['plant']); psl,psh=map(float,kw['plantS'].split(':')); prl,prh=map(float,kw['plantR'].split(':'))
    for k in range(N-1):
        if rng.uniform()<fr: S[hp[k],hp[k+1]]=rng.uniform(psl,psh); R[hp[k],hp[k+1]]=rng.uniform(prl,prh)
if kw['hid']:
    open(kw['hid'],'w').write(' '.join(str(int(x)+1) for x in hp)+'\n')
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
elif pm.startswith('wchain:'):
    W=int(pm.split(':')[1]); cid=rng.integers(0,W,N); chains=[[int(hp[x]) for x in range(N) if cid[x]==c] for c in range(W)]
    K=1
    while True:
        E_=set()
        for ch in chains:
            for i in range(len(ch)):
                for j in range(i+1,min(len(ch),i+1+K)): E_.add((ch[i],ch[j]))
        if len(E_)>=M or K>N: break
        K+=1
    E_=set(list(sorted(E_,key=lambda e:(pos[e[1]]-pos[e[0]])))[:M]) if len(E_)>M else E_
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
with open(out,'w') as f:
    f.write(f"{N} {L0} {B}\n")
    for i in range(N): f.write(f"{Q[i]:.3f} {O[i]} {pin[i]} {pout[i]}\n")
    np.savetxt(f,S,fmt='%.3f'); np.savetxt(f,R,fmt='%.3f')
    f.write(f"{len(E_)}\n")
    for u,v in sorted(E_): f.write(f"{u+1} {v+1}\n")
    for i in range(N): f.write(f"{l[i]} {r[i]}\n")
mw=np.mean(r-l+1)/N
print(out,'smith/B=%.4f hidden/B=%.4f M=%d meanW/N=%.3f full=%.3f pinned=%d meanS=%.2f meanR=%.3f'%(cs/B,cost(hp)/B,len(E_),mw,np.mean((l==1)&(r==N)),int(np.sum(l==r)),S.sum()/(N*(N-1)),R.sum()/(N*(N-1))))
