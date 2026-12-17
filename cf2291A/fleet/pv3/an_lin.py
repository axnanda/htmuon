#!/usr/bin/env python3
"""an_lin.py RES_V5.tsv RES_LIN.tsv [tag_v5=v5j] [tag_lin=lin] [out=FILE.tsv] [tests=all]
Lineage fingerprint of a stand-in family against the judge, at the judge-equivalent budget:
  v5 det at the judge's iteration budgets (rounds 2-4), g4 at TL 1.0 and 4.6, merge v1 at 4.40, d1 at its judge CPU time,
  the time-based ones at TL_judge x (local/judge CPU ratio of v5 on the same instance).
Per element X: d_X = 100 ln(judge) - mean 100 ln(stand-in); z with the predictive sd of ONE judge instance:
  var = s_I^2 (1 + 1/n) + s_R^2 (1/k_J + 1/(n m)),  s_I = between-instance sd, s_R = within-instance run sd.
Pattern terms (paired per instance): gain g4 1.0 -> 4.6, mv1 - g4, v5 - g4, v5 short (r2) - v5 full (r3/r4), d1 - g4.
"""
import sys, os, math, collections, statistics as stt
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from judge_v5 import rows
from judge_data import G4TL1, MV1, D1, g4runs

RUN_SD = {'g4tl1': None, 'g4': None, 'mv1': None, 'd1': None, 'v5': None}   # filled from stand-in within-instance spread

def load(res_v5, res_lin, tag_v5, tag_lin):
    """returns S[t][elem][inst] = list of 100 ln pts; elements: g4tl1 g4 mv1 d1 v5r2 v5r3 v5r4"""
    S = collections.defaultdict(lambda: collections.defaultdict(lambda: collections.defaultdict(list)))
    J = {(r['test'], str(r['seed']), '%.6f' % r['mul']): r for r in rows()}
    for l in open(res_v5):
        f = l.rstrip('\n').split('\t')
        if f[0] != tag_v5: continue
        b = os.path.basename(f[1]); t = int(b[1:3]); env = dict(x.split('=') for x in f[3].split())
        r = J.get((t, env['SEED'], env['JF']))
        if r is None: continue
        S[t]['v5r%d' % r['k']][b].append(100 * math.log(max(1e-9, float(f[7]))))
    for l in open(res_lin):
        f = l.rstrip('\n').split('\t')
        if not f[0].startswith(tag_lin + '_'): continue
        b = os.path.basename(f[1]); t = int(b[1:3]); el = f[0][len(tag_lin) + 1:]
        if el not in ('g4tl1', 'g4', 'mv1', 'd1'): continue
        S[t][el][b].append(100 * math.log(max(1e-9, float(f[7]))))
    return S

def judge_vals(t):
    J = {}
    if t not in (4, 22, 20): J['g4tl1'] = ([100 * math.log(G4TL1[t-1])], 1)
    J['g4'] = ([100 * math.log(x) for x in g4runs(t)], len(g4runs(t)))
    J['mv1'] = ([100 * math.log(MV1[t-1])], 1)
    if D1[t-1] is not None: J['d1'] = ([100 * math.log(D1[t-1])], 1)
    for r in rows():
        if r['test'] == t and not r['trunc']: J['v5r%d' % r['k']] = ([100 * math.log(r['score'])], 1)
    return J

def comp(x):
    """x: inst -> list of values. returns mean, s_I^2, s_R^2, n, m"""
    ms = [stt.mean(v) for v in x.values()]
    n = len(ms); m = stt.mean([len(v) for v in x.values()])
    wr = [stt.variance(v) for v in x.values() if len(v) > 1]
    sR2 = stt.mean(wr) if wr else float('nan')
    bI = stt.variance(ms) if n > 1 else float('nan')
    sI2 = max(0.0, bI - (sR2 / m if sR2 == sR2 else 0))
    return stt.mean(ms), sI2, sR2, n, m

