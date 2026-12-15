import os,sys,math
# usage: tab2.py SETDIR runA_prefix runB_prefix seeds...   (paired log-% per instance, mean over seeds)
setdir,A,Bp=sys.argv[1],sys.argv[2],sys.argv[3];seeds=sys.argv[4:]
fam=sorted(f[:-4] for f in os.listdir(setdir) if f.endswith('.txt'))
allv=[];print('%-12s %9s %9s %8s'%('inst','A','B','d%'))
for b in fam:
    a=[float(open(f'fleet/bb1/runs/{A}_s{s}/{b}.pts').read() or 0) for s in seeds]
    c=[float(open(f'fleet/bb1/runs/{Bp}_s{s}/{b}.pts').read() or 0) for s in seeds]
    d=[100*math.log(y/x) if x>0 and y>0 else float('nan') for x,y in zip(a,c)]
    allv+=d;print('%-12s %9.4f %9.4f %+8.3f'%(b,sum(a)/len(a),sum(c)/len(c),sum(d)/len(d)))
m=sum(allv)/len(allv);sd=(sum((x-m)**2 for x in allv)/(len(allv)-1))**.5
print(f'mean {m:+.3f}% se {sd/len(allv)**.5:.3f} n={len(allv)} wins {sum(x>0 for x in allv)}')
