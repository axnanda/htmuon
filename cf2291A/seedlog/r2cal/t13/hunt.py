#!/usr/bin/env python3
# hunt.py FILES... [mi=1500000] [seed=13] [vr=200] [a=r3det] [b=r5det] [vrb=...]: det binaries (guards off) at fixed MAXIT/SEED, A vs B outputs.
import subprocess, os, sys, concurrent.futures as cf
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/r5c'
files = [a for a in sys.argv[1:] if '=' not in a]; kv = dict(a.split('=', 1) for a in sys.argv[1:] if '=' in a)
mi, sd, vr = kv.get('mi', '1500000'), kv.get('seed', '13'), kv.get('vr', '200'); vrb = kv.get('vrb', vr)
A, B = kv.get('a', D + '/r3det'), kv.get('b', D + '/r5det')
def run(exe, v, f):
    e = dict(os.environ, MAXIT=mi, SEED=sd, VR=v); [e.pop(k, None) for k in ('TL', 'JF', 'SDV')]
    return subprocess.run([exe], stdin=open(f, 'rb'), capture_output=True, env=e).stdout
def job(f): return f, run(A, vr, f), run(B, vrb, f)
bad = 0
with cf.ThreadPoolExecutor(int(kv.get('par', 4))) as ex:
    for f, x, y in ex.map(job, files):
        ok = x == y and len(x) > 0; bad += not ok
        print('%-40s %s' % (os.path.basename(f), 'IDENTICAL' if ok else 'DIFFER'), flush=True)
print('identical %d/%d' % (len(files) - bad, len(files)))
