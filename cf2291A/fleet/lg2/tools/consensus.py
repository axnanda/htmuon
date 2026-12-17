# consensus.py INST SHORTFINAL SHORTSNAP LONG1 LONG2 : edges the two long runs agree on but the short run lacks
import sys, numpy as np
sys.path.insert(0,__import__('os').path.dirname(__file__))
from instinfo import load
d=load(sys.argv[1]);n=d['n'];S=d['S'];R=d['R']
def rd(fn): return [int(x)-1 for x in open(fn).read().split()]
sh=rd(sys.argv[2]);l1=rd(sys.argv[4]);l2=rd(sys.argv[5])
E=lambda o:set(zip(o,o[1:]))
es,e1,e2=E(sh),E(l1),E(l2)
ll=e1&e2
miss=ll-es
print("edges: short %d, long1&long2 %d, long-consensus missing in short %d, short edges not in either long %d"%(len(es),len(ll),len(miss),len(es-(e1|e2))))
QG=d['Q'].sum()+np.mean([S[a,b] for a,b in sh[:-1] and zip(sh,sh[1:])])*(n-1)
val=lambda e:S[e]/QG-0.002*R[e]
def st(es_,name):
    v=np.array([val(e) for e in es_]);s=np.array([S[e] for e in es_]);r=np.array([R[e] for e in es_])
    print("  %-34s n=%3d  S %.1f  R %.3f  value %.2e"%(name,len(es_),s.mean(),r.mean(),v.mean()))
st(es,"short edges");st(ll,"long consensus");st(miss,"long consensus missing in short");st(es-(e1|e2),"short edges in neither long")
# occupancy of missing edges during the short run
occ={}
snaps=[ [int(x)-1 for x in line.split()[8:]] for line in open(sys.argv[3])]
cnt={}
for o in snaps:
    for e in zip(o,o[1:]):cnt[e]=cnt.get(e,0)+1
ns=len(snaps)
om=np.array([cnt.get(e,0)/ns for e in miss]);ok=np.array([cnt.get(e,0)/ns for e in ll&es])
print("occupancy during short run (fraction of 200 snapshots): consensus-missing mean %.3f, never seen %d of %d; consensus-kept mean %.3f"%(om.mean(),(om==0).sum(),len(om),ok.mean()))
# position of missing edges in short vs long
p1={v:k for k,v in enumerate(l1)}
pos=np.array([p1[e[0]] for e in miss])/n
print("missing-edge positions in long1 (deciles):",np.histogram(pos,bins=10,range=(0,1))[0])
