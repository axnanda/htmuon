#!/usr/bin/env python3
"""Parallel validity stress, same instance mapping as stress.sh (id -> fam = id % NFAM, n = id*7919 % MAXN + 1,
generator seed id+5000), but with an arbitrary solver binary, an id offset (for 10x campaigns) and extra families.

usage: stress.py BIN COUNT MAXN TL [-P 4] [--first 1] [--fams 0-12] [--keep DIR] [--gen ./gen] [--seed-env S]
  prints 'stress done: X bad of COUNT' (X must be 0).  Invalid instances are copied to DIR (default stress/).
  Also reports the worst wall time (the solver must stop near TL even on tiny inputs).
"""
import argparse, os, re, subprocess, sys, tempfile, time
from concurrent.futures import ThreadPoolExecutor

H = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def parse_fams(s):
    out = []
    for part in s.split(','):
        if '-' in part:
            a, b = part.split('-')
            out.extend(range(int(a), int(b) + 1))
        else:
            out.append(int(part))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('bin'); ap.add_argument('count', type=int); ap.add_argument('maxn', type=int); ap.add_argument('tl')
    ap.add_argument('-P', type=int, default=4)
    ap.add_argument('--first', type=int, default=1)
    ap.add_argument('--fams', default='0-12')
    ap.add_argument('--keep', default=os.path.join(H, 'stress'))
    ap.add_argument('--gen', default=os.path.join(H, 'gen'))
    ap.add_argument('--seed-env', default=None)
    a = ap.parse_args()
    fams = parse_fams(a.fams)
    binp = os.path.abspath(a.bin)
    scorer = os.path.join(H, 'scorer')
    os.makedirs(a.keep, exist_ok=True)
    tmpd = tempfile.mkdtemp(prefix='stress_')
    bad = []
    worst = [0.0, None]

    def one(i):
        fam = fams[i % len(fams)]
        n = (i * 7919) % a.maxn + 1
        fi = os.path.join(tmpd, 'i%d.txt' % i)
        fo = os.path.join(tmpd, 'o%d.txt' % i)
        with open(fi, 'wb') as f:
            subprocess.run([a.gen, str(i + 5000), str(n), str(fam)], stdout=f, check=True)
        e = dict(os.environ); e['TL'] = a.tl
        if a.seed_env:
            e['SEED'] = a.seed_env
        t0 = time.perf_counter()
        try:
            with open(fi, 'rb') as f, open(fo, 'wb') as g:
                rc = subprocess.run([binp], stdin=f, stdout=g, stderr=subprocess.DEVNULL, env=e, timeout=60).returncode
        except subprocess.TimeoutExpired:
            rc = -999
        wall = time.perf_counter() - t0
        res = subprocess.run([scorer, fi, fo], stdout=subprocess.PIPE).stdout.decode()
        ok = res.startswith('valid: yes') and rc == 0
        if wall > worst[0]:
            worst[0] = wall; worst[1] = (i, fam, n)
        if not ok:
            keep = os.path.join(a.keep, 'bad_%s_%d.txt' % (os.path.basename(binp), i))
            os.replace(fi, keep)
            bad.append(i)
            print('BAD id=%d fam=%d n=%d rc=%s %s -> %s' % (i, fam, n, rc, res.strip().replace('\n', ' | '), keep), flush=True)
        else:
            os.remove(fi)
        os.remove(fo)

    with ThreadPoolExecutor(max_workers=a.P) as ex:
        list(ex.map(one, range(a.first, a.first + a.count)))
    print('stress done: %d bad of %d   (bin=%s maxn=%d tl=%s fams=%s first=%d, worst wall %.3fs at id/fam/n=%s)' % (
        len(bad), a.count, os.path.basename(binp), a.maxn, a.tl, a.fams, a.first, worst[0], worst[1]))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
