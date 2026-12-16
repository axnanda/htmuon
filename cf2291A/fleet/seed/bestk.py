import collections, json, math, random, statistics as st
S='/tmp/claude-0/s/887862325672/scratchpad/seed'
d=collections.defaultdict(list)
for l in open(S+'/bk/scores.txt'):
    f=l.split()
    if len(f)==3: d[f[0]].append(float(f[2]))
for sd in (21,22):
    for l in open(S+'/q82_%d.res'%sd):
        f=l.split()
        if len(f)>2 and f[0].endswith('_s1'): d[f[0]].append(float(f[2]))
dec={int(r[0]):r for r in json.load(open('/home/user/htmuon/cf2291A/probes/decoded.json'))}
E={5:1.163,10:1.539,20:1.867,40:2.161}
random.seed(1); tot=collections.Counter(); rows=[]
for name in sorted(d):
    x=d[name]; n=len(x); m=st.mean(x); s=st.stdev(x); t=int(name[1:3]); J=dec[t][11]   # judge score of that test (submit7 col)
    emp={}
    for k in (5,10):
        if k<=n: emp[k]=st.mean(max(random.sample(x,k)) for _ in range(2000))-m
    rows.append((t,n,m,100*s/m,J,emp))
    for k,e in E.items(): tot[k]+=J*(s/m)*e
print('test  n   mean   sd%   judgePts  emp best5  emp best10 (gain % of mean)')
for t,n,m,sp,J,emp in rows:
    print('%2d %3d %7.3f %5.2f %8.2f   %s'%(t,n,m,sp,J,'  '.join('%+.2f%%'%(100*v/m) for v in emp.values())))
print('sum of per-test sd in judge points: %.2f'%sum(J*sp/100 for t,n,m,sp,J,emp in rows))
for k in sorted(E): print('expected best-of-%d gain (normal approx, judge scale): +%.2f pts'%(k,tot[k]))
