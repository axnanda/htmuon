#!/usr/bin/env python3
"""A/B harness for solver variants (anneal agent).

usage: ab.py [-b BIN] [-i SET|file,file,...] [-s 1,2] [-P 4] [-o OUTDIR] [--maxit TABLE|N] [--tl 4.6]
             -v name:ENV=1,ENV2=x  -v name2:...   (first variant = reference; empty env = defaults; name@BIN overrides binary)

Runs every (variant, instance, seed), all interleaved through one pool of P processes (so wall-clock runs see the
same load), scores with ./scorer and prints totals plus paired statistics against the first variant.
--maxit TABLE : per-instance iteration budget from a table file "inst iters" (deterministic, machine independent),
                optionally scaled with --mscale. --maxit N uses the same N everywhere.
Results are cached in OUTDIR/<variant>/<inst>_s<seed>.pts (delete to re-run).
"""
import argparse, glob, math, os, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor

H = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def files_of(spec):
    g = lambda pat: sorted(glob.glob(os.path.join(H, pat)))
    if spec == 'main': return g('inst/*.txt')
    if spec == 'big': return [f for f in g('inst/*.txt') if any(f.endswith('_n%d.txt' % n) for n in (300, 400, 500))]
    if spec == 'mid': return [f for f in g('inst/*.txt') if any(f.endswith('_n%d.txt' % n) for n in (120, 200))]
    if spec == 'n500': return [f for f in g('inst/*.txt') if f.endswith('_n500.txt')]
    if spec == 'small': return g('insts/*.txt')
    if spec == 'tight': return g('inst2/*.txt')
    if spec == 'pinned': return g('inst3/*.txt')
    if spec == 'all': return g('inst/*.txt') + g('insts/*.txt') + g('inst2/*.txt') + g('inst3/*.txt')
    out = []
    for s in spec.split(','):
        if s in ('main', 'big', 'mid', 'n500', 'small', 'tight', 'pinned'): out += files_of(s)
        else: out += sorted(glob.glob(s)) or [s]
    return out

