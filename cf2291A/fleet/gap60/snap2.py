#!/usr/bin/env python3
# snap2.py: when do coarse positions settle? displacement of snapshot positions from the run's own final positions vs el
import sys, os, glob, math, numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import inst as IN
H='/home/user/htmuon/cf2291A'
tests='01 02 03 06 10 11 14 15 19 21 23 24'.split(); K=20
res={}
for lab,d,sds in (('short','r/s46',(1,2,3)),('long','r/l60',(1,2))):
    A=np.zeros(K);B=np.zeros(K);C=np.zeros(K);c=0
    for t in tests:
        for s in (1,2):
            name=f'p{t}_s{s}'; I=IN.load(f'{H}/proxy2/inst/{name}.txt'); n=I.n
            for sd in sds:
                pf=IN.posof(IN.readperm(f'{d}/{name}_{sd}.out'))
                for k in range(K):
                    p=IN.posof(IN.readperm(f'{d}/snap/{name}_{sd}_{k:03d}.txt',n)); dd=np.abs(p-pf)
                    A[k]+=dd.mean(); B[k]+=np.mean(dd>15); C[k]+=np.mean(dd>30)
                c+=1
    res[lab]=(A/c,B/c,C/c)
print("el:            "+' '.join(f"{k/K:5.2f}" for k in range(K)))
for lab in res:
    print(f"{lab:6s} mean|d|  "+' '.join(f"{x:5.1f}" for x in res[lab][0]))
    print(f"{lab:6s} frac>15  "+' '.join(f"{x:5.2f}" for x in res[lab][1]))
    print(f"{lab:6s} frac>30  "+' '.join(f"{x:5.2f}" for x in res[lab][2]))
