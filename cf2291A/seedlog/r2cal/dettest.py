#!/usr/bin/env python3
# dettest.py BIN OUTDIR MAXIT : 20 instances; phase A alone (one process), phase B 8 concurrent processes on cores 0-3,
# phase C alone with TL=1 in the environment. Byte comparison A==B==C, SDV iters/cpu recorded.
import subprocess, os, sys, time, concurrent.futures as cf
W='/tmp/claude-0/s/426902832024/scratchpad'
binp,od,maxit=sys.argv[1],sys.argv[2],sys.argv[3]
os.makedirs(od,exist_ok=True)
fams="02 03 04 05 06 09 10 12 13 14 15 17 18 21 22 23 25".split()
insts=[W+'/ref/p%s_s1.txt'%f for f in fams]+[W+'/small/'+x for x in ('s3_n60.txt','t9_n100_1.txt','c11_n80_1.txt')]
def run(inst,tag,extra,cores):
    e=dict(os.environ); e.pop('TL',None); e.update(SEED='5',MAXIT=maxit,SDV='1'); e.update(extra)
    o=os.path.join(od,'%s_%s.out'%(os.path.basename(inst)[:-4],tag))
    with open(inst,'rb') as fi, open(o,'wb') as fo:
        p=subprocess.run(['taskset','-c',cores,binp],stdin=fi,stdout=fo,stderr=subprocess.PIPE,env=e)
    return o,p.stderr.decode().strip()
t=time.time(); A={i:run(i,'A',{},'0') for i in insts}; print('A alone %.1fs'%(time.time()-t))
t=time.time()
with cf.ThreadPoolExecutor(8) as ex: B=dict(zip(insts,ex.map(lambda i:run(i,'B',{},'0-3'),insts)))
print('B 8 procs on 4 cores %.1fs'%(time.time()-t))
t=time.time(); C={i:run(i,'C',{'TL':'1.0'},'0') for i in insts}; print('C alone TL=1 %.1fs'%(time.time()-t))
same=0
for i in insts:
    a=open(A[i][0],'rb').read(); b=open(B[i][0],'rb').read(); c=open(C[i][0],'rb').read()
    ok=a==b==c and len(a)>0; same+=ok
    print('%-14s %s  A[%s]  B[%s]'%(os.path.basename(i)[:-4],'IDENTICAL' if ok else 'DIFFER',A[i][1].split('maxIt=')[1] if 'maxIt=' in A[i][1] else A[i][1],B[i][1].split('iters=')[1] if 'iters=' in B[i][1] else B[i][1]))
print('identical %d/%d'%(same,len(insts)))
