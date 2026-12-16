import re,glob,collections,os
D='/tmp/claude-0/s/846664233952/scratchpad/aud/'
fam=[('loose uniform',['01','02','11','14','15','24']),('low-S',['06','19']),('sparse Q=0',['10','23']),('coupled S/R',['13']),
     ('cost-tight half windows',['04','17']),('dense M~10N',['12','25']),('pinned',['03','16','07','20']),('S band',['09','22']),
     ('M~5N',['05','18']),('low R M~3N',['08','21'])]
names=['reloc','oropt2-12','2opt','exch1-4','rot40','dbridge','pair2']
res={}
for f in glob.glob(D+'b_p*_s*.txt'):
    t=os.path.basename(f)[2:-4]; txt=open(f).read()
    r={'nb':{}}
    m=re.search(r'input pts=([\d.]+)',txt); 
    if not m: continue
    r['pts']=float(m.group(1))
    for mm in re.finditer(r'NB (\d) (\S+)\s+improving_moves_at_input=(\d+) localopt=(\d) descent_steps=(\d+) gain=([\d.]+)%',txt):
        r['nb'][int(mm.group(1))]=(int(mm.group(3)),int(mm.group(4)),int(mm.group(5)),float(mm.group(6)))
    mu=re.search(r'UNION\(0-5\) descent_steps=(\d+) gain=([\d.]+)%.*used=(.*)',txt)
    if mu: r['union']=(int(mu.group(1)),float(mu.group(2)),mu.group(3).strip())
    res[t]=r
print('| family (tests) | orders | not-locally-optimal count per neighbourhood: '+' / '.join(names)+' | mean gain per nb (%) | union gain mean / max (%) |')
print('|---|---|---|---|---|')
allu=[]
for fname,tests in fam:
    keys=[k for k in res if k[1:3] in tests and 'union' in res[k] and len(res[k]['nb'])==7]
    if not keys: continue
    notlo=[sum(1 for k in keys if res[k]['nb'][i][1]==0) for i in range(7)]
    gains=[sum(res[k]['nb'][i][3] for k in keys)/len(keys) for i in range(7)]
    ug=[res[k]['union'][1] for k in keys]; allu+=ug
    print('| %s (%s) | %d | %s | %s | %.4f / %.4f |'%(fname,' '.join(tests),len(keys),' / '.join(str(x) for x in notlo),' / '.join('%.4f'%g for g in gains),sum(ug)/len(ug),max(ug)))
print('total orders %d, union gain mean %.4f%%, max %.4f%%'%(len(allu),sum(allu)/max(1,len(allu)),max(allu) if allu else 0))
for k in sorted(res):
    if 'union' in res[k] and res[k]['union'][1]>0: print(k,'union',res[k]['union'])
