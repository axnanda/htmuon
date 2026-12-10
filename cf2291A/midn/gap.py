#!/usr/bin/env python3
"""midn gap tool.
  gap.py update DIR...        merge result dirs into midn/best/ (keeps the best .out/.pts per instance)
  gap.py show DIR...          per-N / per-family mean relative gap (in %) of each result dir vs midn/best/, plus totals
  gap.py table DIR...         per-instance table: best, then gap% for each dir
A result dir is what benchp.sh writes (NAME.out + NAME.pts). Gaps are relative: 100*(best-pts)/best.
"""
import sys, os, re, shutil, collections
H = os.path.dirname(os.path.abspath(__file__))
BEST = os.path.join(H, 'best')

def read_dir(d):
    r = {}
    for f in os.listdir(d):
        if f.endswith('.pts'):
            try: r[f[:-4]] = float(open(os.path.join(d, f)).read().strip())
            except Exception: pass
    return r

def nof(name):
    m = re.search(r'_n(\d+)', name); return int(m.group(1))
def famof(name):
    m = re.match(r'[a-z](\d+)_', name); return int(m.group(1))

def update(dirs):
    os.makedirs(BEST, exist_ok=True)
    best = read_dir(BEST); nup = 0
    for d in dirs:
        for k, v in read_dir(d).items():
            if v > best.get(k, 0.0) + 1e-9:
                best[k] = v; nup += 1
                shutil.copy(os.path.join(d, k + '.out'), os.path.join(BEST, k + '.out'))
                open(os.path.join(BEST, k + '.pts'), 'w').write('%.10f\n' % v)
                open(os.path.join(BEST, k + '.src'), 'w').write(os.path.basename(os.path.normpath(d)) + '\n')
    print('best: %d instances, %d updates, total %.4f' % (len(best), nup, sum(best.values())))

def buckets(n):
    for lo, hi in ((40, 60), (61, 100), (101, 150), (151, 200), (201, 250), (251, 500), (1, 39)):
        if lo <= n <= hi: return '%d-%d' % (lo, hi)

def show(dirs, table=False):
    best = read_dir(BEST)
    res = [read_dir(d) for d in dirs]
    names = sorted(set.intersection(*[set(r) for r in res]) & set(best), key=lambda s: (nof(s), s))
    labels = [os.path.basename(os.path.normpath(d)) for d in dirs]
    if table:
        print('%-12s %10s ' % ('inst', 'best') + ' '.join('%12s' % l[-12:] for l in labels))
        for k in names:
            print('%-12s %10.4f ' % (k, best[k]) + ' '.join('%12.3f' % (100 * (best[k] - r[k]) / best[k]) for r in res))
    for title, keyf in (('N', lambda k: buckets(nof(k))), ('family', lambda k: 'fam%02d' % famof(k))):
        groups = collections.OrderedDict()
        for k in sorted(names, key=lambda s: (nof(s), s) if title == 'N' else (famof(s), s)): groups.setdefault(keyf(k), []).append(k)
        print('--- mean gap %% by %s (count) ---' % title)
        print('%-10s %4s ' % (title, 'cnt') + ' '.join('%12s' % l[-12:] for l in labels))
        for g, ks in groups.items():
            print('%-10s %4d ' % (g, len(ks)) + ' '.join('%12.4f' % (sum(100 * (best[k] - r[k]) / best[k] for k in ks) / len(ks)) for r in res))
    print('%-10s %4d ' % ('ALL', len(names)) + ' '.join('%12.4f' % (sum(100 * (best[k] - r[k]) / best[k] for k in names) / len(names)) for r in res))
    print('%-10s %4s ' % ('TOTAL pts', '') + ' '.join('%12.3f' % sum(r[k] for k in names) for r in res) + '   best %.3f' % sum(best[k] for k in names))
    print('%-10s %4s ' % ('#gap>0.05%', '') + ' '.join('%12d' % sum(1 for k in names if 100 * (best[k] - r[k]) / best[k] > 0.05) for r in res))
    print('%-10s %4s ' % ('#at best', '') + ' '.join('%12d' % sum(1 for k in names if best[k] - r[k] < 1e-7) for r in res))

if __name__ == '__main__':
    cmd = sys.argv[1]; dirs = sys.argv[2:]
    if cmd == 'update': update(dirs)
    elif cmd == 'show': show(dirs)
    elif cmd == 'table': show(dirs, True)
