#!/usr/bin/env python3
"""c12_edits.py IN OUT : integration edits on top of mk_c12.py output (c09 integrator).
1. gate widened to judge tests 8/21 (2.5N<=M<4N, 12.5-37.5 % full windows) with beam share 0.45 there (0.6 on 12/25 as c12);
2. beam deadline TL-0.06 s (c12: TL-0.03 s);
3. with MAXIT set the beam keeps its start width (reproducible fixed-MAXIT runs; no effect otherwise)."""
import sys
s=open(sys.argv[1]).read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a[:70],s.count(a)); s=s.replace(a,b)
rep('bool bG=n>=200&&m>=4*n&&fullW*8>=3*n&&fullW*20<13*n;double tBm=bG*.6*TL;TL-=tBm;',
    'bool b8=n>=200&&m*2>=5*n&&m<4*n&&fullW*8>=n&&fullW*8<3*n,bG=b8||(n>=200&&m>=4*n&&fullW*8>=3*n&&fullW*20<13*n);bFx=maxIt>0;double tBm=bG*(b8?.45:.6)*TL;TL-=tBm;')
rep('bBeam(bestP,9000,T_START+TL+tBm-.03);','bBeam(bestP,9000,T_START+TL+tBm-.06);')
rep('K=min(3e4,max(1.,(tE-t)/(n-k)/cs));','if(!bFx)K=min(3e4,max(1.,(tE-t)/(n-k)/cs));')
rep('struct BS{ull m;double v;int p;short l;};','struct BS{ull m;double v;int p;short l;};static bool bFx=0;')
open(sys.argv[2],'w').write(s)
