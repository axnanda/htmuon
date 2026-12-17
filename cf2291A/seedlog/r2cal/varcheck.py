#!/usr/bin/env python3
import subprocess, os, sys, concurrent.futures as cf
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog'); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed_r2 as R
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/var'
R2 = '/home/user/htmuon/cf2291A/sol_final_r2.cpp'
def build(base, exe, v):
    cfg = dict(seed=1, jf=1, tgt=4, ch=0, alldet=1, dbg=1, nosize=1, variants=v, rows=[], guard='30', wguard='60')
    src = R.patch_r2(open(base).read(), cfg)
    open(exe + '.cpp', 'w').write(src); subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', exe, exe + '.cpp'], check=True)
B = {}
for name, base, v in (('r2a', R2, 2), ('r2b', R2, 3), ('c03', D + '/r2_c03.cpp', 2), ('c10', D + '/r2_c10.cpp', 2), ('c06', D + '/r2_c06.cpp', 2)):
    build(base, D + '/' + name, v); B[name] = D + '/' + name
B['v5'] = W + '/v5m/v5det'
MAXIT = '1500000'
def run(exe, inst, seed, vr):
    e = dict(os.environ, SEED=str(seed), MAXIT=MAXIT); e.pop('TL', None); e.pop('JF', None)
    if vr is None: e.pop('VR', None)
    else: e['VR'] = str(vr)
    with open(inst, 'rb') as fi: return subprocess.run([exe], stdin=fi, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, env=e).stdout
S = lambda t, k: W + '/sib/p%02d_s%d.txt' % (t, k)
small = sorted(os.listdir(W + '/small'))[::6]
checks = []
for t in range(1, 26): checks.append(('a r2b v0 == r2a', S(t, 1), 41, ('r2b', None), ('r2a', None)))
for f in small: checks.append(('a r2b v0 == r2a', W + '/small/' + f, 42, ('r2b', None), ('r2a', None)))
for t in range(1, 26): checks.append(('b r2b v100 == v5', S(t, 2), 43, ('r2b', 100), ('v5', 0)))
for t in range(1, 26): checks.append(('b r2b v116 == v5 v16', S(t, 3), 44, ('r2b', 116), ('v5', 16)))
for k in (1, 2, 3, 4):
    for sd in (45, 46): checks.append(('c r2b v22 == c03', S(3, k), sd, ('r2b', 22), ('c03', None)))
for t in (10, 23):
    for k in (1, 2, 3, 4):
        for sd in (47, 48): checks.append(('d r2b v23 == c10', S(t, k), sd, ('r2b', 23), ('c10', None)))
for t, k in ((6, 1), (6, 2), (19, 1), (19, 3)):
    for sd in (49, 50): checks.append(('e r2b v20 == c06 (W)', S(t, k), sd, ('r2b', 20), ('c06', None)))
for t, k in ((6, 3), (6, 4), (19, 2), (19, 4)):
    checks.append(('e c06 == r2 on A (c06 off)', S(t, k), 51, ('c06', None), ('r2a', None)))
    checks.append(('e r2b v20 != r2 on A (forced)', S(t, k), 51, ('r2b', 20), ('r2a', None)))
for t in (3, 6, 10, 19, 23):
    checks.append(('f v21 differs from v0', S(t, 1), 52, ('r2b', 21), ('r2b', 0)))
def job(c):
    name, inst, sd, (x, vx), (y, vy) = c
    a = run(B[x], inst, sd, vx); b = run(B[y], inst, sd, vy)
    return name, os.path.basename(inst), a == b and len(a) > 0 and len(b) > 0
res = {}
with cf.ThreadPoolExecutor(4) as ex:
    for name, inst, same in ex.map(job, checks): res.setdefault(name, []).append((inst, same))
for name in sorted(res):
    v = res[name]; n = sum(s for _, s in v)
    print('%-32s identical %d/%d  %s' % (name, n, len(v), ' '.join(i for i, s in v if not s)[:150]))
