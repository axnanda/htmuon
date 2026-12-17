import sys,glob,os,numpy as np
sys.path.insert(0,os.path.dirname(__file__))
from ana import *
for fam in ['p01','p11','p24','p16']:
    for s in [1,2,3,4]:
        I=load(f'inst/{fam}_s{s}.txt'); Cmin=cost_min(I)
        rows=[]
        for k in [1,2,3,4]:
            f=f'out/short/{fam}_s{s}_k{k}.out'
            if not os.path.exists(f): continue
            o=readorder(f); ok=valid(I,o); ev=evaluate(I,o)
            pts=100*(I['Qs']+ev['G'])/(I['Qs']+100*(I['n']-1))*np.exp(-ev['C']/I['B'])*np.exp(-0.002*ev['E'])
            rows.append((pts,ev['G']/(I['n']-1),ev['E']/(I['n']-1),ev['C']/I['B'],ev['F'],ok))
        a=np.array([r[:5] for r in rows])
        print(f"{fam}_s{s} Cmin/B={Cmin/I['B']:.4f} Q={I['Qs']:.0f} pts mean {a[:,0].mean():.4f} sd {a[:,0].std(ddof=1):.4f} | S/edge {a[:,1].mean():.3f} R/edge {a[:,2].mean():.4f} C/B {a[:,3].mean():.4f} (sd {a[:,3].std(ddof=1):.4f}) valid {all(r[5] for r in rows)}")
