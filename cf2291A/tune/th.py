#!/usr/bin/env python3
"""Tuning / regression harness for CF 2291A (library + small CLI).

Principles (see notes/tune.md):
  * every solver run is one job (binary, env-config, instance, seed, TL); results are cached in db/results.jsonl
  * jobs run on P pinned cores (taskset); job order is shuffled inside blocks so that all configurations of a
    comparison see the same machine conditions on average (this container's throughput fluctuates by +-20 %)
  * the official scorer decides validity/points; solver stderr (VERB=1) gives the iteration count as a covariate
  * statistics are paired per instance; noise comes from within-instance replication (seeds)
"""
import os, sys, json, hashlib, subprocess, threading, queue, time, random, re, glob, math

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
BIN_DIR = os.path.join(HERE, 'bin')
DB_DIR = os.path.join(HERE, 'db')
DB_PATH = os.path.join(DB_DIR, 'results.jsonl')
TMP = os.environ.get('TH_TMP', '/tmp/th_out')
SCORER = os.path.join(ROOT, 'scorer')
CXXFLAGS = ['-O2', '-std=c++17']

# ----------------------------------------------------------------------------------------------------------------
# instances
# ----------------------------------------------------------------------------------------------------------------
SET_DIRS = {'main': 'inst', 'small': 'insts', 'tight': 'inst2', 'pinned': 'inst3'}


def inst_list(name):
    """name: main|big|small|tight|pinned|all|<dir>  -> list of instance ids like 'inst/f0_n500'"""
    if name == 'all':
        return sum((inst_list(s) for s in ('main', 'small', 'tight', 'pinned')), [])
    if name == 'big':
        return [i for i in inst_list('main') if inst_n(i) >= 300]
    d = SET_DIRS.get(name, name)
    return sorted(os.path.join(d, os.path.basename(f)[:-4]) for f in glob.glob(os.path.join(ROOT, d, '*.txt')))


def inst_n(i):
    return int(re.search(r'_n(\d+)', i).group(1))


def inst_fam(i):
    return int(re.match(r'[a-z]+(\d+)_', os.path.basename(i)).group(1))


def inst_set(i):
    d = os.path.dirname(i)
    for k, v in SET_DIRS.items():
        if v == d:
            return k
    return d


def nclass(n):
    return 'N<=60' if n <= 60 else ('N80-200' if n <= 200 else 'N>=300')


# ----------------------------------------------------------------------------------------------------------------
# binaries
# ----------------------------------------------------------------------------------------------------------------
_built = {}


def build(src, flags=None):
    """Compile src (path, or 'git:<ref>:<path>') -> short sha naming the binary in tune/bin/."""
    flags = flags or CXXFLAGS
    if src.startswith('git:'):
        _, ref, path = src.split(':', 2)
        code = subprocess.run(['git', 'show', f'{ref}:{path}'], cwd=ROOT, capture_output=True, check=True).stdout
    else:
        code = open(src if os.path.isabs(src) else os.path.join(ROOT, src), 'rb').read()
    h = hashlib.sha1(code + ' '.join(flags).encode()).hexdigest()[:12]
    out = os.path.join(BIN_DIR, h)
    if not os.path.exists(out):
        os.makedirs(BIN_DIR, exist_ok=True)
        cpp = out + '.cpp'
        open(cpp, 'wb').write(code)
        subprocess.run(['g++'] + flags + ['-o', out + '.tmp', cpp], check=True)
        os.replace(out + '.tmp', out)
    _built[h] = src
    return h


# ----------------------------------------------------------------------------------------------------------------
# result cache
# ----------------------------------------------------------------------------------------------------------------
_db = {}
_db_loaded = False
_db_lock = threading.Lock()


def envstr(e):
    return ','.join(f'{k}={e[k]}' for k in sorted(e))


def jkey(j):
    return f"{j['b']}|{envstr(j['e']) if isinstance(j['e'], dict) else j['e']}|{j['i']}|{j['s']}|{j['tl']}"


