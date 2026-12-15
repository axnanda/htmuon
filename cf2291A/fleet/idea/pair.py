#!/usr/bin/env python3
"""Paired benchmark: each variant runs on each (file, seed); variants of one (file, seed) run AT THE SAME TIME on
different cores (so VM speed drift hits them equally). Reports mean % log-ratio vs the first variant, se, wins.
usage: pair.py -s 1,2,3 -v 'g4:sol_g4' -v 'cw5:sol_idea:CW0=0.5' [-t 4.6] [-o DIR] FILES...
variant = name:binary[:ENV=VAL,ENV=VAL]   (binary relative to cf2291A/)
"""
import argparse, os, subprocess, math, statistics as st, concurrent.futures as cf, itertools
H = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ap = argparse.ArgumentParser(); ap.add_argument('-s', default='1'); ap.add_argument('-v', action='append', required=True)
ap.add_argument('-t', default='4.6'); ap.add_argument('-o', default=os.path.join(os.path.dirname(os.path.abspath(__file__)), 'runs_pair'))
ap.add_argument('--cores', default='1,2,3'); ap.add_argument('files', nargs='+'); A = ap.parse_args()
V = []
for v in A.v:
    parts = v.split(':'); env = {}
    if len(parts) > 2 and parts[2]: env = dict(kv.split('=') for kv in parts[2].split(','))
    V.append((parts[0], parts[1], env))
cores = A.cores.split(','); assert len(V) <= len(cores), 'need one core per variant'
os.makedirs(A.o, exist_ok=True)
def pts(inst, out):
    r = subprocess.run([os.path.join(H, 'scorer'), inst, out], capture_output=True, text=True).stdout
    return float(r.split('points:')[1]) if 'valid: yes' in r else 0.0
def one(task):
    f, s = task; name = os.path.basename(f)[:-4]; procs = []
    outs = [os.path.join(A.o, f'{name}__{v[0]}_{A.t}_s{s}.out') for v in V]
    todo = [(v, o, c) for v, o, c in zip(V, outs, cores) if not (os.path.exists(o) and os.path.getsize(o) > 0)]
    for (vn, b, env), o, c in todo:
        e = dict(os.environ, TL=A.t, SEED=s, **env)
        procs.append(subprocess.Popen(['taskset', '-c', c, os.path.join(H, b)], stdin=open(f), stdout=open(o, 'w'), stderr=subprocess.DEVNULL, env=e))
    for p in procs: p.wait()
    return task, [pts(f, o) for o in outs]
tasks = [(f, s) for f in A.files for s in A.s.split(',')]
res = dict(map(one, tasks))  # sequential over tasks: one core per variant
for k, (vn, b, env) in enumerate(V[1:], 1):
    d = [100 * math.log(r[k] / r[0]) for r in res.values() if r[0] > 0 and r[k] > 0]
    inv = sum(1 for r in res.values() if r[k] == 0)
    fam = {}
    for (f, s), r in res.items():
        if r[0] > 0 and r[k] > 0: fam.setdefault(os.path.basename(f)[:3], []).append(100 * math.log(r[k] / r[0]))
    print(f"{vn} vs {V[0][0]}: mean {st.mean(d):+.3f}% se {st.stdev(d) / len(d) ** .5:.3f} wins {sum(x > 0 for x in d)}/{len(d)} invalid {inv}")
    print('   ' + ' '.join(f"{k2}:{st.mean(v):+.2f}" for k2, v in sorted(fam.items())))
