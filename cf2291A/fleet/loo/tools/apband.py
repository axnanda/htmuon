import sys,numpy as np
sys.path.insert(0,'/tmp/claude-0/s/762452622791/scratchpad/tools')
from inst import *
from scipy.optimize import linear_sum_assignment
d=load(sys.argv[1]); order=[int(x)-1 for x in open(sys.argv[2]).read().split()]
n=d['n']; Qs=d['Q'].sum(); sc,G,E,C=score(d,order); QG=Qs+G
V=d['S']/QG-0.002*d['R']; np.fill_diagonal(V,-1e9)
key=(d['O']+1e-9)/d['pin']; sm=np.argsort(key,kind='stable'); sr=np.empty(n,int); sr[sm]=np.arange(n)
pos=np.empty(n,int);pos[order]=np.arange(n)
sol=sum(V[order[k],order[k+1]] for k in range(n-1))
print('solution edge sum %.4f'%sol)
for D in [20,40,80,160,500]:
  for ref,nm in ((sr,'smith'),(pos,'solpos')):
    M=V.copy()
    diff=np.abs(ref[:,None]-ref[None,:]); M[diff>D]=-1e9
    MM=np.zeros((n+1,n+1)); MM[:n,:n]=M; MM[n,n]=-1e9
    r,c=linear_sum_assignment(-MM); ap=MM[r,c].sum()
    nxt=dict(zip(r,c)); seen=set(); cyc=[]
    for s in range(n+1):
        if s in seen: continue
        x=s;L=0
        while x not in seen: seen.add(x); x=nxt[x]; L+=1
        cyc.append(L)
    print('band %s D=%d: AP %.4f cycles %d sizes(top) %s'%(nm,D,ap,len(cyc),sorted(cyc)[-5:]))
