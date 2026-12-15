#!/usr/bin/env python3
# mkce.py: consensus edge files r/cons/INST_e{k}.txt (edges in >=k of the given short runs), weight 1
import sys, os, numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import inst as IN
tests='01 02 03 06 10 11 14 15 19 21 23 24'.split()
for t in tests:
    for s in (1,2):
        name=f'p{t}_s{s}'
        for tag,seeds,ks in (('',range(1,7),(2,3,4,6)),('q',(1,2),(2,)),('t',(1,2,3),(2,3))):
            cnt={}
            for sd in seeds:
                for e in IN.edges(IN.readperm(f'r/s46/{name}_{sd}.out')): cnt[e]=cnt.get(e,0)+1
            for k in ks:
                with open(f'r/cons/{name}_e{tag}{k}.txt','w') as f:
                    for (u,v),c in cnt.items():
                        if c>=k: f.write(f"{u+1} {v+1} 1\n")
print('ok')
