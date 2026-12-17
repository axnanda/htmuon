#!/usr/bin/env python3
"""final_tables.py: step-1 tables for RESULT.md from out/short and out/long (all long orders per instance)."""
import sys,os,itertools,numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from ana import *
from cmp import orders,pair
from agents import excess_cost_per_agent
print('| instance | long runs (CPU s) | dF % | pairing | cost | risk | excess cost/B long / short | edge overlap LL / LS / SS | >20 apart LL / LS / SS |')
print('|---|---|---|---|---|---|---|---|---|')
fam_acc={}
for fam in ['p01','p11','p24','p16']:
    for s in [1,2,3]:
        I=load(f'inst/{fam}_s{s}.txt'); od=orders(fam,s)
        L=[(t,o) for t,o in od if t[0]=='L']; S=[(t,o) for t,o in od if t[0]=='S']
        if not L: continue
        LS=[pair(I,a[1],b[1]) for a in L for b in S]
        LL=[pair(I,a[1],b[1]) for a,b in itertools.combinations(L,2)]
        SS=[pair(I,a[1],b[1]) for a,b in itertools.combinations(S,2)]
        m=lambda rs,k: np.mean([r[k] for r in rs]) if rs else float('nan')
        exL=np.mean([excess_cost_per_agent(I,o).sum() for t,o in L]); exS=np.mean([excess_cost_per_agent(I,o).sum() for t,o in S])
        fam_acc.setdefault(fam,[]).append([m(LS,'dF'),m(LS,'dG'),m(LS,'dC'),m(LS,'dE')])
        cpu={'s2':'600, 450' }
        print(f'| {fam}_s{s} | {len(L)} | {m(LS,"dF"):+.3f} | {m(LS,"dG"):+.3f} | {m(LS,"dC"):+.3f} | {m(LS,"dE"):+.3f} | {exL:.4f} / {exS:.4f} | '
              f'{m(LL,"ov"):.3f} / {m(LS,"ov"):.3f} / {m(SS,"ov"):.3f} | {m(LL,"far"):.2f} / {m(LS,"far"):.2f} / {m(SS,"far"):.2f} |')
print()
for fam,v in fam_acc.items():
    v=np.array(v); print(f'{fam}: mean over {len(v)} instances dF {v[:,0].mean():+.3f} (pairing {v[:,1].mean():+.3f}, cost {v[:,2].mean():+.3f}, risk {v[:,3].mean():+.3f})')
