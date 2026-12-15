#!/usr/bin/env python3
# cmpsol.py INSTANCE SOL_A SOL_B ... : pairwise comparison of solutions of a pinned instance:
# agents in a different compartment (between raw pins), shared edges, mean |position difference|
import sys, itertools
f=open(sys.argv[1]).read().split(); n=int(f[0])
w=f[-2*n:]; lo=list(map(int,w[0::2])); hi=list(map(int,w[1::2]))
pinpos=sorted(lo[i] for i in range(n) if lo[i]==hi[i])
def comp(x): return sum(1 for q in pinpos if q<x)
sols={}
for path in sys.argv[2:]:
    o=list(map(int,open(path).read().split())); pos={a:k+1 for k,a in enumerate(o)}
    sols[path]=(o,pos,{(o[k],o[k+1]) for k in range(n-1)})
print('pins:',len(pinpos),'compartments:',len(pinpos)+1)
for (pa,(oa,pa_,ea)),(pb,(ob,pb_,eb)) in itertools.combinations(sols.items(),2):
    dc=sum(1 for a in range(1,n+1) if comp(pa_[a])!=comp(pb_[a]))
    disp=sum(abs(pa_[a]-pb_[a]) for a in range(1,n+1))/n
    print('%s vs %s: diff-compartment agents %d (%.1f%%), shared edges %d (%.1f%%), mean |dpos| %.1f'%(pa.split('/')[-1],pb.split('/')[-1],dc,100*dc/n,len(ea&eb),100*len(ea&eb)/(n-1),disp))
