#!/usr/bin/env python3
"""merge.py [--feats px13,rev,mid,loo,scanlite,xfer[,bb1]] [--name sol_merge] [--base sol_spd2.cpp] : build sol_merge_full.cpp (readable, all knobs) and sol_merge.cpp (compacted) from pinned sources.
Sources are copied into src/ from the pinned git commits (or taken from src/ if already there).
Order: sol_spd2 (base) <- px13 <- rev <- mid <- loo <- scanlite <- xfer (bb1 optional, does not fit). Every feature is ported from its g4 diff with port.py
(each hunk must match exactly once), then seam fixes for spd's extra state are applied and checked."""
import sys, os, re, subprocess
H = os.path.dirname(os.path.abspath(__file__)); C = os.path.abspath(H + '/../..'); R = os.path.abspath(C + '/..')
PIN = {  # file: (git ref, path)
    'sol_g4.cpp':   (None, 'cf2291A/sol_g4.cpp'),
    'sol_spd.cpp':  ('df84f93', 'cf2291A/sol_spd.cpp'),
    'sol_spd2.cpp': ('e6db1cc', 'cf2291A/sol_spd2.cpp'),
    'sol_scan.cpp': ('74ffe1c', 'cf2291A/sol_scan.cpp'),
    'sol_px13.cpp': ('29ad995', 'cf2291A/sol_px13.cpp'),
    'sol_rev.cpp':  ('57c6459', 'cf2291A/sol_rev.cpp'),
    'sol_bb1.cpp':  ('2c8726a', 'cf2291A/sol_bb1.cpp'),
    'sol_loo.cpp':  ('4751e66', 'cf2291A/sol_loo.cpp'),
    'sol_mid.cpp':  (None, 'cf2291A/sol_mid.cpp'),
    'sol_xfer.cpp': ('44b9496', 'cf2291A/sol_xfer.cpp'),
    'sol_sparse.cpp': ('8b18eb2', 'cf2291A/sol_sparse.cpp'),
    'sol_gls.cpp':  ('6066537', 'cf2291A/sol_gls.cpp'),   # written against sol_loo (BASEOF)
}
os.makedirs(H + '/src', exist_ok=True)
for f, (ref, path) in PIN.items():
    dst = f'{H}/src/{f}'
    if os.path.exists(dst): continue
    data = open(f'{R}/{path}').read() if ref is None else subprocess.run(['git', '-C', R, 'show', f'{ref}:{path}'], capture_output=True, text=True, check=True).stdout
    open(dst, 'w').write(data)
args = sys.argv[1:]
feats = (args[args.index('--feats') + 1] if '--feats' in args else 'rev,mid,loo,scanlite,xfer,sparselite').split(',')   # v4: gls and px13 dropped after the TL=8.8 re-measurement
BASE = args[args.index('--base') + 1] if '--base' in args else 'sol_spd2.cpp'
feats = [f for f in feats if f]
name = args[args.index('--name') + 1] if '--name' in args else 'sol_merge'
use_bb1 = 'bb1' in feats
hasMid = any(f.startswith('mid') for f in feats)
if 'scanlite' in feats and not os.path.exists(f'{H}/src/sol_scanlite.cpp'):
    subprocess.run(['python3', f'{H}/mkscanlite.py', f'{H}/src/sol_g4.cpp', f'{H}/src/sol_scanlite.cpp'], check=True)
if 'sparselite' in feats and not os.path.exists(f'{H}/src/sol_sparselite.cpp'):
    subprocess.run(['python3', f'{H}/mksparselite.py', f'{H}/src/sol_g4.cpp', f'{H}/src/sol_sparselite.cpp'], check=True)
assert 'gls' not in feats or ('loo' in feats and feats.index('loo') < feats.index('gls')), 'gls is written against sol_loo: needs loo first'
BASEOF = {'gls': 'sol_loo.cpp'}   # the file each feature was written against (default sol_g4)
src = lambda f: f'{H}/src/{f}'
tmp = f'{H}/build'; os.makedirs(tmp, exist_ok=True)
def run(*a): subprocess.run(['python3', *a], check=True)
cur = src(BASE)
for k, ft in enumerate(feats):
    out = f'{tmp}/{name}_step{k}_{ft}.cpp'; run(f'{H}/port.py', src(BASEOF.get(ft, 'sol_g4.cpp')), src(f'sol_{ft}.cpp'), cur, out); cur = out
s = open(cur).read()
# --- seam fixes: spd keeps (1) float copies POf/PPf of the prefix sums next to POd/PPd and (2) per-agent precedence
#     position slots that must be updated through setPos(). Code ported from g4 updates neither.
n1 = s.count('{POd[x]=(double)PO[x];PPd[x]=(double)PP[x];}')
s = s.replace('{POd[x]=(double)PO[x];PPd[x]=(double)PP[x];}', '{POd[x]=(double)PO[x];PPd[x]=(double)PP[x];POf[x]=(float)PO[x];PPf[x]=(float)PP[x];}')
s, n2 = re.subn(r'(?<![A-Za-z0-9_])pos\[(\w+)\]=(\w+);', r'setPos(\1,\2);', s)
s = s.replace('static inline void setPos(int v,int x){setPos(v,x);', 'static inline void setPos(int v,int x){pos[v]=x;')   # keep the definition
# (3) mid and loo gates disjoint by construction: loo needs >= 60% full windows, mid (judge tests at 25%/50%) now < 60%
if hasMid and 'loo' in feats:
    a = 'midF=n>=150&&ff>=.12&&ff<=.65&&'
    assert s.count(a) == 1; s = s.replace(a, 'midF=n>=150&&ff>=.12&&ff<.6&&')
