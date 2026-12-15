#!/usr/bin/env python3
"""Concurrent paired A/B: for each (instance, seed) run A and B at the same time on two cores (parity alternates).
usage: abpair.py OUTCSV BIN_A 'K=V,..'|- BIN_B 'K=V,..'|- SEEDS(a-b|list) inst...   -> rows: inst,seed,ptsA,ptsB"""
import sys, os, subprocess, multiprocessing as mp, itertools
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
out, A, ea, Bb, eb, seeds = sys.argv[1], os.path.abspath(sys.argv[2]), sys.argv[3], os.path.abspath(sys.argv[4]), sys.argv[5], sys.argv[6]
insts = [os.path.abspath(x) for x in sys.argv[7:]]
kv = lambda s: {} if s == '-' else dict(x.split('=', 1) for x in s.split(','))
S = list(range(int(seeds.split('-')[0]), int(seeds.split('-')[1]) + 1)) if '-' in seeds else [int(x) for x in seeds.split(',')]
SCR = '/tmp/claude-0/s/780846748192/scratchpad/ab'; os.makedirs(SCR, exist_ok=True)
def pts(inst, o):
    r = subprocess.run([os.path.join(ROOT, 'scorer'), inst, o], capture_output=True, text=True).stdout
    return float([l.split()[1] for l in r.splitlines() if l.startswith('points')][0])
def job(t):
    k, (inst, s) = t; w = mp.current_process()._identity[0] - 1; c0, c1 = 2 * (w % 2), 2 * (w % 2) + 1
    if k % 2: c0, c1 = c1, c0
    oa = '%s/%s_%d_A.out' % (SCR, os.path.basename(inst), s); ob = '%s/%s_%d_B.out' % (SCR, os.path.basename(inst), s)
    pa = subprocess.Popen(['taskset', '-c', str(c0), A], stdin=open(inst), stdout=open(oa, 'w'), stderr=subprocess.DEVNULL, env=dict(os.environ, SEED=str(s), **kv(ea)))
    pb = subprocess.Popen(['taskset', '-c', str(c1), Bb], stdin=open(inst), stdout=open(ob, 'w'), stderr=subprocess.DEVNULL, env=dict(os.environ, SEED=str(s), **kv(eb)))
    pa.wait(); pb.wait()
    return os.path.basename(inst)[:-4], s, pts(inst, oa), pts(inst, ob)
if __name__ == '__main__':
    tasks = list(enumerate([(i, s) for s in S for i in insts]))
    with mp.Pool(2) as pool, open(out, 'a') as f:
        for r in pool.imap_unordered(job, tasks): f.write('%s,%d,%.10f,%.10f\n' % r); f.flush()
