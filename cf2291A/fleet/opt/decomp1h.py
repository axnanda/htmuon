#!/usr/bin/env python3
"""(c) Where does the 1 h solution differ from the 4.6 s ones?  For each instance with a 1 h row:
- score decomposition 100*[ln P_1h - ln P_4.6] = gain term 100*dln(Q+G) + cost term -100*dC/B + risk term -0.2*dE
  (mean over the 4.6 s seeds);
- agent classes: pinned (lo = hi), windowed (narrower than [1, n]), in a precedence pair, free;
- position shifts |pos_1h - pos_4.6| per class (median, share > 20 positions, share <= 5);
- edges: share of 1 h edges also present in the 4.6 s order; for the 1 h edges NOT present, whether both endpoints moved
  <= 5 positions ("local re-pairing") or one moved > 20 ("coarse move");
- where the gain comes from along the order: G and cost contributions per position decile (1 h minus 4.6 s, by the 1 h
  position of the agent).
usage: decomp1h.py LONG.csv BASE46.csv [inst dir]"""
import sys, csv, collections, os
import numpy as np
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'gap'))
from charstats import load
LONG, BASE = sys.argv[1], sys.argv[2]; IDIR = sys.argv[3] if len(sys.argv) > 3 else 'inst'
rows = lambda f: [r for r in csv.reader(open(f)) if len(r) >= 7]
lng = {r[0]: r for r in rows(LONG)}; base = collections.defaultdict(list)
for r in rows(BASE): base[r[0]].append(r)
def ev(inst, o):
    n, L0, B, A, S, R, E, W = inst; O = A[:, 1].astype(np.int64); pin = A[:, 2].astype(np.int64); pout = A[:, 3].astype(np.int64)
    Q = A[:, 0].sum(); T = L0 + np.concatenate([[0], np.cumsum(O[o])[:-1]])
    cj = pin[o] * T + pout[o] * O[o]; s = S[o[:-1], o[1:]]; r = R[o[:-1], o[1:]]
    return dict(G=s.sum(), E=r.sum(), C=float(cj.sum()), Q=Q, B=B, cj=cj, s=s)
for name in sorted(lng):
    inst = load(os.path.join(IDIR, os.path.basename(name).replace('.txt', '') + '.txt')); n, L0, B, A, S, R, E, W = inst
    o1 = np.array([int(x) for x in lng[name][6].split()]) - 1; e1 = ev(inst, o1)
    pinned = W[:, 0] == W[:, 1]; windowed = (W[:, 1] - W[:, 0] + 1 < n) & ~pinned
    inprec = np.zeros(n, bool); inprec[E[:, 0]] = True; inprec[E[:, 1]] = True
    free = ~pinned & ~windowed & ~inprec
    cls = {'pinned': pinned, 'windowed': windowed, 'prec(full win)': inprec & ~pinned & ~windowed, 'free': free}
    print('== %s  n=%d  pinned %d windowed %d prec-only %d free %d' % (name, n, pinned.sum(), windowed.sum(), cls['prec(full win)'].sum(), free.sum()))
    p1 = np.empty(n, int); p1[o1] = np.arange(n)
    acc = collections.defaultdict(list)
    for r in base[name]:
        o0 = np.array([int(x) for x in r[6].split()]) - 1; e0 = ev(inst, o0)
        gain = 100 * (np.log(e1['Q'] + e1['G']) - np.log(e0['Q'] + e0['G'])); cost = -100 * (e1['C'] - e0['C']) / B; risk = -0.2 * (e1['E'] - e0['E'])
        acc['gain'].append(gain); acc['cost'].append(cost); acc['risk'].append(risk); acc['total'].append(gain + cost + risk)
        acc['dG_per_edge'].append((e1['G'] - e0['G']) / (n - 1)); acc['C/B 4.6'].append(e0['C'] / B)
        p0 = np.empty(n, int); p0[o0] = np.arange(n); sh = np.abs(p1 - p0)
        for k, m in cls.items():
            if m.sum(): acc['shift_med_' + k].append(np.median(sh[m])); acc['shift>20_' + k].append((sh[m] > 20).mean()); acc['shift<=5_' + k].append((sh[m] <= 5).mean())
        ed0 = set(zip(o0[:-1], o0[1:])); ed1 = list(zip(o1[:-1], o1[1:]))
        new = [(a, b) for a, b in ed1 if (a, b) not in ed0]; acc['edges_shared'].append(1 - len(new) / (n - 1))
        loc = sum(1 for a, b in new if sh[a] <= 5 and sh[b] <= 5); crs = sum(1 for a, b in new if max(sh[a], sh[b]) > 20)
        acc['new_edges_local'].append(loc / max(1, len(new))); acc['new_edges_coarse'].append(crs / max(1, len(new)))
        # per decile of 1 h position: G contribution (edge into the agent) and cost contribution, 1 h minus 4.6 s for the same agents
        g1 = np.zeros(n); g1[o1[1:]] = e1['s']; g0 = np.zeros(n); g0[o0[1:]] = e0['s']
        c1 = np.zeros(n); c1[o1] = e1['cj']; c0 = np.zeros(n); c0[o0] = e0['cj']
        dec = (p1 * 10) // n
        for d in range(10):
            m = dec == d; acc['dec_gain_%d' % d].append(100 * (g1[m] - g0[m]).sum() / (e1['Q'] + e1['G'])); acc['dec_cost_%d' % d].append(-100 * (c1[m] - c0[m]).sum() / B)
    mean = lambda k: np.mean(acc[k]) if acc[k] else float('nan')
    print('  score difference (%%, ln points): total %+.3f = gain %+.3f + cost %+.3f + risk %+.3f   (dG per edge %+.2f; C/B 4.6s %.4f)' %
          (mean('total'), mean('gain'), mean('cost'), mean('risk'), mean('dG_per_edge'), mean('C/B 4.6')))
    print('  position shift 1h vs 4.6s: ' + '; '.join('%s med %.0f >20: %.0f%% <=5: %.0f%%' % (k, mean('shift_med_' + k), 100 * mean('shift>20_' + k), 100 * mean('shift<=5_' + k)) for k in cls if acc['shift_med_' + k]))
    print('  edges: shared %.0f%%; of the new 1 h edges %.0f%% are local re-pairings (both ends moved <=5), %.0f%% involve a coarse move (>20)' %
          (100 * mean('edges_shared'), 100 * mean('new_edges_local'), 100 * mean('new_edges_coarse')))
    print('  by 1 h position decile, gain contribution: ' + ' '.join('%+.2f' % mean('dec_gain_%d' % d) for d in range(10)))
    print('  by 1 h position decile, cost contribution: ' + ' '.join('%+.2f' % mean('dec_cost_%d' % d) for d in range(10)))
