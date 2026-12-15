import sys,os,math,collections
# usage: pool.py TAG seeds...   compares runs/t_g4_TAG_sS vs runs/t_bb2_TAG_sS, pooled over seeds
tag=sys.argv[1];seeds=sys.argv[2:]
d=collections.defaultdict(list);allv=[]
for s in seeds:
    A=f'runs/t_g4_{tag}_s{s}';Bd=f'runs/t_bb2_{tag}_s{s}'
    for f in sorted(os.listdir(A)):
        if not f.endswith('.pts'):continue
        a=float(open(f'{A}/{f}').read());b=float(open(f'{Bd}/{f}').read())
        if a<=0 or b<=0: print('ZERO',s,f,a,b);continue
        v=100*math.log(b/a);d[f[:-4]].append(v);allv.append(v)
m=sum(allv)/len(allv);sd=(sum((x-m)**2 for x in allv)/(len(allv)-1))**.5
print(f"{tag}: pairs {len(allv)} mean% {m:+.4f} se {sd/len(allv)**.5:.4f} wins {sum(x>0 for x in allv)} losses {sum(x<0 for x in allv)}")
if len(sys.argv)>1 and os.environ.get('PER'):
    for k,v in sorted(d.items()):print(f"  {k}: {sum(v)/len(v):+.4f}  [{' '.join('%+.3f'%x for x in v)}]")
