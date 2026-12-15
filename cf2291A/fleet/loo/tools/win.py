# window re-annealing test: python3 win.py INST ORDER W STEP TLSUB SOLVER OUT
import sys,os,subprocess,math,numpy as np
sys.path.insert(0,'/tmp/claude-0/s/762452622791/scratchpad/tools')
from inst import *
d=load(sys.argv[1]); order=[int(x)-1 for x in open(sys.argv[2]).read().split()]
W=int(sys.argv[3]); STEP=int(sys.argv[4]); TLS=sys.argv[5]; SOL=sys.argv[6]; OUT=sys.argv[7]
n=d['n'];S=d['S'];R=d['R'];Q=d['Q'];O=d['O'];pin=d['pin'];pout=d['pout']
reach_pairs=d['E']
tmp='/tmp/claude-0/s/762452622791/scratchpad/sub.txt'
def F(o): return math.log(score(d,o)[0])
F0=F(order); print('start F',F0)
s=1
while s+W-1<=n:
    e=s+W-1  # 1-based positions s..e
    ag=order[s-1:e]; has0=s>1; has1=e<n
    idx=[]; 
    if has0: idx.append(-1)
    idx+=ag
    if has1: idx.append(-2)
    m=len(idx)
    G=sum(S[order[k],order[k+1]] for k in range(n-1))
    # edges inside window path incl boundary
    gin=sum(S[order[k],order[k+1]] for k in range(max(0,s-2),min(n-1,e)))
    Qsub=Q.sum()+G-gin
    Obefore=int(O[order[:s-1]].sum())
    L0s=d['L0']+Obefore
    lines=[f"{m} {L0s} {d['B']}"]
    for t,a in enumerate(idx):
        q=Qsub if t==0 else 0.0
        if a<0: lines.append(f"{q:.3f} 0 1 1")
        else: lines.append(f"{q:.3f} {O[a]} {pin[a]} {pout[a]}")
    def row(M,a,b):
        if a==-1: return M[order[s-2],b] if b>=0 else 0.0
        if b==-2: return M[a,order[e]] if a>=0 else 0.0
        if a<0 or b<0: return 0.0
        return M[a,b]
    for M in (S,R):
        for a in idx: lines.append(' '.join('%.3f'%(0.0 if a==b else row(M,a,b)) for b in idx))
    pos={a:t for t,a in enumerate(idx)}
    ed=[(pos[u]+1,pos[v]+1) for u,v in reach_pairs if u in pos and v in pos]
    lines.append(str(len(ed))); lines+=[f"{u} {v}" for u,v in ed]
    off=s-1-(1 if has0 else 0)  # global pos = off + subpos
    for t,a in enumerate(idx):
        if a==-1: lines.append("1 1")
        elif a==-2: lines.append(f"{m} {m}")
        else:
            lo=max(d['lo'][a]-off,2 if has0 else 1); hi=min(d['hi'][a]-off,m-1 if has1 else m)
            lines.append(f"{lo} {hi}")
    open(tmp,'w').write('\n'.join(lines)+'\n')
    res=subprocess.run(f"TL={TLS} {SOL} < {tmp}",shell=True,capture_output=True,text=True).stdout.split()
    so=[idx[int(x)-1] for x in res]
    if has0: assert so[0]==-1; so=so[1:]
    if has1: assert so[-1]==-2; so=so[:-1]
    new=order[:s-1]+so+order[e:]
    f=F(new)
    if f>F0-1e-12: order=new; 
    print('window',s,e,'F %.6f -> %.6f'%(F0,f)); F0=max(F0,f)
    s+=STEP
open(OUT,'w').write(' '.join(str(a+1) for a in order)+'\n')
print('final F',F0)
