#!/usr/bin/env python3
# Paired throughput: per (file, rep) run A and B back-to-back on the same core (order alternates); report mean log ratio and se.
import os, sys, subprocess, argparse, math, threading, queue, statistics
ap = argparse.ArgumentParser()
ap.add_argument('a'); ap.add_argument('b')
ap.add_argument('--maxit', default='500000'); ap.add_argument('--seed', default='1')
ap.add_argument('--files', default='p02,p06,p10,p15,p03,p17,p05,p12,p18')
ap.add_argument('--reps', type=int, default=4); ap.add_argument('--cores', default='0,2')
ap.add_argument('--env', default='')
a = ap.parse_args()
H = os.path.dirname(os.path.abspath(__file__)); SCR = '/tmp/claude-0/s/171399615621/scratchpad'
extra = dict(kv.split('=') for kv in a.env.split(',') if kv)
def timed(binp, f, core):
    env = dict(os.environ, MAXIT=a.maxit, SEED=a.seed, **extra)
    cmd = f'taskset -c {core} {binp} < {H}/../../proxy/inst/{f}_s1.txt > /dev/null 2>&1'
    r = subprocess.run(['bash', '-c', f'TIMEFORMAT=%U; {{ time {cmd} ; }} 2>&1'], env=env, capture_output=True, text=True)
    return float(r.stdout.strip().split()[-1])
q = queue.Queue()
for r in range(a.reps):
    for f in a.files.split(','): q.put((f, r))
res = []
lock = threading.Lock()
def worker(core):
    while True:
        try: f, r = q.get_nowait()
        except queue.Empty: return
        if r % 2 == 0: ta = timed(os.path.abspath(a.a), f, core); tb = timed(os.path.abspath(a.b), f, core)
        else: tb = timed(os.path.abspath(a.b), f, core); ta = timed(os.path.abspath(a.a), f, core)
        with lock: res.append((f, math.log(ta / tb), ta, tb))
ths = [threading.Thread(target=worker, args=(c,)) for c in a.cores.split(',')]
for t in ths: t.start()
for t in ths: t.join()
per = {}
for f, l, ta, tb in res: per.setdefault(f, []).append(l)
for f in sorted(per): print(f'{f}: speedup {math.exp(statistics.mean(per[f])):.3f} (median {math.exp(statistics.median(per[f])):.3f}, n={len(per[f])})')
allv = [l for f, l, _, _ in res]
m = statistics.mean(allv); se = statistics.stdev(allv) / math.sqrt(len(allv))
print(f'ALL: speedup {math.exp(m):.3f}  (log-mean {m:+.4f} se {se:.4f}; median {math.exp(statistics.median(allv)):.3f}; n={len(allv)})')
