#!/usr/bin/env python3
# budget.py STATE LOG RATIOFILE [safety] : per judge test the v5 frozen budget, its clean judge readings, the measured r2/v5 rate
# ratio, the r2 budget eff_r2 = eff_v5 * ratio * safety and the predicted judge CPU (= v5 readings scaled by safety around s0).
import sys, json, math
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog')
import mk_seed as M
st = json.load(open(sys.argv[1])); log = M.readlog(sys.argv[2])
ratio = {int(l.split()[0]): float(l.split()[1]) for l in open(sys.argv[3]) if l.strip() and not l.startswith('#')}
saf = float(sys.argv[4]) if len(sys.argv) > 4 else 1.0
dec = json.load(open('/home/user/htmuon/cf2291A/probes/decoded.json'))
K = M.knowledge(st, log)
print('test   N    M  full  eff_v5  v5 judge t (clean, frozen)   ratio  eff_r2  pred t  margin to 4.75')
tp = []
for i, T in sorted(K.items()):
    d = dec[i - 1]; N = int(round(d[1])); Mm = int(round(d[2])); full = d[7]
    ts = [r['t'] for r in T['repro'] if not r['trunc']]
    tt = [r['t'] for r in T['repro'] if r['trunc']]
    m = sum(ts) / len(ts) if ts else float('nan')
    s0 = M.s0(N); pred = s0 + (m - s0) * saf
    r = ratio.get(i, float('nan')); tp.append(pred)
    print('%3d %4d %4d %.2f  %6.3f  %s%s  %.3f  %6.3f  %.2f  %+.2f' % (i, N, Mm, full, T['eff'], ' '.join('%.2f' % x for x in ts).ljust(22),
          (' T:' + ','.join('%.2f' % x for x in tt)) if tt else '     ', r, T['eff'] * r * saf, pred, 4.75 - pred))
print('predicted judge CPU: mean %.2f, min %.2f, max %.2f' % (sum(tp) / len(tp), min(tp), max(tp)))
