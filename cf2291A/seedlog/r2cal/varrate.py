#!/usr/bin/env python3
# varrate.py : per (test, variant) the iteration-rate factor rate(variant)/rate(v0) of the r2b det build, from simultaneous pairs
# (VR=0 and VR=v on two cores at once, same instance/seed/JF = the test's round-8 mul), 4 siblings x 3 seeds, 2 pairs at a time.
import subprocess, os, re, json, threading, queue, statistics as S, collections, sys
W = '/tmp/claude-0/s/426902832024/scratchpad'; SL = '/home/user/htmuon/cf2291A/seedlog'
sys.path.insert(0, SL); import mk_seed as M
st = json.load(open(SL + '/seedstate.json')); rd8 = st['rounds'][-1]
K = M.knowledge(dict(rounds=[r for r in st['rounds'] if r.get('base') in (None, '988a83e53c17')]), M.readlog(SL + '/seedlog.tsv'))
mul = {i: [r[4] for r in rd8['rows'] if r[0] == T['b1'] and r[1] == T['b2']][0] for i, T in K.items()}
exe = W + '/var/r2b'
plan = [(3, 22), (10, 23), (23, 23), (6, 20), (19, 20)]
jobs = [(t, v, k, sd) for t, v in plan for k in (1, 2, 3, 4) for sd in (61, 62, 63)]
q = queue.Queue(); [q.put((n, j)) for n, j in enumerate(jobs)]; res = collections.defaultdict(list); lock = threading.Lock()
def start(f, sd, vr, jf, core):
    e = dict(os.environ, SEED=str(sd), JF='%.6f' % jf, SDV='1', VR=str(vr)); e.pop('MAXIT', None); e.pop('TL', None)
    return subprocess.Popen(['taskset', '-c', str(core), exe], stdin=open(f, 'rb'), stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, env=e)
def worker(cores):
    while True:
        try: n, (t, v, k, sd) = q.get_nowait()
        except queue.Empty: return
        f = W + '/sib/p%02d_s%d.txt' % (t, k); c0, c1 = (cores if n % 2 == 0 else cores[::-1])
        p0 = start(f, sd, 0, mul[t], c0); p1 = start(f, sd, v, mul[t], c1)
        e0 = p0.communicate()[1].decode(); e1 = p1.communicate()[1].decode()
        t0 = float(re.search(r'cpu=([0-9.]+)', e0).group(1)); t1 = float(re.search(r'cpu=([0-9.]+)', e1).group(1))
        with lock: res[(t, v)].append(t0 / t1)
ths = [threading.Thread(target=worker, args=(c,)) for c in ((0, 1), (2, 3))]; [x.start() for x in ths]; [x.join() for x in ths]
out = []
for (t, v), x in sorted(res.items()):
    m = S.median(x); se = 1.25 * S.stdev(x) / len(x) ** 0.5
    print('test %2d variant %d: rate(v)/rate(v0) median %.4f  se %.4f  n %d  %s' % (t, v, m, se, len(x), ' '.join('%.3f' % y for y in x)))
    out.append('%d %d %.6f %.6f %d\n' % (t, v, m, se, len(x)))
open(W + '/var/varrate.txt', 'w').write('# test variant rate_factor se n\n' + ''.join(out))
