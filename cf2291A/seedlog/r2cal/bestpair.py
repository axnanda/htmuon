#!/usr/bin/env python3
# bestpair.py KA KB [noguard=1] [stand=1] : two final files of the seed table (state rounds KA, KB, possibly on different bases), every
# row re-keyed to its own test's stand-in sib/pNN_s<stand> (b1,b2 from the stand-in bytes, N/M of the stand-in), built as finals
# (wide key, ALLDET=0); each stand-in is a table hit in both, so both replay the same banked run. Outputs must be byte-identical.
# noguard=1 raises GUARD/WGUARD/BGUARD to 30/60/30 (pure logic); otherwise the real constants, one process per core, CPU reported.
import sys, os, json, subprocess, queue, threading
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog'); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed_r2 as R, mk_seed as M
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/bpair'; os.makedirs(D, exist_ok=True); SL = '/home/user/htmuon/cf2291A/seedlog'
KA, KB = int(sys.argv[1]), int(sys.argv[2]); kv = dict(x.split('=', 1) for x in sys.argv[3:]); ng = kv.get('noguard') == '1'; sn = int(kv.get('stand', 1))
BASES = {R.R2TAG: '/home/user/htmuon/cf2291A/sol_final_r2.cpp', R.R3TAG: '/home/user/htmuon/cf2291A/sol_final_r3_readable.cpp', R.R5TAG: '/home/user/htmuon/cf2291A/sol_final_r5_readable.cpp'}
st = json.load(open(SL + '/seedstate.json')); log = M.readlog(SL + '/seedlog.tsv')
Kn = M.knowledge(st, log); key2test = {(T['b1'], T['b2']): i for i, T in Kn.items()}
def fpb(path):
    b = open(path, 'rb').read(); fp = 14695981039346656037
    for c in b: fp ^= c; fp = (fp * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return fp % 73, (fp >> 32) % 71
def nm_of(path):
    t = open(path).read().split(); n = int(t[0]); i = 3 + 4 * n + 2 * n * n; return n, int(t[i])
exes, tests = {}, {}
for tag, K in (('A', KA), ('B', KB)):
    rd = [r for r in st['rounds'] if r['k'] == K][0]; rows, nm = [], {}
    for r in rd['rows']:
        i = key2test[(r[0], r[1])]; f = W + '/sib/p%02d_s%d.txt' % (i, sn); b1, b2 = fpb(f)
        rows.append((b1, b2, r[2], r[3], r[4])); nm[(b1, b2)] = nm_of(f); tests.setdefault(i, {})[tag] = r[3]
    g = ('30', '60', '30') if ng else ('4.75', '8.5', '4.75')
    cfg = dict(seed=1, jf=1, tgt=4, ch=0, alldet=0, dbg=0, nosize=1, variants=rd.get('variants', 4), rows=rows, widekey=True, nm=nm,
               guard=g[0], wguard=g[1], bguard=g[2], tl=rd.get('tl', 4.75), wslack=rd.get('wslack', 3.75))
    s = R.patch_r2(open(BASES[rd['base']]).read(), cfg)
    exe = D + '/' + tag + ('_ng' if ng else ''); open(exe + '.cpp', 'w').write(s)
    subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', exe, exe + '.cpp'], check=True); exes[tag] = exe
both = sorted(i for i, v in tests.items() if 'A' in v and 'B' in v)
q = queue.Queue(); [q.put((i, x)) for i in both for x in ('A', 'B')]; res = {}; lock = threading.Lock()
def worker(c):
    while True:
        try: i, x = q.get_nowait()
        except queue.Empty: return
        e = dict(os.environ); [e.pop(z, None) for z in ('SEED', 'MAXIT', 'JF', 'VR', 'TL', 'SDV')]
        p = subprocess.Popen(['taskset', '-c', str(c), exes[x]], stdin=open(W + '/sib/p%02d_s%d.txt' % (i, sn), 'rb'), stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, env=e)
        o = p.stdout.read(); _, _, ru = os.wait4(p.pid, 0)
        with lock: res[(i, x)] = (o, ru.ru_utime + ru.ru_stime)
ths = [threading.Thread(target=worker, args=(c,)) for c in range(4)]; [t.start() for t in ths]; [t.join() for t in ths]
same = 0
for i in both:
    a, b = res[(i, 'A')], res[(i, 'B')]; eq = a[0] == b[0] and len(a[0]) > 0; same += eq
    print('test %2d  vr %3d -> %3d  CPU %.3f -> %.3f  %s' % (i, tests[i]['A'], tests[i]['B'], a[1], b[1], 'IDENTICAL' if eq else 'DIFFER'))
print('%s: state %d vs state %d on stand-in s%d: identical %d/%d' % ('guards off' if ng else 'real guards', KA, KB, sn, same, len(both)))
