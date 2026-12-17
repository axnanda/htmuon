import sys, math, collections, subprocess, re
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip()]
ref={}
for r in open('runs/u300.tsv'):
    r=r.split('\t'); ref[r[1].replace('u_','')]=(float(r[4]),int(r[5])/int(r[6]),float(r[7]),float(r[8]))
d=collections.defaultdict(list)
for r in rows: d[(r[0],r[1])].append((float(r[4]),int(r[5])/int(r[6]),float(r[7]),float(r[8])))
m=lambda xs:sum(xs)/len(xs)
print('%-16s %8s | %-28s | %-28s'%('instance','P(pi*)','r2 4.75 s (2 seeds)','r2 60 s'))
for (tag,inst),v in sorted(d.items(),key=lambda kv:(kv[0][1],kv[0][0])):
    if tag=='p60': continue
    base=inst.replace('pl_','').replace('u_','')
    base=re.sub(r'_k\d','',base)
    P0=ref[base][0]
    g=[100*math.log(x[0]/P0) for x in v]
    line='%-16s %8.3f | %s %+.3f%% (%s)'%(inst,P0,'unc ' if tag=='q475' else 'plan',m(g),' '.join('%+.3f'%x for x in g))
    if ('p60',inst) in d: line+=' | %+.3f%%'%(100*math.log(d[('p60',inst)][0][0]/P0))
    print(line)
