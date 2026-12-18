import subprocess, os, sys, concurrent.futures as cf
D='/tmp/claude-0/s/426902832024/scratchpad'; files=sys.argv[1:]
bins={'r5':D+'/r5c/r5det','r5p':D+'/t13/uninit/r5det_pattern','r5z':D+'/t13/uninit/r5det_zero','r3':D+'/r5c/r3det','r3p':D+'/t13/uninit/r3det_pattern','r3z':D+'/t13/uninit/r3det_zero'}
def run(b,f):
    e=dict(os.environ,MAXIT='8600000',SEED='8',VR='200'); [e.pop(k,None) for k in ('TL','JF','SDV')]
    return subprocess.run([bins[b]],stdin=open(f,'rb'),capture_output=True,env=e).stdout
jobs=[(b,f) for f in files for b in bins]
with cf.ThreadPoolExecutor(4) as ex: res=dict(zip(jobs,ex.map(lambda j:run(*j),jobs)))
for f in files:
    r=res[('r5',f)]; print(os.path.basename(f),' '.join('%s=%s'%(b,'=' if res[(b,f)]==r else 'X') for b in bins))
