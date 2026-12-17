#!/usr/bin/env python3
"""cmp.py: compare short (out/short) and long (out/long) orders per instance: decomposition of dF, overlap, displacement."""
import sys,os,glob,itertools,numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from ana import *
def orders(fam,s):
    sh=[(f'S{k}',f'out/short/{fam}_s{s}_k{k}.out') for k in [1,2,3,4]]
    lo=[(f'L{k}',f'out/long/{fam}_s{s}_k{k}.out') for k in [101,102,103,104]]
    return [(t,readorder(f)) for t,f in sh+lo if os.path.exists(f) and os.path.getsize(f)>0]
def inv_frac(pa,pb):
    # fraction of agent pairs ordered differently
    n=len(pa); i,j=np.triu_indices(n,1)
    return np.mean(np.sign(pa[i]-pa[j])!=np.sign(pb[i]-pb[j]))
def pair(I,oa,ob):
    ea,eb=evaluate(I,oa),evaluate(I,ob)
    dG=100*(np.log(I['Qs']+ea['G'])-np.log(I['Qs']+eb['G'])); dC=-100*(ea['C']-eb['C'])/I['B']; dE=-100*0.002*(ea['E']-eb['E'])
    pa,pb=pos_of(oa),pos_of(ob); d=np.abs(pa-pb)
    ov=len(edgeset(oa)&edgeset(ob))/(I['n']-1)
    return dict(dF=dG+dC+dE,dG=dG,dC=dC,dE=dE,ov=ov,far=np.mean(d>20),md=d.mean(),inv=inv_frac(pa,pb))
if __name__=='__main__':
    fams=sys.argv[1:] or ['p01','p11','p24','p16']
    agg={}
    for fam in fams:
        for s in [1,2,3,4]:
            if not os.path.exists(f'inst/{fam}_s{s}.txt'): continue
            I=load(f'inst/{fam}_s{s}.txt'); od=orders(fam,s)
            L=[x for x in od if x[0][0]=='L']; S=[x for x in od if x[0][0]=='S']
            if not L: continue
            print(f'== {fam}_s{s}')
            for t,o in od:
                e=evaluate(I,o); print(f'  {t}: F={e["F"]:.5f} S/e={e["G"]/(I["n"]-1):.3f} R/e={e["E"]/(I["n"]-1):.4f} C/B={e["C"]/I["B"]:.5f} valid={valid(I,o)}')
            for kind,prs in [('LS',[(a,b) for a in L for b in S]),('LL',list(itertools.combinations(L,2))),('SS',list(itertools.combinations(S,2)))]:
                rs=[pair(I,a[1],b[1]) for a,b in prs]
                if not rs: continue
                m={k:np.mean([r[k] for r in rs]) for k in rs[0]}
                agg.setdefault((fam,kind),[]).append(m)
                print(f'  {kind} n={len(rs)}: dF%={m["dF"]:+.3f} [G {m["dG"]:+.3f} C {m["dC"]:+.3f} E {m["dE"]:+.3f}] edge-overlap={m["ov"]:.3f} far>20={m["far"]:.3f} mean|dpos|={m["md"]:.2f} pair-inversions={m["inv"]:.4f}')
    print('== family means (per instance mean, then mean over instances)')
    for (fam,kind),ms in sorted(agg.items()):
        m={k:np.mean([x[k] for x in ms]) for k in ms[0]}
        print(f'{fam} {kind} inst={len(ms)}: dF%={m["dF"]:+.3f} [G {m["dG"]:+.3f} C {m["dC"]:+.3f} E {m["dE"]:+.3f}] ov={m["ov"]:.3f} far>20={m["far"]:.3f} md={m["md"]:.2f} inv={m["inv"]:.4f}')
