# union move: one heat-bath over block lengths 1..UL starting at the same a (shares prep, sampling and loop overhead);
# counted as k virtual proposals for the acceptance-rate controller and the short/long statistics. UNION=0 -> v5 exactly.
import sys
src=open(sys.argv[1]).read()
def rep(old,new,cnt=1):
    global src
    k=src.count(old)
    if k!=cnt: raise SystemExit(f"anchor count {k}!={cnt}: {old[:70]!r}")
    src=src.replace(old,new)
rep('bool verbose=getenv("VERB")!=nullptr;','bool verbose=getenv("VERB")!=nullptr;const int unionOn=getenv("UNION")?atoi(getenv("UNION")):0;const int unL=getenv("UL")?atoi(getenv("UL")):3;const int unSkip=getenv("UNSKIP")?atoi(getenv("UNSKIP")):0;const int fuseOn=getenv("FUSE")?atoi(getenv("FUSE")):0;const int unRev=getenv("UNREV")?atoi(getenv("UNREV")):1;ll virt=0;')
import os
D=os.path.dirname(os.path.abspath(__file__))
rep('static int cq[4*MAXN+16];static char cOri[4*MAXN+16];static double cF[4*MAXN+16],','static int cq[16*MAXN+16];static char cOri[4*MAXN+16];static double cF[16*MAXN+16],')
rep('static inline int sampleHB(int nc,double invT,bool simd){',open(D+'/fuse_kernels.txt').read()+'static inline int sampleHB(int nc,double invT,bool simd){')
# controller counts virtual proposals
rep('if(adIt<0||iters<adIt){adIt=iters;adAcc=acc;Tad=T0c;}\nelse if(iters-adIt>=adWin){\ndouble rate=(double)(acc-adAcc)/(double)(iters-adIt);',
    'if(adIt<0||iters+virt<adIt){adIt=iters+virt;adAcc=acc;Tad=T0c;}\nelse if(iters+virt-adIt>=adWin){\ndouble rate=(double)(acc-adAcc)/(double)(iters+virt-adIt);')
rep('Tad*=exp(st);adIt=iters;adAcc=acc;','Tad*=exp(st);adIt=iters+virt;adAcc=acc;')
# fast HB branch: hoist state-wide values, loop over L
old_head='''pickCut(a,len);lsP[len>3]++;
int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
precBounds(a,len);
int mSr=precOut[2],mSl=precOut[3],succMin=precOut[0],predMax=precOut[1],mSrR=precOut[4],mSlR=precOut[5];
double POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a];
double aP=PPS*invB,bO=POS*invB;
double baseV=(double)V[lab[prevN]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1];
bool overNow=curC>Bw;double penCur=penOf(curC);
double slackB=(double)(Bw-curC)*invB;
int nc=0,ncO0=0;double cut=-14.0*T;
for(int ori=0;ori<2;ori++){'''
new_head='''pickCut(a,len);lsP[len>3]++;
if(unionOn&&unSkip>1&&len<=unL&&rnk(unSkip)!=0){lsP[0]--;virt--;continue;}
bool overNow=curC>Bw;double penCur=penOf(curC);(void)penCur;
double slackB=(double)(Bw-curC)*invB;
int nc=0,ncO0=0;double cut=-14.0*T;
int Lfrom=len,Lto=len;int segS[34],segO[34];
if(unionOn&&len<=unL){Lfrom=1;Lto=min(unL,n-a+1);lsP[0]+=Lto-Lfrom;virt+=Lto-Lfrom;}
for(int L=Lfrom;L<=Lto;L++){len=L;segS[L]=nc;
int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
precBounds(a,len);
int mSr=precOut[2],mSl=precOut[3],succMin=precOut[0],predMax=precOut[1],mSrR=precOut[4],mSlR=precOut[5];
double POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a];
double aP=PPS*invB,bO=POS*invB;
double baseV=(double)V[lab[prevN]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1];
for(int ori=0;ori<2;ori++){'''
rep(old_head,new_head)
rep('''if(nc==0)continue;
int ch=sampleHB(nc,invTc,simd);
if(ch<0)continue;
int q=cq[ch],ori=ch>=ncO0;''','''segO[L]=ncO0;}
if(nc==0)continue;
int ch=sampleHB(nc,invTc,simd);
if(ch<0)continue;
{int L=Lto;while(L>Lfrom&&segS[L]>ch)L--;len=L;ncO0=segO[L];}
int q=cq[ch],ori=ch>=ncO0;''')
rep('for(int L=Lfrom;L<=Lto;L++){len=L;segS[L]=nc;',open(D+'/fuse_block.txt').read()+'for(int L=Lfrom;L<=Lto;L++){len=L;segS[L]=nc;')
rep('if(verbose)fprintf(stderr,"iters=%lld acc=%lld best=%.6f','if(verbose)fprintf(stderr,"virt=%lld\\n",virt);\nif(verbose)fprintf(stderr,"iters=%lld acc=%lld best=%.6f')
rep('if(ori==1){\nncO0=nc;\nif(len==1||len>revMax)break;','if(ori==1){\nncO0=nc;\nif(len==1||len>(Lfrom<Lto&&!unRev?1:revMax))break;')
open(sys.argv[2],'w').write(src)
print("ok")
