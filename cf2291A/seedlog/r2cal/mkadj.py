#!/usr/bin/env python3
# mkadj.py RATIO_IN OUT [T*=4.40] [timp=4.80] : adjusted carry-over factors for mk_seed.plan(ratio=):
#   adj_i = ratio_i * (T* - s0_i) / (t_i - s0_i),  t_i = mean v5 judge CPU of test i at its frozen budget (clean readings; a
#   guard-truncated reading at the frozen budget counts as timp), so that the r2 budget lands at T* on the judge.
import sys, json
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog')
import mk_seed as M
SL = '/home/user/htmuon/cf2291A/seedlog'
st = json.load(open(SL + '/seedstate.json')); log = M.readlog(SL + '/seedlog.tsv')
rin = {int(l.split()[0]): float(l.split()[1]) for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')}
Tst = float(sys.argv[3]) if len(sys.argv) > 3 else 4.40; timp = float(sys.argv[4]) if len(sys.argv) > 4 else 4.80
K = M.knowledge(st, log); out = []
print('test  ratio   t_v5(n, trunc)  s0     adj    pred(T*)')
for i, T in sorted(K.items()):
    ts = [r['t'] if not r['trunc'] else timp for r in T['repro']]
    t = sum(ts) / len(ts); s0 = M.s0(T['N']); r = rin.get(i, 1.0)
    adj = r * (Tst - s0) / (t - s0)
    out.append('%d %.6f\n' % (i, adj))
    print('%3d  %.4f  %.3f (%d, %d)  %.3f  %.4f  %.2f' % (i, r, t, len(ts), sum(x['trunc'] for x in T['repro']), s0, adj, Tst))
open(sys.argv[2], 'w').write(''.join(out))