# (4) scan's loose defaults and mid both switch skip moves off; keep them disjoint (scan only where mid is off)
if hasMid and 'scanlite' in feats:
    a = 'const bool scanDef=(getenv("SCANDEF")?atoi(getenv("SCANDEF"))!=0:true)&&(openRoute||mixed)&&n>=200;'
    assert s.count(a) == 1; s = s.replace(a, a[:-1] + '&&!midF;')
# (5) sparse and mid: sparse instances are loose in practice (80% full windows), mid needs < 60%; make them disjoint by
#     construction so that GB 0.45 never runs with mid's longer bonus window (untested combination)
if hasMid and 'sparselite' in feats:
    a = 'sparseS=z*2>(long long)n*(n-1);'
    assert s.count(a) == 1; s = s.replace(a, 'sparseS=z*2>(long long)n*(n-1)&&!midF;')
# (6) gls and sparse both change the bonus; gls is for constrained (< 60% full) instances, sparse ones are loose in practice:
#     disjoint by construction as well (gls off where sparse fires)
if 'gls' in feats and 'sparselite' in feats:
    a = '(fullW*10<6*n?0.5:0.0)'
    assert s.count(a) == 1; s = s.replace(a, '(fullW*10<6*n&&!sparseS?0.5:0.0)')
# (7) readable build only (compact drops it): one line saying which gated pieces fire, for the per-class checks
if 'scanlite' in feats:
    a = 'const bool scanDef='
    i = s.index(a); j = s.index('\n', i)
    g = ' '.join(k for k, f in [('mid=%d', 'mid*'), ('loo=%d', 'loo'), ('scan=%d', 'scanlite'), ('sparse=%d', 'sparselite'), ('gls=%d', 'gls'), ('dcb=%d', 'px13')] if (f in feats or (f == 'mid*' and hasMid)))
    v = ','.join(x for x, f in [('midF', 'mid*'), ('(int)looseF', 'loo'), ('(int)scanDef', 'scanlite'), ('(int)sparseS', 'sparselite'), ('(int)(gQD>0)', 'gls'), ('dcb', 'px13')] if (f in feats or (f == 'mid*' and hasMid)))
    s = s[:j + 1] + 'if(verbose)fprintf(stderr,"GATES n=%d ' + g + '\\n",n,' + v + ');\n' + s[j + 1:]
print(f'seam fixes: POf/PPf refresh x{n1}, setPos x{n2 - 1}')
# checks: every POd/PPd store has its float twin; no raw pos[] store outside setPos
for m in re.finditer(r'POd\[(\w+)\]=\(double\)PO\[\1\];PPd\[\1\]=\(double\)PP\[\1\];', s):
    assert s[m.end():m.end() + 6] == 'POf[' + m.group(1)[0] or s[m.end():].startswith('POf['), s[m.start() - 60:m.end() + 40]
raw = [m.start() for m in re.finditer(r'(?<![A-Za-z0-9_])pos\[\w+\]=', s)]
assert len(raw) == 1, [s[i - 40:i + 30] for i in raw]
desc = {'scanlite': 'scan (loose N>=200 defaults: pickCut 5 tries, no skip path, tournament 3)', 'loo': 'loo (cost weight schedule, loose n>=350)', 'px13': 'px13 (double-centred temperature base)', 'rev': 'rev (N<200 exact-wall final phase, equal-length block exchange)',
        'mid': 'mid (mid-family gate)', 'bb1': 'bb1 (budget-cliff DP polish)',
        'xfer': 'xfer (bonus gate armed when phase 0 ends; a refresh with the fast path off waits for the next mark)',
        'sparselite': 'sparse (bonus 0.45*base when more than half of S is exactly 0)', 'gls': 'gls (bonus scaled by the edge deficit in the startup assignment, < 60% full windows)'}
hdr = '// ' + name + ': ' + BASE[:-4] + ' (throughput)' + ''.join(' + ' + (desc[f] if f in desc else 'mid retuned for TL 8.8 (' + f + ')') for f in feats) + '; built by fleet/merge/merge.py\n'
odir = C if name == 'sol_merge' else tmp
open(f'{odir}/{name}_full.cpp', 'w').write(hdr + s)
run(f'{H}/compact.py', f'{odir}/{name}_full.cpp', f'{odir}/{name}.cpp')
print('sizes: full', len(hdr + s), 'compact', os.path.getsize(f'{odir}/{name}.cpp'))