def load_db(paths=None):
    global _db_loaded
    if paths is None:
        paths = sorted(glob.glob(os.path.join(DB_DIR, '*.jsonl')))
    for path in paths:
        with open(path) as f:
            for line in f:
                line = line.strip()
                if not line:
                    continue
                try:
                    r = json.loads(line)
                except Exception:
                    continue
                _db[jkey(r)] = r
    _db_loaded = True
    return _db


def job(b, e, i, s, tl=4.6):
    return {'b': b, 'e': dict(e), 'i': i, 's': int(s), 'tl': tl}


def get(j):
    if not _db_loaded:
        load_db()
    return _db.get(jkey(j))


# ----------------------------------------------------------------------------------------------------------------
# runner
# ----------------------------------------------------------------------------------------------------------------
def _run_one(j, core):
    os.makedirs(TMP, exist_ok=True)
    binp = os.path.join(BIN_DIR, j['b'])
    instp = os.path.join(ROOT, j['i'] + '.txt')
    outp = os.path.join(TMP, f'o{core}.txt')
    env = dict(os.environ)
    for k in ('TL', 'SEED', 'MAXIT', 'VERB'):
        env.pop(k, None)
    env.update({k: str(v) for k, v in j['e'].items()})
    env['SEED'] = str(j['s'])
    env['TL'] = str(j['tl'])
    env['VERB'] = '1'
    pre = ['taskset', '-c', str(core)] if core is not None else []
    t0 = time.perf_counter()
    try:
        with open(instp, 'rb') as fin, open(outp, 'wb') as fout:
            p = subprocess.run(pre + [binp], stdin=fin, stdout=fout, stderr=subprocess.PIPE, env=env, timeout=60)
        rc = p.returncode
        err = p.stderr.decode(errors='replace')
    except subprocess.TimeoutExpired:
        rc, err = -999, ''
    w = time.perf_counter() - t0
    m = re.search(r'iters=(\d+) acc=(\d+)', err)
    it, acc = (int(m.group(1)), int(m.group(2))) if m else (0, 0)
    m0 = re.search(r'phase0 done at ([0-9.]+)s', err)
    sc = subprocess.run(pre + [SCORER, instp, outp], capture_output=True).stdout.decode()
    ok = sc.startswith('valid: yes') and rc == 0
    mp = re.search(r'points: ([0-9.eE+-]+)', sc)
    pts = float(mp.group(1)) if (mp and ok) else 0.0
    r = {'b': j['b'], 'e': envstr(j['e']), 'i': j['i'], 's': j['s'], 'tl': j['tl'], 'pts': pts, 'ok': int(ok),
         'it': it, 'acc': acc, 'w': round(w, 3), 'c': core, 'ts': int(time.time())}
    if m0:
        r['p0'] = float(m0.group(1))
    if not ok:
        r['why'] = (sc.strip().splitlines() or ['?'])[1 if sc.startswith('valid: no') else 0][:80] + f' rc={rc}'
    return r


def run_jobs(jobs, P=4, cores=None, tag='', quiet=False, dbfile=None):
    """Run all jobs that are not cached. Order of `jobs` is preserved (shuffle/block before calling)."""
    if not _db_loaded:
        load_db()
    seen = set()
    todo = []
    for j in jobs:
        k = jkey(j)
        if k in _db or k in seen:
            continue
        seen.add(k)
        todo.append(j)
    if not todo:
        return 0
    cores = cores if cores is not None else list(range(P))
    q = queue.Queue()
    for j in todo:
        q.put(j)
    os.makedirs(DB_DIR, exist_ok=True)
    dbf = open(dbfile or DB_PATH, 'a')
    t_start = time.time()
    done = [0]
    bad = [0]

    def worker(core):
        while True:
            try:
                j = q.get_nowait()
            except queue.Empty:
                return
            r = _run_one(j, core)
            with _db_lock:
                _db[jkey(r)] = r
                dbf.write(json.dumps(r, separators=(',', ':')) + '\n')
                dbf.flush()
                done[0] += 1
                if not r['ok']:
                    bad[0] += 1
                    print(f"!! INVALID {r['i']} seed={r['s']} env={r['e']} bin={r['b']}: {r.get('why')}", flush=True)
                if r['w'] > r['tl'] + 0.30 and 'MAXIT' not in r['e']:
                    print(f"!! SLOW {r['i']} seed={r['s']} wall={r['w']} tl={r['tl']} env={r['e']}", flush=True)
                if not quiet and done[0] % 200 == 0:
                    el = time.time() - t_start
                    print(f"  [{tag}] {done[0]}/{len(todo)} jobs, {el:.0f}s elapsed, eta {el / done[0] * (len(todo) - done[0]):.0f}s",
                          flush=True)

    th = [threading.Thread(target=worker, args=(c,)) for c in cores[:P]]
    for t in th:
        t.start()
    for t in th:
        t.join()
    dbf.close()
    if not quiet:
        print(f"  [{tag}] ran {len(todo)} jobs in {time.time() - t_start:.0f}s, invalid={bad[0]}", flush=True)
    return len(todo)


