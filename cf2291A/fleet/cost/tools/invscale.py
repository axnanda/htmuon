#!/usr/bin/env python3
# cost excess over the Smith minimum, decomposed by the position distance of inverted pairs
# usage: invscale.py INST ORDER [ORDER2 ...]
import sys,numpy as np
sys.path.insert(0,'/home/user/htmuon/cf2291A/fleet/cost/tools')
from inst import load,cost
d=load(sys.argv[1]); n=d['n']; O=d['O'].astype(np.float64); P=d['pin'].astype(np.float64); B=d['B']
key=O/P
bins=[1,2,4,8,16,32,64,128,256,512]
smith=list(np.argsort((d['O']+1e-9)/d['pin'],kind='stable'))
cs=cost(d,smith)
print('bins(max dist):',bins)
for f in sys.argv[2:]:
    order=np.array([int(x)-1 for x in open(f).read().split()])
    # pair (a at pos u, b at pos v>u): inversion weight w = O_a P_b - O_b P_a if > 0
    Oa=O[order];Pa=P[order]
    M=np.outer(Oa,Pa); W=M-M.T  # W[u,v]=O[a_u]*P[a_v]-O[a_v]*P[a_u]
    W=np.triu(W,1); W[W<0]=0
    u,v=np.nonzero(W)
    dist=v-u; w=W[u,v]
    tot=w.sum()
    ex=(cost(d,list(order))-cs)
    hist=[]
    lo=0
    for b in bins:
        m=(dist>lo)&(dist<=b); hist.append(w[m].sum()/B); lo=b
    print('%s: excess/B=%.5f (check %.5f)  by dist:'%(f.split('/')[-1],tot/B,ex/B),' '.join('%.4f'%h for h in hist))
    # cumulative share
    c=np.cumsum(hist)/max(1e-12,sum(hist)); print('   cum share:',' '.join('%.2f'%x for x in c))
