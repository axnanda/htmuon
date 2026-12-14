import sys,glob,os,re
from collections import defaultdict
# usage: cmpn.py base var [seeds]  -> per-N delta sums, per seed
r='/home/user/htmuon/cf2291A/out/m2/r/'
base,var=sys.argv[1],sys.argv[2]; seeds=sys.argv[3].split(',') if len(sys.argv)>3 else ['1','2']
tot=defaultdict(float)
for s in seeds:
    d=defaultdict(float); w=l=0
    for f in glob.glob(r+base+'_s'+s+'/*.pts'):
        b=os.path.basename(f); n=int(re.search(r'n(\d+)',b).group(1))
        x=float(open(f).read()); y=float(open(r+var+'_s'+s+'/'+b).read()); d[n]+=y-x
        if y>x+1e-9:w+=1
        elif y<x-1e-9:l+=1
    print(var,'s'+s,' '.join('n%d:%+.3f'%(n,d[n]) for n in sorted(d)),'TOTAL %+.3f'%sum(d.values()),'W/L %d/%d'%(w,l))
