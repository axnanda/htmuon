#!/usr/bin/env python3
"""interleave.py BASE CAND [reps] : standalone interleaved timing on all 68 stand-ins (spk's method).
Per job and rep: base and cand at MAXIT=3M and 300k (order alternating), CPU via wait4, 4 workers pinned.
Whole-run ratio = median of adjacent-pair ratios at 3M; loop-only = (min T3M - min T300k) ratio."""
import os, sys, glob, math, collections
from concurrent.futures import ThreadPoolExecutor
S = '/tmp/claude-0/s/624953554141/scratchpad'
B, C = sys.argv[1], sys.argv[2]; R = int(sys.argv[3]) if len(sys.argv) > 3 else 4
insts = sorted(glob.glob(S + '/inst/*.txt'))
def run(binp, inst, core, mx):
    env = dict(os.environ, MAXIT=mx, SEED='5')
    fd = os.open(inst, os.O_RDONLY); pid = os.fork()
    if pid == 0:
        os.sched_setaffinity(0, {core}); os.dup2(fd, 0); dn = os.open('/dev/null', os.O_WRONLY); os.dup2(dn, 1); os.execve(binp, [binp], env)
    os.close(fd); _, st, ru = os.wait4(pid, 0); return ru.ru_utime + ru.ru_stime
jobs = [(i, r) for r in range(R) for i in insts]
res = collections.defaultdict(lambda: collections.defaultdict(list))
def work(a):
    k, (inst, r) = a; core = k % 4; out = []
    for mx in ('3000000', '300000'):
        order = [('b', B), ('c', C)] if (k + r) % 2 == 0 else [('c', C), ('b', B)]
        for nm, bp in order: out.append((nm + mx, run(bp, inst, core, mx)))
    return inst, out
with ThreadPoolExecutor(4) as ex:
    for inst, out in ex.map(work, enumerate(jobs)):
        d = dict(out)
        for k2, v in d.items(): res[inst][k2].append(v)
fam = collections.defaultdict(lambda: ([], []))
for inst in insts:
    d = res[inst]
    pr = sorted(b / c for b, c in zip(d['b3000000'], d['c3000000'])); whole = pr[len(pr) // 2]
    lb = min(d['b3000000']) - min(d['b300000']); lc = min(d['c3000000']) - min(d['c300000'])
    f = os.path.basename(inst)[:3]; fam[f][0].append(math.log(whole)); fam[f][1].append(math.log(lb / lc))
    print('%-8s whole(median pair) %.3f  loop-only %.3f  base it/s(loop) %.2fM cand %.2fM' % (os.path.basename(inst)[:6], whole, lb / lc, 2.7 / lb, 2.7 / lc))
W = []; L = []
for f in sorted(fam):
    w, l = fam[f]; W += w; L += l
    print('FAM %s whole %.3f loop %.3f' % (f, math.exp(sum(w) / len(w)), math.exp(sum(l) / len(l))))
print('ALL whole %.4f loop %.4f (n=%d, reps=%d)' % (math.exp(sum(W) / len(W)), math.exp(sum(L) / len(L)), len(W), R))
