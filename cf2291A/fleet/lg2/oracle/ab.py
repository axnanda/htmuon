# ab.py RESULTS: paired (inst,seed) comparison of arms vs base: mean 100 ln(arm/base) per family and total, with se
import sys,math,collections
r=collections.defaultdict(dict)
for l in open(sys.argv[1]):
    i,s,arm,pt=l.split();r[(i,s)][arm]=float(pt)
arms=sorted({a for d in r.values() for a in d if a!='base'})
for arm in arms:
    fam=collections.defaultdict(list)
    for (i,s),d in r.items():
        if arm in d and 'base' in d:fam[i[:3]].append(100*math.log(d[arm]/d['base']))
    allv=[x for v in fam.values() for x in v]
    def ms(v):
        m=sum(v)/len(v);se=(sum((x-m)**2 for x in v)/(len(v)-1)/len(v))**.5 if len(v)>1 else float('nan');return m,se
    print("%-10s total %+.3f ± %.3f (n=%d)  "%(arm,*ms(allv),len(allv))+"  ".join("%s %+.3f±%.3f(%d)"%(f,*ms(v),len(v)) for f,v in sorted(fam.items())))
