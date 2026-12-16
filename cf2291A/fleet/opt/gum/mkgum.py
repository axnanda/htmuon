#!/usr/bin/env python3
"""mkgum.py IN.cpp OUT.cpp: threshold-first (Gumbel-max) heat-bath for the insertion, swap and skip-insertion kernels of
sol_merge v7 / sol_final (compact). Before each scan draw the stay Gumbel G0 and M = ln K + Gumbel (max over the K slots that
can hold a candidate), scan with cut = max(-cutK*T, T*(G0-M)); afterwards one uniform slot J holds M, the other survivors get
truncated Gumbels; the argmax beats G0 or the agent stays. Same distribution as the heat-bath (chi-square checked),
far fewer survivors. Bit-field draws as in the prototype (the solver's 2-shift xorshift has correlated consecutive outputs)."""
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    k = src.count(old)
    if k != cnt: raise SystemExit('anchor count %d != %d: %r' % (k, cnt, old[:80]))
    src = src.replace(old, new)
# tables and helper (after the sampleHB helper; cq/cF/logtab/rnd are globals declared before it)
rep('static char*ibuf', 'static float gumtab[65536],lntab[1100];\n'
    'static inline int gumPick(int nc,int lo0,int K,double G0,double M,double invT,int o0,int off){ull h=rnd();int J=(int)(((h&0xffffffffULL)*(unsigned)K)>>32);double best=G0;int ch=-1;const double eM=exp(-M);'
    'for(int c=0;c<nc;c++){double G;if(cq[c]-lo0+(c>=o0?off:0)==J)G=M;else{h^=h<<7;h^=h>>9;G=-log(eM-(double)logtab[h>>20&65535]);}double v=cF[c]*invT+G;if(v>best){best=v;ch=c;}}return ch;}\n'
    'static inline void gumCut(double&cut,double T,int K,double&G0,double&M){ull g=rnd();G0=gumtab[g&65535];M=(double)gumtab[g>>16&65535]+lntab[K];double c2=T*(G0-M);if(c2>cut)cut=c2;}\n'
    'static char*ibuf')
# table init right after logtab init
rep('i++)logtab[i]=(float)log((i+0.5)/65536.0);', 'i++)logtab[i]=(float)log((i+0.5)/65536.0);for(int i=0;i<65536;i++)gumtab[i]=(float)-log(-log((i+0.5)/65536.0));for(int i=1;i<1100;i++)lntab[i]=(float)log((double)i);')
# insertion kernel
rep('int nc=0,ncO0=0;double cut=-cutK*T;\nfor(int ori=0;ori<2;ori++){',
    'int nc=0,ncO0=0;double cut=-cutK*T;\nint gQlo=predMax,gW=min(n,succMin-1)-predMax+1;if(gW<1)gW=1;double gG0,gM;gumCut(cut,T,2*gW,gG0,gM);\nfor(int ori=0;ori<2;ori++){')
rep('if(nc==0)continue;\nint ch=sampleHB(nc,invTc,simd);\nif(ch<0)continue;\nint q=cq[ch],ori=ch>=ncO0;',
    'if(nc==0)continue;\nint ch=gumPick(nc,gQlo,2*gW,gG0,gM,invTc,ncO0,gW);\nif(ch<0)continue;\nint q=cq[ch],ori=ch>=ncO0;')
# swap kernel
rep('int bhi=min(min(n,succMin-1),a+min(sr[a],D)),blo=max(max(1,predMax+1),a-min(sl[a],D));\nbool overNow=curC>Bw;double penCur=penOf(curC);\nint nc=0;double cut=-cutK*T;',
    'int bhi=min(min(n,succMin-1),a+min(sr[a],D)),blo=max(max(1,predMax+1),a-min(sl[a],D));\nbool overNow=curC>Bw;double penCur=penOf(curC);\nint nc=0;double cut=-cutK*T;\nint sK=bhi-blo+1;if(sK<1)sK=1;double sG0,sM;gumCut(cut,T,sK,sG0,sM);')
i = src.index('int sK=bhi-blo+1;'); k = src.index('acc++;', i)
sec = src[i:k]; nrep = sec.count('ch=sampleHB(nc,invTc,simd);')
if nrep != 2: raise SystemExit('swap sampleHB count %d' % nrep)
src = src[:i] + sec.replace('ch=sampleHB(nc,invTc,simd);', 'ch=gumPick(nc,blo,sK,sG0,sM,invTc,nc,0);') + src[k:]
# skip-insertion kernel
i = src.index('if(typ2<pHB&&lenSel==1&&useSkip')
old = 'int nc=0;double cut=-cutK*T;\n{\nconst int qmax=min(min(n,succMin-1),hi[x]);'
j = src.index(old, i)
src = src[:j] + 'int nc=0;double cut=-cutK*T;\nconst int kQmin=max(max(1,predMax+1),lo[x]);int kK=min(min(n,succMin-1),hi[x])-kQmin+1;if(kK<1)kK=1;double kG0,kM;gumCut(cut,T,kK,kG0,kM);\n{\nconst int qmax=min(min(n,succMin-1),hi[x]);' + src[j + len(old):]
rep('if(nc==0)continue;\nint ch=sampleHB(nc,invTc,simd);\nif(ch<0)continue;\nint h=cq[ch];int i,k;',
    'if(nc==0)continue;\nint ch=gumPick(nc,kQmin,kK,kG0,kM,invTc,nc,0);\nif(ch<0)continue;\nint h=cq[ch];int i,k;')
open(sys.argv[2], 'w').write(src); print('ok', len(src.encode()))
