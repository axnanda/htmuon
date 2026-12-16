import csv, collections, sys
d = collections.defaultdict(list)
for fam, N, s, k, p, opt in csv.reader(open(sys.argv[1])):
    d[(int(N), int(k))].append(100 * (1 - float(p) / float(opt))); d[(fam, int(N), int(k))].append(100 * (1 - float(p) / float(opt)))
Ns = sorted(set(k[0] for k in d if isinstance(k[0], int))); Ks = sorted(set(k[1] for k in d if isinstance(k[0], int)))
print('mean gap to exact optimum %% (runs) by N (rows) and iterations per agent k (cols); [fraction optimal]')
print('N\\k   ' + ''.join('%14d' % k for k in Ks))
for N in Ns:
    print('%-5d ' % N + ''.join('%8.3f [%3.0f%%]' % (sum(d[(N, k)]) / len(d[(N, k)]), 100 * sum(g < 1e-7 for g in d[(N, k)]) / len(d[(N, k)])) if d[(N, k)] else '%14s' % '-' for k in Ks))
for fam in ['14', '06', '10', '03']:
    print('fam %s: ' % fam + '  '.join('N%d k%d %.3f' % (N, k, sum(d[(fam, N, k)]) / len(d[(fam, N, k)])) for N in Ns for k in Ks if d[(fam, N, k)] and k in (300, 3000)))
