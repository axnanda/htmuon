#!/usr/bin/env python3
"""ingest.py LABEL=PASTE [LABEL=PASTE ...] [dry=1] : record a batch of judge pastes at once.

LABEL is a state label (m01..m12, r5b2 -> state 23, ...) or a state number. Each paste must hold 25 lines '#i: OK [t ms, m MB]: points X'.
For every paste: the lines go to seedlog.tsv under the state's k (refused if that state already has lines), then a check:
  - replay rows (a row whose seed/vr/mul repeat an earlier banked run on the same test, e.g. the zero-EI best rows of the mass
    rounds): EXACT if the score equals the banked one, else DIFF (with the time);
  - fresh rows that beat the current best (the max over every earlier reading of the test).
Afterwards build the final as usual: final5 ... (it reads every recorded round).
"""
import sys, os, re, json
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed as M, mk_seed_r2 as R
SL = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
ALIAS = {'r5b2': 23}
args = [a for a in sys.argv[1:] if not a.startswith('dry=')]; dry = 'dry=1' in sys.argv[1:]
st = json.load(open(SL + '/seedstate.json')); rounds = {r['k']: r for r in st['rounds']}
bylabel = {r['label']: r['k'] for r in st['rounds'] if r.get('label')}; bylabel.update(ALIAS)
log = M.readlog(SL + '/seedlog.tsv'); K = M.knowledge(st, log)
k2t = {(T['b1'], T['b2'] if T['b2'] is not None else -1): i for i, T in K.items()}
jobs = []
for a in args:
    lab, path = a.split('=', 1); k = bylabel.get(lab) if not lab.isdigit() else int(lab)
    if k is None or k not in rounds: sys.exit('unknown label %s' % lab)
    if any((k, i) in log for i in range(1, 26)): sys.exit('state %d (%s) already has judge lines' % (k, lab))
    L = re.findall(r'#(\d+):\s*OK\s*\[(\d+)\s*ms,\s*(\d+)\s*MB\]:\s*points\s*([0-9.]+)', open(path).read())
    if len(L) != 25 or sorted(int(x[0]) for x in L) != list(range(1, 26)): sys.exit('%s: expected 25 test lines, got %d' % (path, len(L)))
    jobs.append((lab, k, path, {int(t): (float(p), int(ms), int(mb)) for t, ms, mb, p in L}))
prior = {i: max(v[0] for (kk, ii), v in log.items() if ii == i) for i in range(1, 26)}
banked = []      # (test, seed, var, mul, score) of every banked run in a non-final round (mk_seed.knowledge, as final5 sees them)
finals = {r['k'] for r in st['rounds'] if r.get('final')}
for i, T in K.items():
    for x in T['res']:
        if x['k'] not in finals: banked.append((i, x['seed'], x['var'], x['mul'], x['score']))
def find_banked(i, seed, vrs, mul):
    for (ti, sd, vr, mu, sc) in banked:
        if ti == i and sd == seed and vr in vrs and abs(mu - mul) < 1e-5 * max(1.0, mul): return sc
    return None
for lab, k, path, d in jobs:
    rd = rounds[k]; ex = df = 0; better = []
    for r in rd['rows']:
        i = k2t[(r[0], r[1])]; sc, ms, mb = d[i]
        # a replay row: the same run banked before (mass rounds store the best row with its own mode-encoded vr)
        ob, var = R._origin(rd['base'], r[3]) if r[3] >= 100 else (rd['base'], r[3])
        bk = find_banked(i, r[2], (r[3], var), r[4])
        if bk is not None and r[2] < 100:
            if R._same(sc, bk): ex += 1
            else: df += 1; print('  %s test %2d: replay DIFF %.4f vs banked %.4f at %d ms' % (lab, i, sc, bk, ms))
        elif sc > prior[i] + 1e-9: better.append((i, sc, sc - prior[i], ms))
    print('%s (state %d, %s): total %.4f; replays exact %d, diff %d; beats the previous best on %s' % (lab, k, os.path.basename(path), sum(v[0] for v in d.values()), ex, df,
          ', '.join('t%d %.4f (%+.4f, %d ms)' % x for x in better) or 'none'))
if not dry:
    with open(SL + '/seedlog.tsv', 'a') as f:
        for lab, k, path, d in jobs:
            for i in range(1, 26): f.write('%d\t%d\t%.10f\t%d\t%d\n' % (k, i, d[i][0], d[i][1], d[i][2]))
    print('recorded %d pastes' % len(jobs))
