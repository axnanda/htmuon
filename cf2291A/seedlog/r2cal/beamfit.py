#!/usr/bin/env python3
# beamfit.py : for the beam tests, local CPU of the instrumented r3 det build (SDV: total cpu, BEAM dt) at the round's row budget
# (JF = mul) and at 0.75 x mul, SEED 13, VR 0, 4 stand-ins each, one process per core. Fits local total = A + b * eff per test.
import subprocess, os, re, sys, json, queue, threading, statistics as S
W = '/tmp/claude-0/s/426902832024/scratchpad'; exe = W + '/r3r/r3det_i'
mul = {8: 0.606558, 12: 0.588615, 21: 0.573018, 25: 0.444274}
jobs = [(t, k, m) for t in mul for k in (1, 2, 3, 4) for m in (mul[t], 0.75 * mul[t])]
q = queue.Queue(); [q.put(j) for j in jobs]; res = {}; lock = threading.Lock()
def worker(c):
    while True:
        try: t, k, m = q.get_nowait()
        except queue.Empty: return
        e = dict(os.environ, SEED='13', VR='0', JF='%.6f' % m, SDV='1'); [e.pop(x, None) for x in ('MAXIT', 'TL')]
        r = subprocess.run(['taskset', '-c', str(c), exe], stdin=open(W + '/sib/p%02d_s%d.txt' % (t, k), 'rb'), stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, env=e)
        s = r.stderr.decode(); tot = float(re.search(r'cpu=([0-9.]+)', s).group(1)); b = re.search(r'dt=([0-9.]+)', s)
        with lock: res[(t, k, round(m, 6))] = (tot, float(b.group(1)) if b else 0.0)
ths = [threading.Thread(target=worker, args=(c,)) for c in range(4)]; [x.start() for x in ths]; [x.join() for x in ths]
out = {}
for t in mul:
    hi = [res[(t, k, round(mul[t], 6))] for k in (1, 2, 3, 4)]; lo = [res[(t, k, round(0.75 * mul[t], 6))] for k in (1, 2, 3, 4)]
    th, tl = S.mean(x[0] for x in hi), S.mean(x[0] for x in lo); bh, bl = S.mean(x[1] for x in hi), S.mean(x[1] for x in lo)
    eh, el = 4 * mul[t], 3 * mul[t]; b = (th - tl) / (eh - el); A = th - b * eh
    out[t] = dict(A=A, b=b, beam_hi=bh, beam_lo=bl, t_hi=th, t_lo=tl, tmax_hi=max(x[0] for x in hi))
    print('test %2d: eff %.3f total %.3f (max %.3f) beam %.3f | eff %.3f total %.3f beam %.3f | local fit total = %.3f + %.4f * eff'
          % (t, eh, th, out[t]['tmax_hi'], bh, el, tl, bl, A, b))
json.dump(out, open(W + '/beamfit.json', 'w'), indent=1)
