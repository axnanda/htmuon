#!/usr/bin/env python3
"""Make a tight-budget variant: minimise cost under the instance's windows+precedence (solver on a copy with S=R=0),
then write the instance with B' = cost_min_found * (1+delta).  usage: tighten.py IN OUT delta [TL]"""
import sys, subprocess, os
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
fin, fout, delta = sys.argv[1], sys.argv[2], float(sys.argv[3]); TL = sys.argv[4] if len(sys.argv) > 4 else '4.6'
t = open(fin).read().split(); n = int(t[0]); L0 = int(t[1]); B = int(t[2]); p = 3
agents = t[p:p + 4 * n]; p += 4 * n
S = t[p:p + n * n]; p += n * n; R = t[p:p + n * n]; p += n * n
m = int(t[p]); p += 1; E = t[p:p + 2 * m]; p += 2 * m; W = t[p:p + 2 * n]
def write(f, b, s, r):
    with open(f, 'w') as fh:
        fh.write(f"{n} {L0} {b}\n")
        for i in range(n): fh.write(' '.join(agents[4 * i:4 * i + 4]) + '\n')
        for i in range(n): fh.write(' '.join(s[i * n:(i + 1) * n]) + '\n')
        for i in range(n): fh.write(' '.join(r[i * n:(i + 1) * n]) + '\n')
        fh.write(f"{m}\n")
        for k in range(m): fh.write(E[2 * k] + ' ' + E[2 * k + 1] + '\n')
        for i in range(n): fh.write(W[2 * i] + ' ' + W[2 * i + 1] + '\n')
zero = ['0'] * (n * n); tmp = fout + '.zero.txt'
write(tmp, B, zero, zero)
o = subprocess.run([os.path.join(ROOT, 'sol_g4')], stdin=open(tmp), capture_output=True, text=True, env=dict(os.environ, TL=TL)).stdout
sc = subprocess.run([os.path.join(ROOT, 'scorer'), tmp, '/dev/stdin'], input=o, capture_output=True, text=True).stdout
cmin = int([l for l in sc.splitlines() if l.startswith('cost:')][0].split()[1]); os.remove(tmp)
nb = int(cmin * (1 + delta)); write(fout, nb, S, R)
open(fout + '.minorder', 'w').write(o)
print(fout, 'origB', B, 'cmin_found', cmin, 'cmin/origB %.5f' % (cmin / B), 'newB', nb)
