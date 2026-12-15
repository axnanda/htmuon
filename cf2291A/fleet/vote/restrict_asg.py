#!/usr/bin/env python3
# restrict.py INSTANCE SOLUTION OUT MODE PARAM
#   MODE pm  PARAM k : window of agent i cut to [pos_ref(i)-k, pos_ref(i)+k]
#   MODE dec PARAM d : window cut to the band (of d equal bands) containing pos_ref(i)
# (intersected with the original window; the reference order stays feasible)
import sys
src,sol,out,mode,par=sys.argv[1],sys.argv[2],sys.argv[3],sys.argv[4],float(sys.argv[5])
lines=[l for l in open(src).read().split('\n') if l.strip()!='']
toks=open(src).read().split(); n=int(toks[0])
w=toks[-2*n:]; lo=list(map(int,w[0::2])); hi=list(map(int,w[1::2]))
o=list(map(int,open(sol).read().split())); pos={a:k+1 for k,a in enumerate(o)}
nl=[]
for i in range(n):
    x=pos[i+1]
    if mode=='pm': a,b=x-int(par),x+int(par)
    else:
        d=int(par); band=0
        while (band+1)*n//d < x: band+=1
        a=band*n//d+1; b=(band+1)*n//d
    l2=max(lo[i],a,1); r2=min(hi[i],b,n); assert l2<=x<=r2
    nl.append(f"{l2} {r2}")
open(out,'w').write('\n'.join(lines[:-n]+nl)+'\n')
