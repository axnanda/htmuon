"""pred.py INST...: does the short run's own thermal statistics predict the LONG orders better than its final order?
Positions: mean |thermal mean pos(bucket b) - long pos| vs |final pos - long pos|.
Edges: overlap with long-run edges of (a) final edges, (b) top-(n-1) edges by thermal frequency in buckets [b0,b1)."""
import sys, glob, os, numpy as np
import an


def main(names):
    for nm in names:
        I = an.load(nm); n = I['n']
        L = an.runs(nm, 'long')
        if len(L) < 1: print(nm, 'no long'); continue
        PL = [an.positions(p) for _, p in L]; EL = [an.edgeset(p) for _, p in L]
        Lc = set.intersection(*EL) if len(EL) > 1 else EL[0]
        sts = sorted(glob.glob(os.path.join(an.ROOT, 'runs', 'inst', nm + '_I*_T4.75.st')))
        rows = []
        for f in sts:
            st = an.read_stats(f); fin = st['final']; pf = an.positions(fin)
            d_fin = np.mean([np.abs(pf - pl).mean() for pl in PL])
            d_b = [np.mean([np.abs(st['pos'][b] - pl).mean() for pl in PL]) for b in range(20)]
            Ef = an.edgeset(fin)
            ov_fin = np.mean([len(Ef & e) / (n - 1) for e in EL]); ovc_fin = len(Ef & Lc) / max(len(Lc), 1)
            ovb = {}
            for (b0, b1) in [(4, 8), (8, 12), (12, 16), (16, 20), (10, 19)]:
                cnt = {}
                for b in range(b0, b1):
                    for e, c in st['edges'][b].items():
                        cnt[e] = cnt.get(e, 0) + c / max(st['cnt'][b], 1)
                top = set(e for e, _ in sorted(cnt.items(), key=lambda t: -t[1])[:n - 1])
                ovb[(b0, b1)] = (np.mean([len(top & e) / (n - 1) for e in EL]), len(top & Lc) / max(len(Lc), 1))
            rows.append((os.path.basename(f), d_fin, d_b, ov_fin, ovc_fin, ovb))
        print(f'== {nm}: long-long consensus edges {len(Lc)}/{n-1}')
        for (fn, d_fin, d_b, ov_fin, ovc_fin, ovb) in rows:
            print(f'  {fn}: |pos-long| final {d_fin:.1f}; thermal mean b=4,8,12,16,19: ' +
                  ' '.join(f'{d_b[b]:.1f}' for b in (4, 8, 12, 16, 19)) +
                  f' | edge overlap with long: final {ov_fin:.3f} (consensus {ovc_fin:.3f}); thermal-top ' +
                  ' '.join(f'{k[0]}-{k[1]}:{v[0]:.3f}({v[1]:.3f})' for k, v in ovb.items()))


if __name__ == '__main__':
    main(sys.argv[1:])
