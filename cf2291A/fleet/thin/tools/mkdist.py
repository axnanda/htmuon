#!/usr/bin/env python3
# mkdist.py SRC OUT : for fast HB insertion scans (len 1..3): weight share of candidates by distance |q-a|, and chosen-move distance
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old); assert c == cnt, (old, c); src = src.replace(old, new)
rep('#include <immintrin.h>\n', '#include <immintrin.h>\nstatic double dsW[4][8];static long long dsC[4][8],dsAcc[4][8];static inline int dsB(int d){return d<8?0:d<16?1:d<32?2:d<64?3:d<128?4:d<256?5:6;}\n')
rep('}}\n}\nif(nc==0)continue;\nint ch=sampleHB(nc,invTc,simd);\nif(ch<0)continue;\nint q=cq[ch],ori=ch>=ncO0;',
    '}}\n}\nif(len<=3&&nc){double mx=0;for(int c=0;c<nc;c++)mx=max(mx,cF[c]);double s=exp(-mx/T);for(int c=0;c<nc;c++)s+=exp((cF[c]-mx)/T);for(int c=0;c<nc;c++){int d=abs(cq[c]-a);int k=dsB(d);dsW[len][k]+=exp((cF[c]-mx)/T)/s;dsC[len][k]++;}}\n'
    'if(nc==0)continue;\nint ch=sampleHB(nc,invTc,simd);\nif(ch<0)continue;\nint q=cq[ch],ori=ch>=ncO0;if(len<=3)dsAcc[len][dsB(abs(q-a))]++;')
rep('if(verbose)fprintf(stderr,"rebuilds=%lld\\n",nRebuild);',
    'if(verbose)fprintf(stderr,"rebuilds=%lld\\n",nRebuild);\n'
    'for(int L=1;L<=3;L++){double tw=0;long long tc=0,ta=0;for(int k=0;k<7;k++){tw+=dsW[L][k];tc+=dsC[L][k];ta+=dsAcc[L][k];}'
    'fprintf(stderr,"DS len%d dist<8,16,32,64,128,256,more  movemass:",L);for(int k=0;k<7;k++)fprintf(stderr," %.4f",dsW[L][k]/tw);fprintf(stderr,"  cands:");for(int k=0;k<7;k++)fprintf(stderr," %.3f",dsC[L][k]/(double)tc);fprintf(stderr,"  chosen:");for(int k=0;k<7;k++)fprintf(stderr," %.4f",dsAcc[L][k]/(double)ta);fprintf(stderr,"\\n");}')
open(sys.argv[2], 'w').write(src)
