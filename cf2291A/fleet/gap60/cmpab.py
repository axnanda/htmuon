#!/usr/bin/env python3
# cmpab.py OUTDIR...: paired 100*ln(B/A) over all pairs, per test; zero/invalid count
import sys, os, math, collections
v=[];per=collections.defaultdict(list);bad=0;za=0;zb=0
for o in sys.argv[1:]:
    for f in sorted(os.listdir(o+'/A')):
        if not f.endswith('.pts') or not os.path.exists(f'{o}/B/{f}'): continue
        try: a=float(open(f'{o}/A/{f}').read()); b=float(open(f'{o}/B/{f}').read())
        except: bad+=1; continue
        if a<=0: za+=1
        if b<=0: zb+=1
        if a<=0 or b<=0: continue
        x=100*math.log(b/a); v.append(x); per[f[1:3]].append(x)
k=len(v); m=sum(v)/k; sd=(sum((x-m)**2 for x in v)/(k-1))**.5
print(f"pairs {k}  mean {m:+.3f} se {sd/k**.5:.3f}  wins {sum(x>0 for x in v)}/{k}  zeroA {za} zeroB {zb} unreadable {bad}")
print('per test: '+' '.join(f"{t}:{sum(x)/len(x):+.3f}(n={len(x)})" for t,x in sorted(per.items())))
