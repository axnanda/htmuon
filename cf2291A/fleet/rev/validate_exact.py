#!/usr/bin/env python3
"""Validate dpexact against brute force: weak orders (MAXIT=1) must be reported SOL_SUBOPT with better == brute optimum,
optimal orders (brute's own) must be certified."""
import os, sys, subprocess
os.environ['BRUTE_IMPORT'] = '1'
sys.argv = ['x']
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import small_cmp as sc
ROOT = sc.ROOT; SCR = '/tmp/claude-0/s/780846748192/scratchpad/val'; os.makedirs(SCR, exist_ok=True)
ok = bad = 0
for fam in ['u', 'z', 'p', '0', '3', '5', '6', '12']:
    for n in [6, 8, 10]:
        for s in range(1, 5):
            f = f'{SCR}/v.txt'; o = f'{SCR}/v.out'; o2 = f'{SCR}/v2.out'
            sc.make(fam, n, s, f)
            b = subprocess.run([os.path.join(ROOT, 'fleet/rev/brute'), f], capture_output=True, text=True).stdout.split()
            opt, feas = float(b[1]), int(b[3])
            if feas == 0: continue
            with open(f) as fi, open(o, 'w') as fo:
                subprocess.run([os.path.join(ROOT, 'sol_g4')], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=dict(os.environ, MAXIT='1', RUNS='1'))
            open(o2, 'w').write(' '.join(b[7:]) + '\n')
            for out, label in ((o, 'weak'), (o2, 'opt')):
                r = subprocess.run([os.path.join(ROOT, 'fleet/rev/dpexact'), f, out], capture_output=True, text=True).stdout.split()
                sc_out = subprocess.run([os.path.join(ROOT, 'scorer'), f, out], capture_output=True, text=True).stdout
                solp = float([l.split()[1] for l in sc_out.splitlines() if l.startswith('points')][0])
                if 'SOL_SUBOPT' in r:
                    better = float(r[r.index('better') + 1]); good = abs(better - opt) <= 1e-8 * max(1, opt) and solp < opt * (1 - 1e-12)
                else:
                    good = abs(solp - opt) <= 1e-8 * max(1, opt)
                if good: ok += 1
                else: bad += 1; print('MISMATCH', fam, n, s, label, 'opt', opt, 'sol', solp, ' '.join(r))
print('validated ok', ok, 'bad', bad)
