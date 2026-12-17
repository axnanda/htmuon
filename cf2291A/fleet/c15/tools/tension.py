#!/usr/bin/env python3
"""tension.py INST OUT [OUT_UNCONSTRAINED]: which constraints bind in a solution; violations of an unconstrained order."""
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-0/s/487886871918/scratchpad/c15')
from ev import load, smith
d = load(sys.argv[1]); n = d['n']
def rd(f): return np.array(open(f).read().split(), dtype=int) - 1
o = rd(sys.argv[2]); pos = np.empty(n, int); pos[o] = np.arange(n)
E = d['E']; Wl = d['W'][:,0]-1; Wr = d['W'][:,1]-1
full = (Wl == 0) & (Wr == n-1)
# transitive reduction not needed for slack stats; use all edges
sl = pos[E[:,1]] - pos[E[:,0]] if len(E) else np.zeros(0, int)
print('prec edges', len(E), 'slack==1: %d  <=3: %d  <=10: %d  median %d' % ((sl==1).sum(), (sl<=3).sum(), (sl<=10).sum(), np.median(sl) if len(sl) else -1))
nw = ~full
atw = nw & ((pos == Wl) | (pos == Wr)); near = nw & ((pos - Wl <= 2) | (Wr - pos <= 2))
print('windowed', nw.sum(), 'mean width %.1f' % (Wr[nw]-Wl[nw]+1).mean(), 'at wall', atw.sum(), 'within 2 of wall', near.sum())
sm = smith(d); srank = np.empty(n, int); srank[sm] = np.arange(n)
disp = np.abs(pos - srank)
print('displacement from Smith rank: median %.0f mean %.1f p90 %.0f' % (np.median(disp), disp.mean(), np.percentile(disp, 90)))
if len(sys.argv) > 3:
    u = rd(sys.argv[3]); pu = np.empty(n, int); pu[u] = np.arange(n)
    if len(E): print('unconstrained order: prec violated %d of %d' % ((pu[E[:,0]] > pu[E[:,1]]).sum(), len(E)))
    print('unconstrained order: windows violated %d of %d' % (((pu < Wl) | (pu > Wr))[nw].sum(), nw.sum()))
    # edge overlap
    eo = set(zip(o[:-1].tolist(), o[1:].tolist())); eu = set(zip(u[:-1].tolist(), u[1:].tolist()))
    print('shared adjacencies with unconstrained: %d of %d' % (len(eo & eu), n-1))
