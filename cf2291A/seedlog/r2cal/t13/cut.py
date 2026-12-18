import subprocess, os, re, sys, concurrent.futures as cf
W='/tmp/claude-0/s/426902832024/scratchpad'; D=W+'/t13'
files=['sib/p13_s%d.txt'%i for i in (1,2,3,4)]+['t13/inst/%s_s%d.txt'%(f,i) for f in 'ARN' for i in (1,2,3)]+['t13/inst4/c97_s%d.txt'%i for i in (1,2,3,4)]
cuts=[float(x) for x in sys.argv[1].split(',')]
def run(f,c):
    e=dict(os.environ,SDV='1'); [e.pop(k,None) for k in ('TL','JF','MAXIT','SEED','VR')]
    if c<1: e['CUTF']=str(c)
    o=D+'/bin/cut_%s_%s'%(c,os.path.basename(f)); p=subprocess.run([D+'/bin/Bcut'],stdin=open(W+'/'+f,'rb'),capture_output=True,env=e); open(o,'wb').write(p.stdout)
    sc=float(re.search(r'points:\s*([0-9.]+)',subprocess.run([W+'/bin/scorer',W+'/'+f,o],capture_output=True,text=True).stdout).group(1))
    m=re.search(r'iters=(\d+) cpu=([0-9.]+)',p.stderr.decode()); return f,c,sc,int(m.group(1)),float(m.group(2))
jobs=[(f,c) for f in files for c in cuts+[1.0]]
with cf.ThreadPoolExecutor(4) as ex: R=list(ex.map(lambda j:run(*j),jobs))
full={f:sc for f,c,sc,it,cp in R if c==1.0}
import statistics as S
for c in cuts:
    d=[100*(sc/full[f]-1) for f,cc,sc,it,cp in R if cc==c]
    print('cut %.2f: score change vs full run %% mean %+.4f  median %+.4f  min %+.4f  max %+.4f  (n %d)'%(c,S.mean(d),S.median(d),min(d),max(d),len(d)))
