#!/usr/bin/env python3
# usage: gap.py DIR [DIR2..]: gap table of result dirs (mean) vs reference (known opt or best over out/diag refs and the given dirs); also shows b2 mean
import glob, os, sys
D = '/home/user/htmuon/cf2291A/out/diag'
def rd(p):
    try: return float(open(p).read().strip())
    except Exception: return None
dirs = sys.argv[1:]
rows = []; tot = totb = 0
for f in sorted(glob.glob(D + '/inst/*.txt')):
    b = os.path.basename(f)[:-4]
    mine = [x for x in (rd(d + '/' + b + '.pts') for d in dirs) if x is not None]
    if not mine: continue
    opt = rd(D + '/inst/' + b + '.optpts')
    b2 = [x for x in (rd(p) for p in glob.glob(D + '/r46_*/' + b + '.pts')) if x is not None]
    refs = [x for x in (rd(p) for p in glob.glob(D + '/ref_*/' + b + '.pts') + glob.glob(D + '/k46_*/' + b + '.pts')) if x is not None]
    best = max(mine + b2 + refs + ([opt] if opt else []))
    m = sum(mine) / len(mine); mb = sum(b2) / len(b2) if b2 else 0
    tot += m; totb += mb
    rows.append(((best - m) / best * 100, b, m, mb, best, 'OPT' if opt else 'BK'))
rows.sort(reverse=True)
for g, b, m, mb, best, src in rows:
    if g >= 0.3 or m < mb - 0.05: print('%-30s d1 %9.4f b2 %9.4f ref %9.4f %s gap %6.2f%% (b2 gap %6.2f%%)' % (b, m, mb, best, src, g, (best - mb) / best * 100))
print('instances', len(rows), 'total d1 %.3f b2 %.3f' % (tot, totb))
