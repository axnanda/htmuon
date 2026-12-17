#!/usr/bin/env python3
"""agents.py: per-agent analysis long vs short: who is displaced, by how much, and input features that predict it."""
import sys,os,itertools,numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from ana import *
from cmp import orders
def excess_cost_per_agent(I,o):
    n=I['n']; O=I['O'].astype(float); P=I['pin'].astype(float); p=pos_of(o)
    W=np.outer(O,P)            # W[i,j]=O_i pin_j: cost if i before j
    before=p[:,None]<p[None,:]
    paid=np.where(before,W,W.T) # cost actually paid for the pair (counted twice over i,j and j,i)
    best=np.minimum(W,W.T)
    ex=(paid-best); np.fill_diagonal(ex,0)
    return ex.sum(1)/2/I['B']   # per-agent half share of pair excess, in units of B
def feats(I):
    n=I['n']; S=I['S'].copy(); R=I['R'].copy(); np.fill_diagonal(S,np.nan); np.fill_diagonal(R,np.nan)
    v=S/62000-0.002*R
    top=lambda M,ax,k: -np.sort(-np.nan_to_num(M,nan=-1e9),axis=ax).take(range(k),axis=ax).mean(ax)
    deg=np.zeros(n)
    for u,w in I['E']: deg[u]+=1; deg[w]+=1
    full=(I['l']<=1)&(I['r']>=n)
    sr=smith_rank(I)/n
    return dict(smith=sr,O=I['O']/5e4,pin=I['pin']/1e4,lkey=np.log((I['O']+1)/I['pin']),full=full.astype(float),
                width=(I['r']-I['l']+1)/n,deg=deg,vout3=top(v,1,3),vin3=top(v,0,3),vout10=top(v,1,10),vin10=top(v,0,10))
if __name__=='__main__':
    fams=sys.argv[1:] or ['p01','p11','p24','p16']
    for fam in fams:
        X=[];Y=[]
        for s in [1,2,3,4]:
            if not os.path.exists(f'inst/{fam}_s{s}.txt'): continue
            I=load(f'inst/{fam}_s{s}.txt'); od=orders(fam,s)
            L=[o for t,o in od if t[0]=='L']; S=[o for t,o in od if t[0]=='S']
            if not L: continue
            F=feats(I); n=I['n']
            exL=np.mean([excess_cost_per_agent(I,o) for o in L],0); exS=np.mean([excess_cost_per_agent(I,o) for o in S],0)
            pL=np.mean([pos_of(o) for o in L],0); pS=np.mean([pos_of(o) for o in S],0)
            smp=smith_rank(I)
            dispL=np.mean([np.abs(pos_of(o)-smp) for o in L],0); dispS=np.mean([np.abs(pos_of(o)-smp) for o in S],0)
            # long-long disagreement per agent and long-short
            if len(L)>=2: dLL=np.abs(pos_of(L[0])-pos_of(L[1]))
            else: dLL=np.full(n,np.nan)
            dLS=np.mean([np.abs(pos_of(a)-pos_of(b)) for a in L for b in S],0)
            dSS=np.mean([np.abs(pos_of(a)-pos_of(b)) for a,b in itertools.combinations(S,2)],0)
            print(f'== {fam}_s{s}: total excess cost/B long {exL.sum():.4f} short {exS.sum():.4f}; mean |pos-smith| long {dispL.mean():.2f} short {dispS.mean():.2f}')
            print(f'   mean |dpos|: LL {np.nanmean(dLL):.2f} LS {dLS.mean():.2f} SS {dSS.mean():.2f}; frac>20: LL {np.nanmean(dLL>20):.3f} LS {np.mean(dLS>20):.3f} SS {np.mean(dSS>20):.3f}')
            # by smith-rank decile: excess cost long-short
            dec=(smp*10//n).astype(int)
            print('   excess-cost/B by Smith decile (long-short)*1e3:',' '.join(f'{1e3*(exL[dec==d].sum()-exS[d==dec].sum()):+.2f}' for d in range(10)))
            print('   |pos-smith| by Smith decile long/short:',' '.join(f'{dispL[dec==d].mean():.1f}/{dispS[dec==d].mean():.1f}' for d in range(10)))
            for k,v in F.items():
                c1=np.corrcoef(v,dLS)[0,1] if np.std(v)>0 else np.nan
                c2=np.corrcoef(v,exL-exS)[0,1] if np.std(v)>0 else np.nan
                c3=np.corrcoef(v,dSS)[0,1] if np.std(v)>0 else np.nan
                X.append((k,c1,c2,c3))
            print('   corr(feature, |dpos| LS / dExcess L-S / |dpos| SS):',' '.join(f'{k}:{c1:+.2f}/{c2:+.2f}/{c3:+.2f}' for k,c1,c2,c3 in X[-len(F):]))
            print(f'   corr(|dpos| LS, |dpos| SS) = {np.corrcoef(dLS,dSS)[0,1]:+.3f}; corr(|dpos| LS, |dpos| LL) = {np.corrcoef(dLS,dLL)[0,1] if len(L)>=2 else float("nan"):+.3f}')
