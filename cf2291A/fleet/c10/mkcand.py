#!/usr/bin/env python3
"""mkcand.py SRC OUT [pHB pHS fU bvK] : c10 (sparse) patch of sol_final_r2.cpp. Only behind the existing sparseS gate.
pHB/pHS: heat-bath move shares; fU: glue-off fraction; bvK>0: skip a segment heat-bath proposal when its closing-arc
value (V[prev][next]-eV[a-1]-eV[a+len-1]) is below -bvK*T (sparse only). Defaults = the shipped values."""
import sys
src, out = sys.argv[1], sys.argv[2]
phb, phs, fu, bvk = (sys.argv[3:7] + ["84", "6", "0.06", "12"][len(sys.argv[3:7]):])
s = open(src).read()
def rep(a, b):
    global s
    assert s.count(a) == 1, a
    s = s.replace(a, b)
rep("if(sparseS&&tl6){base*=1.25;lenMax=32;pHB=66;", "if(sparseS&&tl6){base*=1.25;lenMax=32;pHB=%s;pHS=%s;" % (phb, phs))
rep("if(sparseS&&tl6)fU=0.128558;", "if(sparseS&&tl6)fU=%s;" % fu)
if float(bvk) > 0:
    rep("pickCut(a,len);lsP[len>3]++;\nint fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];\nprecBounds(a,len);",
        "pickCut(a,len);lsP[len>3]++;\nif(sparseS&&(double)(V[pl[a-1]*ST+pl[a+len]]-eV[a-1]-eV[a+len-1])*invTc<-%s)continue;\n"
        "int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];\nprecBounds(a,len);" % bvk)
open(out, "w").write(s)
