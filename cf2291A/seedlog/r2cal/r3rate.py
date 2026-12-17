#!/usr/bin/env python3
# r3rate.py : r3 (mode 0) vs r2 (mode 2) SA-rate factor and the beam's CPU at K 9000, per test, from simultaneous pairs:
# the same r3 det binary (instrumented: BEAM dt) with VR=0 and VR=200 on two cores at once, same stand-in/seed/JF (= the
# refit r2 budget eff/4), 4 stand-ins x 2 seeds, 2 pairs at a time. SA time = total CPU - beam CPU - s0(N).
# f = rate(r3)/rate(r2) = (t2 - s0)/(t0 - beam0 - s0). eff_r3 = eff_r2 * f on the SA part.
import subprocess, os, re, json, threading, queue, statistics as S, collections, sys
W = '/tmp/claude-0/s/426902832024/scratchpad'; exe = W + '/r3r/r3det_i'
eff = {int(k): v for k, v in json.load(open(W + '/refit10.json')).items()}
tests = [int(x) for x in sys.argv[1].split(',')] if len(sys.argv) > 1 else [3, 6, 10, 19, 23, 8, 12, 21, 25]
def s0(n): return 0.10 * (n / 500.0) ** 2 + 0.01
jobs = [(t, k, sd) for t in tests for k in (1, 2, 3, 4) for sd in (64, 65)]
q = queue.Queue(); [q.put((n, j)) for n, j in enumerate(jobs)]; res = collections.defaultdict(list); lock = threading.Lock()
def start(f, sd, vr, jf, core):
    e = dict(os.environ, SEED=str(sd), JF='%.6f' % jf, SDV='1', VR=str(vr)); e.pop('MAXIT', None); e.pop('TL', None)
    return subprocess.Popen(['taskset', '-c', str(core), exe], stdin=open(f, 'rb'), stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, env=e)
def parse(e):
    t = float(re.search(r'cpu=([0-9.]+)', e).group(1)); b = re.search(r'BEAM cpu0=([0-9.]+) dt=([0-9.]+)', e)
    return t, (float(b.group(2)) if b else 0.0)
def worker(cores):
    while True:
        try: n, (t, k, sd) = q.get_nowait()
        except queue.Empty: return
        f = W + '/sib/p%02d_s%d.txt' % (t, k); N = int(open(f).read().split()[0]); c0, c1 = (cores if n % 2 == 0 else cores[::-1])
        p0 = start(f, sd, 0, eff[t] / 4, c0); p1 = start(f, sd, 200, eff[t] / 4, c1)
        e0 = p0.communicate()[1].decode(); e1 = p1.communicate()[1].decode()
        (t0, b0), (t2, b2) = parse(e0), parse(e1)
        with lock: res[t].append(((t2 - s0(N)) / (t0 - b0 - s0(N)), b0, t0, t2, k))
ths = [threading.Thread(target=worker, args=(c,)) for c in ((0, 1), (2, 3))]; [x.start() for x in ths]; [x.join() for x in ths]
out = {}
for t in sorted(res):
    x = res[t]; f = [y[0] for y in x]; b = [y[1] for y in x]
    m = S.median(f); se = 1.25 * S.stdev(f) / len(f) ** 0.5
    out[t] = dict(f=m, se=se, beam_med=S.median(b), beam_max=max(b), t0_max=max(y[2] for y in x), t2_max=max(y[3] for y in x))
    print('test %2d: rate(r3)/rate(r2) median %.4f se %.4f n %d | beam CPU med %.3f max %.3f | total r3 max %.3f, r2 max %.3f | %s'
          % (t, m, se, len(f), S.median(b), max(b), out[t]['t0_max'], out[t]['t2_max'], ' '.join('%.3f' % y for y in f)))
json.dump(out, open(W + '/r3rate.json', 'w'), indent=1)
