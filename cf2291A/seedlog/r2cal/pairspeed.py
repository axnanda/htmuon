#!/usr/bin/env python3
# pairspeed.py A.cpp B.cpp MAXIT N_PAIRS input... : CPU-time ratio A/B on identical work. Both files run the same bare-MAXIT
# path (proven output-identical), so the ratio is the per-iteration speed ratio (plus A's fingerprint where computed).
# Compiled like the judge as far as Linux allows: g++ -O2 -std=c++20 -static -DONLINE_JUDGE. Simultaneous pairs on two cores,
# cores swapped every pair, 2 pairs at a time (4 cores).
import subprocess, os, sys, threading, queue, statistics as S, collections
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/spd'
A, B, MX, NP = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4]); insts = sys.argv[5:]
ex = []
for k, s in (('a', A), ('b', B)):
    e = D + '/' + k; subprocess.run(['g++', '-O2', '-std=c++20', '-static', '-DONLINE_JUDGE', '-o', e, s], check=True, capture_output=True); ex.append(e)
def run(exe, f, core):
    env = dict(os.environ); [env.pop(k, None) for k in ('TL', 'SEED', 'JF', 'VR', 'SDV')]; env['MAXIT'] = MX
    p = subprocess.Popen(['taskset', '-c', str(core), exe], stdin=open(f, 'rb'), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, env=env)
    return p
q = queue.Queue(); [q.put((n, f)) for f in insts for n in range(NP)]; res = collections.defaultdict(list); lock = threading.Lock()
def worker(cores):
    while True:
        try: n, f = q.get_nowait()
        except queue.Empty: return
        c0, c1 = cores if n % 2 == 0 else cores[::-1]
        pa = run(ex[0], f, c0); pb = run(ex[1], f, c1)
        _, _, ra = os.wait4(pa.pid, 0); _, _, rb = os.wait4(pb.pid, 0)
        ta = ra.ru_utime + ra.ru_stime; tb = rb.ru_utime + rb.ru_stime
        with lock: res[f].append((ta / tb, ta, tb))
ths = [threading.Thread(target=worker, args=(c,)) for c in ((0, 1), (2, 3))]; [t.start() for t in ths]; [t.join() for t in ths]
allr = []
for f in insts:
    x = res[f]; r = [y[0] for y in x]; allr += r
    print('%-10s CPU(A)/CPU(B) mean %.4f se %.4f n %d | A %.3f s  B %.3f s' % (os.path.basename(f), S.mean(r), S.stdev(r) / len(r) ** 0.5, len(r), S.mean(y[1] for y in x), S.mean(y[2] for y in x)))
print('all: mean %.4f se %.4f n %d' % (S.mean(allr), S.stdev(allr) / len(allr) ** 0.5, len(allr)))
