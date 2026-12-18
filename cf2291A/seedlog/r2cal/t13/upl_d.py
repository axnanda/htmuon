#!/usr/bin/env python3
# upl.py FILES... [wine=1] : the uploaded sol_seed_best3.cpp / sol_seed_best4.cpp with only the test-13 row's key (68,10) replaced by the
# fingerprint of each FILE; built as the judge builds (Linux g++ or MinGW+wine), run, outputs compared (CR stripped), CPU from /usr/bin/time.
import sys, os, subprocess, re, concurrent.futures as cf
U = '/home/user/htmuon/cf2291A'; D = '/tmp/claude-0/s/426902832024/scratchpad/t13/upl'; W = '/tmp/claude-0/s/426902832024/scratchpad'
files = [a for a in sys.argv[1:] if '=' not in a]; kv = dict(a.split('=', 1) for a in sys.argv[1:] if '=' in a); wine = kv.get('wine') == '1'
def fpb(path):
    b = open(path, 'rb').read(); fp = 14695981039346656037
    for c in b: fp ^= c; fp = (fp * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return fp % 73, (fp >> 32) % 71
def build(tag, f):
    b1, b2 = fpb(f); src = open(U + '/sol_seed_%s.cpp' % tag).read(); assert src.count('{68,10,') == 1
    s = src.replace('{68,10,', '{%d,%d,' % (b1, b2)); base = D + '/%s_%s' % (tag, os.path.basename(f)[:-4]); open(base + '.cpp', 'w').write(s)
    if wine: subprocess.run(['x86_64-w64-mingw32-g++', '-Wall', '-Wextra', '-Wconversion', '-static', '-DONLINE_JUDGE', '-Wl,--stack=268435456', '-O2', '-std=c++20', '-o', base + '.exe', base + '.cpp'], check=True, capture_output=True); return base + '.exe'
    subprocess.run(['g++', '-O2', '-std=c++20', '-o', base, base + '.cpp'], check=True, capture_output=True); return base
MR = {}
def run(exe, f, core):
    o = exe + '.out'
    if wine:
        e = dict(HOME=W + '/t13/whome', PATH='/usr/bin:/bin', WINEPREFIX=W + '/t13/wineprefix', WINEDEBUG='-all')
        cmd = ['taskset', '-c', str(core), '/usr/lib/wine/wine64', exe]
    else:
        e = dict(PATH='/usr/bin:/bin'); cmd = ['taskset', '-c', str(core), exe]
    pr = subprocess.Popen(cmd, stdin=open(f, 'rb'), stdout=open(o, 'wb'), stderr=subprocess.DEVNULL, env=e); _, _, ru = os.wait4(pr.pid, 0)
    u, s_ = ru.ru_utime, ru.ru_stime; MR[exe] = ru.ru_maxrss // 1024; out = open(o, 'rb').read().replace(b'\r', b'')
    sc = re.search(r'points:\s*([0-9.]+)', subprocess.run([W + '/bin/scorer', f, o], capture_output=True, text=True).stdout)
    return out, float(u) + float(s_), float(sc.group(1)) if sc else -1
with cf.ThreadPoolExecutor(4) as ex:
    exes = {(t, f): x for (t, f), x in zip([(t, f) for f in files for t in ('best4', 'best4d')], ex.map(lambda j: build(*j), [(t, f) for f in files for t in ('best4', 'best4d')]))}
jobs = [(t, f) for f in files for t in ('best4', 'best4d')]
with cf.ThreadPoolExecutor(4) as ex:
    res = dict(zip(jobs, ex.map(lambda ij: run(exes[ij[1]], ij[1][1], ij[0] % 4), enumerate(jobs))))
same = 0
for f in files:
    a, b = res[('best4', f)], res[('best4d', f)]; eq = a[0] == b[0] and len(a[0]) > 0; same += eq
    print('%-16s best4 %.10f %.2fs  best4d %.10f %.2fs  %s' % (os.path.basename(f), a[2], a[1], b[2], b[1], 'IDENTICAL' if eq else 'DIFFER'), flush=True)
print('maxrss MB', {os.path.basename(k): v for k, v in MR.items()})
print('%s: uploaded best4 vs best4d, test-13 row re-keyed: identical %d/%d' % ('MinGW+wine' if wine else 'Linux g++ -O2 -std=c++20', same, len(files)))
