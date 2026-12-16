#!/usr/bin/env python3
"""Concurrent paired runs: per (instance, seed) run XR=0 and XR=x at the same time (2 pairs in flight = 4 cores).
usage: pair.py OUT.csv XR TL seeds inst..."""
import sys, subprocess, os, itertools, tempfile
out, xr, tl, seeds = sys.argv[1], sys.argv[2], sys.argv[3], [int(s) for s in sys.argv[4].split(',')]; insts = sys.argv[5:]
D = tempfile.mkdtemp(dir='/tmp/claude-0/s/780846748192/scratchpad')
def start(inst, seed, x, tag):
    env = dict(os.environ, TL=tl, SEED=str(seed), XR=str(x)); o = '%s/%s_%d_%s.out' % (D, os.path.basename(inst), seed, tag)
    return subprocess.Popen(['xr/v7xr'], stdin=open(inst), stdout=open(o, 'w'), stderr=subprocess.DEVNULL, env=env), o
def pts(inst, o):
    r = subprocess.run(['../../scorer', inst, o], capture_output=True, text=True).stdout
    return float([l.split()[1] for l in r.splitlines() if l.startswith('points')][0])
jobs = list(itertools.product(insts, seeds))
with open(out, 'a') as f:
    for k in range(0, len(jobs), 2):
        run = []
        for inst, seed in jobs[k:k + 2]: run.append((inst, seed, start(inst, seed, 0, 'a'), start(inst, seed, xr, 'b')))
        for inst, seed, (pa, oa), (pb, ob) in run:
            pa.wait(); pb.wait(); f.write('%s,%d,%s,%.10f,%.10f\n' % (os.path.basename(inst), seed, xr, pts(inst, oa), pts(inst, ob))); f.flush()
