import sys,os,math,collections
A,B=sys.argv[1],sys.argv[2]
d=collections.defaultdict(list);tot=[0,0]
for f in sorted(os.listdir(A)):
    if not f.endswith('.pts'):continue
    a=float(open(f'{A}/{f}').read());b=float(open(f'{B}/{f}').read())
    tot[0]+=a;tot[1]+=b
    d[f[1:3]].append(100*math.log(b/a))
allv=[x for v in d.values() for x in v]
m=sum(allv)/len(allv);sd=(sum((x-m)**2 for x in allv)/(len(allv)-1))**.5
print(f"total {tot[0]:.3f} -> {tot[1]:.3f}  mean% {m:+.3f} se {sd/len(allv)**.5:.3f} wins {sum(x>0 for x in allv)}/{len(allv)}")
print(' '.join(f"{k}:{sum(v)/len(v):+.2f}" for k,v in sorted(d.items())))
