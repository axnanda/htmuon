#!/usr/bin/env python3
"""relink.py INST A.out B.out: greedy path relinking from order A to order B by single-agent insertions.
Agents outside the longest common subsequence (LCS) of A and B must move once each; at every step the feasible move with the
best dF is taken (insert the agent right after its nearest B-predecessor among already-fixed agents). Prints the F profile."""
import sys,os,bisect,numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from ana import *
def lcs_perm(a,b):
    # LCS of two permutations = LIS of positions-in-b along a
    pb=pos_of(b); seq=pb[a]; tails=[]; tidx=[]; prev=[-1]*len(seq)
    for i,v in enumerate(seq):
        k=bisect.bisect_left(tails,v)
        if k==len(tails): tails.append(v); tidx.append(i)
        else: tails[k]=v; tidx[k]=i
        prev[i]=tidx[k-1] if k>0 else -1
    res=[]; i=tidx[-1] if tidx else -1
    while i>=0: res.append(a[i]); i=prev[i]
    return set(res[::-1])
def run(inst,fa,fb,verbose=True):
    I=load(inst); A=readorder(fa); Bo=readorder(fb); n=I['n']
    fixed=lcs_perm(A,Bo); todo=[x for x in A if x not in fixed]
    pB=pos_of(Bo); cur=A.copy(); F0=evaluate(I,cur)['F']; Fend=evaluate(I,Bo)['F']
    E=I['E']; l=I['l']; r=I['r']; prof=[F0]; lens=[]; stuck=0
    fixedset=set(fixed)
    while todo:
        best=None
        pc=pos_of(cur)
        for x in todo:
            # nearest B-predecessor among fixed
            j=pB[x]-1
            while j>=0 and Bo[j] not in fixedset: j-=1
            o=cur[cur!=x]
            ins=0 if j<0 else int(np.where(o==Bo[j])[0][0])+1
            new=np.insert(o,ins,x)
            pn=pos_of(new)+1
            if np.any(pn<l) or np.any(pn>r): continue
            if len(E) and np.any(pn[E[:,0]]>=pn[E[:,1]]): continue
            ev=evaluate(I,new)
            if ev['C']>I['B']: continue
            if best is None or ev['F']>best[0]: best=(ev['F'],x,new,abs(pc[x]-ins))
        if best is None:
            stuck=len(todo); break
        F,x,new,L=best; cur=new; todo.remove(x); fixedset.add(x); prof.append(F); lens.append(L)
    prof=np.array(prof)
    res=dict(moves=len(prof)-1,stuck=stuck,F0=F0,Fend=Fend,reached=(not stuck),drop=100*(F0-prof.min()),
             maxbelow_end=100*(min(F0,Fend)-prof.min()),monotone=bool(np.all(np.diff(prof)>=-1e-12)),
             nneg=int(np.sum(np.diff(prof)<-1e-12)),medlen=float(np.median(lens)) if lens else 0,
             far=float(np.mean(np.array(lens)>20)) if lens else 0,prof=prof,lens=lens)
    if verbose:
        print(f"{os.path.basename(fa)} -> {os.path.basename(fb)}: moves {res['moves']} stuck {stuck} dF%(end-start) {100*(Fend-F0):+.3f} "
              f"barrier% {res['maxbelow_end']:.3f} (min below start {res['drop']:.3f}) monotone {res['monotone']} neg-steps {res['nneg']} "
              f"median move length {res['medlen']:.0f} frac>20 {res['far']:.2f}")
        q=np.linspace(0,len(prof)-1,11).astype(int)
        print('  F% along path (rel. start):',' '.join(f'{100*(prof[i]-F0):+.3f}' for i in q))
    return res
if __name__=='__main__':
    run(sys.argv[1],sys.argv[2],sys.argv[3])
