import sys,os,numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from ana import *
from cmp import orders
for fam in sys.argv[1:] or ['p01','p11','p24','p16']:
    for s in [1,2,3]:
        if not os.path.exists(f'inst/{fam}_s{s}.txt'): continue
        I=load(f'inst/{fam}_s{s}.txt'); od=orders(fam,s)
        L=[o for t,o in od if t[0]=='L']; S=[o for t,o in od if t[0]=='S']
        if len(L)<2: continue
        QG=I['Qs']+np.mean([evaluate(I,o)['G'] for o in L])
        val=lambda e: I['S'][e]/QG-0.002*I['R'][e]
        eL=[edgeset(o) for o in L]; eS=[edgeset(o) for o in S]
        cons=eL[0]&eL[1]; Lonly=(eL[0]|eL[1])-cons
        cntS={}
        for es in eS:
            for e in es: cntS[e]=cntS.get(e,0)+1
        sh=[np.mean([e in es for e in cons]) for es in eS]
        sh1=[np.mean([e in es for e in eL[0]]) for es in eS]
        sc=[e for e,c in cntS.items() if c>=3]
        scL=np.mean([(e in eL[0]) or (e in eL[1]) for e in sc])
        # value of consensus edges vs others
        vcons=np.mean([val(e) for e in cons]); vLonly=np.mean([val(e) for e in Lonly])
        vSmiss=[np.mean([val(e) for e in es-eL[0]-eL[1]]) for es in eS]
        print(f'{fam}_s{s}: LL-consensus edges {len(cons)} ({len(cons)/(I["n"]-1):.2f}); share present in a short order {np.mean(sh):.3f} (all L101 edges: {np.mean(sh1):.3f});'
              f' short edges in >=3/4 short runs: {len(sc)}, of which in a long order {scL:.3f}; mean edge value x1e4: consensus {1e4*vcons:.2f} long-only {1e4*vLonly:.2f} short-not-long {1e4*np.mean(vSmiss):.2f}')
