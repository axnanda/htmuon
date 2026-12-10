#!/usr/bin/env python3
"""Paired comparison of variants measured with bench.py.

usage: cmp.py [--base LABEL] [--mode MODE] [--detail N] [--fam] RESULTS_DIR [RESULTS_DIR ...]
  Reads RESULTS_DIR/results.jsonl (several dirs are pooled).  For every variant prints the set totals (mean over
  seeds) and, against the base variant, the paired difference per set:
     d      = sum over instances of mean-over-seeds (variant - base)   [points]
     %      = d / base total
     se     = standard error of d from the per-(instance,seed) paired differences
     t      = d / se           (|t| < 2: not distinguishable from noise)
     w/l    = number of (instance,seed) pairs won / lost by more than 1e-9
     it     = mean ratio of iteration counts variant/base (throughput check; only meaningful for wall-clock runs)
  'big' = instances of 'main' with N >= 300.  Zero / invalid outputs are listed loudly.
"""
import argparse, json, math, os, re, sys
from collections import defaultdict


def load(dirs, mode):
    rows = []
    for d in dirs:
        p = os.path.join(d, 'results.jsonl') if os.path.isdir(d) else d
        for line in open(p):
            try:
                r = json.loads(line)
            except Exception:
                continue
            if mode and r.get('mode') != mode:
                continue
            rows.append(r)
    return rows


def nof(inst):
    m = re.search(r'_n(\d+)', inst)
    return int(m.group(1)) if m else 0


