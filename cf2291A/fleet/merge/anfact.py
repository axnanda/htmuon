#!/usr/bin/env python3
# anfact.py OUTDIR : 2x2 factorial q4 queue with arms fin (neither), ld, gum, ldgum. Per job (100*ln):
# ld effect = ((ld-fin)+(ldgum-gum))/2, gum effect = ((gum-fin)+(ldgum-ld))/2, interaction = (ldgum-gum)-(ld-fin), stack = ldgum-fin.
import sys, os, math, collections
O = sys.argv[1]
def pts(a, b):
    p = f'{O}/{a}/{b}.pts'; s = open(p).read().strip() if os.path.exists(p) else ''
    return float(s) if s else None
def st(v):
    n = len(v); m = sum(v) / n; return m, ((sum((x - m) ** 2 for x in v) / (n - 1)) ** .5 / n ** .5 if n > 1 else 0)
R = collections.defaultdict(lambda: collections.defaultdict(list)); bad = 0; nj = 0
for f in sorted(os.listdir(O + '/fin')):
    if not f.endswith('.pts'): continue
    b = f[:-4]; fam = int(b[1:3]); v = {a: pts(a, b) for a in ('fin', 'ld', 'gum', 'ldgum')}
    if None in v.values(): continue
    if min(v.values()) <= 0: bad += 1; continue
    nj += 1; L = {a: 100 * math.log(x) for a, x in v.items()}
    src = 'v3' if b.rsplit('_', 1)[1].startswith('24') else 'v2.1'   # seeds 24x on proxy v3, 22x on proxy v2.1
    for k, x in [('ld effect', ((L['ld'] - L['fin']) + (L['ldgum'] - L['gum'])) / 2), ('gum effect', ((L['gum'] - L['fin']) + (L['ldgum'] - L['ld'])) / 2),
                 ('interaction', (L['ldgum'] - L['gum']) - (L['ld'] - L['fin'])), ('stack - fin', L['ldgum'] - L['fin'])]:
        R[k][(src, fam)].append(x)
print(f'{O}: jobs {nj}, zero/invalid {bad}')
for k, D in R.items():
    allv = [x for f in D for x in D[f]]; m, se = st(allv)
    ex = [x for (s, f) in D for x in D[(s, f)] if f not in (6, 19)]; me, see = st(ex)
    print(f'  {k}: {m:+.3f}% ± {se:.3f} ({m / se if se else 0:+.1f} se), n={len(allv)}; without 06/19 {me:+.3f} ± {see:.3f} ({me / see if see else 0:+.1f} se)')
    print('    ' + '  '.join(f'{s}:{f:02d}:{st(D[(s, f)])[0]:+.2f}±{st(D[(s, f)])[1]:.2f}' for (s, f) in sorted(D)))
