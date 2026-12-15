#!/usr/bin/env python3
# deficit.py INST ORDER... : per solution edge (u,v): deficit = (rowTop8(u)+colTop8(v))/2 - V(u,v), in units of the
# annealer's base temperature scale; prints quantiles and the share of edges with deficit above thresholds.
import sys,numpy as np
sys.path.insert(0,'/home/user/htmuon/cf2291A/fleet/gls/tools')
from inst import load,score
d=load(sys.argv[1]); n=d['n']; S=d['S'];R=d['R'];Qs=d['Q'].sum()
for f in sys.argv[2:]:
    order=[int(x)-1 for x in open(f).read().split()]
    sc,G,E,C=score(d,order)
    QG=Qs+G
    off=~np.eye(n,dtype=bool)
    s=S[off];r=R[off]
    vS=max(np.mean(np.abs(s-s.mean())),0.75*s.std()); vR=max(np.mean(np.abs(r-r.mean())),0.75*r.std())
    ub=S.max(1).sum(); den=max(QG,0.5*(Qs+ub)); base=vS/den+0.002*vR
    V=S/QG-0.002*R; np.fill_diagonal(V,-1e9)
    rt=np.sort(V,1)[:,-8:].mean(1); ct=np.sort(V,0)[-8:,:].mean(0)
    dd=np.array([((rt[order[k]]+ct[order[k+1]])/2-V[order[k],order[k+1]])/base for k in range(n-1)])
    q=np.percentile(dd,[10,25,50,75,90,95])
    print('%-22s base %.2e  deficit/base quantiles 10/25/50/75/90/95: %s  share>0.25 %.2f >0.5 %.2f >1 %.2f'%(f.split('/')[-1][:22],base,' '.join('%.2f'%x for x in q),(dd>0.25).mean(),(dd>0.5).mean(),(dd>1).mean()))
