import sys,os,math,glob,numpy as np
sys.path.insert(0,'/tmp/claude-0/s/762452622791/scratchpad/tools')
from inst import *
o=sys.argv[1]; H='/home/user/htmuon/cf2291A/proxy/inst/'
dc=[];de=[];cache={}
for f in sorted(os.listdir(o+'/A')):
    if not f.endswith('.out'):continue
    inst=f.rsplit('_',1)[0]
    if inst not in cache: cache[inst]=load(H+inst+'.txt')
    d=cache[inst]; Qs=d['Q'].sum()
    r=[]
    for s in 'AB':
        order=[int(x)-1 for x in open(f'{o}/{s}/{f}').read().split()]
        sc,G,E,C=score(d,order); r.append((C/d['B'], math.log(Qs+G)-0.002*E))
    dc.append(r[1][0]-r[0][0]); de.append(r[1][1]-r[0][1])
dc=np.array(dc);de=np.array(de)
print('B-A: cost/B %+.5f (se %.5f)  edge part %+.5f (se %.5f)  n=%d'%(dc.mean(),dc.std()/len(dc)**.5,de.mean(),de.std()/len(de)**.5,len(dc)))
