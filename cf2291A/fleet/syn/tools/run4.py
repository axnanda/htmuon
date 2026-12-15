# concurrent 4-solver runner: for each (file, run seed) run the solvers at the same time on cores 0..3
import subprocess,sys,os,re,glob,time
sys.path.insert(0,os.path.dirname(__file__)); from judge_hist import D1MS
SP='/tmp/claude-0/s/688924808105/scratchpad'; SC='/home/user/htmuon/cf2291A/scorer'
solvers=sys.argv[1].split(','); seeds=[int(x) for x in sys.argv[2].split(',')]; out=sys.argv[3]; files=sys.argv[4:]
os.makedirs(out+'/o',exist_ok=True)
done=set()
if os.path.exists(out+'/res.csv'):
    for l in open(out+'/res.csv'): f,s,v,_=l.strip().split(','); done.add((f,int(s),v))
log=open(out+'/res.csv','a')
for seed in seeds:
  for f in files:
    b=os.path.basename(f)[:-4]; t=int(b[1:3])
    todo=[v for v in solvers if (b,seed,v) not in done]
    if not todo: continue
    ps=[]
    for k,v in enumerate(todo):
        tl=float(os.environ.get('BASETL','4.6'))
        if v=='d1' and t in D1MS: tl=min(4.6,D1MS[t]/1000.0)*tl/4.6
        if v.startswith('probe'): tl=float(v[5:] or 0.15)
        binname=v if not v.startswith('probe') else 's8'
        env=dict(os.environ,TL=str(tl),SEED=str(seed))
        o=f'{out}/o/{b}_{seed}_{v}.out'
        ps.append((v,o,subprocess.Popen(['taskset','-c',str((k+int(os.environ.get('CORE_OFF','0')))%4),f'{SP}/bin2/{binname}'],stdin=open(f),stdout=open(o,'w'),stderr=subprocess.DEVNULL,env=env)))
    for v,o,p in ps: p.wait()
    for v,o,p in ps:
        r=subprocess.run([SC,f,o],capture_output=True,text=True).stdout
        m=re.search(r'points: ([0-9.]+)',r); pts=float(m.group(1)) if m else 0.0
        log.write(f'{b},{seed},{v},{pts}\n'); log.flush()
