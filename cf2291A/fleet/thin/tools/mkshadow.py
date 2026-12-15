#!/usr/bin/env python3
# mkshadow.py SRC OUT : sol_merge_full.cpp + thinning shadow mode (fleet/thin/tools/shadow_block.cpp). Behaviour unchanged.
import sys, os
src = open(sys.argv[1]).read()
blk = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'shadow_block.cpp')).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old); assert c == cnt, (old, c); src = src.replace(old, new)
rep('int main(int argc,char**argv){', blk + 'int main(int argc,char**argv){')
rep('auto rebuildV=[&](){\n', 'auto rebuildV=[&](){thEp++;\n')
rep('double el=maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR;\n', 'double el=maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR;thEl=el;\n')
# check (fast heat-bath insertion, len<=3)
rep('int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];\nprecBounds(a,len);',
    'int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];\nprecBounds(a,len);\n'
    'double thG=0,thU0=1,thU1=1;const bool thOn=len<=3&&!phase0;\n'
    'if(thOn){thG=-((double)V[lab[prevN]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1]);thU0=thU(thE_[0][len][fN],len,a,thG,T,invB);thU1=thU(thE_[1][len][fN],len,a,thG,T,invB);}\n')
rep('}}\n}\nif(nc==0)continue;\nint ch=sampleHB(nc,invTc,simd);\nif(ch<0)continue;\nint q=cq[ch],ori=ch>=ncO0;',
    '}}\n}\nif(thOn){bool cach=overNow||slackB>=POd[n+1]*aP+PPd[n+1]*bO;bool revOk=len>=2&&len<=revMax&&precOut[6]!=0;thAfterScan(a,len,thG,nc,T,cut,invB,cach,revOk,thU0,thU1);}\n'
    'if(nc==0)continue;\nint ch=sampleHB(nc,invTc,simd);\nif(ch<0)continue;\nint q=cq[ch],ori=ch>=ncO0;')
# accepted moves
rep('if(k-1!=s0+len-1)setE(k-1);\ncurG+=newG-oldG;curE+=newE-oldE;curC+=dC;\n',
    'if(k-1!=s0+len-1)setE(k-1);\ncurG+=newG-oldG;curE+=newE-oldE;curC+=dC;\nif(q>=a+len)thNotifySeg(i,k,s0,len,1,invB);else if(q<=a-2)thNotifySeg(i,k,s0,len,-1,invB);else thNotifySpan(i,k);\n')
rep('eV[t]=V[lab[u1]*ST+lab[u2]];newG+=w.s;newE+=w.r;}\ncurG+=newG-oldG;curE+=newE-oldE;curC+=dC;\n',
    'eV[t]=V[lab[u1]*ST+lab[u2]];newG+=w.s;newE+=w.r;}\ncurG+=newG-oldG;curE+=newE-oldE;curC+=dC;thNotifySpan(i,k);\n')
rep('syncFast(i,k);\ncurG+=cG[ch];curE+=cE[ch];curC+=cC[ch];\n', 'syncFast(i,k);\ncurG+=cG[ch];curE+=cE[ch];curC+=cC[ch];thNotifySpan(i,k);\n')
rep('POf[t]=(float)PO[t];PPf[t]=(float)PP[t];}}\ncurG+=cG[ch];curE+=cE[ch];curC+=cC[ch];\n',
    'POf[t]=(float)PO[t];PPf[t]=(float)PP[t];}}\ncurG+=cG[ch];curE+=cE[ch];curC+=cC[ch];thNotifySwap(min(a,b),max(a,b),invB);\n')
rep('syncFast(i,k);\ncurG+=dG;curE+=dE;curC=nC;\n', 'syncFast(i,k);\ncurG+=dG;curE+=dE;curC=nC;thNotifySpan(i,k);\n', 2)
rep('syncFast(a,b+L);\ncurG+=dG;curE+=dE;curC=nC;\n', 'syncFast(a,b+L);\ncurG+=dG;curE+=dE;curC=nC;thNotifySpan(a,b+L);\n')
rep('syncFast(a,c+1);\ncurG+=dG;curE+=dE;curC=nC;\n', 'syncFast(a,c+1);\ncurG+=dG;curE+=dE;curC=nC;thNotifySpan(a,c+1);\n')
rep('syncFast(a,b+1);\ncurG+=dG;curE+=dE;curC=nC;\n', 'syncFast(a,b+1);\ncurG+=dG;curE+=dE;curC=nC;thNotifySpan(a,b+1);\n')
rep('if(verbose)fprintf(stderr,"rebuilds=%lld\\n",nRebuild);', 'if(verbose)fprintf(stderr,"rebuilds=%lld\\n",nRebuild);\nthReport();')
open(sys.argv[2], 'w').write(src)
