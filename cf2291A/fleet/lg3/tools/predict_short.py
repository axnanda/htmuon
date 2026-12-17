import sys,os,numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from ana import *
from cmp import orders
from agents import excess_cost_per_agent
res={}
for fam in ['p01','p11','p24','p16']:
    for s in [1,2,3]:
        I=load(f'inst/{fam}_s{s}.txt'); od=orders(fam,s); n=I['n']
        L=[o for t,o in od if t[0]=='L']; S=[o for t,o in od if t[0]=='S']
        if not L: continue
        QG=I['Qs']+np.mean([evaluate(I,o)['G'] for o in S])
        V=I['S']/QG-0.002*I['R']; np.fill_diagonal(V,-1)
        best_out=np.sort(V,axis=1)[:,-3:].mean(1); best_in=np.sort(V,axis=0)[-3:,:].mean(0)
        for o in S:
            p=pos_of(o); succ=np.full(n,-1); pred=np.full(n,-1); succ[o[:-1]]=o[1:]; pred[o[1:]]=o[:-1]
            vin=np.where(pred>=0,V[pred,np.arange(n)],np.nan); vout=np.where(succ>=0,V[np.arange(n),succ],np.nan)
            q=np.nan_to_num(vin,nan=np.nanmean(vin))+np.nan_to_num(vout,nan=np.nanmean(vout))
            deficit=(best_in+best_out)-q          # how far the agent's two edges are from its best options
            ex=excess_cost_per_agent(I,o)
            for Lo in L:
                pL=pos_of(Lo); sL=np.full(n,-1); sL[Lo[:-1]]=Lo[1:]; pr=np.full(n,-1); pr[Lo[1:]]=Lo[:-1]
                moved=(np.abs(pL-p)>20).astype(float)
                changed=((sL!=succ)|(pr!=pred)).astype(float)
                for nm,x in [('edge value q',q),('edge deficit',deficit),('excess cost',ex)]:
                    res.setdefault((fam,nm),[]).append((np.corrcoef(x,moved)[0,1],np.corrcoef(x,changed)[0,1]))
for (fam,nm),v in sorted(res.items()):
    v=np.array(v); print(f'{fam} {nm:13s}: corr with moved>20 {v[:,0].mean():+.3f}, with any-neighbour-changed {v[:,1].mean():+.3f}  (n={len(v)} short x long pairs)')
