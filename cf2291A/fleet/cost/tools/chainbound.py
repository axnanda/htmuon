#!/usr/bin/env python3
# How much of the cost excess could ideal chain reordering remove?  Chains = maximal runs of the solution after cutting the
# k weakest edges (by V); blocks are then put in block-Smith order (sum O / sum pin), internal order kept, junctions and
# constraints ignored -> an upper bound on the cost reduction any chain-level move can achieve.
import sys,numpy as np,math
sys.path.insert(0,'/home/user/htmuon/cf2291A/fleet/cost/tools')
from inst import load,cost,score
d=load(sys.argv[1]); n=d['n']; O=d['O'];P=d['pin']
smith=list(np.argsort((O+1e-9)/P,kind='stable')); cs=cost(d,smith)
for f in sys.argv[2:]:
    order=[int(x)-1 for x in open(f).read().split()]
    sc,G,E,C=score(d,order); QG=d['Q'].sum()+G
    V=d['S']/QG-0.002*d['R']
    ev=np.array([V[order[k],order[k+1]] for k in range(n-1)])
    print(f.split('/')[-1],'excess/B %.5f'%((C-cs)/d['B']))
    for k in [0,10,40,80,160,320]:
        cut=set(np.argsort(ev)[:k]); ch=[];cur=[order[0]]
        for t in range(n-1):
            if t in cut: ch.append(cur);cur=[order[t+1]]
            else: cur.append(order[t+1])
        ch.append(cur)
        ch.sort(key=lambda c: sum(O[c])/max(1,sum(P[c])))
        no=[a for c in ch for a in c]
        print('  k=%3d blocks=%3d mean len %5.1f: remaining excess/B %.5f (%.0f%% of excess removable)'%(k,len(ch),n/len(ch),(cost(d,no)-cs)/d['B'],100*(C-cost(d,no))/max(1,C-cs)))
