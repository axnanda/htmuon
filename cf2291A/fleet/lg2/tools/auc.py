# auc.py INST SHORTFINAL SHORTSNAP LONG1 LONG2: AUC for predicting "edge of the short final absent from both long runs"
# from (a) occupancy of the edge over the short run's 200 snapshots (low = suspicious) and (b) edge value S/(Q+G)-0.002R (low = suspicious)
import sys, numpy as np
sys.path.insert(0,__import__('os').path.dirname(__file__))
from instinfo import load
d=load(sys.argv[1]);S=d['S'];R=d['R'];n=d['n']
rd=lambda fn:[int(x) for x in open(fn).read().split()]
sh=rd(sys.argv[2]);l1=rd(sys.argv[4]);l2=rd(sys.argv[5])
E=lambda o:list(zip(o,o[1:]))
el1=set(E(l1));el2=set(E(l2))
snaps=[set(E([int(x) for x in l.split()[8:]])) for l in open(sys.argv[3])]
QG=d['Q'].sum()+np.mean([S[a-1,b-1] for a,b in E(sh)])*(n-1)
y=[];occ=[];val=[]
for e in E(sh):
    y.append(int(e not in el1 and e not in el2))
    occ.append(sum(e in s for s in snaps)/len(snaps))
    a,b=e[0]-1,e[1]-1;val.append(S[a,b]/QG-0.002*R[a,b])
def auc(score,y):  # P(score of positive < score of negative): low score predicts positive
    s=np.array(score);y=np.array(y);pos=s[y==1];neg=s[y==0]
    return np.mean([(p<neg).mean()+0.5*(p==neg).mean() for p in pos])
print("%s: wrong edges %d/%d  AUC occupancy %.3f  AUC edge value %.3f"%(sys.argv[1].split('/')[-1],sum(y),len(y),auc(occ,y),auc(val,y)))