def blocked_order(jobs, block_key, rng):
    """Shuffle jobs inside blocks (same block_key) and shuffle the blocks: configurations of one comparison run
    close together in time, the block sequence is random."""
    blocks = {}
    for j in jobs:
        blocks.setdefault(block_key(j), []).append(j)
    keys = list(blocks)
    rng.shuffle(keys)
    out = []
    for k in keys:
        b = blocks[k]
        rng.shuffle(b)
        out += b
    return out


# ----------------------------------------------------------------------------------------------------------------
# statistics
# ----------------------------------------------------------------------------------------------------------------
def mean(x):
    return sum(x) / len(x)


def var(x):
    if len(x) < 2:
        return 0.0
    m = mean(x)
    return sum((v - m) ** 2 for v in x) / (len(x) - 1)


def collect(b, e, insts, seeds, tl=4.6, field='pts'):
    """-> {inst: [values over seeds]} (missing runs skipped)"""
    out = {}
    for i in insts:
        v = []
        for s in seeds:
            r = get(job(b, e, i, s, tl))
            if r is not None:
                v.append(r[field])
        out[i] = v
    return out


def compare(A, Bv, insts, label='', groups=None, quiet=False):
    """A, Bv: {inst: [pts...]}. Paired per-instance comparison Bv - A.
    Returns dict with total diff, noise SE (within-instance replication), relative mean diff in %, and
    an across-instance SE (generalisation to new instances of the same kind)."""
    d, vd, rel, vrel = [], [], [], []
    for i in insts:
        a, b = A.get(i, []), Bv.get(i, [])
        if not a or not b:
            continue
        ma, mb = mean(a), mean(b)
        di = mb - ma
        vi = var(a) / len(a) + var(b) / len(b)
        d.append(di)
        vd.append(vi)
        if ma > 0:
            rel.append(100.0 * di / ma)
            vrel.append(1e4 * vi / (ma * ma))
        else:
            rel.append(0.0)
            vrel.append(0.0)
    n = len(d)
    if n == 0:
        return None
    tot = sum(d)
    se_noise = math.sqrt(sum(vd))
    mrel = mean(rel)
    se_rel_noise = math.sqrt(sum(vrel)) / n
    se_rel_inst = math.sqrt(var(rel) / n) if n > 1 else float('nan')
    wins = sum(1 for x, v in zip(d, vd) if x > 2 * math.sqrt(v) and x > 1e-9)
    losses = sum(1 for x, v in zip(d, vd) if x < -2 * math.sqrt(v) and x < -1e-9)
    res = {'n': n, 'base': sum(mean(A[i]) for i in insts if A.get(i) and Bv.get(i)), 'diff': tot, 'se': se_noise,
           'z': tot / se_noise if se_noise > 0 else 0.0, 'rel': mrel, 'se_rel': se_rel_noise, 'se_rel_inst': se_rel_inst,
           'wins': wins, 'losses': losses}
    if not quiet:
        print(f"{label:<28s} n={n:3d} base={res['base']:9.3f} diff={tot:+8.3f} ±{se_noise:.3f} (z={res['z']:+5.1f})  "
              f"rel={mrel:+.4f}% ±{se_rel_noise:.4f} (inst-SE {se_rel_inst:.4f})  sig+/-: {wins}/{losses}")
    return res


