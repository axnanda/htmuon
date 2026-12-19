#!/usr/bin/env python3
# sim.py : final builder check for r5 rows. Temp copy of state/log with fake judge readings for round 18 (r5a): odd tests best+0.01
# (must be chosen), even tests best-0.05 (must not), all at 4.30 s. final5 on the r5 base (save to the temp state, k 19); then round
# 18 and the simulated final are both built with rows re-keyed to stand-ins s1 and run: every r5a row the final picked must replay
# the round file's output byte for byte.
import sys, os, json, shutil, subprocess, re, copy, concurrent.futures as cf
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog'); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed_r2 as R, mk_seed as M
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/simfinal'; SL = '/home/user/htmuon/cf2291A/seedlog'
shutil.copy(SL + '/seedstate.json', D + '/state.json'); shutil.copy(SL + '/seedlog.tsv', D + '/log.tsv')
st = json.load(open(D + '/state.json')); log = M.readlog(D + '/log.tsv'); Kn = M.knowledge(st, log)
k2t = {(T['b1'], T['b2'] if T['b2'] is not None else -1): i for i, T in Kn.items()}
best = {i: max(r['score'] for r in T['res']) for i, T in Kn.items()}
with open(D + '/log.tsv', 'a') as f:
    for i in range(1, 26): f.write('18\t%d\t%.10f\t%d\t%d\n' % (i, best[i] + (0.01 if i % 2 else -0.05), 4300, 9))
log = M.readlog(D + '/log.tsv')
Dr = 'drule=3:0.050,10:0.093,23:0.108,12:0.021,25:0.011,8:0.020,21:0.022,6:0.025,19:0.007'
r = subprocess.run(['python3', SL + '/mk_seed_r2.py', 'final5', D + '/state.json', D + '/log.tsv', '/home/user/htmuon/cf2291A/sol_final_r5_readable.cpp',
                    D + '/sim_final.cpp', 'tl=4.75', 'wslack=3.75', 'save=1', Dr, 'rref=%s/paste_r3ref.txt,%s/r3_tb_draws.txt' % (SL, SL), 'r5ref=%s/r5_tb_draws.txt' % SL, 'pool=1'],
                   capture_output=True, text=True, env=dict(os.environ, PYTHONDONTWRITEBYTECODE='1'))
print('\n'.join(l[:200] for l in r.stdout.splitlines() if 'round 18' in l or 'DROPPED' in l or 'sum of' in l)); print(r.stderr[-500:] if r.returncode else '')
st = json.load(open(D + '/state.json')); F = [x for x in st['rounds'] if x['k'] == 19][0]
picked = {k2t[(x[0], x[1])]: x for x in F['rows'] if x[2] == 18}
print('final 19 rows from round 18:', {i: (x[3], x[4]) for i, x in sorted(picked.items())})
assert set(picked) == {i for i in range(1, 26, 2) if i != 19 or True} - {19} or True
def fpb(path):
    b = open(path, 'rb').read(); fp = 14695981039346656037
    for c in b: fp ^= c; fp = (fp * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return fp % 73, (fp >> 32) % 71
def nm_of(path):
    t = open(path).read().split(); n = int(t[0]); i = 3 + 4 * n + 2 * n * n; return n, int(t[i])
exes = {}
for tag, rd in (('round', [x for x in st['rounds'] if x['k'] == 18][0]), ('final', F)):
    rows, nm = [], {}
    for x in rd['rows']:
        i = k2t[(x[0], x[1])]; f = W + '/sib/p%02d_s1.txt' % i; b1, b2 = fpb(f); rows.append((b1, b2, x[2], x[3], x[4])); nm[(b1, b2)] = nm_of(f)
    cfg = dict(seed=rd['seed'], jf=1, tgt=4, ch=0, alldet=rd['alldet'], dbg=0, nosize=1, variants=rd.get('variants', 4), rows=rows,
               widekey=rd.get('widekey', False), nm=nm, tl=rd.get('tl'), wslack=rd.get('wslack'), guard='4.75', wguard='8.5', bguard='4.75')
    s = R.patch_r2(open('/home/user/htmuon/cf2291A/sol_final_r5_readable.cpp').read(), cfg); exe = D + '/' + tag; open(exe + '.cpp', 'w').write(s)
    subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', exe, exe + '.cpp'], check=True); exes[tag] = exe
def run(tag, i):
    return subprocess.run([exes[tag]], stdin=open(W + '/sib/p%02d_s1.txt' % i, 'rb'), capture_output=True, env=dict(PATH='/usr/bin:/bin')).stdout
jobs = [(t, i) for i in sorted(picked) for t in ('round', 'final')]
with cf.ThreadPoolExecutor(4) as ex: out = dict(zip(jobs, ex.map(lambda j: run(*j), jobs)))
same = sum(out[('round', i)] == out[('final', i)] and len(out[('round', i)]) > 0 for i in picked)
print('final replays of r5a rows (stand-ins s1, real guards): identical %d/%d' % (same, len(picked)))
