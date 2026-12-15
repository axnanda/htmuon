#!/usr/bin/env python3
# usage: ft_report.py OUT.tsv  -> paired mean % (log score), se, wins, iteration ratio, per-class split
import sys, math, collections
rows = [(l.rstrip('\n').split('\t') + ['-1', '-1'])[:8] for l in open(sys.argv[1]) if l.strip()]
loose = {'02','06','10','13','15','01','11','14','19','23','24'}; constr = {'05','12','18','25','08','21'}
def stats(v):
    m = sum(v)/len(v); sd = (sum((x-m)**2 for x in v)/(len(v)-1))**.5 if len(v) > 1 else 0
    return m, sd/len(v)**.5
d = collections.defaultdict(list); it = []; allv = []; zero = 0
mv = []
for f, s, a, b, ia, ib, aa, ab in rows:
    if int(aa) > 0 and int(ab) > 0: mv.append(math.log(int(ab)/int(aa)))
    a, b = float(a), float(b)
    if a <= 0 or b <= 0: zero += 1; continue
    x = 100*math.log(b/a); allv.append(x); d[f[1:3]].append(x)
    if int(ia) > 0 and int(ib) > 0: it.append(math.log(int(ib)/int(ia)))
m, se = stats(allv)
print(f"pairs {len(allv)} zero/invalid {zero}  mean% {m:+.4f} se {se:.4f} ({m/se if se else 0:+.1f} se)  wins {sum(x>0 for x in allv)}/{len(allv)}")
mi, sei = stats(it); print(f"iterations ratio B/A: {math.exp(mi):.4f} (log se {sei:.4f})")
if len(mv) > 1: mm_, sm_ = stats(mv); print(f"moves (iterations that move) ratio B/A: {math.exp(mm_):.4f} (log se {sm_:.4f})")
for name, S in [('loose(80% full windows)', loose), ('constrained(M>=3N/tight)', constr)]:
    v = [x for k, xs in d.items() if k in S for x in xs]
    if len(v) > 1: mm, ss = stats(v); print(f"  {name}: n={len(v)} mean% {mm:+.4f} se {ss:.4f}")
print('score % by test:', ' '.join(f"{k}:{sum(v)/len(v):+.2f}" for k, v in sorted(d.items())))
itd = collections.defaultdict(list)
for f, s, a, b, ia, ib, aa, ab in rows:
    if int(ia) > 0 and int(ib) > 0: itd[f[1:3]].append(int(ib)/int(ia))
print('iteration ratio by test:', ' '.join(f"{k}:{sum(v)/len(v):.2f}" for k, v in sorted(itd.items())))
