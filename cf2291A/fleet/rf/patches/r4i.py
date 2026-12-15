# Instrumentation on top of the r4 output (not a solver change): counts fast-insertion lookups, budget-free draws,
# hits on empty cached lists, and empty scan results. usage: python3 r4i.py t_r4.cpp t_r4i.cpp
import sys
s = open(sys.argv[1]).read()
def rep(a, b):
    global s
    if s.count(a) != 1: raise SystemExit(f'pattern count {s.count(a)} != 1: {a[:60]!r}')
    s = s.replace(a, b)
rep("long long cHits=0,cLook=0;", "long long cHits=0,cLook=0,cHitE=0,cHitEL=0,cLF=0,cEmpty=0,cEmptyLF=0,cIns=0;")
rep("if(hitC){cHits++;", "if(useC){cIns++;if(limFree)cLF++;}\nif(hitC){cHits++;if(ce->n==0){cHitE++;if(ce->lf)cHitEL++;}")
rep("if(useC){// store and", "if(useC){if(nc==0){cEmpty++;if(!collect)cEmptyLF++;}}\nif(useC){// store and")
rep('"rebuilds=%lld cache hits %lld/%lld\\n",nRebuild,cHits,cLook);',
    '"rebuilds=%lld cache hits %lld/%lld\\n",nRebuild,cHits,cLook);if(verbose)fprintf(stderr,"INS %lld limFree %lld hitEmpty %lld (lf %lld) missEmpty %lld (lf %lld)\\n",cIns,cLF,cHitE,cHitEL,cEmpty,cEmptyLF);')
open(sys.argv[2], 'w').write(s)
print('ok')
