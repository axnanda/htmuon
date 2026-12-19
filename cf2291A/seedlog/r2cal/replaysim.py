#!/usr/bin/env python3
# replaysim.py : end-to-end row replay check for a final5 file. Each of the 25 rows of the final (state round FINALK) is
# re-keyed to its own test's stand-in sib/pNN_s<SN> (argument 3, default 1) (b1,b2 from the stand-in's bytes, N,M from the stand-in) and built as a
# final-type det build (wide key, ALLDET=0, guards off). The reference is the row's original base with the same row in a
# narrow-key table: r2 rows -> patch_r2 at the round's variant level; v5-mode rows -> base_merge_v5 through mk_seed.patch;
# mode-3 rows of an r5 final -> the r3 base; mode-0 rows of an r5 final -> the r5 base as a round file (ALLDET=1).
# Outputs on the stand-in must be byte-identical.
import sys, os, json, subprocess, concurrent.futures as cf
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog'); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed_r2 as R, mk_seed as M
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/rsim' + (sys.argv[3] if len(sys.argv) > 3 else ''); os.makedirs(D, exist_ok=True); SL = '/home/user/htmuon/cf2291A/seedlog'
FINALK = int(sys.argv[1]) if len(sys.argv) > 1 else 10
FBASE = sys.argv[2] if len(sys.argv) > 2 else '/home/user/htmuon/cf2291A/sol_final_r2.cpp'
SN = int(sys.argv[3]) if len(sys.argv) > 3 else 1   # stand-in index: sib/pNN_s<SN>
st = json.load(open(SL + '/seedstate.json')); rd = [r for r in st['rounds'] if r['k'] == FINALK][0]
K = M.knowledge(st, M.readlog(SL + '/seedlog.tsv'))
key2test = {(T['b1'], T['b2']): i for i, T in K.items()}
def fpb(path):
    b = open(path, 'rb').read(); fp = 14695981039346656037
    for c in b: fp ^= c; fp = (fp * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return fp % 73, (fp >> 32) % 71
def nm_of(path):
    t = open(path).read().split(); n = int(t[0]); i = 3 + 4 * n + 2 * n * n; return n, int(t[i])
rows_final, rows_r2, rows_v5, rows_r3, rows_r5, tests = [], [], [], [], [], []
R3F = R.is_r3(open(FBASE).read()) and not R.is_r4p(open(FBASE).read())   # mode 0 = r3 only on an r3 final
R5F = R.is_r4p(open(FBASE).read())   # mode 0 = r5 on an r5 final: a run banked in an r5 round
nm = {}
for r in rd['rows']:
    i = key2test[(r[0], r[1])]; f = W + '/sib/p%02d_s%d.txt' % (i, SN); b1, b2 = fpb(f); n, m = nm_of(f)
    rows_final.append((b1, b2, r[2], r[3], r[4])); nm[(b1, b2)] = (n, m); tests.append((i, f, r[3]))
    if 100 <= r[3] < 200: rows_v5.append((b1, b2, r[2], r[3] - 100, r[4]))
    elif r[3] < 100 and R3F: rows_r3.append((b1, b2, r[2], r[3], r[4]))     # mode 0 of an r3 final: a banked r3 run
    elif r[3] < 100 and R5F: rows_r5.append((b1, b2, r[2], r[3], r[4]))     # mode 0 of an r5 final: a banked r5 run
    elif 300 <= r[3] < 400: rows_r3.append((b1, b2, r[2], r[3] - 300, r[4]))   # mode 3 of an r5 final: a banked r3 run
    else: rows_r2.append((b1, b2, r[2], r[3] % 100, r[4]))
def build(src_path, exe, cfg, patcher):
    src = patcher(open(src_path).read(), cfg).replace('#define GUARD 4.75', '#define GUARD 30').replace('#define WGUARD 8.5', '#define WGUARD 60')
    open(exe + '.cpp', 'w').write(src); subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', exe, exe + '.cpp'], check=True)
R2 = '/home/user/htmuon/cf2291A/sol_final_r2.cpp'
build(FBASE, D + '/final', dict(seed=1, jf=1, tgt=4, ch=0, alldet=0, dbg=0, nosize=1, variants=rd.get('variants', 4), rows=rows_final, widekey=True, nm=nm, guard='30', wguard='60', bguard='30', tl=4.75, wslack=3.75), R.patch_r2)
build(R2, D + '/ref_r2', dict(seed=1, jf=1, tgt=4, ch=0, alldet=1, dbg=0, nosize=1, variants=5, rows=rows_r2, guard='30', wguard='60'), R.patch_r2)
if rows_r5: build(FBASE, D + '/ref_r5', dict(seed=1, jf=1, tgt=4, ch=0, alldet=1, dbg=0, nosize=1, variants=5, rows=rows_r5, guard='30', wguard='60', bguard='30'), R.patch_r2)
if rows_r3: build('/home/user/htmuon/cf2291A/sol_final_r3_readable.cpp', D + '/ref_r3', dict(seed=1, jf=1, tgt=4, ch=0, alldet=1, dbg=0, nosize=1, variants=5, rows=rows_r3, guard='30', wguard='60', bguard='30'), R.patch_r2)
build(SL + '/base_merge_v5.cpp', D + '/ref_v5', dict(seed=1, jf=1, tgt=4, ch=0, alldet=1, dbg=0, nosize=1, variants=2, rows=rows_v5), M.patch_merge)
def run(exe, f):
    e = dict(os.environ); [e.pop(k, None) for k in ('SEED', 'MAXIT', 'JF', 'VR', 'TL', 'SDV')]
    with open(f, 'rb') as fi: return subprocess.run([exe], stdin=fi, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, env=e).stdout
def job(t):
    i, f, v = t; a = run(D + '/final', f); b = run(D + ('/ref_v5' if 100 <= v < 200 else '/ref_r3' if ((v < 100 and R3F) or 300 <= v < 400) else '/ref_r5' if (v < 100 and R5F) else '/ref_r2'), f)
    return i, v, a == b and len(a) > 0
ok = 0
with cf.ThreadPoolExecutor(4) as ex:
    for i, v, same in ex.map(job, tests): ok += same; print('test %2d var %3d %s' % (i, v, 'IDENTICAL' if same else 'DIFFER'), flush=True)
print('row replays identical to their original base: %d/%d' % (ok, len(tests)))
