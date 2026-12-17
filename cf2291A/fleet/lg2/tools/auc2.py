# auc2.py SHORTFINAL SHORTSNAP LONG1 LONG2: among edges visited during the short run but absent from its final order,
# how well does occupancy identify those that both long runs contain?
import sys, numpy as np
rd=lambda fn:[int(x) for x in open(fn).read().split()]
E=lambda o:set(zip(o,o[1:]))
es=E(rd(sys.argv[1]));l1=E(rd(sys.argv[3]));l2=E(rd(sys.argv[4]));cons=l1&l2
cnt={}
snaps=[E([int(x) for x in l.split()[8:]]) for l in open(sys.argv[2])]
for s in snaps:
    for e in s:cnt[e]=cnt.get(e,0)+1
vis=[e for e in cnt if e not in es]
y=np.array([e in cons for e in vis]);o=np.array([cnt[e]/len(snaps) for e in vis])
pos=o[y];neg=o[~y]
auc=np.mean([(p>neg).mean()+0.5*(p==neg).mean() for p in pos])
top=np.argsort(-o)[:int(y.sum())]
print("visited-not-final %d, of which long-consensus %d; AUC occupancy %.3f; precision of top-%d by occupancy %.2f"%(len(vis),y.sum(),auc,y.sum(),y[top].mean()))
