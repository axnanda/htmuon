import csv, collections, math, sys
def load(f):
    d = collections.defaultdict(dict)
    for r in csv.reader(open(f)): d[r[0]][int(r[1])] = float(r[2])
    return d
a, b = load(sys.argv[1]), load(sys.argv[2])
groups = collections.defaultdict(list); allv = []
for k in sorted(a):
    if k not in b: continue
    ss = sorted(set(a[k]) & set(b[k]))
    ma = sum(a[k][s] for s in ss) / len(ss); mb = sum(b[k][s] for s in ss) / len(ss)
    d = 100 * math.log(mb / ma); groups[k[:3]].append(d); allv.append(d)
    if len(sys.argv) > 3: print('%-8s A %s | B %s  d=%+.3f%%' % (k, ' '.join('%.4f' % a[k][s] for s in ss), ' '.join('%.4f' % b[k][s] for s in ss), d))
def stat(v):
    m = sum(v) / len(v); sd = (sum((x - m) ** 2 for x in v) / max(1, len(v) - 1)) ** .5; return m, sd / len(v) ** .5
m, se = stat(allv); print('ALL n=%d mean %+.4f%% se %.4f' % (len(allv), m, se))
for g, v in sorted(groups.items()): m, se = stat(v); print('  %s n=%d mean %+.4f%% se %.4f' % (g, len(v), m, se))
