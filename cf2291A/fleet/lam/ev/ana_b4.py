#!/usr/bin/env python3
"""Brief 4 analysis.  ana_b4.py OUTDIR BASE REF variants...
For each variant: paired % vs BASE and vs REF (same file and seed, run concurrently), and from the TDUMP stats:
mean floored path edges while the floor is on, decile changes per accepted move, S/edge and R/edge at the floor end
(current state) and at the end (best order)."""
import sys, os, math, glob, collections
H = '/home/user/htmuon/cf2291A'
INST = os.environ.get('INST', H + '/proxy2/inst')
out, base, ref = sys.argv[1], sys.argv[2], sys.argv[3]
vs = sys.argv[4:]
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
            try: d[(s, os.path.basename(fn)[:-4])] = float(open(fn).read())
            except ValueError: pass
    return d

def stats(v, s, f):
    fn = f"{out}/S_{v}/{key[f]}_{s}.T"
    if not os.path.exists(fn): return None
    w = open(fn).read().strip().split('\n')[-1].split()
    return {w[i]: float(w[i + 1]) for i in range(1, len(w) - 1, 2)}

def ms(xs):
    n = len(xs); m = sum(xs) / n
    return m, ((sum((x - m) ** 2 for x in xs) / (n - 1)) ** .5 / n ** .5 if n > 1 else float('nan'))

P = {v: pts(v) for v in [base, ref] + vs}
for v in [ref] + vs:
    line = f"{v:7s}"
    for b in (base, ref):
        if b == v: continue
        ks = sorted(set(P[b]) & set(P[v]))
        d = [100 * math.log(P[v][k] / P[b][k]) for k in ks if P[v][k] > 0 and P[b][k] > 0]
        if d:
            m, se = ms(d)
            line += f" | vs {b}: {m:+.3f} +- {se:.3f} (n={len(d)}, wins {sum(x>0 for x in d)})"
    fl = []; dc = []; sb = []; rb = []; se_ = []; re_ = []
    for k in P[v]:
        st = stats(v, *k)
        if not st: continue
        if st.get('vfSamp', 0) > 0: fl.append(st['vfCnt'] / st['vfSamp'])
        dc.append(st['dc'] / max(1, st['acc'] + st['prAcc']))
        if st.get('sEb', -1) > 0: sb.append(st['sEb']); rb.append(st['rEb'])
        se_.append(st['sEe']); re_.append(st['rEe'])
    a = lambda x: sum(x) / len(x) if x else float('nan')
    line += f" | floored path edges {a(fl):.1f} | decile changes/acc {a(dc):.3f} | S/edge,R/edge at floor end {a(sb):.2f},{a(rb):.4f} | end {a(se_):.2f},{a(re_):.4f}"
    print(line)
