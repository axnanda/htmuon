#!/usr/bin/env python3
"""ana.py: instance/order analysis helpers for CF2291A (lg3)."""
import numpy as np, sys, os, glob, re
from functools import lru_cache

def _tokens(path):
    with open(path) as f: return f.read().split()

@lru_cache(maxsize=64)
def load(path):
    t=_tokens(path); i=0
    n=int(t[0]); L0=int(t[1]); B=int(t[2]); i=3
    a=np.array(t[i:i+4*n],dtype=float).reshape(n,4); i+=4*n
    Q=a[:,0]; O=a[:,1].astype(np.int64); pin=a[:,2].astype(np.int64); pout=a[:,3].astype(np.int64)
    S=np.array(t[i:i+n*n],dtype=float).reshape(n,n); i+=n*n
    R=np.array(t[i:i+n*n],dtype=float).reshape(n,n); i+=n*n
    m=int(t[i]); i+=1
    E=np.array(t[i:i+2*m],dtype=np.int64).reshape(m,2)-1; i+=2*m
    lr=np.array(t[i:i+2*n],dtype=np.int64).reshape(n,2); i+=2*n
    return dict(n=n,L0=L0,B=B,Q=Q,O=O,pin=pin,pout=pout,S=S,R=R,m=m,E=E,l=lr[:,0],r=lr[:,1],Qs=Q.sum())

def readorder(path):
    return np.array(open(path).read().split(),dtype=np.int64)-1

def evaluate(I,o):
    n=I['n']; O=I['O'][o]; pin=I['pin'][o]; pout=I['pout'][o]
    T=I['L0']+np.concatenate([[0],np.cumsum(O)[:-1]])
    costk=pin*T+pout*O
    C=int(costk.sum())
    s=I['S'][o[:-1],o[1:]]; r=I['R'][o[:-1],o[1:]]
    G=s.sum(); E=r.sum()
    F=np.log(I['Qs']+G)-C/I['B']-0.002*E
    return dict(G=G,E=E,C=C,F=F,s=s,r=r,costk=costk,T=T)

def valid(I,o):
    n=I['n']
    if sorted(o.tolist())!=list(range(n)): return False
    pos=np.empty(n,dtype=np.int64); pos[o]=np.arange(1,n+1)
    if np.any(pos<I['l']) or np.any(pos>I['r']): return False
    if I['m'] and np.any(pos[I['E'][:,0]]>=pos[I['E'][:,1]]): return False
    return evaluate(I,o)['C']<=I['B']

def pos_of(o):
    p=np.empty(len(o),dtype=np.int64); p[o]=np.arange(len(o)); return p

def smith_rank(I):
    # ascending O/pin (Smith order for minimising sum_{h<k} O_h pin_k)
    key=I['O']/I['pin']
    idx=np.argsort(key,kind='stable'); return pos_of(idx)

def edgeset(o): return set(zip(o[:-1].tolist(),o[1:].tolist()))

def cost_min(I):
    idx=np.argsort(I['O']/I['pin'],kind='stable'); return evaluate(I,idx)['C']