def report_compare(A, Bv, insts, title=''):
    """Full breakdown: per set, per N class, per family."""
    print(f'== {title}')
    compare(A, Bv, insts, 'ALL')
    for s in ('main', 'small', 'tight', 'pinned'):
        sub = [i for i in insts if inst_set(i) == s]
        if sub:
            compare(A, Bv, sub, f'set {s}')
    sub = [i for i in insts if inst_set(i) == 'main' and inst_n(i) >= 300]
    if sub:
        compare(A, Bv, sub, 'set big')
    for c in ('N<=60', 'N80-200', 'N>=300'):
        sub = [i for i in insts if nclass(inst_n(i)) == c]
        if sub:
            compare(A, Bv, sub, f'class {c}')
    fams = sorted(set(inst_fam(i) for i in insts))
    for f in fams:
        sub = [i for i in insts if inst_fam(i) == f]
        compare(A, Bv, sub, f'family {f}')


def worst_instances(A, Bv, insts, k=8):
    rows = []
    for i in insts:
        a, b = A.get(i, []), Bv.get(i, [])
        if not a or not b:
            continue
        di = mean(b) - mean(a)
        se = math.sqrt(var(a) / len(a) + var(b) / len(b))
        rows.append((di / se if se > 0 else (0 if abs(di) < 1e-9 else math.copysign(99, di)), di, se, i, mean(a)))
    rows.sort()
    print('  most negative / most positive instances (z, diff, se, inst, base):')
    for r in rows[:k] + rows[-k:]:
        print(f'    z={r[0]:+6.1f} diff={r[1]:+.4f} se={r[2]:.4f} {r[3]:<22s} base={r[4]:.4f}')


# ----------------------------------------------------------------------------------------------------------------
# CLI
# ----------------------------------------------------------------------------------------------------------------
def parse_env(s):
    e = {}
    if s:
        for kv in s.split(','):
            if kv:
                k, v = kv.split('=')
                e[k] = v
    return e


def cmd_ab(args):
    """A/B regression test: th.py ab BASE_SRC CAND_SRC [--sets all] [--seeds 1-4] [--tl 4.6] [--ea K=V,..] [--eb K=V,..]"""
    import argparse
    ap = argparse.ArgumentParser(prog='th.py ab')
    ap.add_argument('base')
    ap.add_argument('cand')
    ap.add_argument('--sets', default='all')
    ap.add_argument('--seeds', default='1-2')
    ap.add_argument('--tl', type=float, default=4.6)
    ap.add_argument('--ea', default='')
    ap.add_argument('--eb', default='')
    ap.add_argument('-P', type=int, default=4)
    ap.add_argument('--norun', action='store_true')
    a = ap.parse_args(args)
    lo, hi = (a.seeds.split('-') + [a.seeds])[:2]
    seeds = list(range(int(lo), int(hi) + 1))
    insts = sum((inst_list(s) for s in a.sets.split(',')), [])
    insts = sorted(set(insts))
    bA, bB = build(a.base), build(a.cand)
    eA, eB = parse_env(a.ea), parse_env(a.eb)
    print(f'base {a.base} -> {bA} env[{envstr(eA)}]   cand {a.cand} -> {bB} env[{envstr(eB)}]   '
          f'{len(insts)} instances x seeds {seeds} tl={a.tl}')
    if not a.norun:
        jobs = [job(bA, eA, i, s, a.tl) for i in insts for s in seeds] + [job(bB, eB, i, s, a.tl) for i in insts for s in seeds]
        rng = random.Random(12345)
        jobs = blocked_order(jobs, lambda j: (j['s'], j['i']), rng)
        run_jobs(jobs, P=a.P, tag='ab')
    A = collect(bA, eA, insts, seeds, a.tl)
    Bv = collect(bB, eB, insts, seeds, a.tl)
    report_compare(A, Bv, insts, f'cand - base, seeds {a.seeds}, tl={a.tl}')
    worst_instances(A, Bv, insts)
    # validity / time safety summary
    for nm, b, e in (('base', bA, eA), ('cand', bB, eB)):
        rows = [get(job(b, e, i, s, a.tl)) for i in insts for s in seeds]
        rows = [r for r in rows if r]
        print(f"  {nm}: runs={len(rows)} invalid={sum(1 for r in rows if not r['ok'])} max_wall={max(r['w'] for r in rows):.3f}s")


