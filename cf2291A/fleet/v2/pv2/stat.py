#!/usr/bin/env python3
# stat.py INST_DIR RUN_DIR... : per test, mean pts / S/edge / R/edge / C/B of solver outputs (RUN_DIR/<name>.out) vs judge
import sys,os,glob,math,collections,subprocess
__file__j=os.path.join(os.path.dirname(os.path.abspath(__file__)),'judge.py');exec(compile(open(__file__j).read().replace("'__file__' in dir()",'True').replace('__file__',repr(__file__j)),__file__j,'exec'))
ANA=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','bb2','ana')
inst=sys.argv[1];runs=sys.argv[2:]
acc=collections.defaultdict(list)
for rd in runs:
    for o in glob.glob(rd+'/*.out'):
        b=os.path.basename(o)[:-4];f=os.path.join(inst,b+'.txt')
        if not os.path.exists(f):continue
        r=subprocess.run([ANA,f,o],capture_output=True,text=True).stdout
        line=[l for l in r.splitlines() if l.startswith('order:')]
        if not line:continue
        t=line[0].split();d=dict(x.split('=') for x in t[1:] if '=' in x)
        test=int(b[1:3]);acc[test].append((float(d['pts']),float(d['S/edge']),float(d['R/edge']),float(d['C/B'])))
print("test  judge  proxy  diff%   S/e(judge)   S/e     R/e(judge)    R/e     C/B   n  flags")
for t in sorted(acc):
    v=acc[t];m=[sum(x[k] for x in v)/len(v) for k in range(4)]
    bs,br=B.get(t,((None,None),(None,None)))
    fl=''
    if bs[0] is not None:
        if not(bs[0]-0.5<=m[1]<=bs[1]+0.5):fl+=' S!'
        if not(br[0]-0.005<=m[2]<=br[1]+0.005):fl+=' R!'
    d=100*math.log(m[0]/score[t])
    if abs(d)>1:fl+=' P!'
    sb=f"{bs[0]}-{bs[1]}" if bs[0] is not None else '-';rb=f"{br[0]:.2f}-{br[1]:.2f}" if br[0] is not None else '-'
    print(f"{t:4d} {score[t]:6.2f} {m[0]:6.2f} {d:+6.2f}  {sb:>11} {m[1]:6.1f}  {rb:>11} {m[2]:6.3f}  {m[3]:.3f} {len(v):2d} {fl}")
