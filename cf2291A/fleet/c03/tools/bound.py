import numpy as np, sys
from scipy.optimize import linear_sum_assignment
sys.path.insert(0,'/tmp/claude-0/s/498143886067/scratchpad')
from anal import load, terms
fn, outf = sys.argv[1], sys.argv[2]
I=load(fn); n=I['n']; lo=I['lo']; hi=I['hi']
order=np.array([int(x)-1 for x in open(outf).read().split()])
C,G,E,P=terms(I,order); Qs=I['Q'].sum(); den=Qs+G
w=I['S']/den-0.002*I['R']
A_sol=G/den-0.002*E
def asg(allowed):
    M=np.full((n+1,n+1),-1.0)  # node n = dummy
    M[:n,:n]=np.where(allowed,w,-1.0)
    np.fill_diagonal(M,-1.0)
    M[n,:n]=np.where(lo==1,0.0,-1.0); M[:n,n]=np.where(hi==n,0.0,-1.0); M[n,n]=-1.0
    r,c=linear_sum_assignment(-M)
    return M[r,c].sum()
allow_all=~np.eye(n,dtype=bool)
k_ok=(hi[:,None]+1>=lo[None,:])&(lo[:,None]+1<=hi[None,:])
prec=np.zeros((n,n),bool)
for u,v in I['E']: prec[v,u]=True   # arc v->u forbidden (u must precede v)
allow_win=allow_all&k_ok&~prec
b_all=asg(allow_all); b_win=asg(allow_win)
key=(I['O']+1e-9)/I['pin']; sm=np.argsort(key,kind='stable')
Csm,_,_,_=terms(I,sm)
print("%s: sol arcs %.5f (cost/B %.4f) | asg bound all %.5f (+%.2f%%) win %.5f (+%.2f%%) | smith C/B %.4f (cost gap %.2f%%)"%(
  fn.split('/')[-1],A_sol,C/I['B'],b_all,100*(b_all-A_sol),b_win,100*(b_win-A_sol),Csm/I['B'],100*(C-Csm)/I['B']))
