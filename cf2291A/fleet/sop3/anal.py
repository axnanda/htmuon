#!/usr/bin/env python3
import sys, math, collections
rows=[l.split('\t') for l in open(sys.argv[1]) if l.strip()]
base=sys.argv[2] if len(sys.argv)>2 else 'base'
d=collections.defaultdict(dict)
for f,s,a,p in rows: d[(f,s)][a]=float(p)
arms=sorted({a for v in d.values() for a in v}-{base})
def ms(x):
    n=len(x); m=sum(x)/n; 
    return m,(math.sqrt(sum((y-m)**2 for y in x)/(n-1)/n) if n>1 else float('nan'))
for a in arms:
    g=[];fam=collections.defaultdict(list); bad=0
    for (f,s),v in d.items():
        if a in v and base in v:
            if v[a]<=0: bad+=1; continue
            x=100*math.log(v[a]/v[base]); g.append(x); fam[f[1:3]].append(x)
    m,se=ms(g)
    print('%-10s n=%3d gain %+.3f%% +- %.3f  invalid %d'%(a,len(g),m,se,bad))
    print('   '+' '.join('%s:%+.2f'%(k,sum(v)/len(v)) for k,v in sorted(fam.items())))