def famof(inst):
    m = re.match(r'[a-z]+(\d+)_', inst)
    return m.group(1) if m else '?'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--base', default=None)
    ap.add_argument('--mode', default=None)
    ap.add_argument('--detail', type=int, default=0, help='print the N largest per-instance mean differences')
    ap.add_argument('--fam', action='store_true', help='per family x size-class breakdown')
    ap.add_argument('--seeds', default=None, help='restrict to these seeds (comma list)')
    ap.add_argument('dirs', nargs='+')
    a = ap.parse_args()
    rows = load(a.dirs, a.mode)
    if a.seeds:
        ss = set(a.seeds.split(','))
        rows = [r for r in rows if str(r['seed']) in ss]
    modes = sorted(set(r.get('mode') for r in rows))
    if len(modes) > 1:
        print('WARNING: several modes pooled:', modes, '(use --mode)')
    labels = []
    for r in rows:
        if r['label'] not in labels:
            labels.append(r['label'])
    base = a.base or labels[0]
    # data[label][(set,inst)][seed] = (pts, iters, wall, valid)
    data = defaultdict(lambda: defaultdict(dict))
    for r in rows:
        data[r['label']][(r['set'], r['inst'])][str(r['seed'])] = (r['pts'], r.get('iters'), r.get('wall'), r.get('valid') and r.get('rc') == 0)
    bad = [(r['label'], r['set'], r['inst'], r['seed'], r['pts'], r.get('rc')) for r in rows if not r.get('valid') or r.get('rc') != 0 or r['pts'] <= 0]
    if bad:
        print('!!!! INVALID / ZERO / CRASH RUNS: %d' % len(bad))
        for b in bad[:40]:
            print('   ', b)
    sets = []
    for r in rows:
        if r['set'] not in sets:
            sets.append(r['set'])
    views = []
    for s in sets:
        views.append((s, lambda k, s=s: k[0] == s))
        if s == 'main':
            views.append(('big', lambda k: k[0] == 'main' and nof(k[1]) >= 300))
    views.append(('ALL', lambda k: True))
    print('mode=%s base=%s' % (','.join(str(m) for m in modes), base))
    maxwall = {l: max((v[2] or 0) for kk in data[l].values() for v in kk.values()) for l in labels}
    for name, pred in views:
        keysb = [k for k in data[base] if pred(k)]
        if not keysb:
            continue
        print('--- %-7s (%d inst) ---' % (name, len(keysb)))
        for l in labels:
            # common (instance, seed) pairs with base
            ds, tot_l, tot_b, itr, wins, losses, npairs, ninst = [], 0.0, 0.0, [], 0, 0, 0, 0
            for k in keysb:
                if k not in data[l]:
                    continue
                seeds = [s for s in data[base][k] if s in data[l][k]]
                if not seeds:
                    continue
                ninst += 1
                dl = []
                for s in seeds:
                    pb, ib, _, _ = data[base][k][s]
                    pl, il, _, _ = data[l][k][s]
                    dl.append(pl - pb)
                    if pl - pb > 1e-9:
                        wins += 1
                    elif pl - pb < -1e-9:
                        losses += 1
                    if ib and il:
                        itr.append(il / ib)
                tot_b += sum(data[base][k][s][0] for s in seeds) / len(seeds)
                tot_l += sum(data[l][k][s][0] for s in seeds) / len(seeds)
                ds.extend(dl)
                npairs += len(seeds)
            if not ds:
                continue
            n = len(ds)
            mean = sum(ds) / n
            sd = math.sqrt(sum((x - mean) ** 2 for x in ds) / (n - 1)) if n > 1 else 0.0
            d = tot_l - tot_b
            se = ninst * sd / math.sqrt(n) if n > 1 else 0.0
            if l == base:
                print('  %-14s total %10.3f   (%d inst x %.1f seeds)  maxwall %.2fs' % (l, tot_l, ninst, npairs / max(ninst, 1), maxwall[l]))
            else:
                print('  %-14s total %10.3f   d %+8.3f (%+.3f%%)  se %.3f  t %+5.1f   w/l %d/%d of %d   it x%.3f  maxwall %.2fs' % (
                    l, tot_l, d, 100 * d / tot_b if tot_b else 0, se, d / se if se > 0 else 0, wins, losses, n,
                    sum(itr) / len(itr) if itr else float('nan'), maxwall[l]))
    if a.fam:
        print('=== per family / size class (mean over seeds, sum over instances): variant - base ===')
        for l in labels:
            if l == base:
                continue
            agg = defaultdict(lambda: [0.0, 0.0, 0])
            for k in data[base]:
                if k not in data[l]:
                    continue
                seeds = [s for s in data[base][k] if s in data[l][k]]
                if not seeds:
                    continue
                n_ = nof(k[1])
                cls = 'n<=60' if n_ <= 60 else 'n<=200' if n_ <= 200 else 'n>=300'
                key = (k[0], famof(k[1]), cls)
                agg[key][0] += sum(data[base][k][s][0] for s in seeds) / len(seeds)
                agg[key][1] += sum(data[l][k][s][0] for s in seeds) / len(seeds)
                agg[key][2] += 1
            print(' variant %s' % l)
            for key in sorted(agg):
                b, v, c = agg[key]
                print('   %-7s fam %-3s %-7s n=%2d  base %9.3f  d %+7.3f (%+.3f%%)' % (key[0], key[1], key[2], c, b, v - b, 100 * (v - b) / b if b else 0))
    if a.detail:
        for l in labels:
            if l == base:
                continue
            lst = []
            for k in data[base]:
                if k not in data[l]:
                    continue
                seeds = [s for s in data[base][k] if s in data[l][k]]
                if not seeds:
                    continue
                pb = sum(data[base][k][s][0] for s in seeds) / len(seeds)
                pl = sum(data[l][k][s][0] for s in seeds) / len(seeds)
                lst.append((pl - pb, k, pb, pl, [round(data[l][k][s][0] - data[base][k][s][0], 4) for s in seeds]))
            lst.sort()
            print('=== %s vs %s: largest losses / gains per instance ===' % (l, base))
            for x in lst[:a.detail] + lst[-a.detail:]:
                print('   %-8s %-14s base %9.4f  var %9.4f  d %+8.4f (%+.3f%%)  per-seed %s' % (x[1][0], x[1][1], x[2], x[3], x[0], 100 * x[0] / x[2] if x[2] else 0, x[4]))


if __name__ == '__main__':
    main()
