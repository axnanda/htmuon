#!/usr/bin/env python3
"""an_hr.py RES.tsv TAG [judge-weights from mean judge v5 score] : headroom and seed sd of merge v5 per family.
base = TL 4.6 x r_i (judge-equivalent), several seeds on instances s1,s2; 60 = TL 60 s (local) seed 1; 300 = TL 300 s seed 1.
headroom60/300 = mean over instances of 100 ln(long / mean of base seeds on the same instance).
seed sd = pooled within-instance sd of 100 ln(base) over seeds; judge points = sd% x judge score / 100 (judge v5 mean)."""
import sys, os, math, collections, statistics as stt
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from judge_v5 import rows
JV5 = collections.defaultdict(list)
for r in rows(): JV5[r['test']].append(r['score'])
def main():
    res, tag = sys.argv[1], sys.argv[2]
    A = collections.defaultdict(lambda: collections.defaultdict(lambda: collections.defaultdict(list)))
    for l in open(res):
        f = l.rstrip('\n').split('\t')
        if not f[0].startswith(tag + '_'): continue
        kind = f[0][len(tag) + 1:]; b = os.path.basename(f[1]); t = int(b[1:3])
        A[t][kind][b].append(100 * math.log(max(1e-9, float(f[7]))))
    print('test  judge  base(n)  sd_seed%%  pts_sd | h60%% (inst)        pts60 | h300%%  pts300')
    T = dict(sd=0, h60=0, h300=0, n60=0, n300=0)
    out = []
    for t in sorted(A):
        js = stt.mean(JV5[t]); base = A[t]['base']
        wv = [stt.variance(v) for v in base.values() if len(v) > 1]
        sd = math.sqrt(stt.mean(wv)) if wv else float('nan')
        h60 = [A[t]['60'][b][0] - stt.mean(base[b]) for b in A[t]['60'] if b in base]
        h300 = [A[t]['300'][b][0] - stt.mean(base[b]) for b in A[t]['300'] if b in base]
        m60 = stt.mean(h60) if h60 else float('nan'); m300 = stt.mean(h300) if h300 else float('nan')
        T['sd'] += sd * js / 100
        if h60: T['h60'] += m60 * js / 100; T['n60'] += 1
        if h300: T['h300'] += m300 * js / 100; T['n300'] += 1
        out.append((t, js, sd, m60, m300))
        print('%2d  %6.2f  %d  %6.3f  %6.3f | %+6.2f (%s)  %+5.2f | %+6.2f  %+5.2f' % (t, js, sum(len(v) for v in base.values()), sd, sd * js / 100, m60,
              ' '.join('%+.2f' % x for x in h60), m60 * js / 100 if h60 else float('nan'), m300, m300 * js / 100 if h300 else float('nan')))
    print('SUM seed sd = %.3f judge pts | headroom 60 s = %+.2f pts (%d tests) | 300 s = %+.2f pts (%d tests)' % (T['sd'], T['h60'], T['n60'], T['h300'], T['n300']))
if __name__ == '__main__':
    main()
