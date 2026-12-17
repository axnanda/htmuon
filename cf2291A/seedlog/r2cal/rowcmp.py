#!/usr/bin/env python3
# rowcmp.py OLD.cpp NEW.cpp ROUND STANDINS(e.g. 1,2) [noguard=1] : run every row of state round ROUND forced by env (SEED, VR,
# JF = row mul; the round file is ALLDET=1, so a stand-in runs det with exactly the row's parameters) on its test's stand-ins,
# with both builds, one process per core; compare outputs byte for byte and report CPU. noguard=1 raises GUARD/WGUARD/BGUARD
# to 30/60/30 in both builds (pure logic identity: no guard can fire).
import subprocess, os, sys, json, queue, threading
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog'); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed as M
W = '/tmp/claude-0/s/426902832024/scratchpad'; SL = '/home/user/htmuon/cf2291A/seedlog'; D = W + '/rowcmp'; os.makedirs(D, exist_ok=True)
old, new, K = sys.argv[1], sys.argv[2], int(sys.argv[3]); ks = [int(x) for x in sys.argv[4].split(',')]
kv = dict(x.split('=', 1) for x in sys.argv[5:]); ng = kv.get('noguard') == '1'
ex = []
for tag, src in (('old', old), ('new', new)):
    s = open(src).read()
    if ng:
        for a, b in (('#define GUARD 4.75', '#define GUARD 30'), ('#define WGUARD 8.5', '#define WGUARD 60'), ('#define BGUARD 4.85', '#define BGUARD 30'), ('#define BGUARD 4.75', '#define BGUARD 30')):
            s = s.replace(a, b)
    open(D + '/' + tag + '.cpp', 'w').write(s); subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', D + '/' + tag, D + '/' + tag + '.cpp'], check=True); ex.append(D + '/' + tag)
st = json.load(open(SL + '/seedstate.json')); rd = [r for r in st['rounds'] if r['k'] == K][0]
Kn = M.knowledge(st, M.readlog(SL + '/seedlog.tsv')); k2t = {(T['b1'], T['b2']): i for i, T in Kn.items()}
jobs = []
for r in rd['rows']:
    t = k2t[(r[0], r[1])]
    for k in ks:
        for x in (0, 1): jobs.append((t, k, r[2], r[3], r[4], x))
q = queue.Queue(); [q.put(j) for j in jobs]; res = {}; lock = threading.Lock()
def worker(c):
    while True:
        try: t, k, sd, vr, mul, x = q.get_nowait()
        except queue.Empty: return
        e = dict(os.environ); [e.pop(z, None) for z in ('MAXIT', 'TL', 'SDV')]; e.update(SEED=str(sd), VR=str(vr), JF='%.6f' % mul)
        p = subprocess.Popen(['taskset', '-c', str(c), ex[x]], stdin=open(W + '/sib/p%02d_s%d.txt' % (t, k), 'rb'), stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, env=e)
        o = p.stdout.read(); _, _, ru = os.wait4(p.pid, 0)
        with lock: res[(t, k, x)] = (o, ru.ru_utime + ru.ru_stime)
ths = [threading.Thread(target=worker, args=(c,)) for c in range(4)]; [z.start() for z in ths]; [z.join() for z in ths]
same = 0; n = 0
for r in rd['rows']:
    t = k2t[(r[0], r[1])]
    for k in ks:
        a, b = res[(t, k, 0)], res[(t, k, 1)]; n += 1; eq = a[0] == b[0] and len(a[0]) > 0; same += eq
        print('test %2d s%d vr %3d: old CPU %.3f new CPU %.3f  %s' % (t, k, r[3], a[1], b[1], 'IDENTICAL' if eq else 'DIFFER'))
print('%s: identical %d/%d' % ('guards off (30/60/30)' if ng else 'real guards', same, n))
