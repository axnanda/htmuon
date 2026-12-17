#!/usr/bin/env python3
"""mk_r3.py R2 OUT [only=c03,c06,c12] : round-3 integration on sol_final_r2.cpp.
c03: claude/fleet-c03 mkc03.py (4 edits).  c06: claude/fleet-c06 mk_c06.py (2 edits).
c12: claude/fleet-c12 cand_c12.cpp @d736f95 (beam block after evaluateOrder, gate before the annealer, call after the final
harvest) with three integration changes: (1) gate widened to M in [2.5N,4N) with 12.5-37.5 % full windows (judge 8/21),
(2) beam deadline TL-0.06 s instead of TL-0.03 s, (3) with MAXIT set the beam keeps its start width (no time-adaptive
width), so fixed-MAXIT runs are reproducible."""
import sys, os
D = os.path.dirname(os.path.abspath(__file__))
s = open(sys.argv[1]).read(); only = (sys.argv[3].split('=')[1].split(',') if len(sys.argv) > 3 else ['c03', 'c06', 'c12'])
def rep(a, b):
    global s
    assert s.count(a) == 1, (a[:70], s.count(a))
    s = s.replace(a, b)
if 'c03' in only:
    rep("midF=n>=150&&ff>=.12&&ff<.6&&nwm>=.03&&nwm<=.25&&mr>=.5&&((1)||(mr<=4.&&(ff>=.375||sb<.87)));\n}",
        "midF=n>=150&&ff>=.12&&ff<.6&&nwm>=.03&&nwm<=.25&&mr>=.5&&((1)||(mr<=4.&&(ff>=.375||sb<.87)));\n}\nint c3F=0;{int t=0;for(int i=0;i<n;i++)t+=lo[i]==hi[i];c3F=midF&&n>=350&&t*40>=n&&m<=2*n;}")
    rep("if(t*20<n)skipRate=0;}}", "if(t*20<n)skipRate=0;}if(c3F)pHB=72,pHS=28;}")
    rep("MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}", "MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}if(c3F)adA1*=2;")
    rep("int tourK=scanDef?3:2;", "int tourK=scanDef||c3F?3:2;")
if 'c06' in only:
    DET = ("bool cW=0;if(!gpSym){vector<double>v(n),w(n);double g=0,M[2]={},C[2]={},q=0;"
           "for(int i=0;i<n;i++){v[i]=i*7919%13-6;for(int j=0;j<n;j++)g+=W[i*ST+j].s;}g/=n*(n-1.)/2;"
           "for(int t=0;t<12;t++){double a=0;for(double x:v)a+=x;for(int i=0;i<n;i++){double s=-g*a;for(int j=0;j<n;j++)s+=(W[i*ST+j].s+WT[i*ST+j].s)*v[j];w[i]=s;}v=w;}"
           "for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j){double s=W[i*ST+j].s;int k=v[i]>0==v[j]>0;M[k]+=s;C[k]++;q+=s*s;}"
           "double c=C[0]+C[1],m=(M[0]+M[1])/c;cW=M[1]/C[1]-M[0]/C[0]>sqrt(q/c-m*m);}")
    rep("bool gpSym=symC<=0.3;", "bool gpSym=symC<=0.3;" + DET)
    rep("if(sparseS)GB=(tl6?0.359994:0.45)*base;", "if(sparseS)GB=(tl6?0.359994:0.45)*base;if(cW)GB*=.5;")
if 'c12' in only:
    blk = open(os.path.join(D, 'c12_block.txt')).read()
    a = "K=min(3e4,max(1.,(tE-t)/(n-k)/cs));"; assert blk.count(a) == 1
    blk = blk.replace(a, "if(!bFx)" + a)
    a = "struct BS{ull m;double v;int p;short l;};"; assert blk.count(a) == 1
    blk = blk.replace(a, a + "static bool bFx=0;")
    gate = open(os.path.join(D, 'c12_gate.txt')).read()
    a = "bool bG=n>=200&&m>=4*n&&fullW*8>=3*n&&fullW*20<13*n;"; assert gate.count(a) == 1
    gate = gate.replace(a, "bool bG=n>=200&&(m>=4*n&&fullW*8>=3*n&&fullW*20<13*n||m*2>=5*n&&m<4*n&&fullW*8>=n&&fullW*8<3*n);bFx=maxIt>0;")
    call = open(os.path.join(D, 'c12_call.txt')).read()
    a = "bBeam(bestP,9000,T_START+TL+tBm-.03);"; assert call.count(a) == 1
    call = call.replace(a, "bBeam(bestP,9000,T_START+TL+tBm-.06);")
    rep("return true;\n}\nstatic bool deadlineOrder(", "return true;\n}\n" + blk + "static bool deadlineOrder(")
    rep("ll iters=0,acc=0;int dbgLast=-1;ll dbgAcc=0,dbgIt=0;\n", "ll iters=0,acc=0;int dbgLast=-1;ll dbgAcc=0,dbgIt=0;\n" + gate)
    rep("if(n>=200&&haveBest){hH(0);double q;ll z;if(hF>bestF&&evaluateOrder(hR,q,z)&&z<=B)memcpy(bestP,hR,4*n+8);}\n",
        "if(n>=200&&haveBest){hH(0);double q;ll z;if(hF>bestF&&evaluateOrder(hR,q,z)&&z<=B)memcpy(bestP,hR,4*n+8);}\n" + call)
open(sys.argv[2], 'w').write(s)
