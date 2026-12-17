import sys,os,numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from ana import *
from cmp import orders
for fam in sys.argv[1:] or ['p01','p11','p24','p16']:
    for s in [1,2]:
        if not os.path.exists(f'inst/{fam}_s{s}.txt'): continue
        I=load(f'inst/{fam}_s{s}.txt'); od=orders(fam,s); n=I['n']
        L=[o for t,o in od if t[0]=='L']; S=[o for t,o in od if t[0]=='S']
        if len(L)<1: continue
        QG=I['Qs']+np.mean([evaluate(I,o)['G'] for o in L])
        V=I['S']/QG-0.002*I['R']; np.fill_diagonal(V,-1)
        # rank of v among u's out-partners, of u among v's in-partners (0 = best)
        ro=np.argsort(np.argsort(-V,axis=1),axis=1); ri=np.argsort(np.argsort(-V,axis=0),axis=0)
        # restricted ranks: partners within +-60 Smith positions
        sr=smith_rank(I); near=np.abs(sr[:,None]-sr[None,:])<=60
        Vn=np.where(near,V,-1); ron=np.argsort(np.argsort(-Vn,axis=1),axis=1); rin=np.argsort(np.argsort(-Vn,axis=0),axis=0)
        def st(es):
            es=list(es); u=np.array([e[0] for e in es]); v=np.array([e[1] for e in es])
            r=np.minimum(ro[u,v],ri[u,v]); rn=np.minimum(ron[u,v],rin[u,v])
            return np.median(ro[u,v]),np.median(ri[u,v]),np.mean(r<3),np.mean(rn<3),np.median(rn)
        eL=[edgeset(o) for o in L]; eS=[edgeset(o) for o in S]
        cons=eL[0]&eL[1] if len(eL)>1 else eL[0]
        sonly=set().union(*[es-set().union(*eL) for es in eS])
        a=st(set().union(*eL)); b=st(set().union(*eS)); c=st(cons); d=st(sonly)
        f=lambda t: f'med out-rank {t[0]:.0f} in-rank {t[1]:.0f}, min-rank<3 {t[2]:.2f}, near-rank<3 {t[3]:.2f} (med {t[4]:.0f})'
        print(f'{fam}_s{s}: long edges: {f(a)}\n         short edges: {f(b)}\n         LL-consensus: {f(c)}\n         short-only: {f(d)}')
