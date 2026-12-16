#!/usr/bin/env python3
"""anq4t.py OUTDIR BASE BASEDUP ARM [ARM..] [--excl=06,19] : q4 run analysis.
Per job (file, seed): arm - mean(base, basedup) in 100*ln points; also arm-vs-arm when two test arms are given, and the duplicate floor
base - basedup. Reported overall, per family, and without the excluded families."""
import sys, os, math, collections
args = [a for a in sys.argv[1:] if not a.startswith('--')]
excl = [a.split('=')[1].split(',') for a in sys.argv[1:] if a.startswith('--excl=')]
excl = excl[0] if excl else []
O, B, BD, arms = args[0], args[1], args[2], args[3:]
def pts(a, b):
    try: return float(open(f'{O}/{a}/{b}.pts').read() or 0)
    except FileNotFoundError: return None
def st(v):
    n = len(v)
    if n < 2: return f'n={n}'
    m = sum(v) / n; se = (sum((x - m) ** 2 for x in v) / (n - 1)) ** .5 / n ** .5
    return f'n={n:3d} {m:+.3f} ± {se:.3f} ({m / se if se else 0:+.1f} se) wins {sum(x > 0 for x in v)}/{n}'
D = collections.defaultdict(lambda: collections.defaultdict(list)); bad = 0
for x in sorted(os.listdir(f'{O}/{B}')):
    if not x.endswith('.pts'): continue
    b = x[:-4]; fam = b[1:3]
    vals = {a: pts(a, b) for a in [B, BD] + arms}
    if any(v is None for v in vals.values()): continue
    if min(vals.values()) <= 0: bad += 1; print('ZERO/INVALID', b, vals); continue
    base = (math.log(vals[B]) + math.log(vals[BD])) / 2
    rows = {f'{a} - base': 100 * (math.log(vals[a]) - base) for a in arms}
    if len(arms) >= 2: rows[f'{arms[-1]} - {arms[-2]}'] = 100 * (math.log(vals[arms[-1]]) - math.log(vals[arms[-2]]))
    rows['floor: base - basedup'] = 100 * (math.log(vals[B]) - math.log(vals[BD]))
    for k, v in rows.items():
        D[k]['ALL'].append(v); D[k]['fam ' + fam].append(v)
        if excl and fam not in excl: D[k]['ALL without ' + '/'.join(excl)].append(v)
print(f'{O}: invalid={bad}')
for k, g in D.items():
    print(k)
    for c, v in sorted(g.items(), key=lambda kv: (not kv[0].startswith('ALL'), kv[0])):
        print(f'   {c:22s} {st(v)}')
