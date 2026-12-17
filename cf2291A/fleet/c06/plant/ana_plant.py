#!/usr/bin/env python3
"""ana_plant.py: Task A table. gap = 100 ln(P / P(pi*)) where P(pi*) is pi*'s score (feasible on every planting)."""
import collections, math, re, os
D = '/tmp/claude-0/s/223411086695/scratchpad/c06/plant'
pi = {}
for l in open(os.path.join(D, 'pistar.log')):
    x = l.split()
    if len(x) >= 3: pi[x[0]] = float(x[2])
chk = {}
for l in open(os.path.join(D, 'pistar_check.log')):
    x = l.split(); m = re.search(r'points:\s*([0-9.]+)', l)
    chk[(x[0], x[1])] = (('valid: yes' in l), float(m.group(1)) if m else 0.0)
R = collections.defaultdict(list)
for fn in ('res475.txt', 'res60.txt'):
    p = os.path.join(D, fn)
    if not os.path.exists(p): continue
    for l in open(p):
        x = l.split()
        if len(x) < 4: continue
        tag, tl, sd, pts = x[0], float(x[1]), int(x[2]), float(x[3])
        base = tag.rsplit('_', 1)[0]; kind = tag.rsplit('_', 1)[1]
        R[(base, 'u' if kind == 'u' else 'p', tl)].append((kind, sd, pts))
types = {'p06_s1': 'W', 'p06_s3': 'A', 'p19_s1': 'W', 'p19_s2': 'A'}
def ms(v):
    n = len(v); m = sum(v) / n
    return m, (math.sqrt(sum((a - m) ** 2 for a in v) / (n - 1) / n) if n > 1 else float('nan'))
print("%-9s %-2s %8s | %-22s | %-22s | %-22s | %s" % ("base", "ty", "P(pi*)", "unconstr 4.75 s", "planted hard 4.75 s", "planted hard 60 s", "pi* valid on plantings"))
for b in sorted(pi):
    out = "%-9s %-2s %8.3f |" % (b, types.get(b, ''), pi[b])
    for key in ((b, 'u', 4.75), (b, 'p', 4.75), (b, 'p', 60.0)):
        v = [100 * math.log(x[2] / pi[b]) for x in R.get(key, []) if x[2] > 0]
        inval = sum(1 for x in R.get(key, []) if x[2] <= 0)
        if v:
            m, s = ms(v); out += " %+.3f ± %.3f (n%d%s) |" % (m, s, len(v), ", %d inv" % inval if inval else "")
        else:
            out += " %-22s |" % "-"
    out += " " + " ".join("k%s:%s%.3f" % (k[-1], 'ok ' if chk[(b, 'k' + k[-1])][0] else 'BAD ', chk[(b, 'k' + k[-1])][1]) for k in ('k1', 'k2') if (b, k) in chk)
    print(out)
