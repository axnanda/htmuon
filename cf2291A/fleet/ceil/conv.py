#!/usr/bin/env python3
# Summarise convergence runs: tag format <solver>_T<TL>; prints per-TL means (loose/mid), paired log-ratio vs merge at same TL,
# and accepted long-move rates (displacement>30) in the fluid phase (el<0.6) from the 'LC dur=.. long: d0..d9 acc: a0..a9' line.
import sys, collections, math, re
LOOSE={'p01','p02','p06','p10','p11','p14','p15','p19','p23'}
pts=collections.defaultdict(dict); lc={}
for fn in sys.argv[1:]:
    for l in open(fn):
        f=l.rstrip('\n').split('\t')
        if len(f)<3: continue
        tag,inst,p=f[0],f[1].replace('.txt',''),float(f[2]); err=f[3] if len(f)>3 else ''
        pts[tag][inst]=p
        m=re.search(r'LC dur=([0-9.]+) long:((?: \d+){10}) acc:((?: \d+){10})',err)
        if m: lc[(tag,inst)]=(float(m.group(1)),list(map(int,m.group(2).split())),list(map(int,m.group(3).split())))
def tl(tag): return float(tag.split('_T')[1])
def solver(tag): return tag.split('_T')[0]
tls=sorted(set(tl(t) for t in pts)); sols=sorted(set(solver(t) for t in pts))
print('mean points (loose / mid / all) and paired mean log-ratio vs merge at the same TL (%, +-se, n)')
for T in tls:
    for s in sols:
        tag=f'{s}_T{T:g}'
        if tag not in pts: continue
        d=pts[tag]; L=[v for k,v in d.items() if k[:3] in LOOSE]; M=[v for k,v in d.items() if k[:3] not in LOOSE]
        mt=f'merge_T{T:g}'; rr=[]
        if s!='merge' and mt in pts:
            rr=[100*math.log(d[k]/pts[mt][k]) for k in d if k in pts[mt] and d[k]>0 and pts[mt][k]>0]
        mean=lambda x: sum(x)/len(x) if x else float('nan')
        se=(math.sqrt(sum((x-mean(rr))**2 for x in rr)/(len(rr)-1)/len(rr)) if len(rr)>1 else float('nan'))
        print(f'TL={T:<5g} {s:8s} loose {mean(L):7.3f} (n={len(L)})  mid {mean(M):7.3f} (n={len(M)})  all {mean(L+M):7.3f}'+(f'   vs merge {mean(rr):+6.2f}% +-{se:.2f} (n={len(rr)})' if rr else ''))
print('\naccepted long moves (disp>30) per second in the fluid phase el<0.6, and all accepted moves/s; mean over instances')
for T in tls:
    for s in sols:
        tag=f'{s}_T{T:g}'; rows=[v for (t,i),v in lc.items() if t==tag]
        if not rows: continue
        lr=[sum(lg[:6])/(0.6*d) for d,lg,ac in rows]; ar=[sum(ac[:6])/(0.6*d) for d,lg,ac in rows]
        late=[sum(lg[6:])/(0.4*d) for d,lg,ac in rows]
        print(f'TL={T:<5g} {s:8s} long/s(el<.6) {sum(lr)/len(lr):10.0f}   acc/s(el<.6) {sum(ar)/len(ar):11.0f}   long/s(el>=.6) {sum(late)/len(late):9.0f}  (n={len(rows)})')
