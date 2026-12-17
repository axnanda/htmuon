#!/usr/bin/env python3
# v5mode.py : (1) r2 det build with the v5-mode code vs without it (VR unset): byte-identical? (2) v5 det (base_merge_v5) with
# VR=v vs r2 det with VR=100+v: byte-identical? Fixed MAXIT, SEED, 2 workers. Stand-ins: sib/pNN_sK for all 25 tests.
import subprocess, os, sys, concurrent.futures as cf
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog')
import mk_seed_r2 as R
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/v5m'; os.makedirs(D, exist_ok=True)
SL = '/home/user/htmuon/cf2291A/seedlog'
def build(base, exe, **kw):
    cfg = dict(seed=1, jf=1, tgt=4, ch=0, alldet=1, dbg=1, nosize=1, variants=2, rows=[], guard='30', wguard='60'); cfg.update(kw)
    src = R.patch_r2(open(base).read(), cfg).replace('#define GUARD 4.75', '#define GUARD 30').replace('#define WGUARD 8.5', '#define WGUARD 60')
    open(exe + '.cpp', 'w').write(src); subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', exe, exe + '.cpp'], check=True)
build(SL + '/base_merge_v5.cpp', D + '/v5det')
build('/home/user/htmuon/cf2291A/sol_final_r2.cpp', D + '/r2det_o5')
build('/home/user/htmuon/cf2291A/sol_final_r2.cpp', D + '/r2det_plain', v5mode=0)
MAXIT = sys.argv[1] if len(sys.argv) > 1 else '1500000'
def run(exe, inst, seed, vr):
    e = dict(os.environ, SEED=str(seed), MAXIT=MAXIT); e.pop('TL', None)
    if vr is not None: e['VR'] = str(vr)
    else: e.pop('VR', None)
    with open(inst, 'rb') as fi:
        return subprocess.run([exe], stdin=fi, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, env=e).stdout
jobs = []
for t in range(1, 26):
    jobs.append(('plain', W + '/sib/p%02d_s1.txt' % t, 11, None))
    jobs.append(('v0', W + '/sib/p%02d_s1.txt' % t, 12, 0))
    jobs.append(('v16', W + '/sib/p%02d_s2.txt' % t, 13, 16))
def job(j):
    kind, inst, seed, vr = j
    if kind == 'plain':
        a = run(D + '/r2det_plain', inst, seed, None); b = run(D + '/r2det_o5', inst, seed, None)
    else:
        a = run(D + '/v5det', inst, seed, vr); b = run(D + '/r2det_o5', inst, seed, 100 + vr)
    return kind, os.path.basename(inst), a == b and len(a) > 0
res = {}
with cf.ThreadPoolExecutor(int(os.environ.get('NP', '2'))) as ex:
    for kind, name, ok in ex.map(job, jobs):
        res.setdefault(kind, []).append((name, ok))
for kind, v in res.items():
    bad = [n for n, ok in v if not ok]
    print('%-6s identical %d/%d %s' % (kind, sum(ok for _, ok in v), len(v), ('DIFFER: ' + ' '.join(bad)) if bad else ''))
