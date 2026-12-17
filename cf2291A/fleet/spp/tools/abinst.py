#!/usr/bin/env python3
"""abinst.py SRC OUT : in-process A/B timing scaffold. Declares 'static int abF' (0 = old code, 1 = new code), toggles it
in an ABBA pattern every 4096 main-loop iterations and accumulates TSC time per arm. Prints 'AB tA tB nA nB' at exit.
Step patches in AB form guard their code with abF; both arms evolve identical state (tier-1 changes only)."""
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    if src.count(old) != cnt: sys.exit(f'abinst anchor {src.count(old)}!={cnt}: {old[:60]!r}')
    src = src.replace(old, new)
hdr = '''
#include <x86intrin.h>
static int abF=0;static unsigned long long abT[2],abN[2],abL,abW,abWin[16384];
static void abDump(){fprintf(stderr,"AB %llu %llu %llu %llu\\n",abT[0],abT[1],abN[0],abN[1]);fprintf(stderr,"ABW");for(unsigned long long i=0;i<abW&&i<16384;i++)fprintf(stderr," %llu",abWin[i]);fprintf(stderr,"\\n");}
'''
rep('using namespace std;', 'using namespace std;' + hdr)
rep('int main(int argc,char**argv){\n', 'int main(int argc,char**argv){atexit(abDump);\n')
rep('while(true){\nif(phase0){', 'abL=__rdtsc();\nwhile(true){\nif(phase0){')
rep('if((iters&255)==0){\ndouble tnow=now();', 'if((iters&255)==0){if(iters%3072==0){unsigned long long t=__rdtsc();abT[abF]+=t-abL;abN[abF]++;if(abW<16384)abWin[abW]=t-abL;abL=t;abW++;abF=(int)((abW^(abW>>1))&1);}\ndouble tnow=now();')
open(sys.argv[2], 'w').write(src)
