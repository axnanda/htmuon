import collections, statistics as st, math
D = collections.defaultdict(dict)
for l in open('tail_res.txt'):
    f = l.split()
    if len(f) < 4 or f[3] == 'NA': continue
    D[f[0]][f[1]] = float(f[3])
Nj = [321, 402, 502, 360, 452, 502, 129, 321, 402, 502, 256, 452, 502, 385, 481, 202, 421, 502, 321, 65, 360, 442, 502, 129, 481]
cuts = ['0.97', '0.93', '0.88', '0.80']
loss = {c: [] for c in cuts}; big = {c: [] for c in cuts}; small = {c: [] for c in cuts}
for k, d in sorted(D.items()):
    if '9' not in d or any(c not in d for c in cuts): continue
    p = int(k[1:3]); n = Nj[p - 1]
    row = []
    for c in cuts:
        x = 100 * math.log(d['9'] / d[c]); loss[c].append(x); (big if n >= 200 else small)[c].append(x); row.append(x)
    print(k, n, ' '.join('%.4f' % x for x in row))
for name, L in (('all', loss), ('N>=200', big), ('N<200', small)):
    print(name, ' '.join('cut %s: mean %.4f%% se %.4f max %.4f zero %d/%d' % (c, st.mean(L[c]), st.stdev(L[c]) / math.sqrt(len(L[c])), max(L[c]), sum(1 for x in L[c] if x < 1e-9), len(L[c])) for c in cuts if len(L[c]) > 1))
