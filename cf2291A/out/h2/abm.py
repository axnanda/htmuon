import sys,os,math,collections,glob
# abm.py BASE VAR [seeds]  -> pooled paired over seeds
A,B=sys.argv[1],sys.argv[2]
d=collections.defaultdict(list)
for da in sorted(glob.glob(f'r/{A}_s*')):
    s=da.rsplit('_s',1)[1]; db=f'r/{B}_s{s}'
    if not os.path.exists(db+'/.done') or not os.path.exists(da+'/.done'):continue
    if len(sys.argv)>3 and s not in sys.argv[3].split(','):continue
    for f in sorted(os.listdir(da)):
        if not f.endswith('.pts'):continue
        a=float(open(f'{da}/{f}').read());b=float(open(f'{db}/{f}').read())
        k=f[1:3] if f[0]=='p' else f.split('_')[-1][:-4] if f[0]=='s' else f[:-4]
        d[k].append(100*math.log(b/a))
allv=[x for v in d.values() for x in v]
if not allv: print(B,'no data');sys.exit()
m=sum(allv)/len(allv);sd=(sum((x-m)**2 for x in allv)/(len(allv)-1))**.5
fm=[sum(v)/len(v) for v in d.values()];fmm=sum(fm)/len(fm);fse=(sum((x-fmm)**2 for x in fm)/(len(fm)-1))**.5/len(fm)**.5 if len(fm)>1 else 0
print(f"{B:14s} n={len(allv)} mean% {m:+.3f} se {sd/len(allv)**.5:.3f} (clust {fse:.3f}) wins {sum(x>0 for x in allv)}/{len(allv)}")
if os.environ.get('V'):print('   '+' '.join(f"{k}:{sum(v)/len(v):+.2f}" for k,v in sorted(d.items())))
