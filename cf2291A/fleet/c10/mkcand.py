#!/usr/bin/env python3
"""mkcand.py SRC OUT [pHB pHS fU] : c10 (sparse) patch of sol_final_r2.cpp. Only the sparseS&&tl6 gate changes.
Default = the shipped values."""
import sys
src, out = sys.argv[1], sys.argv[2]
phb, phs, fu = (sys.argv[3:6] + ["84", "6", "0.06"][len(sys.argv[3:6]):])
s = open(src).read()
def rep(a, b):
    global s
    assert s.count(a) == 1, a
    s = s.replace(a, b)
rep("if(sparseS&&tl6){base*=1.25;lenMax=32;pHB=66;", "if(sparseS&&tl6){base*=1.25;lenMax=32;pHB=%s;pHS=%s;" % (phb, phs))
rep("if(sparseS&&tl6)fU=0.128558;", "if(sparseS&&tl6)fU=%s;" % fu)
open(out, "w").write(s)
