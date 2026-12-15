#!/usr/bin/env python3
# refmt.py IN OUT dS dR [g]  : rewrite S with dS decimals and R with dR decimals (g: strip trailing zeros)
import sys
a=sys.argv; t=open(a[1]).read().split(); dS=int(a[3]); dR=int(a[4]); g=len(a)>5
N=int(t[0]); p=3+4*N
def f(x,d):
    s=('%.*f'%(d,float(x)))
    if g and '.' in s: s=s.rstrip('0').rstrip('.')
    return s
S=[f(x,dS) for x in t[p:p+N*N]]; R=[f(x,dR) for x in t[p+N*N:p+2*N*N]]
out=t[:p]+S+R+t[p+2*N*N:]
lines=[' '.join(t[0:3])]+[' '.join(t[3+4*i:7+4*i]) for i in range(N)]
lines+=[' '.join(S[i*N:(i+1)*N]) for i in range(N)]+[' '.join(R[i*N:(i+1)*N]) for i in range(N)]
rest=t[p+2*N*N:]; M=int(rest[0]); lines.append(rest[0])
lines+=[' '.join(rest[1+2*k:3+2*k]) for k in range(M)]
q=1+2*M; lines+=[' '.join(rest[q+2*k:q+2*k+2]) for k in range(N)]
open(a[2],'w').write('\n'.join(lines)+'\n')
