#!/usr/bin/env python3
# consensus.py INSTANCE OUT MODE PARAM SOL1 SOL2 ... : windows cut around the consensus layout of several solutions
#  consensus rank = agents sorted by mean position; MODE dec d -> band of the consensus rank; MODE pm k -> +-k around mean pos
import sys, numpy as np
src,out,mode,par=sys.argv[1],sys.argv[2],sys.argv[3],int(sys.argv[4]); sols=sys.argv[5:]
lines=[l for l in open(src).read().split('\n') if l.strip()!='']
t=open(src).read().split(); n=int(t[0]); w=t[-2*n:]; lo=np.array(list(map(int,w[0::2]))); hi=np.array(list(map(int,w[1::2])))
P=[]
for s in sols:
    o=np.array(list(map(int,open(s).read().split())))-1; pos=np.empty(n,int); pos[o]=np.arange(1,n+1); P.append(pos)
mp=np.mean(P,axis=0); rank=np.empty(n,int); rank[np.argsort(mp,kind='stable')]=np.arange(1,n+1)
nl=[];kept=0
for i in range(n):
    if mode=='dec':
        b=0
        while (b+1)*n//par < rank[i]: b+=1
        a,bb=b*n//par+1,(b+1)*n//par
    else: a,bb=int(round(mp[i]))-par,int(round(mp[i]))+par
    l2,r2=max(lo[i],a,1),min(hi[i],bb,n)
    if l2>r2: l2,r2=lo[i],hi[i];kept+=1
    nl.append(f"{l2} {r2}")
open(out,'w').write('\n'.join(lines[:-n]+nl)+'\n')
print(out,'agents kept at original window:',kept,file=sys.stderr)
