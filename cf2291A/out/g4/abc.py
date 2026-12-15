import sys,os,math,collections
R='/home/user/htmuon/cf2291A/out/g4/conf/'
A,B=sys.argv[1],sys.argv[2];seeds=sys.argv[3:]
L={'01','02','06','10','11','13','14','15','19','23'}
d=collections.defaultdict(list);fm=collections.defaultdict(list);tot=[0,0];ps=[]
for s in seeds:
    da,db=f'{R}{A}_s{s}',f'{R}{B}_s{s}'
    if not os.path.isdir(da) or not os.path.isdir(db):continue
    fs=[f for f in sorted(os.listdir(da)) if f.endswith('.pts')]
    if len(fs)<50 or len([f for f in os.listdir(db) if f.endswith('.pts')])<50:continue
    v=[]
    for f in fs:
        a=float(open(f'{da}/{f}').read());b=float(open(f'{db}/{f}').read());tot[0]+=a;tot[1]+=b
        x=100*math.log(b/a);d[f[1:3]].append(x);fm[f].append(x);v.append(x)
    ps.append(f"s{s}:{sum(v)/len(v):+.3f}")
def st(v):
    m=sum(v)/len(v);sd=(sum((x-m)**2 for x in v)/(len(v)-1))**.5;return f"{m:+.3f} +/- {sd/len(v)**.5:.3f} ({sum(x>0 for x in v)}/{len(v)})"
allv=[x for v in d.values() for x in v]
ns=len(ps)
print(A,'->',B,'ALL',st(allv),'| file-clustered',st([sum(v)/len(v) for v in fm.values()]),f'| pts/seed {tot[0]/ns:.3f} -> {tot[1]/ns:.3f}')
print(' loose',st([x for k,v in d.items() if k in L for x in v]),'| other',st([x for k,v in d.items() if k not in L for x in v]),'|',' '.join(ps))
print(' '+' '.join(f"{k}:{sum(v)/len(v):+.2f}" for k,v in sorted(d.items())))
