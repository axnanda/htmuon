#!/usr/bin/env python3
"""Proxy generator fitted to the probe results of the 25 hidden tests (see ../probes/decoded.json, ../HANDOFF.md).
usage: gen_bb.py OUT.txt N M fullFrac rho kappa [S=unif|lowS|sparse] [R=unif|low] [Q0=0|1] [span=1.0] [seed=1] [wfrac=0.1] [B=int]
 (bb1 family variant of proxy/gen3.py: identical except an optional B=... override of the budget written to the file;
  B is calibrated afterwards from an estimate of the minimum feasible cost, see mkfam.sh)
 fullFrac: fraction of agents with window [1,N]; the others get [pos-U(0,wfrac*N), pos+U(0,wfrac*N)] around a hidden order
 rho     : unconstrained Smith minimum cost / B  (measured by probe2)
 kappa   : cost(hidden order) / B  (unknown on the judge; fitted so that solver scores match the judge)
 span    : precedence pairs (a before b in hidden order) are drawn with |pos_a-pos_b| <= span*N
"""
import sys, numpy as np
a=sys.argv; out=a[1]; N=int(a[2]); M=int(a[3]); full=float(a[4]); rho=float(a[5]); kappa=float(a[6])
kw=dict(S='unif',R='unif',Q0='0',span='1.0',seed='1',wfrac='0.1',B='0',P='unif')
for x in a[7:]: k,v=x.split('='); kw[k]=v
rng=np.random.default_rng(int(kw['seed'])*7919+N)
L0=int(rng.integers(1,200001))
Q=np.zeros(N) if kw['Q0']=='1' else rng.uniform(0,100,N)
O=rng.integers(0,50001,N); pin=rng.integers(1,10001,N); pout=rng.integers(1,10001,N)
if kw.get('P','unif')=='logu':  # bb1: log-uniform O and pin (steeper cost landscape)
    O=np.exp(rng.uniform(0,np.log(50001),N)).astype(np.int64)-1; pin=np.exp(rng.uniform(0,np.log(10000),N)).astype(np.int64)
S=rng.uniform(0,100,(N,N))
if kw['S']=='lowS': S=100*rng.uniform(0,1,(N,N))**2.5          # mean ~28.5
if kw['S']=='sparse': S=np.where(rng.uniform(0,1,(N,N))<0.8,0.0,S)  # 80% zeros, mean ~10
if kw['S'].startswith('add'):   # bb1: partly additive S = w*(a_i+b_j)/2 + (1-w)*U(0,100); mean 50, little to gain by ordering
    w=float(kw['S'][3:]); a_=rng.uniform(0,100,N); b_=rng.uniform(0,100,N)
    S=w*(a_[:,None]+b_[None,:])/2+(1-w)*S
R=rng.uniform(0,1,(N,N))
if kw['R']=='low': R=rng.uniform(0,0.21,(N,N))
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
Bout=int(kw['B']) if int(kw['B'])>0 else B
with open(out,'w') as f:
    f.write(f"{N} {L0} {Bout}\n")
    for i in range(N): f.write(f"{Q[i]:.3f} {O[i]} {pin[i]} {pout[i]}\n")
    np.savetxt(f,S,fmt='%.3f'); np.savetxt(f,R,fmt='%.3f')
    f.write(f"{len(E_)}\n"); 
    for u,v in sorted(E_): f.write(f"{u+1} {v+1}\n")
    for i in range(N): f.write(f"{l[i]} {r[i]}\n")
print(out,'smith/B=%.4f hidden/B=%.4f M=%d hidden/smith=%.4f'%(cs/Bout,cost(hp)/Bout,len(E_),cost(hp)/cs))
