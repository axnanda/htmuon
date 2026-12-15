#!/usr/bin/env python3
# disp.py: per-agent displacement distributions S-S', S-L, L-L'; are far-displaced agents moved as chains?
import sys, os, glob, math, numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import inst as IN
H='/home/user/htmuon/cf2291A'
tests='01 02 03 06 10 11 14 15 19 21 23 24'.split()
th=(5,15,30,60,120)
acc={k:np.zeros(len(th)) for k in ('SS','SL','LL')}; c=0
chain={k:[] for k in ('SS','SL','LL')}
for t in tests:
    for s in (1,2):
        name=f'p{t}_s{s}'; I=IN.load(f'{H}/proxy2/inst/{name}.txt'); n=I.n
        S1=IN.readperm(f'r/s46/{name}_1.out'); S2=IN.readperm(f'r/s46/{name}_2.out')
        L1=IN.readperm(f'r/l60/{name}_1.out'); L2=IN.readperm(f'r/l60/{name}_2.out')
        c+=1
        for k,(a,b) in {'SS':(S1,S2),'SL':(S1,L1),'LL':(L1,L2)}.items():
            pa,pb=IN.posof(a),IN.posof(b); d=pb-pa
            acc[k]+=np.array([np.mean(np.abs(d)>x) for x in th])
            # chain coherence: for agents displaced > 30, fraction whose successor in a is also displaced by similar amount (|dd|<=3)
            far=np.where(np.abs(d)>30)[0]
            if len(far):
                nxt=np.full(n,-1); nxt[a[:-1]]=a[1:]
                coh=[1.0 if nxt[u]>=0 and abs(d[nxt[u]]-d[u])<=3 else 0.0 for u in far]
                chain[k].append(np.mean(coh))
print(f"fraction of agents displaced by more than {th} positions (mean over {c} instances)")
for k in acc: print(k, ' '.join(f"{x/c:.3f}" for x in acc[k]), f"| far agents whose successor moved with them: {np.mean(chain[k]):.2f}")