def analyse(S, t, runsd):
    """runsd: pooled within-instance run variance per element family (used where a test has no replicate runs)."""
    J = judge_vals(t); out = {}
    for el, (jv, k) in J.items():
        x = S[t].get(el)
        if not x: continue
        mu, sI2, sR2, n, m = comp(x)
        if sR2 != sR2: sR2 = runsd.get((t, el[:2]), runsd.get(el[:2], 0.04))
        var = sI2 * (1 + 1.0 / n) + sR2 * (1.0 / k + 1.0 / (n * m))
        d = stt.mean(jv) - mu
        out[el] = dict(d=d, z=d / math.sqrt(var) if var > 0 else 0.0, sd=math.sqrt(var), mu=mu, j=stt.mean(jv), n=n)
    # paired pattern terms
    def paired(a, b, ka, kb):
        if a not in J or b not in J or a not in S[t] or b not in S[t]: return None
        xa, xb = S[t][a], S[t][b]
        ins = sorted(set(xa) & set(xb))
        if len(ins) < 2: return None
        dv = {i: [stt.mean(xa[i]) - stt.mean(xb[i])] for i in ins}
        diffs = [v[0] for v in dv.values()]
        mu = stt.mean(diffs); sI2 = stt.variance(diffs)
        # run noise of the judge difference: element run variances / judge replicate counts
        ra = comp(xa)[2]; rb = comp(xb)[2]
        ra = ra if ra == ra else runsd.get((t, a[:2]), runsd.get(a[:2], 0.04)); rb = rb if rb == rb else runsd.get((t, b[:2]), runsd.get(b[:2], 0.04))
        var = sI2 * (1 + 1.0 / len(ins)) + ra / J[a][1] + rb / J[b][1]
        dj = stt.mean(J[a][0]) - stt.mean(J[b][0])
        var = max(var, 1e-6)
        return dict(j=dj, s=mu, d=dj - mu, z=(dj - mu) / math.sqrt(var), sd=math.sqrt(var), n=len(ins))
    pat = {}
    pat['gain'] = paired('g4', 'g4tl1', 3, 1)
    pat['mv1-g4'] = paired('mv1', 'g4', 1, 3)
    v5full = [e for e in ('v5r4', 'v5r3') if e in J]
    if v5full: pat['v5-g4'] = paired(v5full[0], 'g4', 1, 3)
    if 'v5r2' in J and v5full:
        pr = paired('v5r2', v5full[0], 1, 1)
        if pr: pat['v5short'] = pr
    pat['d1-g4'] = paired('d1', 'g4', 1, 3)
    return out, {k: v for k, v in pat.items() if v}

def pooled_runsd(S):
    acc = collections.defaultdict(list)
    for t in S:
        for el, x in S[t].items():
            for v in x.values():
                if len(v) > 1: acc[el[:2]].append(stt.variance(v)); acc[(t, el[:2])].append(stt.variance(v))
    return {k: stt.mean(v) for k, v in acc.items()}

def main():
    kv = dict(a.split('=', 1) for a in sys.argv[3:])
    S = load(sys.argv[1], sys.argv[2], kv.get('tag_v5', 'v5j'), kv.get('tag_lin', 'lin'))
    runsd = pooled_runsd(S)
    tests = range(1, 26) if kv.get('tests', 'all') == 'all' else [int(x) for x in kv['tests'].split(',')]
    els = ['g4tl1', 'g4', 'mv1', 'd1', 'v5r2', 'v5r3', 'v5r4']
    print('LEVEL: d = 100 ln(judge / stand-in mean) per element, (z)   [stand-in at the judge-equivalent budget]')
    print('test ' + ' '.join('%13s' % e for e in els) + '   common  | chi2_level')
    rowsout = []
    for t in tests:
        lv, pat = analyse(S, t, runsd)
        cells = []; ws = []; ds = []
        for e in els:
            if e in lv: cells.append('%+6.2f(%+5.1f)' % (lv[e]['d'], lv[e]['z'])); ws.append(1 / lv[e]['sd'] ** 2); ds.append(lv[e]['d'])
            else: cells.append('%13s' % '-')
        cm = sum(w * d for w, d in zip(ws, ds)) / sum(ws)
        chi = sum(lv[e]['z'] ** 2 for e in lv)
        print('%2d   ' % t + ' '.join(cells) + '   %+6.2f  | %5.1f' % (cm, chi))
        rowsout.append((t, lv, pat, cm))
    print('\nPATTERN (paired per instance): judge difference vs stand-in difference, d = judge - stand-in (z)')
    pk = ['gain', 'mv1-g4', 'v5-g4', 'v5short', 'd1-g4']
    print('test ' + ' '.join('%26s' % k for k in pk) + ' | chi2_pat')
    for t, lv, pat, cm in rowsout:
        cells = []
        for k in pk:
            if k in pat: p = pat[k]; cells.append('J%+5.2f S%+5.2f d%+5.2f(%+4.1f)' % (p['j'], p['s'], p['d'], p['z']))
            else: cells.append('%26s' % '-')
        print('%2d   ' % t + ' '.join(cells) + ' | %5.1f' % sum(p['z'] ** 2 for p in pat.values()))
    if 'out' in kv:
        with open(kv['out'], 'w') as fo:
            fo.write('test\telem\tjudge\tstandin\td\tz\tsd\n')
            for t, lv, pat, cm in rowsout:
                for e, v in lv.items(): fo.write('%d\t%s\t%.4f\t%.4f\t%.4f\t%.3f\t%.4f\n' % (t, e, v['j'], v['mu'], v['d'], v['z'], v['sd']))
                for e, v in pat.items(): fo.write('%d\tP:%s\t%.4f\t%.4f\t%.4f\t%.3f\t%.4f\n' % (t, e, v['j'], v['s'], v['d'], v['z'], v['sd']))

if __name__ == '__main__':
    main()
