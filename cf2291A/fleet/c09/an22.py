#!/usr/bin/env python3
"""an22.py OUT.tsv : harness-style analysis for arms base,cand,base2,cand2 (names fixed). Per family and total:
gain cand-base (first copies), gain 2+2 (mean of logs), floor base2-base, floor cand2-cand; se over jobs."""
import sys, math, collections, re
FAM=lambda x: re.search(r'p\d\d',x).group(0)
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip()]
J=collections.defaultdict(dict)
for r in rows: J[(r[1],r[2])][r[0]]=float(r[3])
def ms(x):
    n=len(x); m=sum(x)/n
    return (m,math.sqrt(sum((y-m)**2 for y in x)/(n-1)/n)) if n>1 else (m,float('nan'))
def stats(keys):
    g1=[];g2=[];f1=[];f2=[]
    for k in keys:
        v=J[k]
        if not all(a in v and v[a]>0 for a in ('base','cand','base2','cand2')): continue
        L={a:math.log(v[a]) for a in v}
        g1.append(100*(L['cand']-L['base'])); g2.append(100*((L['cand']+L['cand2'])/2-(L['base']+L['base2'])/2))
        f1.append(100*(L['base2']-L['base'])); f2.append(100*(L['cand2']-L['cand']))
    return len(g1),ms(g1),ms(g2),ms(f1),ms(f2)
inv={a:sum(1 for r in rows if r[0]==a and float(r[3])<=0) for a in ('base','cand','base2','cand2')}
fams=sorted(set(FAM(k[0]) for k in J))
print('%-6s %3s  %-18s %-18s %-18s %-18s'%('fam','n','gain cand-base','gain 2+2','floor b2-b','floor c2-c'))
for f in fams+['TOTAL']:
    keys=[k for k in J if f=='TOTAL' or FAM(k[0])==f]
    n,a,b,c,d=stats(keys)
    if n: print('%-6s %3d  %+.3f ± %.3f   %+.3f ± %.3f   %+.3f ± %.3f   %+.3f ± %.3f'%(f,n,a[0],a[1],b[0],b[1],c[0],c[1],d[0],d[1]))
print('invalid',inv,'max user',max(float(r[8]) for r in rows))
