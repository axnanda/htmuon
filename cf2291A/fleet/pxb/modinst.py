#!/usr/bin/env python3
"""modinst.py IN OUT MODE : MODE=costonly (S=R=0 -> solver minimises cost under constraints)
                           | nocost (B=1e15 -> cost term ~0, budget irrelevant; max quality under constraints)
                           | nocons (remove precedence and windows) | nowin (remove windows) | noprec (remove precedence)"""
import sys
inp,out,mode=sys.argv[1:4]
tok=open(inp).read().split(); p=0
def nxt(k=1):
    global p; r=tok[p:p+k]; p+=k; return r
N,L0,B=nxt(3); n=int(N)
agents=[nxt(4) for _ in range(n)]
S=nxt(n*n); R=nxt(n*n); m=int(nxt()[0]); E=[nxt(2) for _ in range(m)]; W=[nxt(2) for _ in range(n)]
if mode=='costonly':
    S=['0']*(n*n); R=['0']*(n*n)
elif mode=='nocost': B='1000000000000000'
elif mode=='nocons': E=[]; W=[['1',str(n)]]*n
elif mode=='nowin': W=[['1',str(n)]]*n
elif mode=='noprec': E=[]
else: raise SystemExit('bad mode')
with open(out,'w') as f:
    f.write(f"{N} {L0} {B}\n")
    for a in agents: f.write(' '.join(a)+'\n')
    for i in range(n): f.write(' '.join(S[i*n:(i+1)*n])+'\n')
    for i in range(n): f.write(' '.join(R[i*n:(i+1)*n])+'\n')
    f.write(f"{len(E)}\n")
    for e in E: f.write(' '.join(e)+'\n')
    for w in W: f.write(' '.join(w)+'\n')
