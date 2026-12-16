#!/usr/bin/env python3
"""Scaled-down exact study: same v2.1 family parameters at small N, exact optimum by dpexact, annealer at effort k*N
iterations (MAXIT) with the N>=200 machinery forced on (ADAN=1 GSN=1 RUNS=1).  usage: smalln.py OUT.csv N_list seeds k_list"""
import sys, os, subprocess, csv
FAM = {'14': (383, 370, '0.80 0.609 0.612 OP=logu S=band:1:99 R=band:0.019:0.981'),
       '06': (500, 488, '0.80 0.672 0.721 S=pow:95:2.333 span=0.2'),
       '10': (500, 546, '0.80 0.613 0.630 S=sparse:0.8:0:100 Q0=1 R=band:0.04:0.96'),
       '03': (500, 469, '0.25 0.848 0.850 pin=0.0333 OP=logu R=band:0.02:0.98')}
out, NL, seeds, KL = sys.argv[1], [int(x) for x in sys.argv[2].split(',')], int(sys.argv[3]), [int(x) for x in sys.argv[4].split(',')]
D = '/tmp/claude-0/s/780846748192/scratchpad/smalln'; os.makedirs(D, exist_ok=True)
def pts(f, o):
    r = subprocess.run(['../../scorer', f, o], capture_output=True, text=True).stdout
    return float([l.split()[1] for l in r.splitlines() if l.startswith('points')][0])
with open(out, 'a') as fo:
    w = csv.writer(fo)
    for N in NL:
        for fam, (N0, M0, rest) in FAM.items():
            for s in range(1, seeds + 1):
                f = '%s/f%s_n%d_s%d.txt' % (D, fam, N, s); M = max(0, round(M0 * N / N0))
                a = rest.split(); subprocess.run(['python3', 'bin/gen5.py', f, str(N), str(M)] + a[:3] + a[3:] + ['seed=%d' % (1000 + s)], stdout=subprocess.DEVNULL, check=True)
                res = {}
                for k in KL:
                    best = None
                    for rs in (1, 2):
                        o = '%s/o.out' % D
                        env = dict(os.environ, MAXIT=str(k * N), SEED=str(rs), ADAN='1', GSN='1', RUNS='1')
                        subprocess.run(['bin/sol_merge3_rec'], stdin=open(f), stdout=open(o, 'w'), stderr=subprocess.DEVNULL, env=env)
                        p = pts(f, o); res.setdefault(k, []).append(p)
                        if best is None or p > best[0]: best = (p, open(o).read())
                    open('%s/best.out' % D, 'w').write(best[1])
                # exact optimum: certify the best annealer output (or get the better order)
                kmax = max(KL); bo = '%s/bestall.out' % D
                allbest = max(((p, k) for k in KL for p in res[k]))
                r = subprocess.run(['bin/dpexact', f, '%s/best.out' % D], capture_output=True, text=True).stdout.split()
                opt = float(r[r.index('better') + 1]) if 'better' in r else float(r[1])
                for k in KL:
                    for p in res[k]: w.writerow([fam, N, s, k, p, opt]); fo.flush()
