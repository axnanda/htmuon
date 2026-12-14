import subprocess,re,sys
S='/tmp/claude-0/s/018152782287/scratchpad'
def cost(t,p):
    it=iter(t.split()); n=int(next(it));L0=int(next(it));B=int(next(it))
    O=[];PI=[];PO=[]
    for i in range(n):
        next(it);O.append(int(next(it)));PI.append(int(next(it)));PO.append(int(next(it)))
    T=L0;c=0
    for a in p: c+=PI[a]*T+PO[a]*O[a]; T+=O[a]
    return c
for f in ['f0_n500','f1_n500','f2_n500','f5_n500','f6_n500','g0_n400','g1_n400','g2_n400','g5_n400','f0_n300','f2_n300','f5_n300','f4_n500','g4_n400','f3_n500','g3_n400']:
    t=open('inst/%s.txt'%f).read()
    l,rest=t.split('\n',1); a=l.split()
    t1='%s %s 1\n'%(a[0],a[1])+rest
    o=subprocess.run(['taskset','-c','2',S+'/b1'],input=t1,capture_output=True,text=True,env={'TL':'3'}).stdout
    cmin=cost(t,[int(x)-1 for x in o.split()])
    cfin=cost(t,[int(x)-1 for x in open('out/b2_base_s1/%s.out'%f).read().split()])
    print(f,'B',a[2],'cmin',cmin,'cfin',cfin,'cmin/cfin %.3f'%(cmin/cfin),flush=True)
    for th in (25,50,80):
        open(S+'/bi/%s_t%d.txt'%(f,th),'w').write('%s %s %d\n'%(a[0],a[1],cmin+(cfin-cmin)*th//100)+rest)
