#!/usr/bin/env python3
# freeze.py INSTANCE SOLUTION OUT : restrict every agent's window to the compartment (between raw pins) it occupies in SOLUTION
import sys
lines=open(sys.argv[1]).read().split('\n')
toks=open(sys.argv[1]).read().split(); n=int(toks[0])
w=toks[-2*n:]; lo=list(map(int,w[0::2])); hi=list(map(int,w[1::2]))
pins=sorted(lo[i] for i in range(n) if lo[i]==hi[i])
o=list(map(int,open(sys.argv[2]).read().split())); pos={a:k+1 for k,a in enumerate(o)}
import bisect
nl=[]
for i in range(n):
    if lo[i]==hi[i]: nl.append(f"{lo[i]} {hi[i]}"); continue
    x=pos[i+1]; c=bisect.bisect_left(pins,x)
    a=(pins[c-1]+1) if c>0 else 1; b=(pins[c]-1) if c<len(pins) else n
    l2=max(lo[i],a); r2=min(hi[i],b); assert l2<=x<=r2
    nl.append(f"{l2} {r2}")
# windows are the last n non-empty lines
body=[l for l in lines if l.strip()!='']
out=body[:-n]+nl
open(sys.argv[3],'w').write('\n'.join(out)+'\n')
