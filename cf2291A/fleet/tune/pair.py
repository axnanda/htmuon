#!/usr/bin/env python3
"""Paired comparisons with common random numbers.
make:    pair.py make NAME TL SET SEEDS CFG1.json [CFG2.json ...]    (SET = train | hold | proxy ; SEEDS = 401,402,...)
         CFG.json = per-class centers {"ld": {...}, "ls": {...}, "mid": {...}} or {"env": {...}} or {"bin": path}
         a config file name "base" means sol_knob with no knobs.
analyze: pair.py an NAME [REF=cfg index 0]   -> mean % difference in log score vs the reference, se, per class / family.
"""
import sys, os, json, glob, math, collections
from knobs import env_for
from analyze import CLASS
H = os.path.dirname(os.path.abspath(__file__))
R = os.path.abspath(H + '/../..')

def files(setname):
    if setname == 'train': return sorted(f for f in glob.glob(H + '/inst/*.txt') if int(f.split('_s')[1][:-4]) < 20)
    if setname == 'hold': return sorted(f for f in glob.glob(H + '/inst/*.txt') if int(f.split('_s')[1][:-4]) > 20)
    if setname.startswith('train_'):
        cl = setname.split('_')[1:]
        return sorted(f for f in glob.glob(H + '/inst/*.txt') if int(f.split('_s')[1][:-4]) < 20 and CLASS[os.path.basename(f)[1:3]] in cl)
    if setname == 'other': return sorted(glob.glob(H + '/insto/*.txt'))
    if setname == 'p21t13': return sorted(glob.glob(H + '/proxy21/inst/p13_s*.txt'))
    if setname.startswith('p21new_'):   # proxy v2.1 inst seeds 5-8 only
        cl = setname.split('_')[1:]
        return sorted(f for f in glob.glob(H + '/proxy21/inst/*.txt') if CLASS.get(os.path.basename(f)[1:3]) in cl and int(f.split('_s')[-1][:-4]) >= 5)
    if setname.startswith('p21_'):      # proxy v2.1 stand-ins of one or more classes, e.g. p21_ls, p21_ld_mid
        cl = setname.split('_')[1:]
        return sorted(f for f in glob.glob(H + '/proxy21/inst/*.txt') if CLASS.get(os.path.basename(f)[1:3]) in cl)
    if setname == 'proxy': return sorted(glob.glob(R + '/proxy/inst/*.txt'))
    if setname == 'proxy15': return sorted(f for f in glob.glob(R + '/proxy/inst/*.txt') if os.path.basename(f)[1:3] in CLASS)
    raise ValueError(setname)

GATE = {'13': 'ld', '05': 'mid', '09': 'mid', '12': 'mid', '18': 'mid', '22': 'mid', '25': 'mid'}  # sol_tune gate on non-training families
def cls_of(b):            # class the tuned solver's gate assigns (n<200 families: untuned)
    return CLASS.get(b[1:3], GATE.get(b[1:3], 'none'))
def grp_of(b):            # reporting group
    from analyze import TRAIN
    return CLASS[b[1:3]] if b[1:3] in TRAIN else 'oth-' + GATE.get(b[1:3], 'none')

def env_of(cfg, b):
    if cfg == 'base': return {}, H + '/sol_knob'
    d = json.load(open(cfg)) if isinstance(cfg, str) else cfg
    binp = d.get('bin', H + '/sol_knob')
    if 'env' in d: return dict(d['env']), binp
    if 'envc' in d: return dict(d['envc'].get(cls_of(b), {})), binp
    c = cls_of(b)
    return env_for(d.get(c, {})), binp

if sys.argv[1] == 'make':
    name, tl, setname, seeds = sys.argv[2], sys.argv[3], sys.argv[4], [int(s) for s in sys.argv[5].split(',')]
    cfgs = sys.argv[6:]
    meta = {'cfgs': cfgs, 'tl': tl, 'set': setname, 'seeds': seeds}
    json.dump(meta, open(f'{H}/jobs/{name}.meta.json', 'w'))
    with open(f'{H}/jobs/{name}.jsonl', 'w') as fo:
        for sd in seeds:
            for f in files(setname):
                b = os.path.basename(f)[:-4]
                for ci, cfg in enumerate(cfgs):
                    env, binp = env_of(cfg, b); env['TL'] = tl; env['SEED'] = sd
                    fo.write(json.dumps({'id': f'{name}_{ci}_{b}_{sd}', 'bin': binp, 'inst': f, 'env': env}) + '\n')
    print(name, 'runs', len(seeds) * len(files(setname)) * len(cfgs))
else:
    name = sys.argv[2]; ref = int(sys.argv[3]) if len(sys.argv) > 3 else 0
    meta = json.load(open(f'{H}/jobs/{name}.meta.json'))
    res = {}
    for l in open(f'{H}/res/{name}.jsonl'):
        d = json.loads(l); res[d['id']] = d['pts']
    nc = len(meta['cfgs'])
    for ci in range(nc):
        if ci == ref: continue
        diffs = collections.defaultdict(list); tot = [0, 0]; bad = 0
        for sd in meta['seeds']:
            for f in files(meta['set']):
                b = os.path.basename(f)[:-4]
                ka, kb = f'{name}_{ref}_{b}_{sd}', f'{name}_{ci}_{b}_{sd}'
                if ka not in res or kb not in res: continue
                if res[ka] <= 0 or res[kb] <= 0: bad += 1; continue
                d = 100 * math.log(res[kb] / res[ka])
                diffs[('cls', grp_of(b))].append(d); diffs[('fam', b[1:3])].append(d); diffs[('all', '')].append(d)
                tot[0] += res[ka]; tot[1] += res[kb]
        def ms(v):
            m = sum(v) / len(v); s = (sum((x - m) ** 2 for x in v) / max(1, len(v) - 1)) ** .5 / len(v) ** .5
            return m, s
        a = diffs[('all', '')]
        if not a: print('no data'); continue
        m, s = ms(a)
        print(f"cfg {ci} ({meta['cfgs'][ci]}) vs {ref} ({meta['cfgs'][ref]}): n={len(a)} mean {m:+.3f}% se {s:.3f} t={m / s if s else 0:+.1f} "
              f"wins {sum(x > 0 for x in a)}/{len(a)} pts {tot[0]:.2f}->{tot[1]:.2f} invalid={bad}")
        print('   ' + '  '.join(f"{k[1]}:{ms(v)[0]:+.3f}±{ms(v)[1]:.3f}(n{len(v)})" for k, v in sorted(diffs.items()) if k[0] == 'cls'))
        print('   ' + ' '.join(f"{k[1]}:{ms(v)[0]:+.2f}" for k, v in sorted(diffs.items()) if k[0] == 'fam'))
