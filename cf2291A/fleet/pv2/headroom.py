#!/usr/bin/env python3
# headroom.py: per test, 60 s score vs mean of 4.6 s runs (same instances), from .pts files
import os,math,collections,sys
long_dir=sys.argv[1];short_dirs=sys.argv[2:]
d=collections.defaultdict(list)
for f in sorted(os.listdir(long_dir)):
    if not f.endswith('.pts'):continue
    L=float(open(os.path.join(long_dir,f)).read())
    S=[float(open(os.path.join(sd,f)).read()) for sd in short_dirs if os.path.exists(os.path.join(sd,f))]
    if not S or L<=0:continue
    d[int(f[1:3])].append(100*math.log(L/(sum(S)/len(S))))
print("test  60s-vs-4.6s %   per instance")
tot=[]
for t in sorted(d):
    v=d[t];tot+=v
    print(f"{t:4d}  {sum(v)/len(v):+6.2f}   "+' '.join('%+.2f'%x for x in v))
print(f"mean {sum(tot)/len(tot):+.3f}")
