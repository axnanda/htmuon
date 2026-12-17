#!/usr/bin/env python3
# widekey2.py : synthetic check of the final-build key (N +-5, M +-max(200, M/4), fingerprint b1/b2, lazy hash). One row keyed
# to a stand-in, its (N, M) reference shifted; the SDV debug line reports hit=0/1. Expected: hit iff b1,b2 match and
# |dN| <= 5 and |dM| <= max(200, mm/4) with mm = the row's reference M.
import sys, os, subprocess
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog'); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed_r2 as R
W = '/tmp/claude-0/s/426902832024/scratchpad'; D = W + '/wk'
f = W + '/sib/p09_s1.txt'; b = open(f, 'rb').read(); fp = 14695981039346656037
for c in b: fp ^= c; fp = (fp * 1099511628211) & 0xFFFFFFFFFFFFFFFF
b1, b2 = fp % 73, (fp >> 32) % 71
t = b.split(); N = int(t[0]); Mi = int(t[3 + 4 * N + 2 * N * N])
cases = [(0, 0, b1, b2), (5, 0, b1, b2), (-5, 0, b1, b2), (6, 0, b1, b2), (-6, 0, b1, b2), (0, 200, b1, b2), (0, -200, b1, b2),
         (0, 201, b1, b2), (0, -201, b1, b2), (0, 0, (b1 + 1) % 73, b2), (0, 0, b1, (b2 + 1) % 71), (0, 0, b1, -1), (3, -150, b1, -1)]
src = open('/home/user/htmuon/cf2291A/sol_final_r3_readable.cpp').read(); ok = 0
for k, (dn, dm, x1, x2) in enumerate(cases):
    mm = Mi + dm; nn = N + dn
    cfg = dict(seed=1, jf=1, tgt=4, ch=0, alldet=0, dbg=1, nosize=1, variants=4, rows=[(x1, x2, 7, 200, 0.05)], widekey=True,
               nm={(x1, x2): (nn, mm)}, guard='30', wguard='60', bguard='30', tl=4.75, wslack=3.75)
    s = R.patch_r2(src, cfg); open(D + '/k.cpp', 'w').write(s)
    subprocess.run(['g++', '-O1', '-std=gnu++20', '-o', D + '/k', D + '/k.cpp'], check=True)
    e = dict(os.environ, SDV='1', TL='0.3'); e.pop('MAXIT', None); e.pop('SEED', None)
    r = subprocess.run([D + '/k'], stdin=open(f, 'rb'), stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, env=e).stderr.decode()
    hit = int(r.split('hit=')[1].split()[0])
    exp = int(x1 == b1 and (x2 < 0 or x2 == b2) and abs(N - nn) <= 5 and abs(Mi - mm) <= max(200, mm // 4))
    ok += hit == exp
    print('case %2d: dN %+d dM %+d b1 %s b2 %s -> hit %d (expected %d) %s' % (k, dn, dm, 'ok' if x1 == b1 else 'wrong', 'ok' if x2 == b2 else ('any' if x2 < 0 else 'wrong'), hit, exp, 'OK' if hit == exp else 'FAIL'))
print('N %d M %d (window max(200, M/4) = %d): %d/%d as expected' % (N, Mi, max(200, Mi // 4), ok, len(cases)))
