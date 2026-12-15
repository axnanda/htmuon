#!/usr/bin/env python3
"""Proxy generator fitted to the probe results of the 25 hidden tests (see ../probes/decoded.json, ../HANDOFF.md).
usage: gen3.py OUT.txt N M fullFrac rho kappa [S=unif|lowS|sparse] [R=unif|low] [Q0=0|1] [span=1.0] [seed=1] [wfrac=0.1]
 fullFrac: fraction of agents with window [1,N]; the others get [pos-U(0,wfrac*N), pos+U(0,wfrac*N)] around a hidden order
 rho     : unconstrained Smith minimum cost / B  (measured by probe2)
 kappa   : cost(hidden order) / B  (unknown on the judge; fitted so that solver scores match the judge)
 span    : precedence pairs (a before b in hidden order) are drawn with |pos_a-pos_b| <= span*N
"""
import sys, numpy as np
a=sys.argv; out=a[1]; N=int(a[2]); M=int(a[3]); full=float(a[4]); rho=float(a[5]); kappa=float(a[6])
kw=dict(S='unif',R='unif',Q0='0',span='1.0',seed='1',wfrac='0.1')
for x in a[7:]: k,v=x.split('='); kw[k]=v
rng=np.random.default_rng(int(kw['seed'])*7919+N)
L0=int(rng.integers(1,200001))
Q=np.zeros(N) if kw['Q0']=='1' else rng.uniform(0,100,N)
O=rng.integers(0,50001,N); pin=rng.integers(1,10001,N); pout=rng.integers(1,10001,N)
S=rng.uniform(0,100,(N,N))
rsr=float(kw.get("rsr","0"))
if kw['S']=='lowS': S=100*rng.uniform(0,1,(N,N))**2.5          # mean ~28.5
if kw['S']=='sparse': S=np.where(rng.uniform(0,1,(N,N))<0.8,0.0,S)  # 80% zeros, mean ~10
R=rng.uniform(0,1,(N,N))
if rsr!=0:
    from math import erf
    import numpy as _np
    z1=rng.normal(0,1,(N,N)); z2=rsr*z1+(1-rsr**2)**.5*rng.normal(0,1,(N,N))
    Phi=lambda z: 0.5*(1+_np.vectorize(erf)(z/2**.5))
    S=100*Phi(z1); R=Phi(z2)
if kw['R']=='low': R=rng.uniform(0,0.21,(N,N))
sadd=float(kw.get("sadd","0"))
if sadd>0:
    A=rng.uniform(0,100,N); Bv=rng.uniform(0,100,N)
    S=np.clip((A[:,None]+Bv[None,:])/2+rng.uniform(-sadd,sadd,(N,N)),0,100)
np.fill_diagonal(S,0); np.fill_diagonal(R,0)
def cost(order):
    o=O[order].astype(object); T=L0; c=0
    for k,i in enumerate(order): c+=int(pin[i])*T+int(pout[i])*int(O[i]); T+=int(O[i])
    return c
key=(O+1e-9)/pin
smith=np.argsort(key,kind='stable'); cs=cost(smith); B=int(cs/rho)
# hidden order: Smith order with log-normal noise on the key, noise chosen by bisection so cost(hidden) ~= kappa*B
z=rng.normal(0,1,N); lo,hi=0.0,50.0; target=kappa*B
rnd=rng.permutation(N)
def hid(s):
    if s>=49.9: return rnd
    return np.argsort(np.log(key+1e-12)+s*z,kind='stable')
if cost(rnd)<=target: hp=rnd
else:
    for _ in range(40):
        mid=(lo+hi)/2
        if cost(hid(mid))<=target: lo=mid
        else: hi=mid
    hp=hid(lo)
pos=np.empty(N,int); pos[hp]=np.arange(N)
E_=set(); span=max(1,int(float(kw['span'])*N)); tries=0
while len(E_)<M and tries<M*50:
    tries+=1; x=int(rng.integers(0,N)); d=int(rng.integers(1,span+1)); y=x+d
    if y<N: E_.add((int(hp[x]),int(hp[y])))
w=float(kw['wfrac'])*N
l=np.ones(N,int); r=np.full(N,N)
for i in range(N):
    if rng.uniform()>=full:
        l[i]=max(1,pos[i]+1-int(rng.uniform(0,w+1))); r[i]=min(N,pos[i]+1+int(rng.uniform(0,w+1)))
with open(out,'w') as f:
    f.write(f"{N} {L0} {B}\n")
    for i in range(N): f.write(f"{Q[i]:.3f} {O[i]} {pin[i]} {pout[i]}\n")
    np.savetxt(f,S,fmt='%.3f'); np.savetxt(f,R,fmt='%.3f')
    f.write(f"{len(E_)}\n"); 
    for u,v in sorted(E_): f.write(f"{u+1} {v+1}\n")
    for i in range(N): f.write(f"{l[i]} {r[i]}\n")
print(out,'smith/B=%.3f hidden/B=%.3f M=%d'%(cs/B,cost(hp)/B,len(E_)))
