#!/usr/bin/env python3
# solcmp.py INST OUT_A OUT_B : shared edges, displacement, decomposition by agent type
import sys, numpy as np
tok = open(sys.argv[1]).read().split(); n = int(tok[0])
i = 3 + 4 * n + 2 * n * n; m = int(tok[i]); i += 1 + 2 * m
lo = np.array([int(tok[i + 2 * k]) for k in range(n)]); hi = np.array([int(tok[i + 2 * k + 1]) for k in range(n)])
A = [int(x) - 1 for x in open(sys.argv[2]).read().split()]; Bs = [int(x) - 1 for x in open(sys.argv[3]).read().split()]
ea = set(zip(A[:-1], A[1:])); eb = set(zip(Bs[:-1], Bs[1:]))
pa = np.empty(n, int); pa[A] = np.arange(n); pb = np.empty(n, int); pb[Bs] = np.arange(n)
w = hi - lo + 1; full = w >= n - 1
print(f"shared edges {len(ea & eb)}/{n-1} = {len(ea&eb)/(n-1):.3f}; mean |dpos| {np.mean(np.abs(pa-pb)):.1f} (full {np.mean(np.abs(pa-pb)[full]):.1f}, narrow {np.mean(np.abs(pa-pb)[~full]):.1f}); max {np.max(np.abs(pa-pb))}")
