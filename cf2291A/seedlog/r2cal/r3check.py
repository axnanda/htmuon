#!/usr/bin/env python3
# r3check.py : exactness of the r3 port (fixed MAXIT, det builds, guards off)
#  mode 2 (VR=200+v) == r2 det (variants 4, VR=v); mode 1 (VR=100+v) == base_merge_v5 det (VR=v);
#  mode 0 == r3 det without the o2 gates (VR unset); mode 0 == r3's own source at fixed MAXIT (native MAXIT mode, n>=200)
import subprocess, os, sys, concurrent.futures as cf
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog'); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed_r2 as R
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/r3'; R2 = '/home/user/htmuon/cf2291A/sol_final_r2.cpp'; R3 = D + '/sol_final_r3.cpp'
def build(base, exe, v, **kw):
    cfg = dict(seed=1, jf=1, tgt=4, ch=0, alldet=1, dbg=1, nosize=1, variants=v, rows=[], guard='30', wguard='60', bguard='30'); cfg.update(kw)
    open(exe + '.cpp', 'w').write(R.patch_r2(open(base).read(), cfg)); subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', exe, exe + '.cpp'], check=True)
build(R3, D + '/r3det', 4); build(R3, D + '/r3plain', 4, r3gates=False); build(R2, D + '/r2det4', 4)
open(D + '/r3native.cpp', 'w').write(open(R3).read().replace('wallSlack=3.75', 'wallSlack=100'))
subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', D + '/r3native', D + '/r3native.cpp'], check=True)
V5 = W + '/v5m/v5det'
MAXIT = '1500000'
def run(exe, inst, sd, vr):
    e = dict(os.environ, SEED=str(sd), MAXIT=MAXIT); e.pop('TL', None); e.pop('JF', None)
    if vr is None: e.pop('VR', None)
    else: e['VR'] = str(vr)
    with open(inst, 'rb') as fi: return subprocess.run([exe], stdin=fi, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, env=e).stdout
S = lambda t, k: W + '/sib/p%02d_s%d.txt' % (t, k)
C = []
for t in range(1, 26): C.append(('mode2 v0  == r2', S(t, 1), 81, (D + '/r3det', 200), (D + '/r2det4', 0)))
for t, v in ((3, 22), (6, 20), (19, 20), (10, 23), (23, 23), (15, 24), (6, 16), (19, 21)):
    for k in (1, 2):
        C.append(('mode2 v%d == r2 v%d' % (v, v), S(t, k), 82, (D + '/r3det', 200 + v), (D + '/r2det4', v)))
for t in range(1, 26): C.append(('mode1 v0  == v5', S(t, 2), 83, (D + '/r3det', 100), (V5, 0)))
for t in (6, 19, 2, 14): C.append(('mode1 v16 == v5 v16', S(t, 3), 84, (D + '/r3det', 116), (V5, 16)))
for t in range(1, 26): C.append(('mode0 == r3 without o2 gates', S(t, 1), 85, (D + '/r3det', None), (D + '/r3plain', None)))
for t in (3, 6, 10, 12, 13, 18, 21, 23, 25, 8, 15, 19):
    C.append(('mode0 det == r3 native MAXIT', S(t, 2), 86, (D + '/r3det', None), (D + '/r3native', None)))
def job(c):
    name, inst, sd, (x, vx), (y, vy) = c
    a = run(x, inst, sd, vx); b = run(y, inst, sd, vy); return name, os.path.basename(inst), a == b and len(a) > 0
res = {}
with cf.ThreadPoolExecutor(4) as ex:
    for name, inst, same in ex.map(job, C): res.setdefault(name, []).append((inst, same))
for name in sorted(res):
    v = res[name]; print('%-32s identical %d/%d %s' % (name, sum(x for _, x in v), len(v), ' '.join(i for i, x in v if not x)))
