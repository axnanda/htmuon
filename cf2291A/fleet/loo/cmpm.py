#!/usr/bin/env python3
# cmpm.py BASEPREFIX NEWPREFIX : per-file mean log-score over all available seeds (dirs PREFIX_s*), mean diff over files
import sys,os,math,glob,collections
def load(pref):
    d=collections.defaultdict(list)
    for dd in sorted(glob.glob(pref+'_s*')):
        for f in os.listdir(dd):
            if f.endswith('.pts'):
                v=float(open(f'{dd}/{f}').read() or 0)
                if v>0: d[f].append(math.log(v))
    return d
A=load(sys.argv[1]);B=load(sys.argv[2])
diffs=[];per=collections.defaultdict(list);na=nb=0
for f in sorted(set(A)&set(B)):
    a=sum(A[f])/len(A[f]);b=sum(B[f])/len(B[f]);diffs.append(100*(b-a));per[f[1:3]].append(100*(b-a));na+=len(A[f]);nb+=len(B[f])
m=sum(diffs)/len(diffs);sd=(sum((x-m)**2 for x in diffs)/(len(diffs)-1))**.5
print(f"{sys.argv[2]} vs {sys.argv[1]}: files={len(diffs)} runs {nb} vs {na}  mean% {m:+.3f} se {sd/len(diffs)**.5:.3f} wins {sum(x>0 for x in diffs)}/{len(diffs)}")
print('  '+' '.join(f"{k}:{sum(v)/len(v):+.2f}" for k,v in sorted(per.items())))
