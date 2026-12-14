import subprocess,sys,os
S='/tmp/claude-0/s/018152782287/scratchpad/'
def run(args,tl):
    f=S+'fit.txt'
    subprocess.run(['python3','gen3.py',f]+args,capture_output=True)
    o=subprocess.run(['../sol_s7'],stdin=open(f),capture_output=True,env=dict(os.environ,TL=str(tl))).stdout
    open(S+'fit.o','wb').write(o)
    r=subprocess.run(['../scorer',f,S+'fit.o'],capture_output=True,text=True).stdout
    return float(r.strip().split('points:')[1])
for line in open('tests.tsv'):
    t=line.split(); i,N,M,full,rho,St,Rt,Q0,j46,j02=t; rho=float(rho); j02=float(j02)
    span='1.0'
    base=[N,M,full,str(rho)]
    ex=['S='+St,'R='+Rt,'Q0='+Q0,'span='+span]
    lo,hi=rho,1.0
    slo=run(base+[str(lo)]+ex,0.2); shi=run(base+[str(hi)]+ex,0.2)
    if j02>=slo: k=lo
    elif j02<=shi: k=hi
    else:
        for _ in range(6):
            mid=(lo+hi)/2; s=run(base+[str(mid)]+ex,0.2)
            if s>j02: lo=mid
            else: hi=mid
        k=(lo+hi)/2
    s=run(base+[str(k)]+ex,0.2)
    print(i,N,'kappa=%.3f rho=%.3f'%(k,rho),'proxy0.2=%.2f judge0.2=%.2f'%(s,j02),'range[%.2f..%.2f]'%(shi,slo),flush=True)
