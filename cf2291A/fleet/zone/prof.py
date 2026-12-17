#!/usr/bin/env python3
"""prof.py INST OUT_A OUT_B [W]: where do two orders of the same instance differ in quality?
Local score density along positions (linearised objective, units of the log score):
  edge term at x (edge x->x+1): S/(Q+G_A) - 0.002 R
  cost: C = const + sum_{h<k} O[pi_h] pin[pi_k]; excess over the Smith order = sum over inverted pairs of
        (O_i pin_j - O_j pin_i)/B, attributed half to each agent's position.
Reports: exact scores, displacement stats, shared edges, and window (width W, stride W/2) differences B-A:
  mean, sd, share of the total in the top-K windows, and the K worst windows of A relative to B."""
import sys, numpy as np
def rd(path):
    t=open(path).read().split(); it=iter(t)
    n=int(next(it)); L0=int(next(it)); B=int(next(it))
    Q=np.zeros(n); O=np.zeros(n,dtype=np.int64); PI=np.zeros(n,dtype=np.int64); PO=np.zeros(n,dtype=np.int64)
    for i in range(n): Q[i]=float(next(it)); O[i]=int(next(it)); PI[i]=int(next(it)); PO[i]=int(next(it))
    S=np.array([float(next(it)) for _ in range(n*n)]).reshape(n,n)
    R=np.array([float(next(it)) for _ in range(n*n)]).reshape(n,n)
    return n,L0,B,Q,O,PI,PO,S,R
def rdo(path,n): return np.array([int(x)-1 for x in open(path).read().split()][:n])
def score(inst,p):
    n,L0,B,Q,O,PI,PO,S,R=inst
    G=S[p[:-1],p[1:]].sum(); E=R[p[:-1],p[1:]].sum()
    T=L0+np.concatenate([[0],np.cumsum(O[p])[:-1]])
    C=(PI[p]*T).sum()+(PO[p]*O[p]).sum()
    return np.log(Q.sum()+G)-C/B-0.002*E, G, E, C
def density(inst,p,qg):
    n,L0,B,Q,O,PI,PO,S,R=inst
    d=np.zeros(n)
    e=S[p[:-1],p[1:]]/qg-0.002*R[p[:-1],p[1:]]
    d[:-1]+=0.5*e; d[1:]+=0.5*e
    # inversion excess: pairs h<k with O[ph]*PI[pk] > O[pk]*PI[ph]
    Op=O[p].astype(np.float64); Pp=PI[p].astype(np.float64)
    M=np.outer(Op,Pp)-np.outer(Pp,Op)   # M[h,k]=O_h pin_k - O_k pin_h
    M=np.triu(M,1); M[M<0]=0
    exc=(M.sum(axis=1)+M.sum(axis=0))*0.5/B
    d-=exc
    return d,M.sum()/B
def main():
    inst=rd(sys.argv[1]); n=inst[0]
    A=rdo(sys.argv[2],n); Bo=rdo(sys.argv[3],n); W=int(sys.argv[4]) if len(sys.argv)>4 else 50
    fA,GA,EA,CA=score(inst,A); fB,GB,EB,CB=score(inst,Bo)
    Qs=inst[3].sum()
    print(f"A: F={fA:.6f} G={GA:.1f} E={EA:.2f} C/B={CA/inst[2]:.5f}")
    print(f"B: F={fB:.6f} G={GB:.1f} E={EB:.2f} C/B={CB/inst[2]:.5f}   B-A = {100*(fB-fA):+.3f}%")
    posA=np.empty(n,int); posA[A]=np.arange(n); posB=np.empty(n,int); posB[Bo]=np.arange(n)
    disp=np.abs(posA-posB)
    print(f"displacement |posA-posB|: median {np.median(disp):.0f} mean {disp.mean():.1f} p90 {np.percentile(disp,90):.0f} max {disp.max()}")
    eA=set(zip(A[:-1],A[1:])); eB=set(zip(Bo[:-1],Bo[1:]))
    print(f"shared edges {len(eA&eB)}/{n-1} = {len(eA&eB)/(n-1):.3f}")
    qg=Qs+0.5*(GA+GB)
    dA,xA=density(inst,A,qg); dB,xB=density(inst,Bo,qg)
    print(f"inversion excess/B: A {xA:.5f} B {xB:.5f}; linearised total B-A {100*(dB.sum()-dA.sum()):+.3f}%")
    # windows by position
    st=max(1,W//2); wins=[(a,min(n,a+W)) for a in range(0,n-W//2,st)]
    D=np.array([dB[a:b].sum()-dA[a:b].sum() for a,b in wins])*100
    print(f"windows W={W} stride {st}: {len(wins)}; diff B-A per window mean {D.mean():+.4f}% sd {D.std():.4f}%  (#pos {np.sum(D>0)}, #neg {np.sum(D<0)})")
    # non-overlapping windows for shares
    nw=[(a,min(n,a+W)) for a in range(0,n,W)]
    Dn=np.array([dB[a:b].sum()-dA[a:b].sum() for a,b in nw])*100
    tot=Dn.sum(); srt=np.sort(Dn)[::-1]
    sh=" ".join(f"top{k}={srt[:k].sum():+.3f}" for k in (1,2,3,5) if k<=len(srt))
    print(f"non-overlapping W={W}: total {tot:+.3f}%  {sh}  positive-sum {srt[srt>0].sum():+.3f}%  negative-sum {srt[srt<0].sum():+.3f}%")
    print("per window (start: B-A %):", " ".join(f"{a}:{d:+.3f}" for (a,b),d in zip(nw,Dn)))
main()
