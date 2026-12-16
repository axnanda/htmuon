#!/usr/bin/env python3
"""strip.py IN OUT [prec|win|both]: drop precedence pairs and/or windows (windows -> [1,n])."""
import sys
t = open(sys.argv[1]).read().split(); mode = sys.argv[3] if len(sys.argv) > 3 else 'both'
n = int(t[0]); p = 3 + 4 * n + 2 * n * n; m = int(t[p]); pairs = t[p + 1:p + 1 + 2 * m]; w = t[p + 1 + 2 * m:p + 1 + 2 * m + 2 * n]
if mode in ('prec', 'both'): pairs = []
if mode in ('win', 'both'): w = ' '.join('1 %d' % n for _ in range(n)).split()
open(sys.argv[2], 'w').write(' '.join(t[:p]) + '\n%d\n' % (len(pairs) // 2) + ' '.join(pairs) + '\n' + ' '.join(w) + '\n')
