#!/usr/bin/env python3
# cmpx.py PLAINDIR CFGDIR... : per config: mean 100*ln(cfg/plain) over (inst,seed) +- se, and gap closure vs the 60 s level
#   closure = sum(F_cfg - F_plain) / sum(F_60 - F_plain), F_60 = mean of r/l60 seeds 1,2 (log points)
import sys, os, glob, math, collections
D=os.path.dirname(os.path.abspath(__file__))
def rd(f):
    try: return float(open(f).read() or 0)
    except: return 0.0
plain=sys.argv[1]
L60={}
for f in glob.glob(f'{D}/r/l60/*.pts'):
    b=os.path.basename(f)[:-4]; inst=b.rsplit('_',1)[0]; L60.setdefault(inst,[]).append(rd(f))
L300={}
for f in glob.glob(f'{D}/r/l300/*.pts'):
    b=os.path.basename(f)[:-4]; inst=b.rsplit('_',1)[0]; L300.setdefault(inst,[]).append(rd(f))
filt=os.environ.get('TESTS')
for cd in sys.argv[2:]:
    v=[];num=0;den=0;pert=collections.defaultdict(list);bad=0
    for f in sorted(glob.glob(f'{cd}/*.pts')):
        b=os.path.basename(f); inst=b[:-4].rsplit('_',1)[0]
        if filt and inst[1:3] not in filt.split(','): continue
        a=rd(f'{plain}/{b}'); c=rd(f)
        if a<=0 or c<=0: bad+=1; continue
        x=100*math.log(c/a); v.append(x); pert[inst[1:3]].append(x)
        if inst in L60:
            l=sum(math.log(y) for y in L60[inst])/len(L60[inst]); num+=math.log(c/a); den+=l-math.log(a)
    if not v: print(cd,'none'); continue
    k=len(v); m=sum(v)/k; sd=(sum((x-m)**2 for x in v)/max(1,k-1))**.5
    print(f"{os.path.basename(cd.rstrip('/')):24s} n={k:3d} mean {m:+.3f} se {sd/k**.5:.3f} closure {num/den if den else float('nan'):+.2f} bad {bad} | "+' '.join(f"{t}:{sum(x)/len(x):+.2f}" for t,x in sorted(pert.items())))
