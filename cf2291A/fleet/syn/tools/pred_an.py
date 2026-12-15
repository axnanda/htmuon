import math,collections,sys
D=collections.defaultdict(list)
for l in open(sys.argv[1]):
    b,s,tl,m,y=l.strip().split(','); m=float(m); y=float(y)
    src='stand-in' if b.startswith('inst/f') else 'v2'
    t=b.split('/')[1][1:3]
    D[(src,tl,t)].append(100*math.log(y/m) if m>0 and y>0 else float('nan'))
for k in sorted(D):
    d=D[k]; n=len(d); mu=sum(d)/n; sd=(sum((x-mu)**2 for x in d)/(n-1))**.5 if n>1 else 0
    w=sum(1 for x in d if x>0)
    print(f"{k[0]:9s} TL {k[1]:5s} test {k[2]}: {mu:+.3f}% ± {sd/n**.5:.3f}  (n={n}, syn wins {w}/{n})")
