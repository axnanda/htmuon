import subprocess, os, sys, concurrent.futures as cf
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog'); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed_r2 as R
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/var'; R2 = '/home/user/htmuon/cf2291A/sol_final_r2.cpp'
def build(base, exe, v):
    cfg = dict(seed=1, jf=1, tgt=4, ch=0, alldet=1, dbg=1, nosize=1, variants=v, rows=[], guard='30', wguard='60')
    open(exe + '.cpp', 'w').write(R.patch_r2(open(base).read(), cfg)); subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', exe, exe + '.cpp'], check=True)
build(R2, D + '/r2v5', 5)
def run(exe, inst, sd, vr):
    e = dict(os.environ, SEED=str(sd), MAXIT='1500000'); e.pop('TL', None); e.pop('JF', None)
    if vr is None: e.pop('VR', None)
    else: e['VR'] = str(vr)
    with open(inst, 'rb') as fi: return subprocess.run([exe], stdin=fi, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, env=e).stdout
S = lambda t, k: W + '/sib/p%02d_s%d.txt' % (t, k)
C = [('level5 v0 == level4 v0', S(t, 2), 91, (D + '/r2v5', 0), (D + '/r2v4', 0)) for t in range(1, 26)]
C += [('level5 v24 == level4 v24 (p15)', S(15, k), 92, (D + '/r2v5', 24), (D + '/r2v4', 24)) for k in (1, 2)]
C += [('v%d changes p%02d' % (v, t), S(t, 1), 93, (D + '/r2v5', v), (D + '/r2v5', 0)) for v in (25, 26, 27, 28) for t in (2, 14)]
def job(c):
    name, inst, sd, (x, vx), (y, vy) = c
    a = run(x, inst, sd, vx); b = run(y, inst, sd, vy); return name, a == b and len(a) > 0
res = {}
with cf.ThreadPoolExecutor(4) as ex:
    for name, same in ex.map(job, C): res.setdefault(name, []).append(same)
for name, v in res.items(): print('%-34s identical %d/%d' % (name, sum(v), len(v)))
