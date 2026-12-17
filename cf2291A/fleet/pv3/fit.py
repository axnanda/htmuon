#!/usr/bin/env python3
"""fit.py CANDS.txt RES.tsv [iseeds=11,12,13] [rseeds=1,2] [P=4] [els=g4tl1,g4,mv1,d1] [rounds=2,4] [analyse_only=0]
Lineage fingerprint of candidate families at the judge-equivalent budget (same method as the v2.1 measurement):
  1. instances: fleet/pv3/gen6.py with the candidate's arguments -> proxy3/fit/<variant>/pNN_s<seed>.txt
  2. merge v5 det at the judge's iteration budgets (rounds in `rounds`; non-truncated judge rounds only)
  3. local/judge CPU ratio per instance from step 2 -> TL of g4 (1.0, 4.6), merge v1 (4.40), d1 (judge ms)
  4. per candidate: level d/z per element, gain 1.0 -> 4.6 and other paired terms, observables.
CANDS.txt lines:  variant  test  N M full rho kappa [gen6 keys ...]
"""
import sys, os, math, subprocess, collections, statistics as stt
D = os.path.dirname(os.path.abspath(__file__)); H = os.path.abspath(os.path.join(D, '..', '..'))
sys.path.insert(0, D)
from judge_v5 import rows
from judge_data import D1MS
import an_lin

def cands(path):
    C = []
    for l in open(path):
        if not l.strip() or l.startswith('#'): continue
        f = l.split(); C.append(dict(v=f[0], t=int(f[1]), args=f[2:]))
    return C

def inst_path(v, t, s): return os.path.join(H, 'proxy3', 'fit', v, 'p%02d_s%s.txt' % (t, s))

def gen(C, iseeds, P):
    cmds = []
    for c in C:
        os.makedirs(os.path.dirname(inst_path(c['v'], c['t'], 1)), exist_ok=True)
        for s in iseeds:
            p = inst_path(c['v'], c['t'], s)
            if os.path.exists(p): continue
            cmds.append(['python3', os.path.join(D, 'gen6.py'), p] + c['args'] + ['seed=%s' % s])
    procs = []
    for cmd in cmds:
        procs.append(subprocess.Popen(cmd, stdout=subprocess.DEVNULL))
        if len(procs) >= P:
            procs.pop(0).wait()
    for p in procs: p.wait()

def run(jobs, res, P):
    jp = res + '.jobs'
    with open(jp, 'w') as f:
        for j in jobs: f.write('\t'.join(j) + '\n')
    subprocess.run(['python3', os.path.join(D, 'run.py'), jp, res, 'P=%d' % P], check=True)

