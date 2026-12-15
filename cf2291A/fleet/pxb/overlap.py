#!/usr/bin/env python3
"""overlap.py INST OUT1 OUT2 [...]: pairwise shared directed edges, mean |pos diff|, and per-output
displacement from the Smith order (mean |rank_smith - pos|)."""
import sys
inst=sys.argv[1]; outs=sys.argv[2:]
tok=open(inst).read().split(); n=int(tok[0])
O=[int(tok[3+4*i+1]) for i in range(n)]; P=[int(tok[3+4*i+2]) for i in range(n)]
import functools
sm=sorted(range(n),key=functools.cmp_to_key(lambda a,b: (O[a]*P[b]>O[b]*P[a])-(O[a]*P[b]<O[b]*P[a])))
rk=[0]*n
for k,a in enumerate(sm): rk[a]=k
ords=[[int(x)-1 for x in open(f).read().split()] for f in outs]
for f,o in zip(outs,ords):
    pos=[0]*n
    for k,a in enumerate(o): pos[a]=k
    print(f.split('/')[-1],'mean|pos-smithrank| %.1f'%(sum(abs(pos[a]-rk[a]) for a in range(n))/n))
for i in range(len(ords)):
    for j in range(i+1,len(ords)):
        e1=set(zip(ords[i],ords[i][1:])); e2=set(zip(ords[j],ords[j][1:]))
        p1=[0]*n; p2=[0]*n
        for k,a in enumerate(ords[i]): p1[a]=k
        for k,a in enumerate(ords[j]): p2[a]=k
        print(i,j,'shared edges %.3f'%(len(e1&e2)/(n-1)),'mean|dpos| %.1f'%(sum(abs(p1[a]-p2[a]) for a in range(n))/n))
