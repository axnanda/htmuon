import collections, statistics as st, math
D = collections.defaultdict(dict)          # inst -> (seed, jf) -> score
for l in open('tail_res.txt'):
    f = l.split()
    if f[1] == '9' and f[3] != 'NA': D[f[0]][('4', '1.0')] = float(f[3])
for l in open('g_res.txt'):
    f = l.split()
    if len(f) >= 5 and f[4] != 'NA': D[f[0]][(f[1], f[2])] = float(f[4])
for jf in ('0.95', '0.79'):
    per = []
    for k, d in sorted(D.items()):
        xs = [100 * math.log(d[(s, jf)] / d[(s, '1.0')]) for s in ('4', '5') if (s, jf) in d and (s, '1.0') in d]
        if len(xs) == 2: per.append(sum(xs) / 2)
    m = st.mean(per); se = st.stdev(per) / math.sqrt(len(per))
    print('JF %s vs 1.0: mean %+.4f%% se %.4f (n=%d instances x 2 seeds); per doubling of budget %.3f%%' % (jf, m, se, len(per), -m / math.log2(float(jf))))
