#!/usr/bin/env python3
"""ab.py TAG INSTFILE SEEDS ARM [ARM...]   ARM = name:binary[:ENV=V,ENV=V...]  (first arm = base)
Runs every (instance, seed) job with all arms at the same time, one per core (taskset), arm->core rotated per job:
core = (i + k + k // nfiles) % ncores (i = arm index, k = job index). CPU-clock binaries, TL default 4.75.
Results: runs/ab/<TAG>/results.tsv (inst seed arm pts ls ok user sys wall core). Summary: ab.py --sum TAG"""
import sys, os, subprocess, time, resource, math, collections, numpy as np
ROOT = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, ROOT)
import an


def score(inst_path, out_path):
    I = load_path(inst_path)
    p = np.array(open(out_path).read().split(), dtype=int) - 1
    if len(p) != I['n']: return None
    return an.terms(I, p)


_cache = {}
def load_path(path):
    if path not in _cache:
        _cache[path] = an_load_any(path)
    return _cache[path]


def an_load_any(path):
    tok = open(path).read().split()
    n = int(tok[0]); L0 = int(tok[1]); B = int(tok[2]); it = 3
    a = np.array(tok[it:it + 4 * n], dtype=float).reshape(n, 4); it += 4 * n
    S = np.array(tok[it:it + n * n], dtype=float).reshape(n, n); it += n * n
    R = np.array(tok[it:it + n * n], dtype=float).reshape(n, n); it += n * n
    m = int(tok[it]); it += 1
    E = np.array(tok[it:it + 2 * m], dtype=int).reshape(m, 2) - 1 if m else np.zeros((0, 2), int); it += 2 * m
    W = np.array(tok[it:it + 2 * n], dtype=int).reshape(n, 2)
    return dict(n=n, L0=L0, B=B, Q=a[:, 0], O=a[:, 1].astype(np.int64), pin=a[:, 2].astype(np.int64), pout=a[:, 3].astype(np.int64),
                S=S, R=R, m=m, edges=E, lo=W[:, 0], hi=W[:, 1])


def run(tag, instfile, seeds, arms, ncores=4):
    insts = [l.strip() for l in open(instfile) if l.strip()]
    d = os.path.join(ROOT, 'runs', 'ab', tag); os.makedirs(d, exist_ok=True)
    res = open(os.path.join(d, 'results.tsv'), 'a')
    jobs = [(i, s) for s in seeds for i in insts]
    nf = len(insts)
    for k, (inst, seed) in enumerate(jobs):
        procs = []
        for ai, arm in enumerate(arms):
            name, binp, env = arm
            core = (ai + k + k // nf) % ncores
            out = os.path.join(d, f'{os.path.basename(inst)[:-4]}_{name}_S{seed}.out')
            e = dict(os.environ); e.pop('TL', None); e.pop('MAXIT', None); e['SEED'] = str(seed); e.update({kk: vv.replace('{inst}', os.path.basename(inst)[:-4]) for kk, vv in env.items()})
            fi = open(inst); fo = open(out, 'w')
            t0 = time.time()
            p = subprocess.Popen(['taskset', '-c', str(core), os.path.join(ROOT, 'bin', binp)], stdin=fi, stdout=fo, env=e)
            procs.append((p, name, out, core, t0, fi, fo))
        for p, name, out, core, t0, fi, fo in procs:
            _, status, ru = os.wait4(p.pid, 0)
            wall = time.time() - t0; fi.close(); fo.close()
            t = score(inst, out)
            ok = t is not None and t['ok'] and status == 0
            res.write(f'{os.path.basename(inst)[:-4]}\t{seed}\t{name}\t{t["pts"] if t else 0:.6f}\t{t["ls"] if t else -99:.8f}\t{int(ok)}\t'
                      f'{ru.ru_utime:.3f}\t{ru.ru_stime:.3f}\t{wall:.3f}\t{core}\n')
        res.flush()
    res.close()


def summary(tag):
    d = os.path.join(ROOT, 'runs', 'ab', tag)
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(d, 'results.tsv'))]
    by = collections.defaultdict(dict); arms = []
    bad = collections.Counter(); maxu = collections.defaultdict(float)
    for r in rows:
        inst, seed, arm = r[0], r[1], r[2]
        if arm not in arms: arms.append(arm)
        by[(inst, seed)][arm] = float(r[4]);
        if r[5] != '1': bad[arm] += 1
        maxu[arm] = max(maxu[arm], float(r[6]))
    base = arms[0]
    fams = sorted(set(k[0][:3] for k in by))
    print(f'== {tag}: base={base}; jobs={len(by)}')
    for arm in arms[1:]:
        line = f'{arm:14s}'
        allg = []
        for f in fams:
            g = [100 * (v[arm] - v[base]) for k, v in by.items() if k[0][:3] == f and arm in v and base in v]
            allg += g
            if g: line += f'  {f} {np.mean(g):+.3f}+-{np.std(g, ddof=1)/math.sqrt(len(g)) if len(g)>1 else float("nan"):.3f} (n={len(g)})'
        if allg:
            se = np.std(allg, ddof=1) / math.sqrt(len(allg))
            line += f'  | ALL {np.mean(allg):+.3f}+-{se:.3f} ({np.mean(allg)/se:+.1f} se) n={len(allg)}'
        line += f'  invalid={bad[arm]} maxCPU={maxu[arm]:.3f}'
        print(line)
    print(f'{base:14s} invalid={bad[base]} maxCPU={maxu[base]:.3f}')
    b2 = [a for a in arms if a.startswith('base') and a != base]
    if b2:
        b2 = b2[0]
        print(f'-- vs mean of {base} and {b2}:')
        for arm in arms[1:]:
            if arm == b2: continue
            line = f'{arm:14s}'; allg = []
            for f in fams:
                g = [100 * (v[arm] - (v[base] + v[b2]) / 2) for k, v in by.items() if k[0][:3] == f and arm in v and base in v and b2 in v]
                allg += g
                if len(g) > 1: line += f'  {f} {np.mean(g):+.3f}+-{np.std(g, ddof=1)/math.sqrt(len(g)):.3f} (n={len(g)})'
            if len(allg) > 1:
                se = np.std(allg, ddof=1) / math.sqrt(len(allg)); line += f'  | ALL {np.mean(allg):+.3f}+-{se:.3f} ({np.mean(allg)/se:+.1f} se) n={len(allg)}'
            print(line)


if __name__ == '__main__':
    if sys.argv[1] == '--sum':
        for t in sys.argv[2:]: summary(t)
        sys.exit()
    tag, instfile, seeds = sys.argv[1], sys.argv[2], [int(x) for x in sys.argv[3].split(',')]
    arms = []
    for a in sys.argv[4:]:
        parts = a.split(':')
        env = dict(kv.split('=') for kv in parts[2].split(',')) if len(parts) > 2 and parts[2] else {}
        arms.append((parts[0], parts[1], env))
    nc = int(os.environ.get('NCORES', '4'))
    run(tag, instfile, seeds, arms, nc)
    summary(tag)
