import sys,numpy as np
sys.path.insert(0,'/tmp/claude-0/s/762452622791/scratchpad/tools')
from inst import *
d=load(sys.argv[1]); order=[int(x)-1 for x in open(sys.argv[2]).read().split()]
n=d['n'];O=d['O'];pin=d['pin']
key=(O+1e-9)/pin; smith=np.argsort(key,kind='stable'); srank=np.empty(n,int); srank[smith]=np.arange(n)
pos=np.empty(n,int); pos[order]=np.arange(n)
disp=pos-srank
print('n',n,'cost/B',cost(d,order)/d['B'],'smith/B',cost(d,list(smith))/d['B'])
print('|disp| mean %.1f median %.1f p90 %.1f max %d'%(np.abs(disp).mean(),np.median(np.abs(disp)),np.percentile(np.abs(disp),90),np.abs(disp).max()))
# edge rank distance
er=[srank[order[k+1]]-srank[order[k]] for k in range(n-1)]
er=np.array(er); print('edge smith-rank diff: mean %.1f mean|.| %.1f p10 %.1f p90 %.1f'%(er.mean(),np.abs(er).mean(),np.percentile(er,10),np.percentile(er,90)))
Qs=d['Q'].sum(); 
sc,G,E,C=score(d,order); print('pts',sc,'S/edge',G/(n-1),'R/edge',E/(n-1),'Q+G',Qs+G)
V=d['S']/(Qs+G)-0.002*d['R']
# rank of chosen successor among all successors by V
rk=[]
for k in range(n-1):
    u=order[k];v=order[k+1]
    rk.append((V[u]>V[u,v]).sum())
rk=np.array(rk); print('rank of chosen succ by V: mean %.1f median %.1f p90 %.1f'%(rk.mean(),np.median(rk),np.percentile(rk,90)))
full=((d['lo']==1)&(d['hi']==n)).sum(); print('full windows',full/n)
