#!/usr/bin/env python3
"""Compare a solver with the exhaustive optimum on many small instances.
usage: small_cmp.py BIN OUTLOG [TL] [seeds] [nlist] [fams] [workers]
fams: comma list of gen.cpp families (0-12) and/or 'p' for proxy/gen3.py variants."""
import sys, os, subprocess, random, multiprocessing as mp, tempfile
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
if __name__ == '__main__' or 'BRUTE_IMPORT' not in os.environ:
    BIN = os.path.abspath(sys.argv[1]); OUT = sys.argv[2]
    TL = sys.argv[3] if len(sys.argv) > 3 else '0.3'
    SEEDS = int(sys.argv[4]) if len(sys.argv) > 4 else 20
    NL = [int(x) for x in (sys.argv[5] if len(sys.argv) > 5 else '2,3,4,5,6,7,8,9').split(',')]
    FAMS = (sys.argv[6] if len(sys.argv) > 6 else ','.join(map(str, range(13))) + ',p,u,z').split(',')
    W = int(sys.argv[7]) if len(sys.argv) > 7 else 4
SCR = os.environ.get('SCR', '/tmp/claude-0/s/780846748192/scratchpad/small')
os.makedirs(SCR, exist_ok=True)
BRUTE = os.path.join(ROOT, 'fleet/rev/brute')
SEEDENV = os.environ.get('SOLSEED')

def zgen(f, n, seed):
    """adversarial small instances: ties, zeros, Q=0, pinned agents, exact / near-exact / huge budgets"""
    rnd = random.Random(seed * 7777 + n)
    L0 = rnd.choice([1, rnd.randint(1, 200000)])
    O = [rnd.choice([0, rnd.randint(0, 50000), rnd.randint(0, 50)]) for _ in range(n)]
    pin = [rnd.choice([1, rnd.randint(1, 10000)]) for _ in range(n)]
    pout = [rnd.randint(1, 10000) for _ in range(n)]
    qmode = rnd.randint(0, 2)
    Q = [0.0 if qmode == 0 else (100.0 if qmode == 1 and rnd.random() < 0.3 else round(rnd.uniform(0, 100), 3)) for _ in range(n)]
    smode = rnd.randint(0, 3); rmode = rnd.randint(0, 3)
    def sval():
        if smode == 0: return float(rnd.randint(0, 3))
        if smode == 1: return 0.0 if rnd.random() < 0.8 else round(rnd.uniform(0, 100), 3)
        if smode == 2: return 100.0 if rnd.random() < 0.5 else 0.0
        return round(rnd.uniform(0, 100), 3)
    def rval():
        if rmode == 0: return 0.0
        if rmode == 1: return float(rnd.randint(0, 1))
        if rmode == 2: return round(rnd.uniform(0, 0.05), 3)
        return round(rnd.uniform(0, 1), 3)
    S = [[0.0 if i == j else sval() for j in range(n)] for i in range(n)]
    R = [[0.0 if i == j else rval() for j in range(n)] for i in range(n)]
    hp = list(range(n)); rnd.shuffle(hp)
    if rnd.random() < 0.4: hp.sort(key=lambda i: (O[i] / pin[i], rnd.random()))
    pos = [0] * n
    for k, a in enumerate(hp): pos[a] = k
    def cost(order):
        c = 0; T = L0
        for a in order: c += pin[a] * T + pout[a] * O[a]; T += O[a]
        return c
    ch = cost(hp)
    bm = rnd.randint(0, 3)
    B = ch if bm == 0 else (ch + rnd.randint(0, 3) if bm == 1 else (int(ch * rnd.uniform(1.0, 1.5)) if bm == 2 else 10**15))
    B = max(B, ch); B = min(B, 10**15)
    E = set(); wantM = rnd.choice([0, 0, rnd.randint(0, n), rnd.randint(0, 3 * n)])
    for _ in range(wantM * 3):
        if len(E) >= wantM: break
        a, b = rnd.randrange(n), rnd.randrange(n)
        if a == b: continue
        if a > b: a, b = b, a
        E.add((hp[a], hp[b]))
    wm = rnd.randint(0, 3)
    lr = []
    for i in range(n):
        if wm == 0: l, r = 1, n
        elif wm == 1:
            g = rnd.randint(0, 2)
            if g == 0: l = r = pos[i] + 1
            elif g == 1: l, r = 1, n
            else: l, r = max(1, pos[i] + 1 - rnd.randint(0, 2)), min(n, pos[i] + 1 + rnd.randint(0, 2))
        elif wm == 2: l, r = max(1, pos[i] + 1 - rnd.randint(0, n)), min(n, pos[i] + 1 + rnd.randint(0, n))
        else: l, r = (1, n) if rnd.random() < 0.7 else (pos[i] + 1, pos[i] + 1)
        lr.append((l, r))
    with open(f, 'w') as fh:
        fh.write(f"{n} {L0} {B}\n")
        for i in range(n): fh.write(f"{Q[i]:.3f} {O[i]} {pin[i]} {pout[i]}\n")
        for row in S: fh.write(' '.join(f"{x:.3f}" for x in row) + "\n")
        for row in R: fh.write(' '.join(f"{x:.3f}" for x in row) + "\n")
        fh.write(f"{len(E)}\n")
        for u, v in sorted(E): fh.write(f"{u+1} {v+1}\n")
        for l, r in lr: fh.write(f"{l} {r}\n")
