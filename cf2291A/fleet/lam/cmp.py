#!/usr/bin/env python3
"""cmp.py OUTDIR BASE V1 [V2 ...] [--files f1,f2] [--seeds 1,2] [--per]
Paired comparison of variants against BASE: mean 100*ln(V/BASE) over all (seed, file) pairs present in both,
se (pairs), se clustered by test id (pNN), wins; groups: loose / mid / other.  --per prints per-test means."""
import sys, os, math, collections
args = sys.argv[1:]
per = '--per' in args
if per: args.remove('--per')
ffilter = None; sfilter = None
if '--files' in args:
    i = args.index('--files'); ffilter = set(args[i + 1].split(',')); del args[i:i + 2]
if '--seeds' in args:
    i = args.index('--seeds'); sfilter = set(args[i + 1].split(',')); del args[i:i + 2]
out, base, vs = args[0], args[1], args[2:]
LOOSE = {'01', '02', '06', '10', '11', '14', '15', '19', '23'}
MID = {'03', '04', '16', '17', '08', '21'}
def load(v):
    d = {}
    vd = os.path.join(out, v)
    if not os.path.isdir(vd): return d
    for sd in os.listdir(vd):
        if sfilter and sd[1:] not in sfilter: continue
        for fn in os.listdir(os.path.join(vd, sd)):
            if not fn.endswith('.pts'): continue
            f = fn[:-4]
            if ffilter and f not in ffilter and f[:3] not in ffilter: continue
            try:
                x = float(open(os.path.join(vd, sd, fn)).read())
            except ValueError:
                continue
            d[(sd, f)] = x
    return d
def stats(xs):
    n = len(xs)
    if n < 2: return (xs[0] if xs else float('nan')), float('nan')
    m = sum(xs) / n
    sd = (sum((x - m) ** 2 for x in xs) / (n - 1)) ** .5
    return m, sd / n ** .5
B = load(base)
for v in vs:
    V = load(v)
    keys = sorted(set(B) & set(V))
    if not keys:
        print(v, 'no pairs'); continue
    zero = sum(1 for k in keys if V[k] <= 0)
    diffs = {k: 100 * math.log(V[k] / B[k]) for k in keys if V[k] > 0 and B[k] > 0}
    allv = list(diffs.values())
    m, se = stats(allv)
    bytest = collections.defaultdict(list)
    for (sd, f), x in diffs.items(): bytest[f[1:3]].append(x)
    tm = [sum(x) / len(x) for x in bytest.values()]
    mc, sec = stats(tm)
    g = {}
    for name, S in (('loose', LOOSE), ('mid', MID)):
        xs = [x for (sd, f), x in diffs.items() if f[1:3] in S]
        if xs: g[name] = stats(xs) + (len(xs),)
    xs = [x for (sd, f), x in diffs.items() if f[1:3] not in LOOSE | MID]
    if xs: g['other'] = stats(xs) + (len(xs),)
    wins = sum(1 for x in allv if x > 0)
    gs = '  '.join(f"{k} {a:+.3f}+-{b:.3f}({c})" for k, (a, b, c) in g.items())
    print(f"{v:28s} n={len(allv):4d} mean {m:+.3f} se {se:.3f} (test-clustered se {sec:.3f}, {len(tm)} tests) wins {wins}/{len(allv)} zero={zero} | {gs}")
    if per:
        print('   ' + ' '.join(f"{t}:{sum(x)/len(x):+.2f}" for t, x in sorted(bytest.items())))
