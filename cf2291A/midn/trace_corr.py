#!/usr/bin/env python3
"""Predictiveness of intermediate annealing states.
usage: trace_corr.py BIN MAXIT NSEEDS OUTDIR inst...   (env P = parallel procs, default 4; extra env knobs are passed through)
Runs BIN with TRACE=1 RUNS=1 MAXIT=<MAXIT> for seeds 1..NSEEDS on each instance (deterministic, timing independent) and
prints, per instance, the Pearson/Spearman correlation across seeds between the mean current F in each 5 % segment of the
run and the final best F; plus mean/std of the final points."""
import sys, os, subprocess, math, re
from concurrent.futures import ThreadPoolExecutor
bin_, maxit, ns, outdir = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4]; insts = sys.argv[5:]
os.makedirs(outdir, exist_ok=True)
def run(job):
    inst, seed = job
    name = os.path.basename(inst)[:-4]; tr = os.path.join(outdir, '%s.s%d.tr' % (name, seed))
    if not os.path.exists(tr):
        env = dict(os.environ, TRACE='1', RUNS='1', MAXIT=maxit, SEED=str(seed), VERB='1')
        with open(inst) as fi:
            r = subprocess.run([bin_], stdin=fi, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, env=env)
        open(tr, 'wb').write(r.stderr)
    return 0
jobs = [(i, s) for i in insts for s in range(1, ns + 1)]
with ThreadPoolExecutor(int(os.environ.get('P', '4'))) as ex: list(ex.map(run, jobs))
def pearson(x, y):
    n = len(x); mx = sum(x) / n; my = sum(y) / n
    sxx = sum((a - mx) ** 2 for a in x); syy = sum((b - my) ** 2 for b in y); sxy = sum((a - mx) * (b - my) for a, b in zip(x, y))
    return sxy / math.sqrt(sxx * syy) if sxx > 0 and syy > 0 else float('nan')
def ranks(x):
    o = sorted(range(len(x)), key=lambda i: x[i]); r = [0] * len(x)
    for k, i in enumerate(o): r[i] = k
    return r
print('%-12s %9s %8s | corr(meanF@el, final bestF): el = 0.10 0.20 0.30 0.40 0.50 0.60 0.70 0.80 0.90 1.00' % ('inst', 'meanpts', 'std%'))
for inst in insts:
    name = os.path.basename(inst)[:-4]; segs = []; fin = []; pts = []
    for s in range(1, ns + 1):
        tr = open(os.path.join(outdir, '%s.s%d.tr' % (name, s))).read().split('\n')
        rows = [l.split() for l in tr if l.startswith('TR ')]
        m = re.search(r'best=([-\d.]+) pts=([-\d.]+)', '\n'.join(tr))
        if not m or len(rows) < 20: continue
        segs.append([float(r[4]) for r in rows[:20]]); fin.append(float(m.group(1))); pts.append(float(m.group(2)))
    if len(fin) < 4: print(name, 'insufficient'); continue
    mp = sum(pts) / len(pts); sd = math.sqrt(sum((a - mp) ** 2 for a in pts) / (len(pts) - 1))
    cs = [pearson([sg[j] for sg in segs], fin) for j in range(1, 20, 2)]
    sp = [pearson(ranks([sg[j] for sg in segs]), ranks(fin)) for j in range(1, 20, 2)]
    print('%-12s %9.4f %8.4f | P ' % (name, mp, 100 * sd / mp) + ' '.join('%5.2f' % c for c in cs))
    print('%-12s %9s %8s | S ' % ('', '', '') + ' '.join('%5.2f' % c for c in sp))
