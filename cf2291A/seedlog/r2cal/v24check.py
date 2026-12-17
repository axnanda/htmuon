import subprocess, os, sys, concurrent.futures as cf
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog'); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed_r2 as R
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/var'; R2 = '/home/user/htmuon/cf2291A/sol_final_r2.cpp'
def build(base, exe, v, **kw):
    cfg = dict(seed=1, jf=1, tgt=4, ch=0, alldet=1, dbg=1, nosize=1, variants=v, rows=[], guard='30', wguard='60'); cfg.update(kw)
    open(exe + '.cpp', 'w').write(R.patch_r2(open(base).read(), cfg)); subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', exe, exe + '.cpp'], check=True)
build(R2, D + '/r2v4', 4); build(D + '/r2_c15.cpp', D + '/c15', 2); build(R2, D + '/r2v3', 3)
def run(exe, inst, sd, vr):
    e = dict(os.environ, SEED=str(sd), MAXIT='1500000'); e.pop('TL', None); e.pop('JF', None)
    if vr is None: e.pop('VR', None)
    else: e['VR'] = str(vr)
    with open(inst, 'rb') as fi: return subprocess.run([exe], stdin=fi, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, env=e).stdout
S = lambda t, k: W + '/sib/p%02d_s%d.txt' % (t, k)
checks = [('v24 == c15 on p15', S(15, k), sd, (D + '/r2v4', 24), (D + '/c15', None)) for k in (1, 2, 3, 4) for sd in (71, 72)]
checks += [('v4 code, v0 == v3 code v0', S(t, 1), 73, (D + '/r2v4', 0), (D + '/r2v3', 0)) for t in range(1, 26)]
checks += [('c15 == r2 on non-wkC loose (02,14,01,11,24)', S(t, 1), 74, (D + '/c15', None), (D + '/r2v3', 0)) for t in (2, 14, 1, 11, 24)]
checks += [('v24 no-op on non-loose (03,06,13,25)', S(t, 1), 75, (D + '/r2v4', 24), (D + '/r2v4', 0)) for t in (3, 6, 13, 25)]
def job(c):
    name, inst, sd, (x, vx), (y, vy) = c
    a = run(x, inst, sd, vx); b = run(y, inst, sd, vy); return name, os.path.basename(inst), a == b and len(a) > 0
res = {}
with cf.ThreadPoolExecutor(4) as ex:
    for name, inst, same in ex.map(job, checks): res.setdefault(name, []).append((inst, same))
for name, v in res.items(): print('%-46s identical %d/%d %s' % (name, sum(x for _, x in v), len(v), ' '.join(i for i, x in v if not x)))
