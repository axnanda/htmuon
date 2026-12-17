#!/usr/bin/env python3
"""ab.py [--maxit N] [--set dev|all|mid|list] [--seeds 5,7] AB_SRC : compile an A/B source (abinst + step patch in AB form),
run every instance (4 workers pinned), print per-instance speed-up tA/tB (old/new, >1 = new faster) and the geomean."""
import os, sys, glob, subprocess, math, argparse, hashlib
from concurrent.futures import ThreadPoolExecutor
S = '/tmp/claude-0/s/624953554141/scratchpad'
ap = argparse.ArgumentParser(); ap.add_argument('--maxit', default='3000000'); ap.add_argument('--set', default='dev')
ap.add_argument('--seeds', default='5'); ap.add_argument('--tl', default=None); ap.add_argument('src')
a = ap.parse_args()
if a.set == 'dev': insts = [S + f'/inst/p{t}_s1.txt' for t in '02 03 04 05 06 09 10 12 13 14 15 17 18 21 22 23 25'.split()]
elif a.set == 'all': insts = sorted(glob.glob(S + '/inst/*.txt'))
elif a.set == 'mid': insts = sorted(glob.glob(S + '/mid/p*_s1.txt'))
else: insts = a.set.split(',')
h = hashlib.md5(open(a.src, 'rb').read()).hexdigest()[:10]
b = f'{S}/bin/ab_{h}'
if not os.path.exists(b): subprocess.run(['g++', '-O2', '-std=c++20', a.src, '-o', b], check=True)
jobs = [(i, s) for s in a.seeds.split(',') for i in insts]
def work(args):
    k, (inst, sd) = args
    env = dict(os.environ, SEED=sd)
    if a.tl: env['TL'] = a.tl
    else: env['MAXIT'] = a.maxit
    with open(inst, 'rb') as f:
        r = subprocess.run(['taskset', '-c', str(k % 4), b], stdin=f, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, env=env)
    lines = r.stderr.decode().split('\n')
    l = [x for x in lines if x.startswith('AB ')][0].split()
    tA, tB, nA, nB = map(float, l[1:5])
    w = [int(x) for x in [x for x in lines if x.startswith('ABW')][0].split()[1:]]
    # ABBA groups starting at window 1 (window 0 is the partial first window): positions 4g+1..4g+4 = B B A A? use gray(abW)
    arm = lambda i: ((i ^ (i >> 1)) & 1)
    gr = []
    for g0 in range(4, len(w) - 4, 4):
        sA = sum(w[i] for i in range(g0, g0 + 4) if arm(i) == 0); sB = sum(w[i] for i in range(g0, g0 + 4) if arm(i) == 1)
        gr.append(sA / sB)
    gr.sort(); med1 = gr[len(gr) // 2]
    gr = []
    for g0 in range(6, len(w) - 4, 4):
        sA = sum(w[i] for i in range(g0, g0 + 4) if arm(i) == 0); sB = sum(w[i] for i in range(g0, g0 + 4) if arm(i) == 1)
        gr.append(sA / sB)
    gr.sort(); med2 = gr[len(gr) // 2]
    med = (med1 * med2) ** .5
    return inst, sd, med, (tA / nA) / (tB / nB), nA + nB
lg = []
with ThreadPoolExecutor(4) as ex:
    for inst, sd, r, rmean, nw in ex.map(work, enumerate(jobs)):
        print('%-10s seed %-3s windows %5d  speed-up median-of-groups %.4f  (mean-based %.4f)' % (os.path.basename(inst).replace('.txt', ''), sd, nw, r, rmean)); lg.append(math.log(r))
m = sum(lg) / len(lg); sd = (sum((x - m) ** 2 for x in lg) / max(1, len(lg) - 1)) ** .5 / len(lg) ** .5
print('geomean speed-up (loop only, old/new) %.4f  (se %.4f, n %d)' % (math.exp(m), sd, len(lg)))
