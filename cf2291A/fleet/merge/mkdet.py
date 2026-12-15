#!/usr/bin/env python3
# mkdet.py IN OUT : test-only build in which phase 0's temperature cycle counts iterations instead of wall time when MAXIT is set,
# so that runs which enter phase 0 are repeatable at a fixed MAXIT (the submission keeps the wall-clock cycle).
import sys
s = open(sys.argv[1]).read()
a = 'double ph=fmod(t-P0_START,cyc)/cyc;'
assert s.count(a) == 1, s.count(a)
s = s.replace(a, 'double ph=maxIt>0?fmod((double)iters/(cyc*4e6),1.0):fmod(t-P0_START,cyc)/cyc;')
open(sys.argv[2], 'w').write(s)
