#!/usr/bin/env python3
# roundrun.py K [stand=1] [noguard=0] : state round K (a round file) with every row re-keyed to its test's stand-in sib/pNN_s<stand>,
# real guards; runs each stand-in (one process per core), reports CPU, iterations vs maxIt (SDV), validity and points.
import sys, os, json, subprocess, re, queue, threading
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog'); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed_r2 as R, mk_seed as M
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/rrun'; os.makedirs(D, exist_ok=True); SL = '/home/user/htmuon/cf2291A/seedlog'
K = int(sys.argv[1]); kv = dict(x.split('=', 1) for x in sys.argv[2:]); sn = int(kv.get('stand', 1)); ng = kv.get('noguard') == '1'
BASES = {R.R2TAG: '/home/user/htmuon/cf2291A/sol_final_r2.cpp', R.R3TAG: '/home/user/htmuon/cf2291A/sol_final_r3_readable.cpp', R.R5TAG: '/home/user/htmuon/cf2291A/sol_final_r5_readable.cpp'}
st = json.load(open(SL + '/seedstate.json')); log = M.readlog(SL + '/seedlog.tsv'); Kn = M.knowledge(st, log)
key2test = {(T['b1'], T['b2'] if T['b2'] is not None else -1): i for i, T in Kn.items()}
def fpb(path):
    b = open(path, 'rb').read(); fp = 14695981039346656037
    for c in b: fp ^= c; fp = (fp * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return fp % 73, (fp >> 32) % 71
rd = [r for r in st['rounds'] if r['k'] == K][0]; rows = []; tests = {}
for r in rd['rows']:
    i = key2test[(r[0], r[1])]; f = W + '/sib/p%02d_s%d.txt' % (i, sn); b1, b2 = fpb(f); rows.append((b1, b2, r[2], r[3], r[4])); tests[i] = (f, r)
g = ('30', '60', '30') if ng else ('4.75', '8.5', '4.75')
cfg = dict(seed=rd['seed'], jf=1, tgt=4, ch=0, alldet=rd['alldet'], dbg=1, nosize=1, variants=rd.get('variants', 4), rows=rows,
           guard=g[0], wguard=g[1], bguard=g[2])
s = R.patch_r2(open(BASES[rd['base']]).read(), cfg); exe = D + '/k%d%s' % (K, '_ng' if ng else ''); open(exe + '.cpp', 'w').write(s)
subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', exe, exe + '.cpp'], check=True)
q = queue.Queue(); [q.put(i) for i in sorted(tests)]; res = {}; lock = threading.Lock()
def worker(c):
    while True:
        try: i = q.get_nowait()
        except queue.Empty: return
        f, r = tests[i]; e = dict(PATH='/usr/bin:/bin', SDV='1'); o = D + '/out_k%d_%02d.txt' % (K, i)
        p = subprocess.Popen(['taskset', '-c', str(c), exe], stdin=open(f, 'rb'), stdout=open(o, 'wb'), stderr=subprocess.PIPE, env=e)
        er = p.stderr.read().decode(); _, _, ru = os.wait4(p.pid, 0)
        m = re.search(r'hit=(\d) det=(\d) maxIt=(\d+) iters=(\d+)', er)
        sc = re.search(r'points:\s*([0-9.]+)', subprocess.run([W + '/bin/scorer', f, o], capture_output=True, text=True).stdout)
        with lock: res[i] = (ru.ru_utime + ru.ru_stime, m.groups() if m else None, float(sc.group(1)) if sc else 0.0, r)
ths = [threading.Thread(target=worker, args=(c,)) for c in range(4)]; [t.start() for t in ths]; [t.join() for t in ths]
inv = [i for i in res if res[i][2] <= 0]; cut = [i for i in res if res[i][1] and int(res[i][1][3]) < int(res[i][1][2])]
for i in sorted(res):
    c, m, p, r = res[i]
    print('test %2d  row seed %d vr %3d mul %.6f  hit %s maxIt %s iters %s  CPU %.3f  points %.4f' % (i, r[2], r[3], r[4], m[0] if m else '?', m[2] if m else '?', m[3] if m else '?', c, p))
print('state %d on stand-ins s%d (%s): %d runs, invalid %d %s, ended before maxIt %d %s, max CPU %.3f' % (K, sn, 'guards off' if ng else 'real guards', len(res), len(inv), inv, len(cut), cut, max(v[0] for v in res.values())))
