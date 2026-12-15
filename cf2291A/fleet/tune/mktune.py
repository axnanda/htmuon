#!/usr/bin/env python3
"""Builds the deliverable solver: sol_knob.cpp + per-class tuned constants baked in (no env needed).
usage: mktune.py sol_knob.cpp CENTER.json OUT.cpp
Every knob read goes through tgetenv(): an env var still overrides, otherwise the tuned value of the instance class,
otherwise the sol_g4 default.  Class (decided once, right after the precedence/window propagation, from data g4 already
computes): n < 200 or open route -> untuned; mixed -> ld (zero-S fraction <= 1/2) or ls (> 1/2); not mixed -> mid.
Output at fixed MAXIT is identical to sol_knob run with the class's env (checked by RESULT.md's identity test).
"""
import sys, json, re
sys.path.insert(0, __import__('os').path.dirname(__import__('os').path.abspath(__file__)))
from knobs import env_for
src = open(sys.argv[1]).read(); center = json.load(open(sys.argv[2]))
def rep(old, new, count=1):
    global src
    c = src.count(old); assert c == count, (old, c); src = src.replace(old, new)
# drop the diagnostic CLASS line (bytes)
src = re.sub(r'if\(verbose\)\{long zs=0;.*?\}\n(?=int tries=param)', '', src, flags=re.S)
assert 'CLASS n=' not in src
src = src.replace('getenv(', 'tgetenv(')
tab = []
for c in ('ld', 'ls', 'mid'):
    env = env_for(center.get(c, {}))
    tab.append(' '.join(f'{k}={v}' for k, v in sorted(env.items())))
tdef = ('static int TCLS=-1;static const char*TT[3]={' + ','.join('"' + t + '"' for t in tab) + '};static char tvb[32];\n'
        'static const char*tgetenv(const char*k){const char*e=getenv(k);if(e||TCLS<0)return e;size_t L=strlen(k);'
        'for(const char*s=TT[TCLS];*s;){const char*t=strchr(s,\'=\'),*v=t+1;size_t m=strcspn(v," ");'
        'if((size_t)(t-s)==L&&!strncmp(s,k,L)){memcpy(tvb,v,m);tvb[m]=0;return tvb;}s=v+m;if(*s)s++;}return nullptr;}\n')
rep('static double KN_(', tdef + 'static double KN_(')
# move the top-of-main knob reads behind the class decision
top = re.search(r'double T0m=1\.0,T1m=1\.0;.*?int lenMax=30;if\(tgetenv\("LENMAX"\)\)lenMax=atoi\(tgetenv\("LENMAX"\)\);\n', src, flags=re.S).group(0)
src = src.replace(top, '')
anchor = 'for(int t=n-1;t>=0;t--){int u=topo[t];hi[u]=min(hi[u],n-(int)reach[u].count());for(int v:rs0[u])hi[u]=min(hi[u],hi[v]-1);}\n'
cls = ('{int R=0,P=0,D=0;long z=0;for(int i=0;i<n;i++){R+=hi[i]-lo[i]+1<.70*n;P+=hi[i]-lo[i]<=3;D+=int(succ[i].size());}'
       'for(int a=0;a<n;a++)for(int b=0;b<n;b++)z+=a!=b&&W[a*ST+b].s==0;'
       'TCLS=n<200||(R*12<=n&&P*100<=n&&D*4<3*n)?-1:R*2<=n&&D*2<3*n&&P*25<=n?(2*z>(long)n*(n-1)?1:0):2;}\n')
rep(anchor, anchor + cls + top)
open(sys.argv[3], 'w').write(src)
print(sys.argv[3], len(src.encode()), 'bytes; classes:', tab)
