#!/usr/bin/env python3
# summ.py RUNDIR : paired summary of a pair.sh run directory (B vs A, % log score)
import sys,os,math,collections
o=sys.argv[1];d=[];per=collections.defaultdict(list);bad=0
for f in sorted(os.listdir(o+'/A')):
    if not f.endswith('.pts'):continue
    a=float(open(o+'/A/'+f).read() or 0);b=float(open(o+'/B/'+f).read() or 0)
    if a<=0 or b<=0: bad+=1;continue
    v=100*math.log(b/a);d.append(v);per[f[1:3]].append(v)
m=sum(d)/len(d);sd=(sum((x-m)**2 for x in d)/(len(d)-1))**.5
print(f"{o}: n={len(d)} B vs A mean% {m:+.3f} se {sd/len(d)**.5:.3f} wins {sum(x>0 for x in d)}/{len(d)} bad={bad}")
print('  '+' '.join(f"{k}:{sum(v)/len(v):+.2f}" for k,v in sorted(per.items())))
