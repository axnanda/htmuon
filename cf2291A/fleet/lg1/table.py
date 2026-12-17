"""table.py: markdown tables of the step-1 evidence for all instances with >= 2 long runs."""
import itertools, numpy as np, glob, os
import an
from cmp import pairstats
from wrong import freq
names = [f'p{f}_s{s}' for f in ('03', '14', '15') for s in (1, 2, 3)]
print('| inst | n | short pts (sd%) | long pts | gap % | S | risk | cost | edges L-L | S-L | S-S | pos MAD L-L | S-L | S-S |')
print('|---|---|---|---|---|---|---|---|---|---|---|---|---|---|')
rows2 = []
for nm in names:
    I = an.load(nm); n = I['n']
    S = [p for t, p in an.runs(nm, 'short') if t in ('S1', 'S2', 'S3', 'S4', 'S5', 'S6')]
    L = [p for _, p in an.runs(nm, 'long')]
    if len(L) < 2: continue
    lsS = np.array([an.terms(I, p)['ls'] for p in S]); lsL = np.array([an.terms(I, p)['ls'] for p in L])
    D = [an.decomp(I, a, b) for a in S for b in L]
    dm = {k: np.mean([d[k] for d in D]) for k in D[0]}
    def avg(pairs):
        st = [pairstats(a, b) for a, b in pairs]
        return {k: float(np.mean([s[k] for s in st])) for k in st[0]}
    LL = avg(list(itertools.combinations(L, 2))); SL = avg([(a, b) for a in S for b in L]); SS = avg(list(itertools.combinations(S, 2)))
    print(f'| {nm} | {n} | {np.mean([an.terms(I,p)["pts"] for p in S]):.3f} ({100*lsS.std(ddof=1):.2f}) | ' +
          '/'.join(f'{an.terms(I,p)["pts"]:.3f}' for p in L) + f' | {100*(lsL.mean()-lsS.mean()):+.2f} | {dm["S"]:+.2f} | {dm["E"]:+.2f} | {dm["C"]:+.2f} | '
          f'{LL["edge"]:.2f} | {SL["edge"]:.2f} | {SS["edge"]:.2f} | {LL["mad"]:.0f} | {SL["mad"]:.0f} | {SS["mad"]:.0f} |')
    # predictor overlaps
    EL = [an.edgeset(p) for p in L]
    ov = lambda E: np.mean([len(E & e) / (n - 1) for e in EL])
    fin = []; th = {}; 
    for f in sorted(glob.glob(os.path.join(an.ROOT, 'runs', 'inst', nm + '_I1*_T4.75.st'))):
        st = an.read_stats(f); fin.append(ov(an.edgeset(st['final'])))
        for (b0, b1) in [(0, 1), (0, 2), (0, 4), (1, 7)]:
            F = freq(st, b0, b1, n); np.fill_diagonal(F, -1); idx = np.argsort(F, axis=None)[::-1][:n - 1]
            th.setdefault((b0, b1), []).append(ov(set((int(i // n), int(i % n)) for i in idx)))
    rows2.append((nm, np.mean(fin), {k: np.mean(v) for k, v in th.items()}))
print()
print('| inst | short final | thermal top el 0-.05 | el 0-.1 | el 0-.2 | el .05-.35 |')
print('|---|---|---|---|---|---|')
for nm, f, th in rows2:
    print(f'| {nm} | {f:.3f} | {th[(0,1)]:.3f} | {th[(0,2)]:.3f} | {th[(0,4)]:.3f} | {th[(1,7)]:.3f} |')
