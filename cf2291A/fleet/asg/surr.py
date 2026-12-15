#!/usr/bin/env python3
# surr.py INSTANCE d SOL...: surrogate value of the d-band layout of each solution:
#  sum over bands of the max-weight successor assignment (edge value S/(Q+G)-0.002R, within the band, cycle cover)
#  minus Cost/B of the order "bands in order, agents of a band in Smith order"; also the solution's true F.
import sys, numpy as np
from scipy.optimize import linear_sum_assignment
src=sys.argv[1]; d=int(sys.argv[2]); sols=sys.argv[3:]
t=open(src).read().split(); n=int(t[0]); L0=int(t[1]); B=int(t[2])
Q=np.array([float(t[3+4*i]) for i in range(n)]); O=np.array([int(t[4+4*i]) for i in range(n)]); PI=np.array([int(t[5+4*i]) for i in range(n)]); PO=np.array([int(t[6+4*i]) for i in range(n)])
k=3+4*n; S=np.array(t[k:k+n*n],float).reshape(n,n); R=np.array(t[k+n*n:k+2*n*n],float).reshape(n,n)
def cost(order):
    T=L0;c=0
    for a in order: c+=int(PI[a])*T+int(PO[a])*int(O[a]); T+=int(O[a])
    return c
for s in sols:
    o=np.array(list(map(int,open(s).read().split())))-1
    G=sum(S[o[i],o[i+1]] for i in range(n-1)); E=sum(R[o[i],o[i+1]] for i in range(n-1)); C=cost(o)
    F=np.log(Q.sum()+G)-C/B-0.002*E
    Wm=S/(Q.sum()+G)-0.002*R
    tot=0;order=[]
    for b in range(d):
        a0=b*n//d; a1=(b+1)*n//d; mem=o[a0:a1]
        M=Wm[np.ix_(mem,mem)].copy(); np.fill_diagonal(M,-1e9)
        r,c=linear_sum_assignment(-M); tot+=M[r,c].sum()
        order+=sorted(mem,key=lambda a:(O[a]+1e-9)/PI[a])
    Cs=cost(order)
    print('%-40s trueF=%.5f  surr(AP)=%.5f  smithcost/B=%.5f  surr-total=%.5f'%(s.split('/')[-1],F,tot,Cs/B,tot-Cs/B))
