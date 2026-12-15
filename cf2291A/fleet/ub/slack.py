import math,os,collections
j={1:47.90,2:43.47,3:34.60,4:32.94,5:29.86,6:38.08,7:32.09,8:39.73,9:29.38,10:36.59,11:46.86,12:27.48,13:25.42,14:46.60,15:44.28,16:36.06,17:33.23,18:30.00,19:40.20,20:29.28,21:41.16,22:29.80,23:35.55,24:47.67,25:27.75}
conv={5,7,8,9,12,13,16,18,20,21,22,24,25}
ub={l.split()[0]:float(l.split()[1]) for l in open('ubx_v2.txt')}
extra={}
if os.path.exists('ub_exact.txt'):
    for l in open('ub_exact.txt'): t=l.split(); extra[t[0]]=float(t[1])
d=collections.defaultdict(list)
for b,u in ub.items():
    if b in extra: u=min(u,extra[b])
    g=[float(open(f'../pv2/runs/fin2_g4_s{s}/{b}.pts').read()) for s in (1,2)]
    d[int(b[1:3])].append(100*math.log(u/(sum(g)/2)))
tot=0;tc=0
print("test  bound-g4 %   judge points   converged?")
for t in sorted(d):
    v=sum(d[t])/len(d[t]);pts=j[t]*(math.exp(v/100)-1);tot+=pts
    if t in conv: tc+=pts
    print(f"{t:4d}  {v:+7.2f}    {pts:7.2f}      {'yes' if t in conv else ''}")
print(f"sum of rigorous slack: all {tot:.1f} pts, 'converged' tests {tc:.1f} pts, others {tot-tc:.1f} pts")
