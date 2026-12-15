import sys,os,math,collections
# usage: ab.py base_prefix test_prefix seeds...   dirs are prefix+seed
A,B=sys.argv[1],sys.argv[2];seeds=sys.argv[3:]
d=collections.defaultdict(list)
for s in seeds:
    for f in sorted(os.listdir(B+s)):
        if not f.endswith('.pts'):continue
        a=float(open(f'{A}{s}/{f}').read());b=float(open(f'{B}{s}/{f}').read())
        d[f[1:3]].append(100*math.log(b/a))
allv=[x for v in d.values() for x in v]
m=sum(allv)/len(allv);sd=(sum((x-m)**2 for x in allv)/(len(allv)-1))**.5
print(f"{B} n={len(allv)} mean% {m:+.3f} se {sd/len(allv)**.5:.3f} wins {sum(x>0 for x in allv)}/{len(allv)}")
print(' '.join(f"{k}:{sum(v)/len(v):+.2f}" for k,v in sorted(d.items())))
