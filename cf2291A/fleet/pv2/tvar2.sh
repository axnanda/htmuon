#!/bin/bash
# tvar2.sh TAG "SPEC LINE": 4 instances; g4 at 1.6/4.6/7.3 s (seeds 1,2); 4.6 s score+S/R vs judge; gain 1.6->7.3 s
# (= judge 1.0->4.6 s under the fitted speed factor 1.58) vs judge gain.
TAG=$1; SPEC="$2"; D=${TMPDIR:-/tmp}/tvar/$TAG; rm -rf $D; mkdir -p $D
echo "$SPEC" > $D/spec.txt
OUT=$D/inst SPECS=$D/spec.txt SEEDS="1 2 3 4" ./mk.sh >/dev/null
cd ../..
for s in 1 2; do for tl in 1.6 4.6 7.3; do TL=$tl CORES=0,1,2,3 P=4 SEED=$s ./benchp.sh ./sol_g4 $D/r${tl}_s$s $(ls $D/inst/*.txt) >/dev/null; done; done
cd fleet/pv2
python3 - "$D" <<'PY'
import sys,os,math,subprocess,re
D=sys.argv[1];t=int(open(D+'/spec.txt').read().split()[0])
exec(open("tjudge.py").read())
def pts(tl):
    v=[];S=[];R=[];z=0
    for s in (1,2):
        d=f'{D}/r{tl}_s{s}'
        for f in sorted(os.listdir(d)):
            if f.endswith('.pts'):
                x=float(open(os.path.join(d,f)).read()); v.append(x); z+=(x==0)
            if f.endswith('.out') and tl=='4.6':
                a=subprocess.run(['../bb2/ana',f'{D}/inst/'+f[:-4]+'.txt',os.path.join(d,f)],capture_output=True,text=True).stdout
                m=re.search(r'S/edge=([\d.]+) R/edge=([\d.]+)',a);S.append(float(m.group(1)));R.append(float(m.group(2)))
    return sum(math.log(x) for x in v)/len(v),(sum(S)/len(S) if S else 0),(sum(R)/len(R) if R else 0),z
a,_,_,z1=pts('1.6');b,S,R,z2=pts('4.6');c,_,_,z3=pts('7.3');jm=(r1[t-1]+r2[t-1])/2
print(f"test {t}: 4.6s {math.exp(b):.3f} vs judge {jm:.3f} ({100*(b-math.log(jm)):+.2f}%)  S/e {S:.1f} R/e {R:.3f}  gain 1.6->7.3: v2 {100*(c-a):+.2f}% judge(1.0->4.6) {100*math.log(jm/j1[t-1]):+.2f}%  invalid {z1+z2+z3}  :: {open(D+'/spec.txt').read().strip()}")
PY
