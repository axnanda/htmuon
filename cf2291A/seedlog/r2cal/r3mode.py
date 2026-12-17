#!/usr/bin/env python3
# r3mode.py : which test families does r3 change? Same r3 det binary, VR=0 (mode 0 = r3) vs VR=200 (mode 2 = r2), MAXIT 1.5M,
# SEED 5, on sib/pNN_s1 and _s2; identical output = r3's own features do not act on that instance.
import subprocess, os, concurrent.futures as cf
W = '/tmp/claude-0/s/426902832024/scratchpad'; exe = W + '/r3r/r3det_i'
def run(f, vr):
    e = dict(os.environ, MAXIT='1500000', SEED='5', VR=str(vr), SDV='1'); [e.pop(k, None) for k in ('TL', 'JF')]
    r = subprocess.run([exe], stdin=open(f, 'rb'), capture_output=True, env=e); return r.stdout, r.stderr.decode()
def job(a):
    t, k = a; f = W + '/sib/p%02d_s%d.txt' % (t, k); o0, e0 = run(f, 0); o2, e2 = run(f, 200)
    return t, k, o0 == o2, 'BEAM' in e0
with cf.ThreadPoolExecutor(4) as ex:
    res = list(ex.map(job, [(t, k) for t in range(1, 26) for k in (1, 2)]))
for t in range(1, 26):
    r = [x for x in res if x[0] == t]
    print('test %2d: mode0==mode2 %s  beam %s' % (t, ' '.join('Y' if x[2] else 'n' for x in r), ' '.join('Y' if x[3] else '-' for x in r)))
