#!/usr/bin/env python3
# exact-minimum-budget instances under parallel-chain precedence: chain lengths, O/pin distributions and mixed S/R varied
import sys, numpy as np
sys.path.insert(0, '/home/user/htmuon/cf2291A/out/diag')
import gen2
out = sys.argv[1]; k = 0
for n in (60, 200, 500):
    for L in (2, 3, 6, 10, 25, n // 4, n // 2, n):
        for var in range(3):
            rng = np.random.default_rng(777 + 1000 * n + 13 * L + var)
            Q, O, pin, pout, L0 = gen2.agents(rng, n)
            if var == 1: O = rng.integers(0, 50, n) ** 2 * 20; pin = rng.integers(1, 100, n) ** 2  # skewed
            mixed = var == 2
            S = rng.uniform(0, 100, (n, n)) if mixed else np.zeros((n, n)); R = rng.uniform(0, 1, (n, n)) if mixed else np.zeros((n, n))
            np.fill_diagonal(S, 0); np.fill_diagonal(R, 0)
            hid = [int(x) for x in rng.permutation(n)]
            chains = [hid[i:i + L] for i in range(0, n, L)]; edges = []
            for ch in chains: edges += list(zip(ch[:-1], ch[1:]))
            opt = gen2.chain_opt(chains, O, pin); B = gen2.cost_of(opt, L0, O, pin, pout)
            d = dict(n=n, L0=L0, B=B, Q=Q, O=O, pin=pin, pout=pout, S=np.round(S, 3), R=np.round(R, 3), edges=edges, lo=[1] * n, hi=[n] * n, opt=opt if not mixed else None)
            gen2.write(d, '%s/ch_n%d_L%d_v%d.txt' % (out, n, L, var)); k += 1
print(k, 'instances')
