#!/usr/bin/env python3
# usage: cmp.py BASEDIR_PREFIX NEWDIR_PREFIX seeds...   e.g. cmp.py r/g4 r/loo_a 1 2 3  -> dirs r/g4_s1 ...
import sys,os,math,collections
A,Bp=sys.argv[1],sys.argv[2]; seeds=sys.argv[3:]
allv=[];per=collections.defaultdict(list)
for s in seeds:
    da=f'{A}_s{s}';db=f'{Bp}_s{s}'
    for f in sorted(os.listdir(da)):
        if not f.endswith('.pts'):continue
        if not os.path.exists(f'{db}/{f}'):continue
        a=float(open(f'{da}/{f}').read() or 0);b=float(open(f'{db}/{f}').read() or 0)
        if a<=0 or b<=0: print('ZERO',s,f,a,b);continue
        v=100*math.log(b/a);allv.append(v);per[f[1:3]].append(v)
m=sum(allv)/len(allv);sd=(sum((x-m)**2 for x in allv)/max(1,len(allv)-1))**.5
print(f"{Bp} vs {A}: n={len(allv)} mean% {m:+.3f} se {sd/len(allv)**.5:.3f} wins {sum(x>0 for x in allv)}/{len(allv)}")
print('  '+' '.join(f"{k}:{sum(v)/len(v):+.2f}" for k,v in sorted(per.items())))
