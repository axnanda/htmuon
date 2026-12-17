#!/usr/bin/env python3
"""eqpair.py TAG_BASE TAG_CAND: paired gain 100 ln(cand/base) over out/eq_TAG/<inst>_<seed>.out files present in both."""
import sys, os, glob, math, re, subprocess
W = '/tmp/claude-0/s/487886871918/scratchpad/c15'
def pts(instf, outf):
    r = subprocess.run([W + '/bin/scorer', instf, outf], capture_output=True, text=True)
    m = re.search(r'points:\s*([0-9.eE+-]+)', r.stdout); return float(m.group(1)) if m else 0.0
tb, tc = sys.argv[1], sys.argv[2]
fam = {}
for f in sorted(glob.glob('%s/out/eq_%s/*.out' % (W, tc))):
    b = os.path.basename(f); g = '%s/out/eq_%s/%s' % (W, tb, b)
    if not os.path.exists(g): continue
    name = b.rsplit('_', 1)[0]
    inst = None
    for d in ('inst', 'fresh', 'other'):
        if os.path.exists('%s/%s/%s.txt' % (W, d, name)): inst = '%s/%s/%s.txt' % (W, d, name); break
    pb, pc = pts(inst, g), pts(inst, f)
    if pb <= 0 or pc <= 0: print('INVALID', b, pb, pc); continue
    fam.setdefault(name[:3], []).append(100 * math.log(pc / pb)); fam.setdefault('ALL', []).append(100 * math.log(pc / pb))
for k, v in fam.items():
    m = sum(v) / len(v); se = (sum((x - m) ** 2 for x in v) / (len(v) - 1)) ** .5 / len(v) ** .5 if len(v) > 1 else float('nan')
    print('%s vs %s  %-4s n=%2d  gain %+.3f +- %.3f' % (tc, tb, k, len(v), m, se))
