#!/usr/bin/env python3
# minspeed.py MAXIT REPS input -- exe... : alternate the executables on one core (taskset 0), nothing else running, REPS rounds;
# report min / median CPU (user+sys) per executable. The minimum is robust to interference from other tenants.
import subprocess, os, sys, statistics as S
MX, R, f = sys.argv[1], int(sys.argv[2]), sys.argv[3]; exes = sys.argv[5:]
t = {e: [] for e in exes}
for r in range(R):
    for e in (exes if r % 2 == 0 else exes[::-1]):
        env = dict(os.environ); [env.pop(k, None) for k in ('TL', 'SEED', 'JF', 'VR', 'SDV')]; env['MAXIT'] = MX
        p = subprocess.Popen(['taskset', '-c', '0', e], stdin=open(f, 'rb'), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, env=env)
        _, _, ru = os.wait4(p.pid, 0); t[e].append(ru.ru_utime + ru.ru_stime)
b = min(t[exes[0]])
for e in exes: print('%-28s min %.4f  med %.4f  min/min(first) %.4f' % (os.path.basename(e), min(t[e]), S.median(t[e]), min(t[e]) / b))
