#!/usr/bin/env python3
# mkdeliv.py SRC OUT "wE" ["wL" ES] [A0S A1S] : sol_merge_full.cpp + baked-in move-mix weights (no env), optional phase switch
# at schedule fraction ES (weights wL after it) and optional scaling of the acceptance targets (A0S, A1S; 1 = unchanged).
# Weights: heat-bath insertion len1 / len2-3 / long draw / heat-bath swap / exact moves, renormalised against the base mix.
import sys
src = open(sys.argv[1]).read(); out = sys.argv[2]
wE = sys.argv[3]; wL = sys.argv[4] if len(sys.argv) > 4 and sys.argv[4] != '-' else wE
ES = sys.argv[5] if len(sys.argv) > 5 and sys.argv[5] != '-' else '2'
A0S = sys.argv[6] if len(sys.argv) > 6 else '1'; A1S = sys.argv[7] if len(sys.argv) > 7 else '1'
two = wL != wE
def rep(old, new, cnt=1):
    global src
    c = src.count(old); assert c == cnt, (old[:80], c); src = src.replace(old, new)
rep('if(getenv("A0"))adA0=atof(getenv("A0"));',
    '// move mix: weights for heat-bath insertion len1 / len2-3 / long draw / heat-bath swap / exact moves on the base mix, renormalised\n'
    '// (fleet/thin/mix); recomputed when the long-segment share adapts' + (' and at the phase switch' if two else '') + '.\n'
    f'const double mxE[5]={{{wE}}}' + (f',mxL[5]={{{wL}}};bool mxLate=false;' if two else ';') + 'int mT1=0,mT2=0,pLqM=pLq,mT1s=32;\n'
    'auto mxU=[&](){const double*w=' + ('mxLate?mxL:mxE' if two else 'mxE') + ';double q=pLq/512.0,H=pHB/100.0,S=pHS/100.0,X=max(0.0,1.0-H-S),a=H*(1-q)/2*w[0],b=H*(1-q)/2*w[1],c=H*q*w[2],d=S*w[3],Z=a+b+c+d+X*w[4];\n'
    'mT1=(int)(10000*(a+b+c)/Z+0.5);mT2=(int)(10000*(a+b+c+d)/Z+0.5);pLqM=(int)(512*c/(a+b+c)+0.5);mT1s=(int)(64*a/(a+b)+0.5);};\n'
    'mxU();\n'
    + (f'adA0*={A0S};adA1*={A1S};\n' if (A0S, A1S) != ('1', '1') else '') +
    'if(getenv("A0"))adA0=atof(getenv("A0"));')
if two:
    rep('if(gS&&(int)(el*200)!=lastEma){', f'if(!mxLate&&el>={ES}){{mxLate=true;mxU();}}\nif(gS&&(int)(el*200)!=lastEma){{')
rep('pLq=(int)(pLq0*f+0.5);if(pLq<1)pLq=1;\n', 'pLq=(int)(pLq0*f+0.5);if(pLq<1)pLq=1;mxU();\n')
rep('fqDone=false;pLq=pLq0;for(int t=0;t<2;t++)lsEP[t]=lsEA[t]=0;\n', 'fqDone=false;pLq=pLq0;' + ('mxLate=false;' if two else '') + 'mxU();for(int t=0;t<2;t++)lsEP[t]=lsEA[t]=0;\n')
rep('int typ2=(int)rnk(100);\n', 'int typ2=(int)rnk(10000);typ2=typ2<mT1?0:typ2<mT2?pHB:100;\n')
rep('int lenSel=1+(int)(r&3);if(lenSel==4)lenSel=1;\n', 'int lenSel;{int u6=(int)((r&3)|((r>>4&15)<<2));lenSel=u6<mT1s?1:2+(u6&1);}\n')
rep('const bool tk=lenMax>3&&(int)(r>>23&511)<pLq;', 'const bool tk=lenMax>3&&(int)(r>>23&511)<pLqM;')
open(out, 'w').write(src)
