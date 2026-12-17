#!/bin/bash
# sweep.sh TAG "ENV..." : run knob build on the 4/17 screen set (seed 1), compare with hr/tl4 baseline
W=/tmp/claude-0/s/785866145111/scratchpad/w; cd $W
TAG=$1; shift
I="inst/p04_s1.txt inst/p04_s2.txt inst/p04_s3.txt inst/p04_s4.txt fresh/p04_s11.txt fresh/p04_s12.txt fresh/p04_s13.txt fresh/p04_s14.txt inst/p17_s1.txt inst/p17_s2.txt inst/p17_s3.txt inst/p17_s4.txt fresh/p17_s11.txt fresh/p17_s12.txt fresh/p17_s13.txt fresh/p17_s14.txt"
[ -n "$SET" ] && I="$SET"
rm -rf sw/$TAG; SEEDS="${SEEDS:-1}" python3 run.py sw/$TAG bin/${BIN:-knob} TL=4.75 "$@" -- $I > sw/$TAG.log 2>&1
python3 - $TAG "${REF:-hr/tl4/res.tsv}" <<'EOF'
import sys,math
tag=sys.argv[1]; ref=sys.argv[2]
def load(fn):
    d={}
    for l in open(fn):
        p=l.split('\t'); d[(p[0],p[1])]=float(p[2])
    return d
a=load(ref); b=load('sw/%s/res.tsv'%tag)
for fam in ('p04','p17','p12','q12','p25',''):
    g=[100*math.log(b[k]/a[k]) for k in b if k in a and k[0].startswith(fam)]
    if len(g)<2: continue
    n=len(g); mu=sum(g)/n; se=(sum((x-mu)**2 for x in g)/(n-1))**.5/n**.5
    print('%-12s %-4s n %2d gain %+.3f +- %.3f'%(tag,fam or 'ALL',n,mu,se))
EOF
