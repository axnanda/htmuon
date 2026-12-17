"""gsum.py INST...: summarise runs/guide/<inst>_<tag>_S<seed>.out against base short runs (runs/short) and long runs."""
import sys, glob, os, re, numpy as np, collections
import an
for nm in sys.argv[1:]:
    I = an.load(nm)
    base = [100 * an.terms(I, p)['ls'] for _, p in an.runs(nm, 'short')]
    L = {t: an.terms(I, p) for t, p in an.runs(nm, 'long')}
    b0 = np.mean(base)
    print(f'== {nm}: base(short) mean {np.mean([an.terms(I,p)["pts"] for _,p in an.runs(nm,"short")]):.4f} sd% {np.std(base, ddof=1):.3f} n={len(base)}; long: ' +
          ' '.join(f'{t}:{100*v["ls"]-b0:+.3f}%' for t, v in L.items()))
    by = collections.defaultdict(list)
    for f in glob.glob(os.path.join(an.ROOT, 'runs', 'guide', nm + '_*_S*.out')):
        tag = os.path.basename(f)[len(nm) + 1:].rsplit('_S', 1)[0]
        p = an.read_order(f); t = an.terms(I, p)
        if not t['ok']: by[tag].append(float('nan')); continue
        Ls = list(an.runs(nm, 'long'))
        ovl = [len(an.edgeset(p) & an.edgeset(q)) / (I['n'] - 1) for _, q in Ls]
        by[tag].append((100 * t['ls'] - b0, *ovl))
    for tag in sorted(by):
        a = np.array(by[tag], float)
        print(f'   {tag:12s} n={len(a)} gain% {np.nanmean(a[:,0]):+.3f} +- {np.nanstd(a[:,0], ddof=1)/np.sqrt(len(a)):.3f}  edge-overlap with longs ' +
              ' '.join(f'{np.nanmean(a[:,k]):.3f}' for k in range(1, a.shape[1])))
