#!/usr/bin/env python3
# simbud.py EXE ROUND : run every row of state round ROUND at its own budget/variant/seed (env JF = mul, VR, SEED) on its test's
# 4 stand-ins, one process per core (guards off in EXE), and report local CPU per test (user+sys) next to the 4.45 s target.
import subprocess, os, sys, json, queue, threading, statistics as S
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog'); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed as M
W = '/tmp/claude-0/s/426902832024/scratchpad'; SL = '/home/user/htmuon/cf2291A/seedlog'; exe, K = sys.argv[1], int(sys.argv[2])
st = json.load(open(SL + '/seedstate.json')); rd = [r for r in st['rounds'] if r['k'] == K][0]
Kn = M.knowledge(st, M.readlog(SL + '/seedlog.tsv')); key2test = {(T['b1'], T['b2']): i for i, T in Kn.items()}
jobs = []
for r in rd['rows']:
    t = key2test[(r[0], r[1])]
    for k in (1, 2, 3, 4): jobs.append((t, k, r[2], r[3], r[4]))
q = queue.Queue(); [q.put(j) for j in jobs]; res = {}; lock = threading.Lock()
def worker(c):
    while True:
        try: t, k, sd, vr, mul = q.get_nowait()
        except queue.Empty: return
        e = dict(os.environ); [e.pop(x, None) for x in ('MAXIT', 'TL', 'SDV')]; e.update(SEED=str(sd), VR=str(vr), JF='%.6f' % mul)
        p = subprocess.Popen(['taskset', '-c', str(c), exe], stdin=open(W + '/sib/p%02d_s%d.txt' % (t, k), 'rb'), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, env=e)
        _, status, ru = os.wait4(p.pid, 0)
        with lock: res[(t, k)] = ru.ru_utime + ru.ru_stime
ths = [threading.Thread(target=worker, args=(c,)) for c in range(4)]; [x.start() for x in ths]; [x.join() for x in ths]
allt = []
for r in rd['rows']:
    t = key2test[(r[0], r[1])]; x = [res[(t, k)] for k in (1, 2, 3, 4)]; allt += x
    print('test %2d vr %3d mul %.4f: local CPU %s  mean %.3f max %.3f' % (t, r[3], r[4], ' '.join('%.3f' % y for y in x), S.mean(x), max(x)))
print('all rows: mean %.3f, max %.3f' % (S.mean(allt), max(allt)))
