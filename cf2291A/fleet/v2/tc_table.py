#!/usr/bin/env python3
"""tc_table.py : per-test time curve of sol_g4 on proxy v2 relative to 4.6 s (mean of 100*ln(score/score_4.6))."""
import os,math,statistics as st
S='/tmp/claude-0/s/887862325672/scratchpad/v2'
L=['01','02','06','10','11','14','15','19','23']; M=['03','04','08','17','21']
def pts(d,b):
    f=f'{S}/{d}/{b}.pts'
    return float(open(f).read()) if os.path.exists(f) else None
rows=[];fam={'loose':{},'mid':{}}
print('test | 1.15 s | 18.4 s | 60 s (s1 only) | C/B-Smith/B @4.6 (s1)')
for t in L+M:
    r={}
    for d,k in (('g4_115_1','1.15'),('g4_184_1','18.4')):
        v=[100*math.log(pts(d,f'p{t}_s{s}')/pts('g4_46_1',f'p{t}_s{s}')) for s in (1,2,3,4)]
        r[k]=st.mean(v); fam['loose' if t in L else 'mid'].setdefault(k,[]).extend(v)
    v60=100*math.log(pts('g4_60_1',f'p{t}_s1')/pts('g4_46_1',f'p{t}_s1')); fam['loose' if t in L else 'mid'].setdefault('60',[]).append(v60)
    print(f"p{t} | {r['1.15']:+.2f}% | {r['18.4']:+.2f}% | {v60:+.2f}%")
for k in ('loose','mid'):
    f=fam[k]; print(f"{k}: 1.15 s {st.mean(f['1.15']):+.2f}% (se {st.stdev(f['1.15'])/len(f['1.15'])**.5:.2f}) | 18.4 s {st.mean(f['18.4']):+.2f}% (se {st.stdev(f['18.4'])/len(f['18.4'])**.5:.2f}) | 60 s {st.mean(f['60']):+.2f}% (se {st.stdev(f['60'])/len(f['60'])**.5:.2f})")
