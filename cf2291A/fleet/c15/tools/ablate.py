#!/usr/bin/env python3
"""ablate.py INST OUTPREFIX : writes OUTPREFIX_{noprec,nowin,none}.txt (same instance, constraints stripped)."""
import sys
t = open(sys.argv[1]).read().split()
n = int(t[0]); it = 3 + 4*n + 2*n*n
head = t[:it]; m = int(t[it]); prec = t[it+1:it+1+2*m]; win = t[it+1+2*m:it+1+2*m+2*n]
assert len(win) == 2*n
full = []
for i in range(n): full += ['1', str(n)]
def w(name, P, Wn):
    with open(sys.argv[2] + '_' + name + '.txt', 'w') as f:
        f.write(' '.join(head[:3]) + '\n')
        for i in range(n): f.write(' '.join(head[3+4*i:3+4*i+4]) + '\n')
        b = 3 + 4*n
        for i in range(2*n): f.write(' '.join(head[b+n*i:b+n*i+n]) + '\n')
        f.write('%d\n' % (len(P)//2))
        for i in range(0, len(P), 2): f.write(P[i] + ' ' + P[i+1] + '\n')
        for i in range(n): f.write(Wn[2*i] + ' ' + Wn[2*i+1] + '\n')
w('noprec', [], win); w('nowin', prec, full); w('none', [], full)
