#!/usr/bin/env python3
"""tim.py SRC OUT : add window timing (rdtsc) to a solver source without touching its trajectory.
Windows: setup (start..loop), then every 65536 iterations of the main loop, then final (loop end..exit). Printed to stderr."""
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    if src.count(old) != cnt: sys.exit(f'tim.py anchor {src.count(old)}!={cnt}: {old[:60]!r}')
    src = src.replace(old, new)
hdr = '''
#include <x86intrin.h>
static unsigned long long twS,twL,twW[4096];static int twN=0;
static void twDump(){unsigned long long e=__rdtsc();fprintf(stderr,"TW");for(int i=0;i<twN;i++)fprintf(stderr," %llu",twW[i]);fprintf(stderr," %llu\\n",e-twL);}
'''
rep('using namespace std;', 'using namespace std;' + hdr)
rep('int main(int argc,char**argv){\n', 'int main(int argc,char**argv){twS=__rdtsc();atexit(twDump);\n')
rep('while(true){\nif(phase0){', '{unsigned long long t=__rdtsc();twW[twN++]=t-twS;twL=t;}\nwhile(true){\nif(phase0){')
rep('if((iters&255)==0){\ndouble tnow=now();', 'if((iters&255)==0){if((iters&65535)==0&&iters&&twN<4095){unsigned long long t=__rdtsc();twW[twN++]=t-twL;twL=t;}\ndouble tnow=now();')
rep('if(n>=200&&haveBest){hH(0);', '{unsigned long long t=__rdtsc();if(twN<4095)twW[twN++]=t-twL;twL=t;}if(n>=200&&haveBest){hH(0);')
open(sys.argv[2], 'w').write(src)
