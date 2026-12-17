#!/usr/bin/env python3
# pairjudge.py MULS_JSON : for each test in MULS_JSON {test: [mul_r3, mul_r8]}: simultaneous pairs on two cores, the same stand-in
# and seed: r3 det mode 0 at mul_r3 (VR 0, with the beam) vs r2 det (VR 200 = mode 2) at the round-8 budget mul_r8. The CPU ratio
# R = t_r3/t_r2 is free of the machine's speed level; predicted judge CPU = R x judge readings of rounds 8 and 9 (same r2 budget).
import subprocess, os, re, sys, json, threading, queue, statistics as S, collections
W = '/tmp/claude-0/s/426902832024/scratchpad'; exe = W + '/r3r/r3det_i'
M = {int(k): v for k, v in json.load(open(sys.argv[1])).items()}
J = {8: (4.328, 4.218), 12: (4.312, 4.281), 21: (4.234, 4.375), 25: (4.406, 4.062), 3: (4.187, 4.203), 10: (4.734, 4.390), 23: (3.968, 4.484)}
jobs = [(t, k, sd) for t in M for k in (1, 2, 3, 4) for sd in (13, 14)]
q = queue.Queue(); [q.put((n, j)) for n, j in enumerate(jobs)]; res = collections.defaultdict(list); lock = threading.Lock()
def start(f, sd, vr, jf, core):
    e = dict(os.environ, SEED=str(sd), JF='%.6f' % jf, SDV='1', VR=str(vr)); e.pop('MAXIT', None); e.pop('TL', None)
    return subprocess.Popen(['taskset', '-c', str(core), exe], stdin=open(f, 'rb'), stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, env=e)
def worker(cores):
    while True:
        try: n, (t, k, sd) = q.get_nowait()
        except queue.Empty: return
        f = W + '/sib/p%02d_s%d.txt' % (t, k); c0, c1 = (cores if n % 2 == 0 else cores[::-1])
        vr3, m3, vr2, m8 = M[t]
        p0 = start(f, sd, vr3, m3, c0); p1 = start(f, sd, vr2, m8, c1)
        e0 = p0.communicate()[1].decode(); e1 = p1.communicate()[1].decode()
        t0 = float(re.search(r'cpu=([0-9.]+)', e0).group(1)); t1 = float(re.search(r'cpu=([0-9.]+)', e1).group(1))
        with lock: res[t].append(t0 / t1)
ths = [threading.Thread(target=worker, args=(c,)) for c in ((0, 1), (2, 3))]; [x.start() for x in ths]; [x.join() for x in ths]
out = {}
for t in sorted(res):
    x = res[t]; m = S.mean(x); se = S.stdev(x) / len(x) ** 0.5
    out[t] = dict(R=m, se=se, pred_mean=m * S.mean(J[t]), pred_max=m * max(J[t]))
    print('test %2d: R = t_r3/t_r2(e8) %.4f se %.4f n %d -> judge pred mean %.2f max %.2f  (%s)' % (t, m, se, len(x), out[t]['pred_mean'], out[t]['pred_max'], ' '.join('%.3f' % y for y in x)))
json.dump(out, open(W + '/pairjudge.json', 'w'), indent=1)
