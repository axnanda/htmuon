#!/usr/bin/env python3
"""bench2.py [--maxit N] [--reps R] [--set dev|all|mid|list] SRC_BASE SRC_CAND [...] : robust paired timing.
Each source gets tim.py window timers; for every instance and binary, R reps (interleaved, 4 workers pinned to cores);
per window the minimum over reps is taken, windows summed -> time estimate. Prints ratios base/cand (>1 = faster)."""
import os, sys, glob, subprocess, math, argparse, collections, hashlib
from concurrent.futures import ThreadPoolExecutor
S = '/tmp/claude-0/s/624953554141/scratchpad'
ap = argparse.ArgumentParser(); ap.add_argument('--maxit', default='3000000'); ap.add_argument('--reps', type=int, default=5)
ap.add_argument('--set', default='dev'); ap.add_argument('--seed', default='5'); ap.add_argument('srcs', nargs='+')
a = ap.parse_args()
if a.set == 'dev': insts = [S + f'/inst/p{t}_s1.txt' for t in '02 03 04 05 06 09 10 12 13 14 15 17 18 21 22 23 25'.split()]
elif a.set == 'all': insts = sorted(glob.glob(S + '/inst/*.txt'))
elif a.set == 'mid': insts = sorted(glob.glob(S + '/mid/p*_s1.txt'))
else: insts = a.set.split(',')
bins = []
for s in a.srcs:
    h = hashlib.md5(open(s, 'rb').read()).hexdigest()[:10]
    tb = f'{S}/bin/tw_{h}'
    if not os.path.exists(tb):
        subprocess.run(['python3', S + '/tim.py', s, tb + '.cpp'], check=True)
        subprocess.run(['g++', '-O2', '-std=c++20', tb + '.cpp', '-o', tb], check=True)
    bins.append(tb)
def run(binp, inst, core):
    env = dict(os.environ, MAXIT=a.maxit, SEED=a.seed)
    with open(inst, 'rb') as f:
        r = subprocess.run(['taskset', '-c', str(core), binp], stdin=f, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, env=env)
    line = [l for l in r.stderr.decode().split('\n') if l.startswith('TW')][0]
    return [int(x) for x in line.split()[1:]]
jobs = [(inst, r) for r in range(a.reps) for inst in insts]
res = collections.defaultdict(lambda: collections.defaultdict(list))
def work(args):
    k, (inst, r) = args
    core = k % 4
    order = list(range(len(bins))) if (k + r) % 2 == 0 else list(range(len(bins)))[::-1]
    return inst, [(i, run(bins[i], inst, core)) for i in order]
with ThreadPoolExecutor(4) as ex:
    for inst, out in ex.map(work, enumerate(jobs)):
        for i, w in out: res[inst][i].append(w)
names = [os.path.basename(s).replace('.cpp', '') for s in a.srcs]
print('%-12s' % 'instance' + ''.join('%11s' % (n[:10]) for n in names) + ''.join('%9s' % ('x' + n[:7]) for n in names[1:]) + '   (ms: min-envelope; setup+final ms of base)')
logs = collections.defaultdict(list)
for inst in insts:
    tots = []
    for i in range(len(bins)):
        ws = res[inst][i]; L = min(len(w) for w in ws)
        if any(len(w) != L for w in ws): print('window count mismatch', inst, names[i])
        tots.append(sum(min(w[j] for w in ws) for j in range(L)) / 2.1e6)
    w0 = res[inst][0][0]
    sf = (min(w[0] for w in res[inst][0]) + min(w[-1] for w in res[inst][0])) / 2.1e6
    print('%-12s' % os.path.basename(inst).replace('.txt', '') + ''.join('%11.1f' % t for t in tots) + ''.join('%9.4f' % (tots[0] / t) for t in tots[1:]) + '   %.0f' % sf)
    for i in range(1, len(bins)): logs[i].append(math.log(tots[0] / tots[i]))
for i in range(1, len(bins)):
    v = logs[i]
    print('geomean speed-up %-24s %.4f   (min %.4f, max %.4f)' % (names[i], math.exp(sum(v) / len(v)), math.exp(min(v)), math.exp(max(v))))
print(f'MAXIT={a.maxit} reps={a.reps}')
