#!/usr/bin/env python3
# summarise long-run batches: per instance, sol_merge v3 at 4.6 / 8.8 / 60 / 300 s and gains vs 4.6 s and vs 8.8 s
import sys, collections, math
d=collections.defaultdict(dict); ex={}
for fn in sys.argv[1:]:
    for l in open(fn):
        f=l.rstrip('\n').split('\t')
        if len(f)<3: continue
        d[f[1].replace('.txt','')][f[0]]=float(f[2]); ex[(f[1].replace('.txt',''),f[0])]=f[3] if len(f)>3 else ''
for i in sorted(d):
    r=d[i]
    if 'm3_T4.6' not in r: continue
    b=r['m3_T4.6']; b8=r.get('m3_T8.8')
    cells=[f"{t.split('_T')[1]}s {r[t]:.3f}" for t in ['m3_T4.6','m3_T8.8','m3_T60','m3_T300'] if t in r]
    best=max(v for k,v in r.items())
    g=[f"{100*math.log(r[t]/b):+.2f}" for t in ['m3_T8.8','m3_T60','m3_T300'] if t in r]
    g8=f"{100*math.log(best/b8):+.2f}" if b8 else 'n/a'
    print(f"{i:16s} {' | '.join(cells):60s} gain vs 4.6: {' '.join(g):22s} best vs 4.6 {100*math.log(best/b):+.2f}  best vs 8.8 {g8}  [{ex.get((i,'m3_T4.6'),'')}]")
