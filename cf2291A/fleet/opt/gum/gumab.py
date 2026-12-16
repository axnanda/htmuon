#!/usr/bin/env python3
"""Interleaved 3-arm queue (A = GUM 0, B = GUM 1, A2 = GUM 0 duplicate) on 25 v2.1 specs x 2 instances x 3 seeds, TL 4.8,
CPU-only clock (WSL=1000) in every arm, 4 workers on 4 cores; arm order rotated per triple.
rows: spec,inst,seed,arm,points,iters.  usage: gumab.py OUT.csv [BIN] [extra env K=V ...]"""
import sys, os, subprocess, itertools, re, tempfile
from concurrent.futures import ThreadPoolExecutor
out = sys.argv[1]; BIN = sys.argv[2] if len(sys.argv) > 2 else 'gum/smgum_ab'; extra = dict(x.split('=', 1) for x in sys.argv[3:])
specs = os.environ['SPECS'].split() if os.environ.get('SPECS') else [l.split()[0] for l in open('xr/specs_v21.txt') if l.strip()]
INS = [int(x) for x in os.environ.get('INSTS', '1 2').split()]
D = tempfile.mkdtemp(dir='/tmp/claude-0/s/780846748192/scratchpad')
tuples = [(sp, ins, sd) for sd in (1, 2, 3) for ins in INS for sp in specs]   # round-robin over specs
arms = [('A', '0'), ('B', os.environ.get('GUMB', '1')), ('A2', '0')]
jobs = []
for k, t in enumerate(tuples):
    rot = arms[k % 3:] + arms[:k % 3]
    for arm, g in rot: jobs.append((t, arm, g))
def run(job):
    (sp, ins, sd), arm, g = job; f = 'xr/inst/p%s_s%d.txt' % (sp, ins); o = '%s/%s_%d_%d_%s.out' % (D, sp, ins, sd, arm)
    env = dict(os.environ, TL=os.environ.get('TLV', '4.8'), WSL='1000', SEED=str(sd), GUM=g, **extra)
    r = subprocess.run([BIN], stdin=open(f), stdout=open(o, 'w'), stderr=subprocess.PIPE, text=True, env=env)
    it = re.search(r'iters=(\d+)', r.stderr); it = int(it.group(1)) if it else -1
    sc = subprocess.run(['../../scorer', f, o], capture_output=True, text=True).stdout
    pts = float([l.split()[1] for l in sc.splitlines() if l.startswith('points')][0])
    return '%s,%d,%d,%s,%.10f,%d\n' % (sp, ins, sd, arm, pts, it)
with ThreadPoolExecutor(max_workers=4) as ex, open(out, 'a') as fo:
    for line in ex.map(run, jobs): fo.write(line); fo.flush()
