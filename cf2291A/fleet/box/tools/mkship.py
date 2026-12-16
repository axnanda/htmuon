# ship patch on the readable v5 (sol_merge_full.cpp @96d86d8): "union" heat-bath moves.
# A short block move (len<=3 after tournament/pickCut, fast mode) samples once from the union of the insertion positions of the
# blocks of length 1, 2 and 3 starting at the same position (no reversed orientation inside union moves). It is counted as
# Lto proposals for the acceptance-rate controller and the short/long statistics. UNION=0 gives v5 exactly.
import sys
src=open(sys.argv[1]).read()
def rep(old,new,cnt=1):
    global src
    k=src.count(old)
    if k!=cnt: raise SystemExit(f"anchor count {k}!={cnt}: {old[:70]!r}")
    src=src.replace(old,new)
rep('// sol_merge: ','// sol_box: sol_merge v5 + union moves (lengths 1..3 at one start, one heat-bath sample); sol_merge: ')
rep('static int cq[4*MAXN+16];static char cOri[4*MAXN+16];static double cF[4*MAXN+16],','static int cq[8*MAXN+16];static char cOri[4*MAXN+16];static double cF[8*MAXN+16],')
rep('bool verbose=getenv("VERB")!=nullptr;','bool verbose=getenv("VERB")!=nullptr;const int unionOn=getenv("UNION")?atoi(getenv("UNION")):1;ll virt=0;')
rep('if(adIt<0||iters<adIt){adIt=iters;adAcc=acc;Tad=T0c;}\nelse if(iters-adIt>=adWin){\ndouble rate=(double)(acc-adAcc)/(double)(iters-adIt);',
    'if(adIt<0||iters+virt<adIt){adIt=iters+virt;adAcc=acc;Tad=T0c;}\nelse if(iters+virt-adIt>=adWin){\ndouble rate=(double)(acc-adAcc)/(double)(iters+virt-adIt);')
rep('Tad*=exp(st);adIt=iters;adAcc=acc;','Tad*=exp(st);adIt=iters+virt;adAcc=acc;')
CUT='-cutK*T' if 'int nc=0,ncO0=0;double cut=-cutK*T;' in src else '-14.0*T'
rep('''pickCut(a,len);lsP[len>3]++;
int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
precBounds(a,len);
int mSr=precOut[2],mSl=precOut[3],succMin=precOut[0],predMax=precOut[1],mSrR=precOut[4],mSlR=precOut[5];
double POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a];
double aP=PPS*invB,bO=POS*invB;
double baseV=(double)V[lab[prevN]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1];
bool overNow=curC>Bw;double penCur=penOf(curC);
double slackB=(double)(Bw-curC)*invB;
int nc=0,ncO0=0;double cut=-14.0*T;
for(int ori=0;ori<2;ori++){'''.replace('-14.0*T',CUT),'''pickCut(a,len);lsP[len>3]++;
bool overNow=curC>Bw;
double slackB=(double)(Bw-curC)*invB;
int nc=0,ncO0=0;double cut=-14.0*T;
// union move: lengths 1..Lto at start a, one sample over all their positions; counts as Lto proposals
int Lfrom=len,Lto=len,segS[4],segO[4];
if(unionOn&&len<=3){Lfrom=1;Lto=min(3,n-a+1);lsP[0]+=Lto-1;virt+=Lto-1;}
for(int L=Lfrom;L<=Lto;L++){len=L;segS[L-Lfrom]=nc;
int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
precBounds(a,len);
int mSr=precOut[2],mSl=precOut[3],succMin=precOut[0],predMax=precOut[1],mSrR=precOut[4],mSlR=precOut[5];
double POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a];
double aP=PPS*invB,bO=POS*invB;
double baseV=(double)V[lab[prevN]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1];
for(int ori=0;ori<2;ori++){'''.replace('-14.0*T',CUT))
rep('if(ori==1){\nncO0=nc;\nif(len==1||len>revMax)break;','if(ori==1){\nncO0=nc;\nif(len==1||len>revMax||Lfrom<Lto)break;')
rep('''if(nc==0)continue;
int ch=sampleHB(nc,invTc,simd);
if(ch<0)continue;
int q=cq[ch],ori=ch>=ncO0;''','''segO[L-Lfrom]=ncO0;}
if(nc==0)continue;
int ch=sampleHB(nc,invTc,simd);
if(ch<0)continue;
{int L=Lto;while(L>Lfrom&&segS[L-Lfrom]>ch)L--;len=L;ncO0=segO[L-Lfrom];}
int q=cq[ch],ori=ch>=ncO0;''')
open(sys.argv[2],'w').write(src)
print("ok")
