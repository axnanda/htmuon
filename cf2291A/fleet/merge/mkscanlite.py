#!/usr/bin/env python3
# mkscanlite.py G4 OUT : sol_scan's active defaults only (loose N>=200: pickCut tries 9->5, no skip-path move, tournament of 3).
# The rest of sol_scan (pz masks, multi-length scans) is off by default there; equivalence to sol_scan is checked at fixed MAXIT.
import sys
s = open(sys.argv[1]).read()
def rep(a, b):
    global s
    assert s.count(a) == 1, a; s = s.replace(a, b)
rep('int tries=param("TRY",n<75?0:openRoute?24:mixed?9:0);',
    'const bool scanDef=(getenv("SCANDEF")?atoi(getenv("SCANDEF"))!=0:true)&&(openRoute||mixed)&&n>=200;\nint tries=param("TRY",n<75?0:openRoute?24:mixed?(scanDef?5:9):0);')
rep('bool useSkip=true;', 'bool useSkip=!scanDef;')
rep('int tourK=2;', 'int tourK=scanDef?3:2;')
open(sys.argv[2], 'w').write(s)
