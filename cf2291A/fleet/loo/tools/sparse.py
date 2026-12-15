import sys,numpy as np
sys.path.insert(0,'/tmp/claude-0/s/762452622791/scratchpad/tools')
from inst import *
d=load(sys.argv[1]); order=[int(x)-1 for x in open(sys.argv[2]).read().split()]
n=d['n'];S=d['S'];R=d['R']
sc,G,E,C=score(d,order); QG=d['Q'].sum()+G
es=np.array([S[order[k],order[k+1]] for k in range(n-1)]); er=np.array([R[order[k],order[k+1]] for k in range(n-1)])
print('pts %.3f S/edge %.2f R/edge %.3f zeroS edges %d  QG %.0f'%(sc,es.mean(),er.mean(),(es==0).sum(),QG))
nz=(S>0).sum(1); print('nonzero S per row: mean %.1f'%nz.mean())
V=S/QG-0.002*R
rk=[(V[order[k]]>V[order[k],order[k+1]]).sum() for k in range(n-1)]
print('chosen successor rank by V: mean %.1f median %.1f p90 %.1f'%(np.mean(rk),np.median(rk),np.percentile(rk,90)))
print('V of edges: mean %.2e; top1 V per row mean %.2e'%(np.mean([V[order[k],order[k+1]] for k in range(n-1)]),np.sort(V,1)[:,-1].mean()))
