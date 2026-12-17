#!/usr/bin/env python3
"""abinst2.py SRC OUT : in-process A/B with the whole main loop compiled twice.
The loop becomes a generic lambda LOOP(NV) (constexpr bool NEWV = NV), instantiated for old (false) and new (true);
a driver runs it in chunks of 3072 iterations, alternating arms in an ABBA pattern and timing each chunk with TSC.
Step patches in this AB form use NEWV in constant expressions / if constexpr (no runtime dispatch inside the loop).
Prints 'AB tA tB nA nB' and 'ABW <chunk times>' like abinst.py."""
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    if src.count(old) != cnt: sys.exit(f'abinst2 anchor {src.count(old)}!={cnt}: {old[:60]!r}')
    src = src.replace(old, new)
hdr = '''
#include <x86intrin.h>
static unsigned long long abT[2],abN[2],abWin[16384],abW;static int abArm=0;
static void abDump(){fprintf(stderr,"AB %llu %llu %llu %llu\\n",abT[0],abT[1],abN[0],abN[1]);fprintf(stderr,"ABW");for(unsigned long long i=0;i<abW&&i<16384;i++)fprintf(stderr," %llu",abWin[i]);fprintf(stderr,"\\n");}
'''
rep('using namespace std;', 'using namespace std;' + hdr)
rep('int main(int argc,char**argv){\n', 'int main(int argc,char**argv){atexit(abDump);\n')
rep('while(true){\nif(phase0){', 'bool abRet=false;ll abStartIt=0;\nauto LOOP=[&](auto NV){constexpr bool NEWV=decltype(NV)::value;(void)NEWV;abStartIt=iters;\nwhile(true){\nif(phase0){')
rep('if((iters&255)==0){\ndouble tnow=now();', 'if((iters&255)==0){if(iters%3072==0&&iters!=abStartIt){abRet=true;return;}\ndouble tnow=now();')
rep('CB\n}\n}\nif(n>=200&&haveBest){hH(0);', '''CB
}
}
};
while(true){abRet=false;const unsigned long long t0=__rdtsc();if(abArm)LOOP(std::true_type{});else LOOP(std::false_type{});const unsigned long long dt=__rdtsc()-t0;
abT[abArm]+=dt;abN[abArm]++;if(abW<16384)abWin[abW]=dt;abW++;if(!abRet)break;abArm=(int)((abW^(abW>>1))&1);}
if(n>=200&&haveBest){hH(0);''')
open(sys.argv[2], 'w').write(src)
