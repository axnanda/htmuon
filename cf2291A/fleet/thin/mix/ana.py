#!/usr/bin/env python3
# ana.py RESULTS.jsonl [tag-substring ...] : paired % = 100*ln(B/A) per tag, by class, with se; iteration and acceptance ratios
# operating points: J = judge-equivalent (TL 8.8 on the 2.1 GHz container, 7.0 on the 2.3 GHz one), H = half (4.6 / 3.65)
import sys, json, math, collections
LOOSE = {'01', '02', '06', '10', '11', '13', '14', '15', '19', '23'}; MID = {'03', '04', '08', '16', '17', '21'}
rs = [json.loads(l) for l in open(sys.argv[1]) if l.strip()]; flt = sys.argv[2:]
by = collections.defaultdict(list)
for d in rs:
    if flt and not any(f in d['tag'] for f in flt): continue
    by[(d['tag'], {8.8: 'J', 7.0: 'J', 4.6: 'H', 3.65: 'H'}.get(d['tl'], str(d['tl'])))].append(d)
def st(v):
    k = len(v)
    if k == 0: return '   -'
    m = sum(v) / k; sd = (sum((x - m) ** 2 for x in v) / max(1, k - 1)) ** .5
    return f"{m:+.3f}±{sd / k ** .5:.3f} (n={k:3d}, w={sum(x > 0 for x in v):3d})"
print(f"{'tag':34s} {'TL':>4s} | {'all':30s} | {'loose':30s} | {'mid':30s} | it B/A  accB/A per it")
for (tag, tl), ds in sorted(by.items(), key=lambda x: (x[0][1], x[0][0])):
    ok = [d for d in ds if d['a'] > 0 and d['b'] > 0]; bad = len(ds) - len(ok)
    v = [100 * math.log(d['b'] / d['a']) for d in ok]
    t = lambda d: d['file'].split('/')[-1][1:3]
    vl = [100 * math.log(d['b'] / d['a']) for d in ok if t(d) in LOOSE]; vm = [100 * math.log(d['b'] / d['a']) for d in ok if t(d) in MID]
    ir = sum(d['ib'] for d in ok) / max(1, sum(d['ia'] for d in ok))
    ar = (sum(d['ab'] for d in ok) / max(1, sum(d['ib'] for d in ok))) / max(1e-12, sum(d['aa'] for d in ok) / max(1, sum(d['ia'] for d in ok)))
    print(f"{tag:34s} {tl:>4s} | {st(v):30s} | {st(vl):30s} | {st(vm):30s} | {ir:5.3f}  {ar:5.3f}" + (f'  ZERO/INVALID {bad}' if bad else ''))
