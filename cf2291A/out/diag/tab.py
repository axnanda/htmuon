#!/usr/bin/env python3
# usage: tab.py  -> gap table: reference = max(known opt, all runs in out/diag/ref_*/ and r46_*), result = mean of r46_s*
import glob, os, sys
D = os.path.dirname(os.path.abspath(__file__))
def rd(p):
    try: return float(open(p).read().strip())
    except Exception: return None
rows = []
for f in sorted(glob.glob(D + '/inst/*.txt')):
    b = os.path.basename(f)[:-4]
    opt = rd(D + '/inst/' + b + '.optpts')
    r46 = [x for x in (rd(p) for p in sorted(glob.glob(D + '/r46_*/' + b + '.pts'))) if x is not None]
    refs = {os.path.basename(os.path.dirname(p)): rd(p) for p in glob.glob(D + '/ref_*/' + b + '.pts') + glob.glob(D + '/k46_*/' + b + '.pts')}
    refs = {k: v for k, v in refs.items() if v is not None}
    if not r46: continue
    best = max(r46 + list(refs.values()) + ([opt] if opt else []))
    src = 'OPT' if opt and opt >= best - 1e-9 else (max(refs, key=refs.get) if refs and max(refs.values()) >= best - 1e-12 else 'r46')
    mean = sum(r46) / len(r46)
    gap = (best - mean) / best * 100 if best > 0 else 0.0
    fam, n = b.rsplit('_n', 1)
    rows.append((gap, fam, int(n), mean, min(r46), best, src, opt))
rows.sort(reverse=True)
lim = float(sys.argv[1]) if len(sys.argv) > 1 else -1
print('%-22s %4s %9s %9s %9s %7s %s' % ('family', 'N', 'mean4.6', 'min4.6', 'ref', 'gap%', 'refsrc'))
for g, fam, n, mean, mn, best, src, opt in rows:
    if g >= lim: print('%-22s %4d %9.4f %9.4f %9.4f %7.3f %s%s' % (fam, n, mean, mn, best, g, src, '' if opt else ' (no known opt)'))