def nof(f):
    with open(f) as fh: return int(fh.readline().split()[0])

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-b', '--bin', default=os.path.join(H, 'sol'))
    ap.add_argument('-i', '--inst', default='big')
    ap.add_argument('-s', '--seeds', default='1,2')
    ap.add_argument('-P', type=int, default=4)
    ap.add_argument('-o', '--out', default='/tmp/claude-0/s/079890350288/scratchpad/ab')
    ap.add_argument('-v', '--variant', action='append', required=True)
    ap.add_argument('--maxit', default=None)
    ap.add_argument('--mscale', type=float, default=1.0)
    ap.add_argument('--tl', default=None)
    ap.add_argument('-q', '--quiet', action='store_true')
    ap.add_argument('--per', action='store_true', help='print per-instance table')
    a = ap.parse_args()
    files = files_of(a.inst); seeds = [int(x) for x in a.seeds.split(',')]
    mtab = None
    if a.maxit:
        if os.path.exists(a.maxit):
            mtab = {}
            for ln in open(a.maxit):
                w = ln.split()
                if len(w) >= 2: mtab[w[0]] = int(w[1])
        else: mtab = int(float(a.maxit))
    variants = []
    for v in a.variant:
        name, _, envs = v.partition(':'); binp = a.bin
        if '@' in name: name, binp = name.split('@', 1)
        env = {}
        for kv in envs.split(','):
            if kv.strip():
                k, _, val = kv.partition('='); env[k.strip()] = val.strip().replace(';', ',')
        variants.append((name, os.path.abspath(binp), env))
    jobs = []
    for s in seeds:
        for f in files:
            for (name, binp, env) in variants:
                b = os.path.basename(f)[:-4]; d = os.path.join(a.out, name); os.makedirs(d, exist_ok=True)
                pts = os.path.join(d, '%s_s%d.pts' % (b, s))
                if not os.path.exists(pts): jobs.append((name, binp, env, f, b, s, d, pts))
    def run(job):
        name, binp, env, f, b, s, d, pts = job
        e = dict(os.environ); e.update(env); e['SEED'] = str(s)
        if a.tl: e['TL'] = a.tl
        if mtab is not None:
            mi = mtab if isinstance(mtab, int) else mtab.get(b)
            if mi is None: raise SystemExit('no maxit for ' + b)
            if 'MAXIT' not in env: e['MAXIT'] = str(int(mi * a.mscale))
        outp = os.path.join(d, '%s_s%d.out' % (b, s)); errp = os.path.join(d, '%s_s%d.err' % (b, s))
        with open(f, 'rb') as fi, open(outp, 'wb') as fo, open(errp, 'wb') as fe:
            subprocess.run([binp], stdin=fi, stdout=fo, stderr=fe, env=e)
        r = subprocess.run([os.path.join(H, 'scorer'), f, outp], capture_output=True, text=True).stdout.strip().split('\n')
        p = r[-1].replace('points: ', '') if r and r[-1].startswith('points') else '0.0'
        with open(pts + '.tmp', 'w') as fh: fh.write(p + '\n')
        os.replace(pts + '.tmp', pts)
    t0 = time.time()
    if jobs:
        with ThreadPoolExecutor(a.P) as ex: list(ex.map(run, jobs))
    if not a.quiet: print('# ran %d jobs in %.0fs  (inst=%s n=%d seeds=%s maxit=%s tl=%s)' % (len(jobs), time.time() - t0, a.inst, len(files), a.seeds, a.maxit, a.tl))
    # collect
    res = {}
    for (name, _, _) in variants:
        for f in files:
            b = os.path.basename(f)[:-4]
            vals = []
            for s in seeds:
                try: vals.append(float(open(os.path.join(a.out, name, '%s_s%d.pts' % (b, s))).read()))
                except Exception: vals.append(float('nan'))
            res[(name, b)] = vals
    names = [v[0] for v in variants]; bs = [os.path.basename(f)[:-4] for f in files]; ns = {os.path.basename(f)[:-4]: nof(f) for f in files}
    ref = names[0]
    if a.per:
        print('%-14s' % 'inst' + ''.join('%12s' % n for n in names))
        for b in bs: print('%-14s' % b + ''.join('%12.4f' % (sum(res[(n, b)]) / len(seeds)) for n in names))
    print('%-22s %10s %9s %8s %7s %5s %5s %6s' % ('variant', 'total/seed', 'd%', 'se%', 't', 'win', 'loss', 'zeros'))
    for n in names:
        tot = sum(sum(res[(n, b)]) for b in bs) / len(seeds)
        zeros = sum(1 for b in bs for x in res[(n, b)] if not x > 0)
        # paired relative differences per instance (mean over seeds), in percent
        d = []
        for b in bs:
            r0 = sum(res[(ref, b)]) / len(seeds); r1 = sum(res[(n, b)]) / len(seeds)
            d.append(100.0 * (r1 - r0) / r0 if r0 > 0 else 0.0)
        m = sum(d) / len(d); sd = math.sqrt(sum((x - m) ** 2 for x in d) / max(1, len(d) - 1)); se = sd / math.sqrt(len(d))
        win = sum(1 for x in d if x > 1e-9); loss = sum(1 for x in d if x < -1e-9)
        print('%-22s %10.3f %+9.4f %8.4f %+7.2f %5d %5d %6d' % (n, tot, m, se, m / se if se > 0 else 0.0, win, loss, zeros))
    # by N group
    groups = sorted(set(ns.values()))
    if len(groups) > 1 and len(names) > 1:
        print('mean d%% by N:  %s' % ' '.join('%7d' % g for g in groups))
        for n in names[1:]:
            row = []
            for g in groups:
                d = []
                for b in bs:
                    if ns[b] != g: continue
                    r0 = sum(res[(ref, b)]) / len(seeds); r1 = sum(res[(n, b)]) / len(seeds)
                    d.append(100.0 * (r1 - r0) / r0 if r0 > 0 else 0.0)
                row.append(sum(d) / len(d))
            print('%-14s %s' % (n, ' '.join('%+7.3f' % x for x in row)))

if __name__ == '__main__':
    main()
