#!/usr/bin/env python3
"""mkseg.py SRC OUT MODE : segment-exchange heat-bath outside the c03 gate.
MODE segN  : r2 + segment exchange on N % of swap moves, every family, nothing else changed
MODE Ball  : B (mkc03b.py) with the gate opened to every family (c3F=1)"""
import sys, subprocess, os
D = os.path.dirname(os.path.abspath(__file__))
src, out, mode = sys.argv[1], sys.argv[2], sys.argv[3]
if mode == "Ball":
    subprocess.run([sys.executable, os.path.join(D, "mkc03b.py"), src, out], check=True)
    s = open(out).read()
    old = "c3F=midF&&n>=350&&t*40>=n&&m<=2*n;"
    assert s.count(old) == 1
    s = s.replace(old, "c3F=1;")
    open(out, "w").write(s); sys.exit()
assert mode.startswith("seg")
sh = int(mode[3:])
subprocess.run([sys.executable, os.path.join(D, "mkc03b.py"), src, out], check=True)
s = open(out).read()
# undo A's changes and B's swap share; keep only the segment block, opened to all families with share sh
def rep(old, new):
    global s
    assert s.count(old) == 1, old
    s = s.replace(old, new)
rep("int c3F=0;{int t=0;for(int i=0;i<n;i++)t+=lo[i]==hi[i];c3F=midF&&n>=350&&t*40>=n&&m<=2*n;}\n", "")
rep("if(c3F)pHB=66,pHS=34;}", "}")
rep("MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}if(c3F)adA1*=2;", "MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}")
rep("int tourK=scanDef||c3F?3:2;", "int tourK=scanDef?3:2;")
rep("if(c3F&&(int)rnk(100)<20){int L=2+rnk(2);", "if((int)rnk(100)<%d){int L=2+rnk(2);" % sh)
open(out, "w").write(s)