def main():
    C = cands(sys.argv[1]); res = os.path.abspath(sys.argv[2])
    kv = dict(a.split('=', 1) for a in sys.argv[3:])
    iseeds = kv.get('iseeds', '11,12,13').split(','); rseeds = kv.get('rseeds', '1,2').split(',')
    P = int(kv.get('P', 4)); els = kv.get('els', 'g4tl1,g4,mv1,d1').split(','); rounds = [int(x) for x in kv.get('rounds', '2,4').split(',')]
    J = [r for r in rows() if r['k'] in rounds and not r['trunc']]
    if kv.get('analyse_only', '0') != '1':
        gen(C, iseeds, P)
        jobs = []
        for c in C:
            for r in J:
                if r['test'] != c['t']: continue
                for s in iseeds:
                    jobs.append(['v5:' + c['v'], inst_path(c['v'], c['t'], s), os.path.join(H, 'sol_det4'), 'SEED=%d JF=%.6f' % (r['seed'], r['mul'])])
        run(jobs, res, P)
        # ratios per instance (full path)
        Jk = {(r['test'], str(r['seed']), '%.6f' % r['mul']): r for r in rows()}
        acc = collections.defaultdict(list)
        for l in open(res):
            f = l.rstrip('\n').split('\t')
            if not f[0].startswith('v5:'): continue
            env = dict(x.split('=') for x in f[3].split()); r = Jk.get((int(os.path.basename(f[1])[1:3]), env['SEED'], env['JF']))
            if r is None or r['trunc']: continue
            acc[f[1]].append(math.log((float(f[4]) + float(f[5])) / (r['ms'] / 1000.0)))
        ratio = {k: math.exp(sum(v) / len(v)) for k, v in acc.items()}
        jobs = []
        for c in C:
            t = c['t']
            for s in iseeds:
                p = inst_path(c['v'], t, s); r = ratio[p]
                for el in els:
                    if el == 'g4tl1': b, tl, rs = 'sol_g4', 1.0, rseeds
                    elif el == 'g4': b, tl, rs = 'sol_g4', 4.6, rseeds
                    elif el == 'mv1': b, tl, rs = 'sol_mv1', 4.40, rseeds[:1]
                    elif el == 'd1':
                        if D1MS[t-1] is None: continue
                        b, tl, rs = 'sol_d1b', D1MS[t-1] / 1000.0, rseeds[:1]
                    else: raise SystemExit(el)
                    for sd in rs:
                        jobs.append(['L:%s_%s' % (c['v'], el), p, os.path.join(H, b), 'SEED=%s TL=%.3f' % (sd, tl * r)])
        run(jobs, res, P)
    report(C, res)

def obs(res, tag):
    A = []
    for l in open(res):
        f = l.rstrip('\n').split('\t')
        if f[0] != tag: continue
        N = int(f[12]); A.append((float(f[10]) / (N - 1), float(f[11]) / (N - 1), int(f[8]) / int(f[9])))
    if not A: return None
    return tuple(stt.mean(x[i] for x in A) for i in range(3))

def report(C, res):
    runsd = None
    print('%-14s %2s | %-6s %-13s %-13s %-13s %-13s %-13s | %-24s %-20s %-20s | S/e  R/e   C/B' % (
        'variant', 't', 'common', 'g4tl1', 'g4', 'mv1', 'd1', 'v5', 'gain J/S d(z)', 'mv1-g4 d(z)', 'd1-g4 d(z)'))
    for c in C:
        S = an_lin.load(res, res, 'v5:' + c['v'], 'L:' + c['v'])
        if runsd is None: runsd = an_lin.pooled_runsd(S)
        t = c['t']
        if t not in S: continue
        lv, pat = an_lin.analyse(S, t, runsd)
        ws = [1 / v['sd'] ** 2 for v in lv.values()]; cm = sum(w * v['d'] for w, v in zip(ws, lv.values())) / sum(ws) if ws else float('nan')
        def cell(e):
            if e == 'v5':
                ks = [k for k in ('v5r4', 'v5r3', 'v5r2') if k in lv]
                if not ks: return '%13s' % '-'
                d = stt.mean(lv[k]['d'] for k in ks); z = stt.mean(lv[k]['z'] for k in ks)
                return '%+6.2f(%+5.1f)' % (d, z)
            return '%+6.2f(%+5.1f)' % (lv[e]['d'], lv[e]['z']) if e in lv else '%13s' % '-'
        def pc(k, w):
            if k not in pat: return '%-*s' % (w, '-')
            p = pat[k]
            return ('J%+5.2f S%+5.2f %+5.2f(%+4.1f)' % (p['j'], p['s'], p['d'], p['z'])) if w > 20 else '%+5.2f(%+4.1f)' % (p['d'], p['z'])
        o = obs(res, 'L:%s_g4' % c['v'])
        print('%-14s %2d | %+6.2f %s %s %s %s %s | %-24s %-20s %-20s | %s' % (c['v'], t, cm, cell('g4tl1'), cell('g4'), cell('mv1'), cell('d1'), cell('v5'),
              pc('gain', 25), pc('mv1-g4', 12), pc('d1-g4', 12), ('%.2f %.3f %.4f' % o) if o else '-'))

if __name__ == '__main__':
    main()
