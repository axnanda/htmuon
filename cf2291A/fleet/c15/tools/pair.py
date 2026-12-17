#!/usr/bin/env python3
"""pair.py TAG --arms NAME=BIN[:K=V,K=V] ... --inst FILES... --seeds S... [--tl 4.75] [--cores 0,1,2,3]
Runs all arms of one job (instance, seed) at the same time, one per core, rotating arm->core per job.
CPU-clock builds only. Writes W/out/pair/TAG/results.tsv and prints paired gains 100 ln(arm/arm0) per family and total."""
import sys, os, subprocess, time, math, itertools, re, collections
W = '/tmp/claude-0/s/487886871918/scratchpad/c15'
args = sys.argv[1:]; tag = args[0]; i = 1; arms = []; inst = []; seeds = []; tl = '4.75'; cores = [0, 1, 2, 3]; summ_only = False
mode = None
while i < len(args):
    a = args[i]
    if a in ('--arms', '--inst', '--seeds'): mode = a; i += 1; continue
    if a == '--tl': tl = args[i+1]; i += 2; continue
    if a == '--cores': cores = [int(x) for x in args[i+1].split(',')]; i += 2; continue
    if a == '--summary': summ_only = True; i += 1; continue
    if mode == '--arms': arms.append(a)
    elif mode == '--inst': inst.append(a)
    elif mode == '--seeds': seeds.append(a)
    i += 1
def parse_arm(a):
    name, rest = a.split('=', 1)
    if ':' in rest: b, e = rest.split(':', 1)
    else: b, e = rest, ''
    env = dict(kv.split('=', 1) for kv in e.split(',') if kv)
    return name, b, env
arms = [parse_arm(a) for a in arms]
od = os.path.join(W, 'out/pair', tag); os.makedirs(od, exist_ok=True)
res_path = os.path.join(od, 'results.tsv')
done = set()
if os.path.exists(res_path):
    for line in open(res_path):
        f = line.rstrip('\n').split('\t'); done.add((f[0], f[1], f[2]))
def score(instf, outf):
    r = subprocess.run([W + '/bin/scorer', instf, outf], capture_output=True, text=True)
    m = re.search(r'points:\s*([0-9.eE+-]+)', r.stdout)
    v = float(m.group(1)) if m else 0.0
    return v if 'valid: yes' in r.stdout or v > 0 else 0.0
if not summ_only:
    jobs = [(f, s) for s in seeds for f in inst]
    for k, (f, s) in enumerate(jobs):
        b = os.path.basename(f)[:-4]
        if all((b, s, a[0]) in done for a in arms): continue
        procs = []
        for j, (name, binp, env) in enumerate(arms):
            core = cores[(j + k) % len(cores)]
            e = dict(os.environ); e.pop('MAXIT', None); e['SEED'] = s; e['TL'] = tl; e.update(env)
            outf = os.path.join(od, '%s_%s_%s.out' % (b, s, name))
            fi = open(f); fo = open(outf, 'w')
            t0 = time.time()
            p = subprocess.Popen(['taskset', '-c', str(core), binp if binp.startswith('/') else os.path.join(W, binp)], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=e)
            procs.append((name, p, outf, fi, fo, t0))
        rows = []
        for name, p, outf, fi, fo, t0 in procs:
            _, st, ru = os.wait4(p.pid, 0)
            fi.close(); fo.close()
            pts = score(f, outf)
            rows.append('%s\t%s\t%s\t%.10f\t%.3f\t%.3f\t%d' % (b, s, name, pts, ru.ru_utime, time.time() - t0, st))
        with open(res_path, 'a') as fr:
            for r in rows: fr.write(r + '\n')
# summary
data = collections.defaultdict(dict); util = collections.defaultdict(list)
for line in open(res_path):
    f = line.rstrip('\n').split('\t'); data[(f[0], f[1])][f[2]] = float(f[3]); util[f[2]].append(float(f[4]))
names = [a[0] for a in arms] if arms else sorted({k for v in data.values() for k in v})
base = names[0]
def stats(xs):
    n = len(xs)
    if n == 0: return float('nan'), float('nan'), 0
    m = sum(xs)/n
    if n < 2: return m, float('nan'), n
    sd = math.sqrt(sum((x-m)**2 for x in xs)/(n-1)); return m, sd/math.sqrt(n), n
fams = sorted({k[0][:3] for k in data})
print('tag', tag, 'jobs', len(data))
hdr = '%-8s' % 'family' + ''.join('%22s' % nm for nm in names[1:])
print(hdr)
for fam in fams + ['TOTAL']:
    line = '%-8s' % fam
    for nm in names[1:]:
        xs = []
        for (b, s), v in data.items():
            if fam != 'TOTAL' and b[:3] != fam: continue
            if base in v and nm in v and v[base] > 0 and v[nm] > 0: xs.append(100*math.log(v[nm]/v[base]))
        m, se, n = stats(xs)
        line += '%14.3f +- %5.3f' % (m, se) if n > 1 else '%22s' % ('n=%d' % n)
    print(line)
inv = {nm: sum(1 for v in data.values() if nm in v and v[nm] <= 0) for nm in names}
print('invalid', inv, 'max user', {nm: max(util[nm]) if util[nm] else 0 for nm in names})
