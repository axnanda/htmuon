#!/usr/bin/env python3
# summarize pairs.py output dirs: mean 100*ln(B/A), se, wins, per test; zero counts
import sys,os,math,collections
d=collections.defaultdict(list);allv=[];zA=zB=0
for D in sys.argv[1:]:
    for f in sorted(os.listdir(D)):
        if not f.endswith('.A.pts'):continue
        a=float(open(f'{D}/{f}').read());bp=f'{D}/{f[:-6]}.B.pts'
        if not os.path.exists(bp):continue
        b=float(open(bp).read())
        if a<=0:zA+=1
        if b<=0:zB+=1
        if a<=0 or b<=0:continue
        v=100*math.log(b/a);d[f[1:3]].append(v);allv.append(v)
n=len(allv);m=sum(allv)/n;sd=(sum((x-m)**2 for x in allv)/(n-1))**.5
print(f"pairs {n}  mean% {m:+.4f}  se {sd/n**.5:.4f}  t {m/(sd/n**.5):+.2f}  sd/pair {sd:.3f}  wins {sum(x>0 for x in allv)}/{n}  zeroA {zA} zeroB {zB}")
print('  '.join(f"{k}:{sum(v)/len(v):+.3f}(n{len(v)})" for k,v in sorted(d.items())))
