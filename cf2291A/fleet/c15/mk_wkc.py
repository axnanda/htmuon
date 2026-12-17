#!/usr/bin/env python3
"""mk_wkc.py SRC DST: optional c15 patch on sol_final_r2.cpp (weak-cost loose instances only).
Gate wkC = looseF && (cost of the input order - Smith cost) < B/7 (p15-like: O and pin strongly correlated, flat cost).
On wkC: gap60 consensus-edge bonus 0.2 -> 0.6 base, and consensus counting continues to el 0.6 (bonus still switches on at
0.35 and off at 0.87, refreshed at every rebuild). No RNG draw is added; every other instance is byte-identical."""
import sys
s = open(sys.argv[1]).read()
def rep(old, new):
    global s
    assert s.count(old) == 1, old
    s = s.replace(old, new)
rep('ll smithC=0;{', 'll smithC=0,idC=0;{ll t=L0;for(int i=0;i<n;i++){idC+=PIv[i]*t+POUTv[i]*Ov[i];t+=Ov[i];}}{')
rep('double lamL=looseF?log(1.5):0.0,', 'const bool wkC=looseF&&(idC-smithC)*7.<B;double lamL=looseF?log(1.5):0.0,')
rep('thB=.2*base;', 'thB=(wkC?.6:.2)*base;')
rep('if(el>=.05&&el<.35&&(int)(el*200)!=thL)', 'if(el>=.05&&el<(wkC?.6:.35)&&(int)(el*200)!=thL)')
open(sys.argv[2], 'w').write(s)
print(sys.argv[2], len(s.encode()))
