#!/usr/bin/env python3
# family x N matrix of gap% (ref - mean 4.6s)/ref, and LENMAX=30 effect at 4.6 s
import glob, os
D = os.path.dirname(os.path.abspath(__file__))
def rd(p):
    try: return float(open(p).read().strip())
    except Exception: return None
G = {}; L = {}; K = {}
for f in sorted(glob.glob(D + '/inst/*.txt')):
    b = os.path.basename(f)[:-4]; fam, n = b.rsplit('_n', 1); n = int(n)
    opt = rd(D + '/inst/' + b + '.optpts')
    r46 = [rd(p) for p in sorted(glob.glob(D + '/r46_*/' + b + '.pts'))]
    refs = [rd(p) for p in glob.glob(D + '/ref_*/' + b + '.pts') + glob.glob(D + '/k46_*/' + b + '.pts')]
    best = max(r46 + refs + ([opt] if opt else [])); mean = sum(r46) / len(r46)
    G.setdefault(fam, {})[n] = (best - mean) / best * 100
    k = rd(D + '/k46_len30/' + b + '.pts'); L.setdefault(fam, {})[n] = (k - mean) / best * 100; K[fam] = 'OPT' if opt else 'best-known'
Ns = [30, 80, 150, 300, 500]
print('gap%% = (reference - mean of 2 seeds at 4.6 s) / reference;  [..] = change with LENMAX=30 at 4.6 s (1 run), %% of reference')
print('%-22s %-10s ' % ('family', 'ref') + ' '.join('%16s' % ('N=%d' % n) for n in Ns))
for fam in sorted(G, key=lambda f: -max(G[f].values())):
    print('%-22s %-10s ' % (fam, K[fam]) + ' '.join('%7.2f [%+6.2f]' % (G[fam][n], L[fam][n]) for n in Ns))
