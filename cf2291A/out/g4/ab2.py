import sys,os,math,collections
R='/home/user/htmuon/cf2291A/out/g4/r/'
A,B=sys.argv[1],sys.argv[2];seeds=sys.argv[3:]
d=collections.defaultdict(list);fm=collections.defaultdict(list)
for s in seeds:
    da,db=f'{R}{A}_s{s}',f'{R}{B}_s{s}'
    if not (os.path.exists(da+'/.done') and os.path.exists(db+'/.done')):continue
    for f in sorted(os.listdir(da)):
        if not f.endswith('.pts'):continue
        if not os.path.exists(f'{db}/{f}'):continue
        a=float(open(f'{da}/{f}').read());b=float(open(f'{db}/{f}').read())
        d[f[1:3]].append(100*math.log(b/a));fm[f].append(100*math.log(b/a))
allv=[x for v in d.values() for x in v]
if len(allv)<2:print(B,'nodata');sys.exit()
m=sum(allv)/len(allv);sd=(sum((x-m)**2 for x in allv)/(len(allv)-1))**.5
fmm=[sum(v)/len(v) for v in fm.values()];m2=sum(fmm)/len(fmm);se2=(sum((x-m2)**2 for x in fmm)/(len(fmm)-1))**.5/len(fmm)**.5
print(f"{B:28s} n={len(allv):3d} mean% {m:+.3f} se {sd/len(allv)**.5:.3f} (file-clustered se {se2:.3f}) wins {sum(x>0 for x in allv)}/{len(allv)} | "+' '.join(f"{k}:{sum(v)/len(v):+.2f}" for k,v in sorted(d.items())))
