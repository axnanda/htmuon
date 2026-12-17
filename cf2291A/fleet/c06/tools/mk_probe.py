#!/usr/bin/env python3
"""mk_probe.py SRC OUT: r3 readable -> flag probe (prints the structural gates of an instance to stderr and exits right
after the family settings). Used for the gate tables in RESULT.md (flags_all.txt)."""
import sys
s = open(sys.argv[1]).read()
anchor = 'if(sparseS)GB=(tl6?0.359994:0.45)*base;if(cW)GB*=.5;if(sparseS&&tl6)fU=0.06;if(ldF)fU=0.11371;'
assert s.count(anchor) == 1
s = s.replace(anchor, anchor + '\n{fprintf(stderr,"FLAGS n=%d m=%d fullW=%d looseF=%d midF=%d c3F=%d sparseS=%d ldF=%d gpSym=%d symC=%.3f cW=%d '
    'openRoute=%d mixed=%d scanDef=%d tourK=%d fU=%.3f lamL=%.3f restricted=%d pinned=%d deps=%d B=%lld smithC=%lld\\n",n,m,fullW,'
    '(int)looseF,(int)midF,(int)c3F,(int)sparseS,(int)ldF,(int)gpSym,symC,(int)cW,(int)openRoute,(int)mixed,(int)scanDef,tourK,fU,lamL,'
    '(int)restricted,(int)pinned,(int)dependencies,(long long)B,(long long)smithC);exit(0);}')
open(sys.argv[2], 'w').write(s)
