import sys,os,math
name,seeds,base=sys.argv[1],sys.argv[2].split(),sys.argv[3]
L=[f'p{t}_s{k}' for t in ('01','02','06','10','11','14','15','19','23') for k in (1,2)]
if len(sys.argv)>4 and sys.argv[4]=='all': L=sorted(f[:-4] for f in os.listdir('proxy/inst') if f.endswith('.txt'))
d=[];per={}
for f in L:
    for s in seeds:
        bdir=f'fleet/bb1/runs/{base}_s{s}' if os.path.isdir(f'fleet/bb1/runs/{base}_s{s}') else f'fleet/pt/runs/{base}_s{s}'
        a=float(open(f'{bdir}/{f}.pts').read());b=float(open(f'fleet/pt/runs/{name}_s{s}/{f}.pts').read())
        x=100*math.log(b/a);d.append(x);per.setdefault(f[:3],[]).append(x)
m=sum(d)/len(d);sd=(sum((x-m)**2 for x in d)/(len(d)-1))**.5
print(f'{name}: mean {m:+.3f}% se {sd/len(d)**.5:.3f} n={len(d)} wins {sum(x>0 for x in d)}  | '+' '.join(f'{k}:{sum(v)/len(v):+.2f}' for k,v in sorted(per.items())))
