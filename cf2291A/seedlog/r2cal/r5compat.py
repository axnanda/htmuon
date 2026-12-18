#!/usr/bin/env python3
# r5compat.py : the r5 file's compat modes against the r3 file, det, guards off, MAXIT 1.5M, SEED 13, stand-ins s1 and s2 of all
# 25 families: r5 VR=300 (mode 3) vs r3 VR=0 (mode 0); r5 VR=200 vs r3 VR=200 (r2 mode); r5 VR=100 vs r3 VR=100 (v5 mode).
import subprocess, os, concurrent.futures as cf
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/r5c'
def run(exe, vr, f):
    e = dict(os.environ, MAXIT='1500000', SEED='13', VR=str(vr)); [e.pop(k, None) for k in ('TL', 'JF', 'SDV')]
    return subprocess.run([D + '/' + exe], stdin=open(f, 'rb'), capture_output=True, env=e).stdout
jobs = [(t, k, a, b) for t in range(1, 26) for k in (1, 2) for (a, b) in ((300, 0), (200, 200), (100, 100))]
def job(j):
    t, k, v5, v3 = j; f = W + '/sib/p%02d_s%d.txt' % (t, k)
    x, y = run('r5det', v5, f), run('r3det', v3, f); return j, x == y and len(x) > 0
res = {}
with cf.ThreadPoolExecutor(4) as ex:
    for j, ok in ex.map(job, jobs): res[j] = ok
for a, b, name in ((300, 0, 'r5 mode 3 vs r3 mode 0'), (200, 200, 'r5 mode 2 vs r3 mode 2'), (100, 100, 'r5 mode 1 vs r3 mode 1')):
    r = [(t, k) for (t, k, x, y), ok in res.items() if x == a and not ok]
    print('%s: identical %d/50%s' % (name, 50 - len(r), ('  DIFFER: ' + ' '.join('p%02d_s%d' % z for z in sorted(r))) if r else ''))
