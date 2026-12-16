#!/usr/bin/env python3
"""Brief 1 analysis.  ana_b1.py OUTDIR [variants...]
Paired % (100 ln(V/base)) per variant vs 'base' (same file, same seed, run concurrently), temperature ratios at
el = 0.2 / 0.5 / 0.8 from the TDUMP tables (S_<variant>/ vs S_base/), and accepted events per run (acc + prAcc)."""
import sys, os, math, glob, collections
H = '/home/user/htmuon/cf2291A'
INST = os.environ.get('INST', H + '/proxy2/inst')
out = sys.argv[1]
vs = sys.argv[2:] or ['rep', 'n1c', 'n1r']
key = {}
for fn in glob.glob(INST + '/*.txt'):
    with open(fn) as f:
        n, L0, B = f.readline().split()[:3]
    key[os.path.basename(fn)[:-4]] = f"{n}_{L0}_{B}"

def pts(v):
    d = {}
    for sd in glob.glob(f"{out}/{v}/s*"):
        s = sd.rsplit('/s', 1)[1]
        for fn in glob.glob(sd + '/*.pts'):
            try:
                d[(s, os.path.basename(fn)[:-4])] = float(open(fn).read())
            except ValueError:
                pass
    return d

def table(v, s, f):
    fn = f"{out}/S_{v}/{key[f]}_{s}.T"
    if not os.path.exists(fn):
        return None
    T = []; st = None
    for l in open(fn):
        if l.startswith('#'):
            w = l.split(); st = {w[i]: float(w[i + 1]) for i in range(1, len(w) - 1, 2)}
        else:
            T.append(float(l.split()[2]))
    return T, st

def ms(xs):
    n = len(xs); m = sum(xs) / n
    se = (sum((x - m) ** 2 for x in xs) / (n - 1)) ** .5 / n ** .5 if n > 1 else float('nan')
    return m, se

B = pts('base')
for v in vs:
    V = pts(v)
    ks = sorted(set(B) & set(V))
    if not ks:
        print(v, 'no pairs'); continue
    d = [100 * math.log(V[k] / B[k]) for k in ks if V[k] > 0 and B[k] > 0]
    m, se = ms(d)
    bytest = collections.defaultdict(list)
    for k, x in zip(ks, d): bytest[k[1][:3]].append(x)
    tr = {0.2: [], 0.5: [], 0.8: []}; ev = []; evb = []; evr = []
    for (s, f) in ks:
        a = table('base', s, f); b = table(v, s, f)
        if not a or not b: continue
        for e in tr:
            i = min(63, int(e * 64))
            tr[e].append(math.log(b[0][i] / a[0][i]))
        ea = a[1]['acc'] + a[1]['prAcc']; eb = b[1]['acc'] + b[1]['prAcc']
        ev.append(eb / ea); evb.append(ea); evr.append(eb)
    trs = ' '.join(f"T/Tbase@{e}={math.exp(sum(x)/len(x)):.3f}" for e, x in tr.items() if x)
    evs = f"events ratio {sum(ev)/len(ev):.3f} (base {sum(evb)/len(evb)/1e3:.0f}k, var {sum(evr)/len(evr)/1e3:.0f}k)" if ev else ''
    print(f"{v:8s} n={len(d):3d} mean {m:+.3f} se {se:.3f} wins {sum(x>0 for x in d)}/{len(d)} | {trs} | {evs}")
    print('    ' + ' '.join(f"{t}:{sum(x)/len(x):+.2f}" for t, x in sorted(bytest.items())))
