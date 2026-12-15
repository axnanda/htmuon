#!/usr/bin/env python3
"""decomp.py OUTDIR [OUTDIR2]: per-instance decomposition (pts, C/B, S/edge, R/edge) from benchp.sh output dirs.
Instance path is taken from proxy/inst/<name>.txt. With two dirs prints paired differences."""
import sys, os, subprocess, math
H = os.path.dirname(os.path.abspath(__file__)) + '/../..'
def dec(d, name):
    inst = f'{H}/proxy/inst/{name}.txt'
    if not os.path.exists(inst):
        for sub in ['fleet/mid/pinst', 'inst', 'inst2', 'inst3', 'insts']:
            if os.path.exists(f'{H}/{sub}/{name}.txt'): inst = f'{H}/{sub}/{name}.txt'
    r = subprocess.run([f'{H}/scorer', inst, f'{d}/{name}.out'], capture_output=True, text=True).stdout.split('\n')
    kv = {}
    for l in r:
        if ':' in l: k, v = l.split(':', 1); kv[k.strip()] = v.strip()
    n = int(open(inst).readline().split()[0])
    c, b = kv['cost'].split('/')
    return dict(n=n, pts=float(kv['points']), cb=int(c) / int(b), S=float(kv['gain']) / (n - 1), R=float(kv['risk']) / (n - 1))
dirs = sys.argv[1:]
names = sorted(f[:-4] for f in os.listdir(dirs[0]) if f.endswith('.out'))
print(f"{'inst':10s} " + ' | '.join(f"{'pts':>8s} {'C/B':>6s} {'S/e':>6s} {'R/e':>6s}" for _ in dirs) + ('   dlog%  dC/B   dS/e   dR/e' if len(dirs) == 2 else ''))
acc = []
for nm in names:
    if not all(os.path.exists(f'{d}/{nm}.out') for d in dirs): continue
    rs = [dec(d, nm) for d in dirs]
    line = f"{nm:10s} " + ' | '.join(f"{r['pts']:8.4f} {r['cb']:6.4f} {r['S']:6.2f} {r['R']:6.4f}" for r in rs)
    if len(dirs) == 2:
        a, b = rs
        dl = 100 * math.log(b['pts'] / a['pts']) if a['pts'] > 0 and b['pts'] > 0 else float('nan')
        acc.append((dl, b['cb'] - a['cb'], b['S'] - a['S'], b['R'] - a['R']))
        line += f"   {dl:+6.3f} {b['cb']-a['cb']:+.4f} {b['S']-a['S']:+6.2f} {b['R']-a['R']:+.4f}"
    print(line)
if acc:
    k = len(acc); m = sum(x[0] for x in acc) / k
    sd = (sum((x[0] - m) ** 2 for x in acc) / max(1, k - 1)) ** .5
    print(f"mean dlog% {m:+.3f} se {sd / k ** .5:.3f}  mean dC/B {sum(x[1] for x in acc)/k:+.4f} dS/e {sum(x[2] for x in acc)/k:+.3f} dR/e {sum(x[3] for x in acc)/k:+.4f}")
