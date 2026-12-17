#!/usr/bin/env python3
"""mkknob.py SRC OUT : add env knobs + stats (behaviour-neutral when no knob env is set)."""
import sys, re
src = open(sys.argv[1]).read().split("\n")
out = []
E = lambda k: 'getenv("%s")' % k
acc_idx = 0; nc_idx = 0
for i, l in enumerate(src):
    ln = i + 1
    if l.startswith("static int MGk=0;"):
        out.append(l)
        out.append("static long long cA[12],cP[12],cN[12];")
        continue
    if "if(base<1e-7)base=1e-7;" in l and "ldF" in l:
        out.append(l)
        out.append('if(%s)base*=atof(%s);' % (E("BASEM"), E("BASEM")))
        continue
    if l.startswith("if(midF){adA0=0.07;pHB=82;pHS=18;"):
        out.append(l)
        out.append('if(%s)skipRate=atoi(%s);if(%s)pHB=atoi(%s);if(%s)pHS=atoi(%s);' % (E("SKIP"), E("SKIP"), E("PHB"), E("PHB"), E("PHS"), E("PHS")))
        continue
    if l.startswith("MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}"):
        out.append(l)
        out.append('if(%s)adA0*=atof(%s);if(%s)adA1*=atof(%s);if(%s)qF=atof(%s);if(%s)qM=atof(%s);if(%s)adHi*=atof(%s);if(%s)adLo*=atof(%s);if(%s)lenMax=atoi(%s);if(%s)adWin=atoll(%s);' % tuple(x for k in ("ADA0M","ADA1M","QF","QM","ADHIM","ADLOM","LENMAX","ADWIN") for x in (E(k), E(k))))
        continue
    if l.startswith("const double cutK="):
        l = l.replace("const double cutK=sparseS&&tl6?8.19491:ldF?10.5923:14.0;", 'const double cutK=%s?atof(%s):sparseS&&tl6?8.19491:ldF?10.5923:14.0;' % (E("CUTK"), E("CUTK")))
        l = l.replace("int pBx=(n<200?10:0);", 'int pBx=(n<200?10:0);if(%s)pBx=atoi(%s);' % (E("PBX"), E("PBX")))
        out.append(l); continue
    if l.startswith("double gE2=.1,fU=midF?.06:.13;GB=.3*base;"):
        out.append(l)
        out.append('if(%s)GB*=atof(%s);if(%s)fU=atof(%s);if(%s)gS=0;' % (E("GBM"), E("GBM"), E("FU"), E("FU"), E("NOGLUE")))
        continue
    if l.startswith("acc++"):
        acc_idx += 1
        l = l.replace("acc++", "acc++,cA[%d]++" % acc_idx, 1)
        out.append(l); continue
    if l == "if(nc==0)continue;":
        nc_idx += 1
        out.append("cP[%d]++;cN[%d]+=nc;" % (nc_idx, nc_idx))
        out.append(l); continue
    if l.startswith("int*outP=haveBest?bestP:minCP;"):
        out.append('if(%s){fprintf(stderr,"n %%d midF %%d ldF %%d sparse %%d skipRate %%d useSkip %%d scanDef %%d pHB %%d pHS %%d base %%.4g T0 %%.4g T1 %%.4g Tend %%.4g iters %%lld acc %%lld\\n",n,midF,(int)ldF,(int)sparseS,skipRate,(int)useSkip,(int)scanDef,pHB,pHS,base,T0,T1,T,iters,acc);' % E("STATS"))
        out.append('for(int k=1;k<12;k++)if(cA[k]||cP[k])fprintf(stderr,"  br%d acc %lld  hbcalls %lld meanCand %.2f\\n",k,cA[k],cP[k],cP[k]?(double)cN[k]/cP[k]:0.0);}')
        out.append(l); continue
    out.append(l)
open(sys.argv[2], "w").write("\n".join(out))
print("acc sites", acc_idx, "nc sites", nc_idx)
