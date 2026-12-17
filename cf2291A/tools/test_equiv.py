#!/usr/bin/env python3
"""test_equiv.py READABLE.cpp MINIFIED.cpp [--core N] [--maxit 300000] [--seed 37] [--work DIR]

Builds both sources with `g++ -O2 -std=gnu++20`, runs both on a fixed instance list with a fixed iteration budget
(env MAXIT, SEED; TL unset) and compares the outputs byte for byte.  Then runs the two statement samples (with the
iteration budget and with the default clock) and scores them with the tournament scorer.
Read-only on the repository; everything is written below --work (default: ./equiv_work next to this script)."""
import sys, os, subprocess, hashlib, glob, argparse, time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = '/home/user/htmuon/cf2291A'
FLEET = '/tmp/claude-0/s/018152782287/scratchpad/dg/cf2291A/fleet/ref/inst'

ap = argparse.ArgumentParser()
ap.add_argument('readable')
ap.add_argument('minified')
ap.add_argument('--core', default='1')
ap.add_argument('--maxit', default='300000')
ap.add_argument('--seed', default='37')
ap.add_argument('--work', default=os.path.join(HERE, 'equiv_work'))
ap.add_argument('--limit', type=int, default=0)
a = ap.parse_args()
W = a.work
os.makedirs(os.path.join(W, 'inst'), exist_ok=True)


def sh(cmd, **kw):
    return subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, **kw)


bins = {}
for tag, src in (('readable', a.readable), ('minified', a.minified)):
    exe = os.path.join(W, 'sol_' + tag)
    r = sh(['g++', '-O2', '-std=gnu++20', '-o', exe, os.path.abspath(src)])
    if r.returncode:
        sys.exit('build failed: ' + r.stderr.decode()[:2000])
    bins[tag] = exe
    print('built %-8s %s (%d bytes source, md5 %s) -> binary md5 %s' % (
        tag, src, os.path.getsize(src), hashlib.md5(open(src, 'rb').read()).hexdigest(),
        hashlib.md5(open(exe, 'rb').read()).hexdigest()), flush=True)
scorer = os.path.join(W, 'scorer')
r = sh(['g++', '-O2', '-std=gnu++17', '-o', scorer, os.path.join(REPO, 'local_scorer.cpp')])
if r.returncode:
    sys.exit('scorer build failed')

# ---- instance list: every family, small to large
insts = []
for f in sorted(glob.glob(os.path.join(FLEET, 'p*_s[13].txt.xz'))):  # 17 judge-like families (N >= 350) x 2 seeds
    dst = os.path.join(W, 'inst', 'fleet_' + os.path.basename(f)[:-3])
    if not os.path.exists(dst):
        with open(dst, 'wb') as o:
            subprocess.check_call(['xz', '-dc', f], stdout=o)
    insts.append(dst)
for d, pat in (('inst', '*.txt'), ('inst2', '*.txt'), ('inst3', '*.txt'), ('insts', 's*_n10.txt'),
               ('insts', 's*_n45.txt'), ('insts', 's*_n140.txt')):
    insts += sorted(glob.glob(os.path.join(REPO, d, pat)))
if a.limit:
    insts = insts[:a.limit]


def run(exe, inst, env_extra, timeout=60):
    env = {k: v for k, v in os.environ.items() if k not in ('TL', 'MAXIT', 'SEED')}
    env.update(env_extra)
    with open(inst, 'rb') as f:
        r = subprocess.run(['taskset', '-c', a.core, exe], stdin=f, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                           env=env, timeout=timeout)
    return r.returncode, r.stdout


def points(inst, out):
    p = os.path.join(W, 'out.tmp')
    with open(p, 'wb') as f:
        f.write(out)
    r = sh([scorer, inst, p])
    for line in r.stdout.decode().split('\n'):
        if line.startswith('points:'):
            return float(line.split()[1])
    return 0.0


env = {'MAXIT': a.maxit, 'SEED': a.seed}
print('\n%d instances, env MAXIT=%s SEED=%s, core %s' % (len(insts), a.maxit, a.seed, a.core))
print('%-34s %4s %-32s %-9s %12s' % ('instance', 'N', 'md5(output of readable)', 'minified', 'points'))
same = diff = invalid = 0
t0 = time.time()
for inst in insts:
    n = int(open(inst).read(64).split()[0])
    ra = run(bins['readable'], inst, env)
    rb = run(bins['minified'], inst, env)
    ok = ra == rb and ra[0] == 0
    note = ''
    if not ok:
        ra2 = run(bins['readable'], inst, env)
        note = '  (readable vs readable rerun: %s)' % ('same' if ra2 == ra else 'ALSO DIFFERENT -> run not deterministic')
    pts = points(inst, ra[1])
    if pts <= 0:
        invalid += 1
    same += ok
    diff += not ok
    name = os.path.relpath(inst, REPO) if inst.startswith(REPO) else os.path.basename(inst)
    print('%-34s %4d %-32s %-9s %12.6f%s' % (name, n, hashlib.md5(ra[1]).hexdigest(), 'IDENTICAL' if ok else 'DIFFERENT',
                                           pts, note), flush=True)
print('fixed-budget outputs: %d identical, %d different, %d invalid (of %d) in %.0f s' % (
    same, diff, invalid, len(insts), time.time() - t0))

# ---- statement samples
print('\nstatement samples (PROBLEM.md): documented output and its score vs the solver')
bad = 0
for inst, doc_out, doc_pts in ((os.path.join(REPO, 's1.txt'), b'2 1 3 4\n', 14.07149),
                               (os.path.join(REPO, 's2.txt'), b'2 3 1\n', 0.18363)):
    dp = points(inst, doc_out)
    print('%s: documented output %r scores %.5f (statement: %.5f)' % (os.path.basename(inst), doc_out.decode().strip(), dp, doc_pts))
    for label, e in (('MAXIT=%s SEED=%s' % (a.maxit, a.seed), env), ('default clock (TL unset)', {})):
        for tag in ('readable', 'minified'):
            rc, out = run(bins[tag], inst, e)
            p = points(inst, out)
            ok = rc == 0 and abs(p - doc_pts) < 5e-6 and abs(p - dp) < 1e-9
            bad += not ok
            print('   %-9s %-26s output %-10r points %.5f  %s' % (tag, label, out.decode().strip(), p,
                                                                 'matches documented score' if ok else 'MISMATCH'))
print('\nRESULT: %s' % ('ALL IDENTICAL, samples OK' if diff == 0 and bad == 0 and invalid == 0 else 'FAILED'))
sys.exit(0 if diff == 0 and bad == 0 and invalid == 0 else 1)
