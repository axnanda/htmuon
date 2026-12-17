import collections, math, sys
t = {l.split()[0]: l.split()[2] for l in open('/tmp/claude-0/s/223411086695/scratchpad/c06/types.txt')}
for tsv in sys.argv[1:]:
    rows = collections.defaultdict(dict)
    for l in open(tsv):
        x = l.split('\t'); rows[(x[0], x[1])][x[2]] = float(x[3])
    arms = sorted({a for d in rows.values() for a in d if a != 'base'})
    for a in arms:
        g = collections.defaultdict(list)
        for (inst, sd), d in rows.items():
            if a in d and 'base' in d and d[a] > 0 and d['base'] > 0:
                ty = t.get(inst[:-4], '?')
                g[inst[:3] + ('W' if ty == '1' else 'A' if ty == '2' else '?')].append(100 * math.log(d[a] / d['base']))
        out = []
        for k in sorted(g):
            v = g[k]; m = sum(v) / len(v); se = math.sqrt(sum((x - m) ** 2 for x in v) / max(1, len(v) - 1) / len(v))
            out.append("%s %+.3f±%.3f(n%d)" % (k, m, se, len(v)))
        print("%-12s %-4s %s" % (tsv.split('/')[-1][:-4], a, "  ".join(out)))
