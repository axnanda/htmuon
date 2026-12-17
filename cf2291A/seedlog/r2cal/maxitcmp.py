#!/usr/bin/env python3
# maxitcmp.py A.cpp B.cpp MAXIT [K=V ...] [glob] : compile A and B (g++ -O2 -std=gnu++20), run both with the same MAXIT env (no other env)
# on every instance of the glob (default: 100 stand-ins + small set + samples), 4 at a time, one per core, and count
# byte-identical outputs. Reports which instances differ, with N, M, and whether the r3 beam gate (bG) applies.
import subprocess, os, sys, glob, queue, threading, hashlib
W = '/tmp/claude-0/s/426902832024/scratchpad'; A, B, MX = sys.argv[1], sys.argv[2], sys.argv[3]
extra = dict(x.split('=', 1) for x in sys.argv[4:] if '=' in x and not x.startswith('/'))
pat = ([x for x in sys.argv[4:] if '=' not in x] or [None])[0]
od = os.path.join(W, 'maxitcmp'); os.makedirs(od, exist_ok=True)
exes = []
for k, s in (('a', A), ('b', B)):
    e = os.path.join(od, k); subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', e, s], check=True); exes.append(e)
if pat: insts = sorted(glob.glob(pat))
else: insts = sorted(glob.glob(W + '/sib/*.txt')) + sorted(glob.glob(W + '/small/*.txt')) + ['/home/user/htmuon/cf2291A/s1.txt', '/home/user/htmuon/cf2291A/s2.txt']
def beam_gate(f):
    t = open(f).read().split(); n = int(t[0]); m = int(t[3 + 4 * n + 2 * n * n])
    return n, m
q = queue.Queue(); [q.put((f, x)) for f in insts for x in (0, 1)]; out = {}
def worker(c):
    while True:
        try: f, x = q.get_nowait()
        except queue.Empty: return
        e = dict(os.environ); [e.pop(k, None) for k in ('TL', 'MAXIT', 'SEED', 'JF', 'VR', 'SDV')]; e['MAXIT'] = MX; e.update(extra)
        with open(f, 'rb') as fi:
            r = subprocess.run(['taskset', '-c', str(c), exes[x]], stdin=fi, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, env=e)
        out[(f, x)] = r.stdout
ts = [threading.Thread(target=worker, args=(c,)) for c in range(4)]; [t.start() for t in ts]; [t.join() for t in ts]
same = 0; diff = []
for f in insts:
    a, b = out[(f, 0)], out[(f, 1)]
    if a == b and len(a) > 0: same += 1
    else: diff.append((os.path.basename(f), beam_gate(f), len(a), len(b)))
print('MAXIT=%s %s: identical outputs %d/%d' % (MX, ' '.join('%s=%s' % kv for kv in extra.items()), same, len(insts)))
for d in diff: print('DIFFER', d)
