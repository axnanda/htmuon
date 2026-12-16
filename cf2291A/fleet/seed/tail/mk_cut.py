# mk_cut.py ROUND_FILE OUT: instrumented copy of a sol_seed round file for the truncation-cost measurement.
# CUT=f (env) stops the run where the guard would, after f*MAXIT iterations; GUARD/WGUARD raised so only CUT truncates.
import sys
s = open(sys.argv[1]).read()
a = 'cpuNow()>GUARD||wallNow()-WALL0>WGUARD'; b = 'cN>GUARD||wN>WGUARD'
assert s.count(a) == 1 and s.count(b) == 1
s = s.replace(a, 'cpuNow()>GUARD||iters>=(long long)(CUTF*maxIt)||wallNow()-WALL0>WGUARD').replace(b, 'cN>GUARD||iters>=(long long)(CUTF*maxIt)||wN>WGUARD')
s = s.replace('#define GUARD 4.75', '#define GUARD 30').replace('#define WGUARD 8.5', '#define WGUARD 60')
i = s.index('#define GUARD')
s = s[:i] + '#include <cstdlib>\nstatic double CUTF=getenv("CUT")?atof(getenv("CUT")):9.0;\n' + s[i:]
open(sys.argv[2], 'w').write(s)
