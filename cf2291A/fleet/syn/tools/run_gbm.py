import subprocess,os,re,sys
SP='/tmp/claude-0/s/688924808105/scratchpad'; SC='/home/user/htmuon/cf2291A/scorer'
arms=[('s7',{}),('g4',{}),('pt0',{'GBM':'0'}),('pt6',{'GBM':'0.6'})]
out=open(SP+'/val/gbm.csv','a')
for f in sys.argv[1:]:
  b=os.path.basename(f)[:-4]
  for seed in (1,2):
    ps=[]
    for k,(name,env) in enumerate(arms):
        e=dict(os.environ,TL='4.6',SEED=str(seed),**env); binn='pt' if name.startswith('pt') else name
        o=f'{SP}/val/starve/{b}_{seed}_{name}.out'
        ps.append((name,o,subprocess.Popen(['taskset','-c',str(k),f'{SP}/bin2/{binn}'],stdin=open(f),stdout=open(o,'w'),stderr=subprocess.DEVNULL,env=e)))
    for n,o,p in ps: p.wait()
    for n,o,p in ps:
        r=subprocess.run([SC,f,o],capture_output=True,text=True).stdout; m=re.search(r'points: ([0-9.]+)',r)
        out.write(f'{b},{seed},{n},{m.group(1) if m else 0}\n'); out.flush()
