import collections,math,sys
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1])]
d=collections.defaultdict(list)
for r in rows:
    tag,inst,seed,env,pts,c,b,g,rk=r[:9]
    d[(tag,inst)].append((float(pts),int(c)/int(b),float(g),float(rk)))
insts=sorted(set(k[1] for k in d))
m=lambda xs:sum(xs)/len(xs)
fam=collections.defaultdict(lambda:collections.defaultdict(list))
for i in insts:
    a=d.get(('h475',i),[])
    if not a: continue
    n={'p05':450,'p08':319,'p09':400,'p18':500,'p21':358,'p22':440}[i[:3]]
    P0=m([x[0] for x in a]);C0=m([x[1] for x in a]);G0=m([x[2] for x in a]);E0=m([x[3] for x in a])
    Q=None
    line='%s 4.75 %.3f C/B %.4f S/e %.2f R/e %.4f'%(i,P0,C0,G0/(n-1),E0/(n-1))
    for tl in ('h60','h300'):
        b=d.get((tl,i))
        if not b: continue
        P,C,G,E=b[0]
        tot=100*math.log(P/P0); dc=-100*(C-C0); de=-100*0.002*(E-E0); dg=tot-dc-de
        fam[i[:3]][tl].append((tot,dg,de,dc))
        line+=' | %s %+.3f%% (S %+.3f R %+.3f C %+.3f)'%(tl,tot,dg,de,dc)
    print(line)
print()
for f in sorted(fam):
    for tl in ('h60','h300'):
        v=fam[f][tl]
        if v: print(f,tl,'n=%d'%len(v),'total %+.3f  S %+.3f  R %+.3f  C %+.3f'%tuple(m([x[j] for x in v]) for j in range(4)))
