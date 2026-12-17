#!/usr/bin/env python3
"""an.py OUT.tsv [BASEARM]: paired gain 100 ln(arm/base) per arm, overall and per family; also dC/B, dS/edge, dR/edge"""
import sys, math, collections, re
FAM=lambda x: re.search(r'p\d\d',x).group(0)
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip()]
base=sys.argv[2] if len(sys.argv)>2 else rows[0][0]
J=collections.defaultdict(dict)
for r in rows:
    J[(r[1],r[2])][r[0]]=(float(r[3]),int(r[4])/int(r[5]),float(r[6]),float(r[7]),float(r[8]))
arms=[]
for r in rows:
    if r[0] not in arms: arms.append(r[0])
def ms(x):
    n=len(x); m=sum(x)/n
    if n<2: return m,float('nan')
    return m,math.sqrt(sum((y-m)**2 for y in x)/(n-1)/n)
fams=sorted(set(FAM(k[0]) for k in J))
inv=sum(1 for r in rows if float(r[3])<=0)
print('base=%s jobs=%d invalid=%d maxuser=%.3f'%(base,len(J),inv,max(float(r[8]) for r in rows)))
for a in arms:
    if a==base: continue
    line='%-10s'%a
    g=[];
    for k,v in J.items():
        if a in v and base in v and v[base][0]>0 and v[a][0]>0: g.append(100*math.log(v[a][0]/v[base][0]))
    m,s=ms(g); line+=' ALL %+.3f±%.3f (n%d)'%(m,s,len(g))
    for f in fams:
        gg=[100*math.log(v[a][0]/v[base][0]) for k,v in J.items() if FAM(k[0])==f and a in v and base in v and v[a][0]>0 and v[base][0]>0]
        if gg: m,s=ms(gg); line+=' | %s %+.3f±%.3f'%(f,m,s)
    print(line)
    # term decomposition (mean over jobs): dC/B, dG, dE
    dc=[v[a][1]-v[base][1] for k,v in J.items() if a in v and base in v]
    dg=[v[a][2]-v[base][2] for k,v in J.items() if a in v and base in v]
    de=[v[a][3]-v[base][3] for k,v in J.items() if a in v and base in v]
    print('           terms: dC/B %+.5f  dG %+.1f  dE %+.2f'%(sum(dc)/len(dc),sum(dg)/len(dg),sum(de)/len(de)))
