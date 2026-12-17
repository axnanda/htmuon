#!/usr/bin/env python3
# riskpair.py : replay speed of best3's rows (r3 binary) vs best2's (r2 binary) and, for v5-mode rows, vs the v5 base itself.
# Simultaneous pairs on two cores, same stand-in / seed / budget; det builds, guards off. Ratio = CPU(A)/CPU(B).
import subprocess, os, sys, threading, queue, statistics as S, collections
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/rsk'
# (test, seed, v5?, var, mul): best2 rows at risk (judge >= 4.5 s in best2) and controls
ROWS = [(11, 3, True, 0, 1.25912), (19, 3, True, 0, 1.14935), (23, 3, True, 0, 1.02586), (24, 3, True, 0, 0.957524),
        (17, 4, True, 0, 0.966487), (15, 9, False, 0, 1.06603), (16, 8, False, 0, 0.846312), (10, 8, False, 0, 1.1141)]
def cmd(exe, vr, sd, mul):
    e = dict(os.environ); [e.pop(k, None) for k in ('MAXIT', 'TL', 'SDV')]; e.update(SEED=str(sd), VR=str(vr), JF='%.6f' % mul); return e
jobs = []
for t, sd, v5, var, mul in ROWS:
    for k in (1, 2, 3, 4):
        for rep in (0, 1):
            a = (D + '/r3det', (100 if v5 else 200) + var); b = (D + '/r2det', (100 if v5 else 0) + var)
            jobs.append(('r3/r2', t, k, rep, a, b, sd, mul))
            if v5: jobs.append(('r2/v5', t, k, rep, (D + '/r2det', 100 + var), (D + '/v5det', var), sd, mul))
q = queue.Queue(); [q.put((n, j)) for n, j in enumerate(jobs)]; res = collections.defaultdict(list); lock = threading.Lock()
def run(spec, f, core, sd, mul):
    exe, vr = spec
    return subprocess.Popen(['taskset', '-c', str(core), exe], stdin=open(f, 'rb'), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, env=cmd(exe, vr, sd, mul))
def worker(cores):
    while True:
        try: n, (kind, t, k, rep, a, b, sd, mul) = q.get_nowait()
        except queue.Empty: return
        f = W + '/sib/p%02d_s%d.txt' % (t, k); c0, c1 = cores if n % 2 == 0 else cores[::-1]
        pa = run(a, f, c0, sd, mul); pb = run(b, f, c1, sd, mul)
        _, _, ra = os.wait4(pa.pid, 0); _, _, rb = os.wait4(pb.pid, 0)
        with lock: res[(kind, t)].append((ra.ru_utime + ra.ru_stime) / (rb.ru_utime + rb.ru_stime))
ths = [threading.Thread(target=worker, args=(c,)) for c in ((0, 1), (2, 3))]; [x.start() for x in ths]; [x.join() for x in ths]
for (kind, t), x in sorted(res.items()):
    print('%-6s test %2d: ratio %.4f se %.4f n %d' % (kind, t, S.mean(x), S.stdev(x) / len(x) ** 0.5, len(x)))
for kind in ('r3/r2', 'r2/v5'):
    allx = [v for (kk, t), x in res.items() if kk == kind for v in x]
    print('%-6s all: %.4f se %.4f n %d' % (kind, S.mean(allx), S.stdev(allx) / len(allx) ** 0.5, len(allx)))
