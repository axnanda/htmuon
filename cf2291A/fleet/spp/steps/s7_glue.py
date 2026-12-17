#!/usr/bin/env python3
"""S7: shorter dependency chains in the heat-bath move set-up (same values).
- pl[x] == lab[p[x]] holds for every x at every step (rebuildV sets it, every move keeps it: -DS7CHECK verifies it every
  64 steps), so V/VT reads written as lab[p[x]] (two dependent loads) use pl[x] (one load): insertion base value,
  reverse-orientation terms and row pointers, skip insertion, swap and segment-exchange moves.
- Start-point tournament: the incumbent's endpoint sum eV[a-1]+eV[a+len-1] (a float sum) is carried to the next round
  instead of being reloaded and re-added after the select (bit-identical float, same comparisons)."""
import sys, os; sys.path.insert(0, os.path.dirname(__file__)); from common import *
s = load()
# skip insertion: row pointers and the base value of both scans
s = rep(s, 'const float*rowT=VT+lab[x]*ST,*row=V+lab[x]*ST;\nint nc=0;double cut=-cutK*T;\n{',
        'const float*rowT=VT+pl[a]*ST,*row=V+pl[a]*ST;\nint nc=0;double cut=-cutK*T;\n{')
s = rep(s, 'const double K=(double)V[lab[p[a-1]]*ST+lab[p[a+1]]]-eV[a-1]-eV[a];', 'const double K=(double)V[pl[a-1]*ST+pl[a+1]]-eV[a-1]-eV[a];', 2)
# insertion: tournament, base value, reverse orientation, row pointers
s = rep(s, '''if((int)(r>>16&127)<tourP){int a2=startAt(len);{const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}
if(tourK>2){a2=startAt(len);const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}}''',
'''if((int)(r>>16&127)<tourP){int a2=startAt(len);float e1=eV[a-1]+eV[a+len-1];{const float e2=eV[a2-1]+eV[a2+len-1];const int bm=-(int)(e2<e1);a=(a2&bm)|(a&~bm);e1=bm?e2:e1;}
if(tourK>2){a2=startAt(len);const float e2=eV[a2-1]+eV[a2+len-1];const int bm=-(int)(e2<e1);a=(a2&bm)|(a&~bm);}}''')
s = rep(s, 'double baseV=(double)V[lab[prevN]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1];', 'double baseV=(double)V[pl[a-1]*ST+pl[a+len]]-eV[a-1]-eV[a+len-1];')
s = rep(s, 'for(int x=a;x<a+len-1;x++)iV+=(double)V[lab[p[x+1]]*ST+lab[p[x]]]-eV[x];', 'for(int x=a;x<a+len-1;x++)iV+=(double)V[pl[x+1]*ST+pl[x]]-eV[x];')
s = rep(s, 'double dF=iV+V[lab[prevN]*ST+lab[f2]]+V[lab[l2]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1]-iCt;',
        'double dF=iV+V[pl[a-1]*ST+pl[a+len-1]]+V[pl[a]*ST+pl[a+len]]-eV[a-1]-eV[a+len-1]-iCt;')
s = rep(s, 'const float*rowT=VT+lab[f2]*ST,*row=V+lab[l2]*ST;\ndouble bV=baseV+iV-iCt;',
        'const float*rowT=VT+pl[ori?a+len-1:a]*ST,*row=V+pl[ori?a:a+len-1]*ST;\ndouble bV=baseV+iV-iCt;')
# swap move: tournament and row pointers, apply
s = rep(s, '''if(fast&&(int)(r>>16&127)<tourP){int a2=startAt(1);{const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}
if(tourK>2){a2=startAt(1);const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}}''',
'''if(fast&&(int)(r>>16&127)<tourP){int a2=startAt(1);float e1=eV[a-1]+eV[a];{const float e2=eV[a2-1]+eV[a2];const int bm=-(int)(e2<e1);a=(a2&bm)|(a&~bm);e1=bm?e2:e1;}
if(tourK>2){a2=startAt(1);const float e2=eV[a2-1]+eV[a2];const int bm=-(int)(e2<e1);a=(a2&bm)|(a&~bm);}}''')
s = rep(s, 'const float*vA=V+pl[a-1]*ST,*vB=VT+pl[a+1]*ST,*vC=VT+lab[x]*ST,*vD=V+lab[x]*ST;', 'const float*vA=V+pl[a-1]*ST,*vB=VT+pl[a+1]*ST,*vC=VT+pl[a]*ST,*vD=V+pl[a]*ST;')
s = rep(s, 'eV[e]=V[lab[p[e]]*ST+lab[p[e+1]]];}}', 'eV[e]=V[pl[e]*ST+pl[e+1]];}}')
# segment exchange (c3F)
s = rep(s, 'dF=(double)V[lab[p[a-1]]*ST+lab[p[b]]]+V[lab[p[b+L-1]]*ST+lab[p[a+L]]]+V[lab[p[b-1]]*ST+lab[A0]]+V[lab[A1]*ST+lab[p[b+L]]]-eA-eV[b-1]-eV[b+L-1]-ct;',
        'dF=(double)V[pl[a-1]*ST+pl[b]]+V[pl[b+L-1]*ST+pl[a+L]]+V[pl[b-1]*ST+pl[a]]+V[pl[a+L-1]*ST+pl[b+L]]-eA-eV[b-1]-eV[b+L-1]-ct;')
# debug check of the invariant
s = rep(s, 'iters++;\nbody:;\n', 'iters++;\nbody:;\n#ifdef S7CHECK\nif((iters&63)==0)for(int x=0;x<=n+1;x++)if(pl[x]!=lab[p[x]]){fprintf(stderr,"S7CHECK pl %d\\n",x);abort();}\n#endif\n')
save(s)
