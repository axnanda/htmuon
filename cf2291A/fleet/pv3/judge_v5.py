#!/usr/bin/env python3
"""judge_v5.py: per test and round (2,3,4 = merge v5 det runs on the judge): seed, mul, budget, judge score, judge time, truncated.
Source: seedlog/seedstate.json + seedlog/seedlog.tsv (claude/ecstatic-knuth-o41fzi a6e6e1a)."""
import json, os
D = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'seedlog')
st = json.load(open(os.path.join(D, 'seedstate.json')))
log = {}
for l in open(os.path.join(D, 'seedlog.tsv')):
    k, t, sc, ms, mb = l.split()[:5]; log[(int(k), int(t))] = (float(sc), int(ms), int(mb))
# b1/b2 per test as decoded by mk_seed (round 1 memory -> b1, round 2 memory -> b2)
B12 = {1:(49,45),2:(53,42),3:(33,53),4:(31,10),5:(72,62),6:(26,13),7:(14,39),8:(69,7),9:(62,7),10:(30,58),11:(14,65),12:(5,64),
       13:(68,10),14:(38,51),15:(60,69),16:(3,24),17:(55,25),18:(4,19),19:(72,30),20:(21,7),21:(16,12),22:(18,10),23:(47,49),24:(71,49),25:(70,3)}
def rows():
    out = []
    for rd in st['rounds']:
        k = rd['k']
        if k < 2 or (k, 1) not in log: continue
        jt = rd.get('jf', 1.5) * rd.get('tgt', 4.3)
        for t in range(1, 26):
            b1, b2 = B12[t]; mul = None; seed = rd['seed']
            for r in rd['rows']:
                if r[0] == b1 and (r[1] < 0 or r[1] == b2): seed, mul = r[2], r[4]; break
            sc, ms, mb = log[(k, t)]
            out.append(dict(test=t, k=k, seed=seed, mul=mul, jf=rd.get('jf'), tgt=rd.get('tgt'), budget=jt * mul, score=sc, ms=ms, trunc=ms >= 4700))
    return out
if __name__ == '__main__':
    for r in rows(): print('%2d %d seed=%d mul=%.6f budget=%.3f score=%.3f ms=%d %s' % (r['test'], r['k'], r['seed'], r['mul'], r['budget'], r['score'], r['ms'], 'TRUNC' if r['trunc'] else ''))
