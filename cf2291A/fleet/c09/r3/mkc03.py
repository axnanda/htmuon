#!/usr/bin/env python3
"""mkc03.py SRC OUT : c03 class patch on sol_final_r2.cpp (gate: midF, n>=350, >=2.5% pinned (l==r), m<=2n)"""
import sys
s = open(sys.argv[1]).read()
def rep(old, new):
    global s
    assert s.count(old) == 1, old
    s = s.replace(old, new)
rep("midF=n>=150&&ff>=.12&&ff<.6&&nwm>=.03&&nwm<=.25&&mr>=.5&&((1)||(mr<=4.&&(ff>=.375||sb<.87)));\n}",
    "midF=n>=150&&ff>=.12&&ff<.6&&nwm>=.03&&nwm<=.25&&mr>=.5&&((1)||(mr<=4.&&(ff>=.375||sb<.87)));\n}\nint c3F=0;{int t=0;for(int i=0;i<n;i++)t+=lo[i]==hi[i];c3F=midF&&n>=350&&t*40>=n&&m<=2*n;}")
rep("if(t*20<n)skipRate=0;}}", "if(t*20<n)skipRate=0;}if(c3F)pHB=72,pHS=28;}")
rep("MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}", "MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}if(c3F)adA1*=2;")
rep("int tourK=scanDef?3:2;", "int tourK=scanDef||c3F?3:2;")
open(sys.argv[2], "w").write(s)