def make(fam, n, seed, f):
    if fam == 'z':
        zgen(f, n, seed)
    elif fam == 'u':
        rnd = random.Random(seed * 1000 + n + 77)
        rho = rnd.uniform(0.3, 0.99); kappa = rnd.uniform(rho, 1.0); S = rnd.choice(['unif', 'lowS', 'sparse']); R = rnd.choice(['unif', 'low'])
        q0 = '1' if (S == 'sparse' and rnd.random() < 0.5) else '0'
        subprocess.run(['python3', os.path.join(ROOT, 'proxy/gen3.py'), f, str(n), '0', '1.0', str(rho), str(kappa),
                        f'S={S}', f'R={R}', f'Q0={q0}', f'seed={seed}'], stdout=subprocess.DEVNULL, check=True)
    elif fam == 'p':
        rnd = random.Random(seed * 1000 + n)
        M = rnd.randint(0, 2 * n); full = rnd.choice([0.25, 0.5, 0.8]); rho = rnd.uniform(0.55, 0.99)
        kappa = rnd.uniform(rho, 1.0); S = rnd.choice(['unif', 'unif', 'lowS', 'sparse']); R = rnd.choice(['unif', 'low'])
        q0 = '1' if (S == 'sparse' and rnd.random() < 0.5) else '0'; wf = rnd.choice([0.1, 0.2, 0.4])
        subprocess.run(['python3', os.path.join(ROOT, 'proxy/gen3.py'), f, str(n), str(M), str(full), str(rho), str(kappa),
                        f'S={S}', f'R={R}', f'Q0={q0}', f'seed={seed}', f'wfrac={wf}'], stdout=subprocess.DEVNULL, check=True)
    else:
        with open(f, 'w') as fh: subprocess.run([os.path.join(ROOT, 'gen'), str(seed + 90000), str(n), fam], stdout=fh, check=True)

def job(t):
    fam, n, seed = t
    f = os.path.join(SCR, f'i_{fam}_{n}_{seed}.txt'); o = f[:-4] + '.out'
    make(fam, n, seed, f)
    b = subprocess.run([BRUTE, f], capture_output=True, text=True).stdout.split()
    opt = float(b[1]); feas = int(b[3]); nopt = int(b[5])
    if feas == 0:
        os.remove(f); return (fam, n, seed, opt, 0.0, True, 0, 0, 0.0)
    env = dict(os.environ, TL=TL)
    if SEEDENV: env['SEED'] = SEEDENV
    with open(f) as fi, open(o, 'w') as fo: subprocess.run([BIN], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=env)
    s = subprocess.run([os.path.join(ROOT, 'scorer'), f, o], capture_output=True, text=True).stdout
    pts = 0.0; valid = 'valid: yes' in s
    for line in s.splitlines():
        if line.startswith('points:'): pts = float(line.split()[1])
    gap = (opt - pts) / opt if opt > 0 else 0.0
    keep = (not valid) or gap > 1e-9
    if not keep:
        os.remove(f); os.remove(o)
    return (fam, n, seed, opt, pts, valid, feas, nopt, gap)
if __name__ == '__main__':
    tasks = [(fam, n, s) for fam in FAMS for n in NL for s in range(1, SEEDS + 1)]
    with mp.Pool(W) as pool, open(OUT, 'w') as log:
        bad = 0; inval = 0; tot = 0; worst = []
        for r in pool.imap_unordered(job, tasks):
            tot += 1; fam, n, seed, opt, pts, valid, feas, nopt, gap = r
            log.write('%s %d %d opt=%.10f sol=%.10f valid=%d feas=%d nopt=%d gap=%.3e\n' % r); log.flush()
            if not valid and feas > 0: inval += 1
            if gap > 1e-9: bad += 1; worst.append((gap, fam, n, seed))
        worst.sort(reverse=True)
        print(f'total {tot}  invalid(feasible exists) {inval}  gap>1e-9 {bad}')
        for w in worst[:20]: print('  gap %.3e fam %s n %d seed %d' % w)
