#!/usr/bin/env python3
# cmp1.py: structural comparison of short (r/s46) vs long (r/l60, r/l300) solutions per instance
import sys, os, glob, itertools, math, numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import inst as IN
H='/home/user/htmuon/cf2291A'
def sols(d,name):
    out={}
    for f in sorted(glob.glob(f'{d}/{name}_*.out')):
        if not os.path.exists(f[:-4]+'.pts') or os.path.getsize(f[:-4]+'.pts')==0: continue
        sd=int(f.rsplit('_',1)[1][:-4]); out[sd]=f
    return out
def mean(v): return sum(v)/len(v) if v else float('nan')
tests=sys.argv[1].split(',') if len(sys.argv)>1 else '01 02 03 06 10 11 14 15 19 21 23 24'.split()
longd=sys.argv[2] if len(sys.argv)>2 else 'r/l60'
rows=[]
print(f"{'inst':8s} {'dF%':>6s} {'dlnQG':>7s} {'-dC/B':>7s} {'-dRE':>7s} | {'ovSS':>5s} {'ovSL':>5s} {'ovLL':>5s} | {'dpSS':>5s} {'dpSL':>5s} {'dpLL':>5s} | {'exS':>6s} {'exL':>6s} | {'S/e S':>6s} {'S/e L':>6s} {'R/e S':>6s} {'R/e L':>6s}")
for t in tests:
    for s in (1,2):
        name=f'p{t}_s{s}'; I=IN.load(f'{H}/proxy2/inst/{name}.txt')
        S=sols('r/s46',name); L=sols(longd,name)
        if not S or not L: continue
        PS={k:IN.readperm(v) for k,v in S.items()}; PL={k:IN.readperm(v) for k,v in L.items()}
        eS={k:IN.evalp(I,p) for k,p in PS.items()}; eL={k:IN.evalp(I,p) for k,p in PL.items()}
        def m(e,key): return mean([x[key] for x in e.values()])
        dF=100*(m(eL,'F')-m(eS,'F')); dq=100*(m(eL,'lnQG')-m(eS,'lnQG')); dc=-100*(m(eL,'cb')-m(eS,'cb')); dr=-100*(m(eL,'re')-m(eS,'re'))
        ovSS=mean([IN.overlap(PS[a],PS[b]) for a,b in itertools.combinations(PS,2)])
        ovSL=mean([IN.overlap(PS[a],PL[b]) for a in PS for b in PL])
        ovLL=mean([IN.overlap(PL[a],PL[b]) for a,b in itertools.combinations(PL,2)]) if len(PL)>1 else float('nan')
        def disp(p,q): return np.abs(IN.posof(p)-IN.posof(q)).mean()
        dSS=mean([disp(PS[a],PS[b]) for a,b in itertools.combinations(PS,2)])
        dSL=mean([disp(PS[a],PL[b]) for a in PS for b in PL])
        dLL=mean([disp(PL[a],PL[b]) for a,b in itertools.combinations(PL,2)]) if len(PL)>1 else float('nan')
        exS=m(eS,'C')/I.B-I.smithC/I.B; exL=m(eL,'C')/I.B-I.smithC/I.B
        n=I.n
        print(f"{name:8s} {dF:+6.3f} {dq:+7.3f} {dc:+7.3f} {dr:+7.3f} | {ovSS:5.3f} {ovSL:5.3f} {ovLL:5.3f} | {dSS:5.1f} {dSL:5.1f} {dLL:5.1f} | {exS:6.4f} {exL:6.4f} | {m(eS,'G')/(n-1):6.2f} {m(eL,'G')/(n-1):6.2f} {m(eS,'E')/(n-1):6.4f} {m(eL,'E')/(n-1):6.4f}")
        rows.append((name,dF,dq,dc,dr,ovSS,ovSL,ovLL,dSS,dSL,dLL))
if rows:
    a=np.array([r[1:] for r in rows],dtype=float)
    print('MEAN     '+' '.join(f"{x:+.3f}" for x in np.nanmean(a,axis=0)))
