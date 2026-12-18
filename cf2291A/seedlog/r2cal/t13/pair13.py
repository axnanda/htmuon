#!/usr/bin/env python3
# pair13.py KA KB TEST FILES... [noguard=1] [tag=x] : the TEST row of state rounds KA and KB, re-keyed to every FILE (one row per
# file, same seed/vr/mul), built as finals (wide key, ALLDET=0, SDV debug line on); both binaries run on every file, one process
# per core, A and B of a file back to back. Prints per file: identical?, maxIt, iters, CPU, score A/B.
import sys, os, json, subprocess, queue, threading, re
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog'); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed_r2 as R, mk_seed as M
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/t13/bin'; os.makedirs(D, exist_ok=True); SL = '/home/user/htmuon/cf2291A/seedlog'
args = [a for a in sys.argv[1:] if '=' not in a]; kv = dict(a.split('=', 1) for a in sys.argv[1:] if '=' in a)
KA, KB, TEST = int(args[0]), int(args[1]), int(args[2]); files = args[3:]; ng = kv.get('noguard') == '1'; tag = kv.get('tag', '')
BASES = {R.R2TAG: '/home/user/htmuon/cf2291A/sol_final_r2.cpp', R.R3TAG: '/home/user/htmuon/cf2291A/sol_final_r3_readable.cpp',
         R.R5TAG: kv.get('r5base', '/home/user/htmuon/cf2291A/sol_final_r5_readable.cpp')}
st = json.load(open(SL + '/seedstate.json')); log = M.readlog(SL + '/seedlog.tsv')
Kn = M.knowledge(st, log); key2test = {(T['b1'], T['b2']): i for i, T in Kn.items()}
def fpb(path):
    b = open(path, 'rb').read(); fp = 14695981039346656037
    for c in b: fp ^= c; fp = (fp * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return fp % 73, (fp >> 32) % 71
def nm_of(path):
    t = open(path).read().split(); n = int(t[0]); i = 3 + 4 * n + 2 * n * n; return n, int(t[i])
exes = {}
for side, K in (('A', KA), ('B', KB)):
    rd = [r for r in st['rounds'] if r['k'] == K][0]
    row = [r for r in rd['rows'] if key2test.get((r[0], r[1])) == TEST][0]
    rows, nm = [], {}
    for f in files:
        b1, b2 = fpb(f); rows.append((b1, b2, row[2], row[3], row[4])); nm[(b1, b2)] = nm_of(f)
    g = ('30', '60', '30') if ng else ('4.75', '8.5', '4.75')
    cfg = dict(seed=1, jf=1, tgt=4, ch=0, alldet=0, dbg=1, nosize=1, variants=rd.get('variants', 4), rows=rows, widekey=True, nm=nm,
               guard=g[0], wguard=g[1], bguard=g[2], tl=rd.get('tl', 4.75), wslack=rd.get('wslack', 3.75))
    base = kv.get('base' + side, BASES[rd['base']])
    s = R.patch_r2(open(base).read(), cfg)
    exe = D + '/' + side + tag + ('_ng' if ng else ''); open(exe + '.cpp', 'w').write(s)
    subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', exe, exe + '.cpp'] + kv.get('cflags', '').split(), check=True); exes[side] = exe
    print('side %s: state %d row %s base %s' % (side, K, row, os.path.basename(base)), flush=True)
q = queue.Queue(); [q.put((f, x)) for f in files for x in ('A', 'B')]; res = {}; lock = threading.Lock()
def worker(c):
    while True:
        try: f, x = q.get_nowait()
        except queue.Empty: return
        e = dict(os.environ); [e.pop(z, None) for z in ('SEED', 'MAXIT', 'JF', 'VR', 'TL')]; e['SDV'] = '1'
        p = subprocess.Popen(['taskset', '-c', str(c), exes[x]], stdin=open(f, 'rb'), stdout=subprocess.PIPE, stderr=subprocess.PIPE, env=e)
        o, er = p.communicate()
        m = re.search(r'maxIt=(\d+) iters=(\d+) cpu=([0-9.]+)', er.decode()); h = re.search(r'hit=(\d)', er.decode())
        of = D + '/out_%s%s_%s.txt' % (x, tag, os.path.basename(f)); open(of, 'wb').write(o)
        sc = subprocess.run([W + '/bin/scorer', f, of], capture_output=True, text=True).stdout
        pts = re.search(r'points:\s*([0-9.]+)', sc)
        with lock: res[(f, x)] = (o, int(m.group(1)) if m else -1, int(m.group(2)) if m else -1, float(m.group(3)) if m else -1,
                                  float(pts.group(1)) if pts else -1, h.group(1) if h else '?')
ths = [threading.Thread(target=worker, args=(c,)) for c in range(int(kv.get('par', 4)))]; [t.start() for t in ths]; [t.join() for t in ths]
same = 0
for f in files:
    a, b = res[(f, 'A')], res[(f, 'B')]; eq = a[0] == b[0] and len(a[0]) > 0; same += eq
    print('%-14s hit %s/%s maxIt %d/%d iters %d/%d cpu %.3f/%.3f pts %.10f/%.10f %s' % (os.path.basename(f), a[5], b[5], a[1], b[1], a[2], b[2],
          a[3], b[3], a[4], b[4], 'IDENTICAL' if eq else 'DIFFER'))
print('%s: state %d vs %d, test %d row: identical %d/%d' % ('guards off' if ng else 'real guards', KA, KB, TEST, same, len(files)))
