#!/usr/bin/env python3
"""ana.py OUT.tsv BASEARM: per arm, paired 100*ln(arm/base) over common (inst,seed): mean +- se, per instance family."""
import sys, math, collections
rows=[l.split('\t') for l in open(sys.argv[1]) if l.strip()]
base=sys.argv[2]
d=collections.defaultdict(dict); inv=collections.Counter()
for arm,inst,seed,pts,valid,t in rows:
    d[arm][(inst,seed)]=float(pts)
    if valid!='yes': inv[arm]+=1
for arm in sorted(d):
    if arm==base: continue
    keys=[k for k in d[arm] if k in d[base] and d[base][k]>0 and d[arm][k]>0]
    if not keys: continue
    x=[100*math.log(d[arm][k]/d[base][k]) for k in keys]
    m=sum(x)/len(x); se=(sum((v-m)**2 for v in x)/max(1,len(x)-1)/len(x))**.5
    fam=collections.defaultdict(list)
    for k,v in zip(keys,x): fam[k[0].split('_')[0]].append(v)
    fs=" ".join(f"{f}:{sum(v)/len(v):+.3f}" for f,v in sorted(fam.items()))
    print(f"{arm:>12} vs {base}: {m:+.4f} +- {se:.4f}  n={len(x)} invalid={inv[arm]}  | {fs}")
