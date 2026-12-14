import subprocess,re,sys,glob,os
S='/tmp/claude-0/s/018152782287/scratchpad'
def cost(t,p):
    it=iter(t.split()); n=int(next(it));L0=int(next(it));B=int(next(it))
    O=[];PI=[];PO=[]
    for i in range(n):
        next(it);O.append(int(next(it)));PI.append(int(next(it)));PO.append(int(next(it)))
    T=L0;c=0
    for a in p: c+=PI[a]*T+PO[a]*O[a]; T+=O[a]
    return c
for path in sorted(glob.glob('insts/*.txt')):
    f=os.path.basename(path)[:-4]
    t=open(path).read()
    l,rest=t.split('\n',1); a=l.split()
    if int(a[0])<20: continue
    o=subprocess.run(['taskset','-c','2',S+'/b1'],input=t,capture_output=True,text=True,env={'TL':'1'}).stdout
    cfin=cost(t,[int(x)-1 for x in o.split()])
    t1='%s %s %d\n'%(a[0],a[1],cfin//2)+rest
    o=subprocess.run(['taskset','-c','2',S+'/b1'],input=t1,capture_output=True,text=True,env={'TL':'1.5'}).stdout
    cmin=cost(t,[int(x)-1 for x in o.split()])
    print(f,'cmin/cfin %.3f'%(cmin/cfin),flush=True)
    if cfin<=cmin: continue
    for th in (15,40,70):
        open(S+'/bs/%s_t%d.txt'%(f,th),'w').write('%s %s %d\n'%(a[0],a[1],cmin+(cfin-cmin)*th//100)+rest)
