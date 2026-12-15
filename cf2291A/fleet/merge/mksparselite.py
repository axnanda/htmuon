#!/usr/bin/env python3
"""mksparselite.py G4 OUT : sol_sparse (claude/fleet-rev 8b18eb2) as a parameter-only change of sol_g4, placed on lines that
the other merge pieces leave alone: the deterministic sparse detector (more than half of the off-diagonal S exactly 0)
and GB = 0.45*base when it fires. sol_sparse's QGF floor is off by default (qgInv() == 1/(Q+G+1e-6)) and is not ported."""
import sys
s = open(sys.argv[1]).read()
a = 'if(base<1e-7)base=1e-7;\ndouble t0Big=0.6;'
assert s.count(a) == 1
s = s.replace(a, 'if(base<1e-7)base=1e-7;\n'
  'bool sparseS=false;{long long z=0;for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j&&W[i*ST+j].s==0.0f)z++;sparseS=z*2>(long long)n*(n-1);'
  'if(getenv("SPARSE"))sparseS=atoi(getenv("SPARSE"))!=0;}\n'
  'double t0Big=0.6;')
a = 'double gE2=.1,fU=.13;GB=.3*base;\n'
assert s.count(a) == 1
s = s.replace(a, a + 'if(sparseS)GB=(getenv("GBS")?atof(getenv("GBS")):0.45)*base;\nif(verbose)fprintf(stderr,"sparseS=%d GB/base=%.3f\\n",(int)sparseS,GB/base);\n')
open(sys.argv[2], 'w').write(s)
