#!/usr/bin/env python3
# gates.py SRC TAG : compile SRC (g++ -O2 -std=gnu++20), run it as uploaded (no env) on the 100 stand-ins (sib/), the harness small
# set (60) and both statement samples, 4 at a time, one per core; score with the tournament scorer; report invalid, CPU, RSS,
# sample sum, size, ASCII/CR.
import subprocess, os, sys, re, concurrent.futures as cf, glob, time
W = '/tmp/claude-0/s/426902832024/scratchpad'; src, tag = sys.argv[1], sys.argv[2]
od = os.path.join(W, 'gates', tag); os.makedirs(od, exist_ok=True)
b = open(src, 'rb').read()
print('size %d bytes, ASCII %s, CR %s, NUL %s' % (len(b), all(x < 128 for x in b), b'\r' in b, b'\0' in b))
exe = os.path.join(od, 'bin'); r = subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', exe, src], capture_output=True, text=True)
if r.returncode: print(r.stderr[-2000:]); sys.exit(1)
if r.stderr.strip(): print('compiler warnings:', r.stderr.strip()[:500])
insts = sorted(glob.glob(W + '/sib/*.txt')) + sorted(glob.glob(W + '/small/*.txt')) + ['/home/user/htmuon/cf2291A/s1.txt', '/home/user/htmuon/cf2291A/s2.txt']
cores = [0, 1, 2, 3]
import queue, threading
q = queue.Queue(); [q.put(i) for i in insts]; res = {}
def worker(c):
    while True:
        try: f = q.get_nowait()
        except queue.Empty: return
        o = os.path.join(od, os.path.basename(f)[:-4] + '.out')
        e = dict(os.environ); [e.pop(k, None) for k in ('TL', 'MAXIT', 'SEED', 'JF', 'VR', 'SDV')]
        t0 = time.time()
        with open(f, 'rb') as fi, open(o, 'wb') as fo:
            p = subprocess.Popen(['taskset', '-c', str(c), exe], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=e)
            _, st, ru = os.wait4(p.pid, 0)
        res[f] = (ru.ru_utime, ru.ru_stime, ru.ru_maxrss / 1024, time.time() - t0, os.waitstatus_to_exitcode(st), o)
ths = [threading.Thread(target=worker, args=(c,)) for c in cores]; [t.start() for t in ths]; [t.join() for t in ths]
scorer = W + '/bin/scorer'; inval = []; pts = {}
for f, (u, s, rss, wall, rc, o) in res.items():
    out = subprocess.run([scorer, f, o], capture_output=True, text=True).stdout
    m = re.findall(r'points:\s*([0-9.eE+-]+)', out); p = float(m[-1]) if m else 0.0; pts[f] = p
    if rc != 0 or p <= 0: inval.append((os.path.basename(f), rc, p))
mx = max(res.items(), key=lambda kv: kv[1][0] + kv[1][1])
print('runs %d, invalid %d %s' % (len(res), len(inval), inval[:10]))
print('max user+sys CPU %.3f s (%s), max user %.3f, max wall %.2f s, max RSS %.0f MB' % (mx[1][0] + mx[1][1], os.path.basename(mx[0]),
      max(v[0] for v in res.values()), max(v[3] for v in res.values()), max(v[2] for v in res.values())))
s1 = pts['/home/user/htmuon/cf2291A/s1.txt']; s2 = pts['/home/user/htmuon/cf2291A/s2.txt']
print('samples %.10f + %.10f = %.10f (expected 14.2551175793)' % (s1, s2, s1 + s2))
for grp in ('sib', 'small'):
    v = [pts[f] for f in res if '/%s/' % grp in f]
    print('%s: %d runs, sum %.3f' % (grp, len(v), sum(v)))
