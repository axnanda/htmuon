"""tlscan.py INST...: prediction quality vs pre-pass length: overlap with long edges of (final order, thermal-top el .05-.35,
3-run consensus thermal-top) for instrumented runs at each TL."""
import sys, glob, os, re, numpy as np, collections
import an
from wrong import freq
for nm in sys.argv[1:]:
    I = an.load(nm); n = I['n']; L = an.runs(nm, 'long'); EL = [an.edgeset(p) for _, p in L]
    ov = lambda E: np.mean([len(E & e) / (n - 1) for e in EL])
    by = collections.defaultdict(list)
    for f in glob.glob(os.path.join(an.ROOT, 'runs', 'inst', nm + '_I*_T*.st')):
        tl = float(re.search(r'_T([0-9.]+)\.st$', f).group(1)); by[tl].append(f)
    for tl in sorted(by):
        fins, ths, Fs, pts = [], [], [], []
        for f in sorted(by[tl]):
            st = an.read_stats(f); F = freq(st, 1, 7, n); Fs.append(F)
            fins.append(ov(an.edgeset(st['final']))); pts.append(100 * an.terms(I, st['final'])['ls'])
            G = F.copy(); np.fill_diagonal(G, -1); idx = np.argsort(G, axis=None)[::-1][:n - 1]
            ths.append(ov(set((int(i // n), int(i % n)) for i in idx)))
        G = np.mean(Fs[:3], 0); np.fill_diagonal(G, -1); idx = np.argsort(G, axis=None)[::-1][:n - 1]
        cons = ov(set((int(i // n), int(i % n)) for i in idx)) if len(Fs) >= 3 else float('nan')
        print(f'{nm} TL={tl:5.2f} runs={len(Fs)} final-ls% {np.mean(pts):8.3f}  overlap: final {np.mean(fins):.3f}  thermal-top {np.mean(ths):.3f}  3-run consensus {cons:.3f}')
