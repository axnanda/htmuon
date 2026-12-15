#!/usr/bin/env python3
"""edgerank.py INST OUT : how the solution's edges rank in each agent's candidate lists (by w=S/(Q+G)-0.002R),
displacement from the Smith order, C/B, S/e, R/e."""
import sys, numpy as np, functools
inst,out=sys.argv[1:3]
tok=open(inst).read().split(); n=int(tok[0]); L0=int(tok[1]); B=int(tok[2])
A=np.array(tok[3:3+4*n],dtype=float).reshape(n,4); Q=A[:,0]; O=A[:,1].astype(np.int64); P=A[:,2].astype(np.int64); PO=A[:,3].astype(np.int64)
S=np.array(tok[3+4*n:3+4*n+n*n],dtype=float).reshape(n,n); R=np.array(tok[3+4*n+n*n:3+4*n+2*n*n],dtype=float).reshape(n,n)
o=np.array([int(x)-1 for x in open(out).read().split()])
G=S[o[:-1],o[1:]].sum(); E=R[o[:-1],o[1:]].sum()
w=S/(Q.sum()+G)-0.002*R; np.fill_diagonal(w,-1e9)
# rank of v in u's successor list and of u in v's predecessor list
rs=np.argsort(np.argsort(-w,axis=1),axis=1); rp=np.argsort(np.argsort(-w,axis=0),axis=0)
r1=rs[o[:-1],o[1:]]; r2=rp[o[:-1],o[1:]]; rm=np.minimum(r1,r2)
key=O/P; sm=np.argsort(key,kind='stable'); rk=np.empty(n,int); rk[sm]=np.arange(n); pos=np.empty(n,int); pos[o]=np.arange(n)
T=L0+np.cumsum(O[o])-O[o]; C=int(np.sum(P[o]*T)+np.sum(PO[o]*O[o]))
Ts=L0+np.cumsum(O[sm])-O[sm]; Cs=int(np.sum(P[sm]*Ts)+np.sum(PO[sm]*O[sm]))
def frac(r): return ' '.join(f'{np.mean(r<k):.2f}' for k in (1,2,4,8,16,32,64))
name=out.split('/')[-1]
print(f"{name}: S/e {G/(n-1):.1f} R/e {E/(n-1):.3f} C/B {C/B:.4f} Smith/B {Cs/B:.4f} | succ-rank<k(1,2,4,8,16,32,64): {frac(r1)} | min-rank: {frac(rm)} | disp mean {np.mean(np.abs(pos-rk)):.1f} p90 {np.percentile(np.abs(pos-rk),90):.0f}")
