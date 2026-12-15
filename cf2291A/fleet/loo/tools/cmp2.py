import sys,numpy as np,math
sys.path.insert(0,'/tmp/claude-0/s/762452622791/scratchpad/tools')
from inst import *
d=load(sys.argv[1]); A=[int(x)-1 for x in open(sys.argv[2]).read().split()]; Bo=[int(x)-1 for x in open(sys.argv[3]).read().split()]
n=d['n']
ea=set(zip(A[:-1],A[1:])); eb=set(zip(Bo[:-1],Bo[1:]))
print('shared edges %.3f'%(len(ea&eb)/(n-1)))
pa=np.empty(n,int);pa[A]=np.arange(n);pb=np.empty(n,int);pb[Bo]=np.arange(n)
dd=np.abs(pa-pb); print('displacement between solutions: mean %.1f median %.1f p90 %.1f'%(dd.mean(),np.median(dd),np.percentile(dd,90)))
key=(d['O']+1e-9)/d['pin']; sm=np.argsort(key,kind='stable'); sr=np.empty(n,int); sr[sm]=np.arange(n)
for nm,p in (('A',pa),('B',pb)):
    disp=p-sr; print(nm,'|pos-smith| mean %.1f  rms %.1f'%(np.abs(disp).mean(),np.sqrt((disp**2).mean())))
# cost contribution by inversions weighted
O=d['O'].astype(float);pin=d['pin'].astype(float)
def invcost(order):
    # sum over pairs i before j with key_i>key_j of (O_i pin_j - O_j pin_i)
    tot=0.0;O_before=0.0;P_before=0.0
    # exact excess = cost(order)-cost(smith)
    return (cost(d,order)-cost(d,list(sm)))/d['B']
print('cost excess A %.5f B %.5f'%(invcost(A),invcost(Bo)))
# per-agent marginal: how far each agent is from smith weighted by |pin*Obar - O*pinbar|
