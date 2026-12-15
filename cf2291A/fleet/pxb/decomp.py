#!/usr/bin/env python3
"""decomp.py INST OUT_actual OUT_nocost OUT_costonly : optimistic bound 100*max(quality)*exp(-min cost/B)
quality = (Q+G)/U*exp(-0.002E) evaluated on the real instance; min cost from the cost-only run, floored by Smith."""
import sys, math, functools
inst,oa,onc,oco=sys.argv[1:5]
tok=open(inst).read().split(); n=int(tok[0]); L0=int(tok[1]); B=int(tok[2])
Q=[float(tok[3+4*i]) for i in range(n)]; O=[int(tok[4+4*i]) for i in range(n)]; P=[int(tok[5+4*i]) for i in range(n)]; PO=[int(tok[6+4*i]) for i in range(n)]
off=3+4*n; S=tok[off:off+n*n]; R=tok[off+n*n:off+2*n*n]
U=sum(Q)+100*(n-1)
def ev(f):
    o=[int(x)-1 for x in open(f).read().split()]
    G=sum(float(S[o[k]*n+o[k+1]]) for k in range(n-1)); E=sum(float(R[o[k]*n+o[k+1]]) for k in range(n-1))
    T=L0; C=0
    for a in o: C+=P[a]*T+PO[a]*O[a]; T+=O[a]
    return (sum(Q)+G)/U*math.exp(-0.002*E), C/B
qa,ca=ev(oa); qn,cn=ev(onc); qc,cc=ev(oco)
sm=sorted(range(n),key=functools.cmp_to_key(lambda a,b:(O[a]*P[b]>O[b]*P[a])-(O[a]*P[b]<O[b]*P[a])))
T=L0; Cs=0
for a in sm: Cs+=P[a]*T+PO[a]*O[a]; T+=O[a]
print(f"actual {100*qa*math.exp(-ca):.3f} (qual {qa:.4f} C/B {ca:.4f}) | nocost qual {qn:.4f} | costonly C/B {cc:.4f} Smith {Cs/B:.4f} |"
      f" bound(max qual, min cost) {100*max(qa,qn)*math.exp(-cc):.3f} (+{100*(max(qa,qn)*math.exp(-cc)/(qa*math.exp(-ca))-1):.2f}%)"
      f" | with Smith floor {100*max(qa,qn)*math.exp(-Cs/B):.3f}")