def cmd_run(args):
    """th.py run SRC [--sets all] [--seeds 1-2] [--tl 4.6] [--env K=V,..] : run + per-set totals and noise"""
    import argparse
    ap = argparse.ArgumentParser(prog='th.py run')
    ap.add_argument('src')
    ap.add_argument('--sets', default='all')
    ap.add_argument('--seeds', default='1-2')
    ap.add_argument('--tl', type=float, default=4.6)
    ap.add_argument('--env', default='')
    ap.add_argument('-P', type=int, default=4)
    ap.add_argument('--norun', action='store_true')
    ap.add_argument('--per', action='store_true')
    a = ap.parse_args(args)
    lo, hi = (a.seeds.split('-') + [a.seeds])[:2]
    seeds = list(range(int(lo), int(hi) + 1))
    insts = sorted(set(sum((inst_list(s) for s in a.sets.split(',')), [])))
    b = build(a.src)
    e = parse_env(a.env)
    if not a.norun:
        jobs = [job(b, e, i, s, a.tl) for i in insts for s in seeds]
        random.Random(777).shuffle(jobs)
        run_jobs(jobs, P=a.P, tag='run')
    summarize(b, e, insts, seeds, a.tl, per=a.per)


def summarize(b, e, insts, seeds, tl=4.6, per=False):
    A = collect(b, e, insts, seeds, tl)
    It = collect(b, e, insts, seeds, tl, 'it')
    Wl = collect(b, e, insts, seeds, tl, 'w')
    Ok = collect(b, e, insts, seeds, tl, 'ok')
    print(f'bin {b} env[{envstr(e)}] tl={tl} seeds={seeds[0]}..{seeds[-1]}')
    if per:
        for i in insts:
            if A[i]:
                print(f"  {i:<22s} mean={mean(A[i]):9.4f} sd={math.sqrt(var(A[i])):.4f} ({100 * math.sqrt(var(A[i])) / max(mean(A[i]), 1e-9):.3f}%) "
                      f"min={min(A[i]):.4f} max={max(A[i]):.4f} it={mean(It[i]) / 1e6:.2f}M (sd {100 * math.sqrt(var(It[i])) / max(mean(It[i]), 1):.0f}%) n={len(A[i])}")
    groups = [('main', lambda i: inst_set(i) == 'main'), ('big', lambda i: inst_set(i) == 'main' and inst_n(i) >= 300),
              ('small', lambda i: inst_set(i) == 'small'), ('tight', lambda i: inst_set(i) == 'tight'),
              ('pinned', lambda i: inst_set(i) == 'pinned')]
    for nm, f in groups:
        sub = [i for i in insts if f(i) and A[i]]
        if not sub:
            continue
        tot = sum(mean(A[i]) for i in sub)
        # sd of a single-seed set total = sqrt(sum of per-instance variances)
        sd1 = math.sqrt(sum(var(A[i]) for i in sub))
        per_seed = []
        for k in range(min(len(A[i]) for i in sub)):
            per_seed.append(sum(A[i][k] for i in sub))
        print(f"  {nm:<7s} n={len(sub):3d} total(mean over seeds)={tot:10.3f}  single-seed sd={sd1:.3f} ({100 * sd1 / tot:.3f}%)  "
              f"per-seed totals: {' '.join(f'{x:.2f}' for x in per_seed[:8])}  invalid={sum(1 for i in sub for o in Ok[i] if not o)} "
              f"max_wall={max(max(Wl[i]) for i in sub):.2f}")


if __name__ == '__main__':
    if len(sys.argv) < 2:
        print(__doc__)
        print(cmd_ab.__doc__)
        sys.exit(0)
    if sys.argv[1] == 'ab':
        cmd_ab(sys.argv[2:])
    elif sys.argv[1] == 'run':
        cmd_run(sys.argv[2:])
    else:
        print('unknown command')
