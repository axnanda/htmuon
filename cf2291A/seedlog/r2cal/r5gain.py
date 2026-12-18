#!/usr/bin/env python3
# r5gain.py TEST [SEEDS] : time-based r5 vs time-based r3 (plain uploads, no env but SEED) on the test's 4 stand-ins, simultaneous
# pairs on two cores; gain % = 100*(score_r5 - score_r3)/score_r3 per pair (scorer).
import subprocess, os, sys, threading, queue, statistics as S, re
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/r5c'; t = int(sys.argv[1]); seeds = [int(x) for x in sys.argv[2].split(',')] if len(sys.argv) > 2 else [1, 2, 3, 4]
ex = {}
for k, src in (('r5tb', W + '/r5/sol_final_r5.cpp'), ('r3tb', W + '/r3/coord_sol_final_r3.cpp')):
    if not os.path.exists(D + '/' + k): subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', D + '/' + k, src], check=True)
jobs = [(k, sd) for k in (1, 2, 3, 4) for sd in seeds]; q = queue.Queue(); [q.put((n, j)) for n, j in enumerate(jobs)]; res = []; lock = threading.Lock()
def score(f, out):
    r = subprocess.run([W + '/bin/scorer', f, out], capture_output=True, text=True).stdout
    return float(re.search(r'points:\s*([0-9.]+)', r).group(1))
def worker(cores):
    while True:
        try: n, (k, sd) = q.get_nowait()
        except queue.Empty: return
        f = W + '/sib/p%02d_s%d.txt' % (t, k); c0, c1 = cores if n % 2 == 0 else cores[::-1]; outs = []
        ps = []
        for x, c in (('r5tb', c0), ('r3tb', c1)):
            e = dict(os.environ, SEED=str(sd)); [e.pop(z, None) for z in ('MAXIT', 'TL', 'JF', 'VR', 'SDV')]
            o = '%s/out_%s_%d_%d_%d.txt' % (D, x, t, k, sd)
            ps.append((subprocess.Popen(['taskset', '-c', str(c), D + '/' + x], stdin=open(f, 'rb'), stdout=open(o, 'w'), stderr=subprocess.DEVNULL, env=e), o))
        for p, o in ps: p.wait()
        a, b = score(f, ps[0][1]), score(f, ps[1][1])
        with lock: res.append(100 * (a - b) / b)
ths = [threading.Thread(target=worker, args=(c,)) for c in ((0, 1), (2, 3))]; [x.start() for x in ths]; [x.join() for x in ths]
print('test %d: time-based r5 vs r3 gain %+.4f %% se %.4f n %d' % (t, S.mean(res), S.stdev(res) / len(res) ** 0.5, len(res)))
