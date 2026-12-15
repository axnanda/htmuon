#!/usr/bin/env python3
# edgediff.py: edges only in L (60 s) vs only in S (4.6 s): Smith-rank gap, value, how far apart the two agents sit in the other solution
import sys, os, glob, math, numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import inst as IN
H='/home/user/htmuon/cf2291A'
tests='01 02 03 06 10 11 14 15 19 21 23 24'.split()
acc={k:[] for k in ('Lonly','Sonly','both')}
far={k:[] for k in ('Lonly','Sonly')}
for t in tests:
    for s in (1,2):
        name=f'p{t}_s{s}'; I=IN.load(f'{H}/proxy2/inst/{name}.txt'); n=I.n
        L=IN.readperm(f'r/l60/{name}_1.out')
        G0=IN.evalp(I,L)['G']; Vm=I.S/(I.Qsum+G0)-0.002*I.R
        for sd in (1,2,3):
            S=IN.readperm(f'r/s46/{name}_{sd}.out')
            EL,ES=IN.edges(L),IN.edges(S); pL,pS=IN.posof(L),IN.posof(S)
            for k,E,other in (('Lonly',EL-ES,pS),('Sonly',ES-EL,pL),('both',EL&ES,None)):
                for u,v in E:
                    acc[k].append((abs(int(I.srank[u])-int(I.srank[v])),Vm[u,v]*1e4))
                    if other is not None: far[k].append(abs(int(other[u])-int(other[v])))
for k in acc:
    a=np.array(acc[k]); print(f"{k:6s} n={len(a):6d} mean|dSmithRank| {a[:,0].mean():6.1f} median {np.median(a[:,0]):5.0f}  mean value(1e-4) {a[:,1].mean():6.3f}"+(f"  dist in other sol: mean {np.mean(far[k]):5.1f} median {np.median(far[k]):4.0f} frac>15 {np.mean(np.array(far[k])>15):.2f} frac>30 {np.mean(np.array(far[k])>30):.2f}" if k in far else ''))
