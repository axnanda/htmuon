import sys,numpy as np
sys.path.insert(0,'/tmp/claude-0/s/762452622791/scratchpad/tools')
from inst import *
from scipy.optimize import linear_sum_assignment
d=load(sys.argv[1]); order=[int(x)-1 for x in open(sys.argv[2]).read().split()]
n=d['n']; Qs=d['Q'].sum()
sc,G,E,C=score(d,order)
QG=Qs+G
V=d['S']/QG-0.002*d['R']
np.fill_diagonal(V,-1e9)
# path: add dummy node n with V=0 to/from all
M=np.zeros((n+1,n+1)); M[:n,:n]=V; M[n,n]=-1e9
r,c=linear_sum_assignment(-M)
ap=M[r,c].sum()
sol=sum(V[order[k],order[k+1]] for k in range(n-1))
print('n',n,'sol edge sum %.5f  AP max %.5f  gap %.5f (%.2f%% of score units)'%(sol,ap,ap-sol,100*(ap-sol)))
print('cost excess over smith: %.5f'%((C-cost(d,list(np.argsort((d['O']+1e-9)/d['pin'],kind='stable'))))/d['B']))
# number of cycles in AP
nxt=dict(zip(r,c)); seen=set(); cyc=0
for s in range(n+1):
    if s in seen: continue
    cyc+=1; x=s
    while x not in seen: seen.add(x); x=nxt[x]
print('AP cycles',cyc)
# per-row best V and S/R of AP
print('AP mean S %.2f mean R %.4f'%(np.mean([d['S'][a,b] for a,b in zip(r,c) if a<n and b<n]),np.mean([d['R'][a,b] for a,b in zip(r,c) if a<n and b<n])))
