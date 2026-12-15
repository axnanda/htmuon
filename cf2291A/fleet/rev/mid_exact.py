#!/usr/bin/env python3
"""Run a solver on generated instances (families of small_cmp.make) and certify with dpexact.
usage: mid_exact.py BIN OUTLOG TL SEEDS NLIST FAMS [W] [SOLSEED]"""
import os, sys, subprocess, multiprocessing as mp, collections
os.environ['BRUTE_IMPORT'] = '1'
args = sys.argv[1:]; sys.argv = ['x']
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import small_cmp as sc
BIN = os.path.abspath(args[0]); OUT = args[1]; TL = args[2]; SEEDS = int(args[3])
NL = [int(x) for x in args[4].split(',')]; FAMS = args[5].split(','); W = int(args[6]) if len(args) > 6 else 4
SOLSEED = args[7] if len(args) > 7 else None
SCR = os.environ.get('SCR2', '/tmp/claude-0/s/780846748192/scratchpad/mx'); os.makedirs(SCR, exist_ok=True)
DPX = os.path.join(sc.ROOT, 'fleet/rev/dpexact')
def job(t):
    fam, n, seed = t
    f = os.path.join(SCR, f'i_{fam}_{n}_{seed}.txt'); o = os.path.join(SCR, f'i_{fam}_{n}_{seed}_{os.path.basename(BIN)}.out')
    if not os.path.exists(f): sc.make(fam, n, seed, f)
    env = dict(os.environ, TL=TL)
    if SOLSEED: env['SEED'] = SOLSEED
    with open(f) as fi, open(o, 'w') as fo: subprocess.run([BIN], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=env)
    r = subprocess.run([DPX, f, o], capture_output=True, text=True).stdout.split()
    sol = float(r[1]) if r[1] != 'INVALID' else 0.0
    better = float(r[r.index('better') + 1]) if 'better' in r else sol
    verdict = [x for x in r if x in ('OPTIMAL_CERT', 'SOL_SUBOPT')][0]
    return (fam, n, seed, sol, better, verdict)
if __name__ == '__main__':
    tasks = [(fam, n, s) for fam in FAMS for n in NL for s in range(1, SEEDS + 1)]
    cnt = collections.Counter(); worst = []
    with mp.Pool(W) as pool, open(OUT, 'w') as log:
        for r in pool.imap_unordered(job, tasks):
            log.write('%s %d %d sol=%.10f opt=%.10f %s\n' % r); log.flush(); cnt[r[5]] += 1
            if r[5] == 'SOL_SUBOPT': worst.append(((r[4] - r[3]) / r[4], r[0], r[1], r[2]))
    worst.sort(reverse=True); print(os.path.basename(BIN), dict(cnt), 'mean gap %.4f%%' % (100 * sum(w[0] for w in worst) / max(1, len(tasks))))
    for w in worst[:12]: print('  gap %.3e fam %s n %d seed %d' % w)
