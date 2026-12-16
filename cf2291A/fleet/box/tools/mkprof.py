# make an instrumented copy of the readable v5 solver: cycle counters per move type/stage, scan extents,
# heat-bath probability mass beyond +-w (PMASS=1), displacement cap CAPW from schedule fraction CAPF0.
import sys,re
src=open(sys.argv[1]).read()
def rep(old,new,cnt=1):
    global src
    k=src.count(old)
    if k!=cnt: raise SystemExit(f"anchor count {k}!={cnt}: {old[:60]!r}")
    src=src.replace(old,new)
# globals
rep('#include <immintrin.h>\n','#include <immintrin.h>\n#include <x86intrin.h>\n'
 'static unsigned long long PA[8],PC[8][5],PN[8],prT=0,pt1=0,pt2=0,pt3=0;static double ncSum=0,ncMoves=0,ncSw=0,nSwM=0,lenH[5],oriH=0,callsH=0;static int prTy=2;\n'
 'static double stR=0,nomR=0,brkR=0,stL=0,nomL=0,brkL=0,nScal=0,nomScal=0,nHB=0;\n'
 'static double bindSucc=0,bindWin=0,bindEnd=0,bindPred=0,bindWinL=0,bindBeg=0;\n'
 'static const int NWB=8;static const int WB[NWB]={10,20,30,40,50,80,120,200};\n'
 'static double pmMove[20],pmOut[20][NWB],pmN[20];static double acD[3][20][NWB],acN[3][20];\n'
 'static int pmass=0,capW=0,pfOn=0,hotOn=0;static double hotA=0,hotB=0,hotN=0;static double capF0=0,elG=0;\n')
# per-iteration attribution at body:
rep('body:;\n','body:;\n{unsigned long long tn=__rdtsc();static long long prAcc=0;if(prT){PA[prTy]+=acc-prAcc;unsigned long long tt=tn-prT;PC[prTy][0]+=tt;PN[prTy]++;if(prTy==0&&pt1){PC[0][1]+=pt1-prT;if(pt2){PC[0][2]+=pt2-pt1;if(pt3){PC[0][3]+=pt3-pt2;PC[0][4]+=tn-pt3;}else PC[0][3]+=tn-pt2;}else PC[0][2]+=tn-pt1;}}prT=tn;prTy=2;pt1=pt2=pt3=0;prAcc=acc;}\n')
# skip-insertion branch type 3
rep('if(typ2<pHB&&lenSel==1&&useSkip&&(int)(r>>8&127)<skipRate){\n','if(typ2<pHB&&lenSel==1&&useSkip&&(int)(r>>8&127)<skipRate){prTy=3;\n')
rep('const int qmax=min(min(n,succMin-1),hi[x]);','const int qmax=min(min(n,succMin-1),(capW&&elG>=capF0)?min(hi[x],a+capW):hi[x]);')
rep('const int qmin=max(max(1,predMax+1),lo[x]);','const int qmin=max(max(1,predMax+1),(capW&&elG>=capF0)?max(lo[x],a-capW):lo[x]);')
rep('int h=cq[ch];int i,k;','int h=cq[ch];int i,k;{int eb=(int)(elG*20);if(eb>19)eb=19;int d=abs(h-a);acN[2][eb]++;for(int w=0;w<NWB;w++)if(d>WB[w])acD[2][eb][w]++;}')
# fast HB branch type 0
rep('if(fast&&typ2<pHB){\n','if(fast&&typ2<pHB){prTy=0;\n')
rep('int mSr=precOut[2],mSl=precOut[3],succMin=precOut[0],predMax=precOut[1],mSrR=precOut[4],mSlR=precOut[5];',
    'int mSr=precOut[2],mSl=precOut[3],succMin=precOut[0],predMax=precOut[1],mSrR=precOut[4],mSlR=precOut[5];if(pfOn){const char*r1=(const char*)(VT+lab[fN]*ST),*r2=(const char*)(V+lab[lN]*ST),*r3=(const char*)(VT+lab[lN]*ST),*r4=(const char*)(V+lab[fN]*ST);int q0=max(predMax,1),q1=min(succMin,n+1);for(int q=q0;q<=q1;q+=14){int L=pl[q]*4;__builtin_prefetch(r1+L);__builtin_prefetch(r2+L);if(pfOn>1&&len>1){__builtin_prefetch(r3+L);__builtin_prefetch(r4+L);}}}pt1=__rdtsc();nHB++;lenH[len==1?0:len<=3?1:len<=8?2:len<=16?3:4]++;')
rep('const float*rowT=VT+lab[f2]*ST,*row=V+lab[l2]*ST;\ndouble bV=baseV+iV-iCt;','const float*rowT=VT+lab[f2]*ST,*row=V+lab[l2]*ST;\ndouble bV=baseV+iV-iCt;if(ori==1)oriH++;')
rep('{int qmax=min(min(n,succMin-1),a+len-1+rSr);',
    '{int qmax=min(min(n,succMin-1),a+len-1+rSr);if(capW&&elG>=capF0)qmax=min(qmax,a+len-1+capW);if(ori==0){if(qmax==succMin-1)bindSucc++;else if(qmax==a+len-1+rSr)bindWin++;else bindEnd++;}')
rep('else if(simd&&hard&&qmax-qstart>=simdMin){double kk=bo*aP-bp*bO;filtInsR(qstart,qmax,len,rowT,row,bV+kk,aP,bO,overNow?1e300:slackB-iCt+kk,cut,nc);}',
    'else if(simd&&hard&&qmax-qstart>=simdMin){double kk=bo*aP-bp*bO;callsH++;int qb_=filtInsR(qstart,qmax,len,rowT,row,bV+kk,aP,bO,overNow?1e300:slackB-iCt+kk,cut,nc);stR+=qb_-qstart;nomR+=qmax-qstart+1;brkR+=(qb_<=qmax);}\nelse if(((qmax>=qstart)?(nScal++,nomScal+=qmax-qstart+1,0):0),false){}')
rep('{int qmin=max(predMax,a-1-rSl);','{int qmin=max(predMax,a-1-rSl);if(capW&&elG>=capF0)qmin=max(qmin,a-1-capW);if(ori==0){if(qmin==predMax)bindPred++;else if(qmin==a-1-rSl)bindWinL++;else bindBeg++;}')
rep('else if(simd&&hard&&qstart-qmin>=simdMin){double kk=bo*aP-bp*bO;filtInsL(qstart,qmin,len,rowT,row,bV+kk,aP,bO,overNow?1e300:slackB-iCt+kk,cut,nc,0);}',
    'else if(simd&&hard&&qstart-qmin>=simdMin){double kk=bo*aP-bp*bO;callsH++;int qb_=filtInsL(qstart,qmin,len,rowT,row,bV+kk,aP,bO,overNow?1e300:slackB-iCt+kk,cut,nc,0);stL+=qstart-qb_;nomL+=qstart-qmin+1;brkL+=(qb_>=qmin);}\nelse if(((qstart>=qmin)?(nScal++,nomScal+=qstart-qmin+1,0):0),false){}')
rep('if(nc==0)continue;\nint ch=sampleHB(nc,invTc,simd);\nif(ch<0)continue;\nint q=cq[ch],ori=ch>=ncO0;',
    'pt2=__rdtsc();ncSum+=nc;ncMoves++;\nif(nc==0)continue;\n'
    'if(pmass){int eb=(int)(elG*20);if(eb>19)eb=19;double mx=0;for(int c=0;c<nc;c++)if(cF[c]>mx)mx=cF[c];double tot=exp(-mx*invTc),mv=0,ou[NWB]={0};'
    'for(int c=0;c<nc;c++){double w=exp((cF[c]-mx)*invTc);tot+=w;mv+=w;int q=cq[c];int d=q>=a+len?q+1-len-a:(q<=a-2?q+1-a:0);d=abs(d);for(int k=0;k<NWB;k++)if(d>WB[k])ou[k]+=w;}'
    'pmN[eb]++;pmMove[eb]+=mv/tot;for(int k=0;k<NWB;k++)pmOut[eb][k]+=ou[k]/tot;}\n'
    'int ch=sampleHB(nc,invTc,simd);pt3=__rdtsc();\nif(ch<0)continue;\nint q=cq[ch],ori=ch>=ncO0;'
    '{int eb=(int)(elG*20);if(eb>19)eb=19;int d=q>=a+len?q+1-len-a:(q<=a-2?q+1-a:0);d=abs(d);acN[0][eb]++;for(int w=0;w<NWB;w++)if(d>WB[w])acD[0][eb][w]++;}')
# non-fast HB type 4
rep('if(typ2<pHB){\nint len=lenSel;\nint a=startAt(len);\nint D=n;','if(typ2<pHB){prTy=4;\nint len=lenSel;\nint a=startAt(len);\nint D=n;')
# swap HB type 1
rep('if(typ2<pHB+pHS){\n','if(typ2<pHB+pHS){prTy=1;\n')
rep('if(typ<pNb&&KN>0){\n','if(typ<pNb&&KN>0){prTy=5;\n')
rep('int la=1+(int)(r&3);if(la==4)la=1;r>>=2;\nint lb;if(la>=n)continue;','prTy=6;int la=1+(int)(r&3);if(la==4)la=1;r>>=2;\nint lb;if(la>=n)continue;')
rep('int bhi=min(min(n,succMin-1),a+min(sr[a],D)),blo=max(max(1,predMax+1),a-min(sl[a],D));',
    'int bhi=min(min(n,succMin-1),a+min(sr[a],D)),blo=max(max(1,predMax+1),a-min(sl[a],D));if(capW&&elG>=capF0){bhi=min(bhi,a+capW);blo=max(blo,a-capW);}')
rep('acc++;\nint b=cq[ch],y=p[b];\np[a]=y;p[b]=x;','acc++;\nint b=cq[ch],y=p[b];{int eb=(int)(elG*20);if(eb>19)eb=19;int d=abs(b-a);acN[1][eb]++;for(int w=0;w<NWB;w++)if(d>WB[w])acD[1][eb][w]++;}\np[a]=y;p[b]=x;')
# el tracking: el computed in housekeeping block
rep('double el=maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR;','double el=maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR;elG=el<0?0:el;')
# env
rep('bool verbose=getenv("VERB")!=nullptr;','bool verbose=getenv("VERB")!=nullptr;pmass=getenv("PMASS")?atoi(getenv("PMASS")):0;capW=getenv("CAPW")?atoi(getenv("CAPW")):0;pfOn=getenv("PF")?atoi(getenv("PF")):0;hotOn=getenv("HOT")?atoi(getenv("HOT")):0;capF0=getenv("CAPF0")?atof(getenv("CAPF0")):0;')
# report at end (before the iters= verbose line)
rep('if(verbose)fprintf(stderr,"iters=%lld acc=%lld best=%.6f pts=%.6f feasible=%d\\n"',
 'if(getenv("PROF")){FILE*fo=stderr;const char*nm[8]={"HBins","HBswap","othSwRvCy","skipIns","HBslow","nbrMetro","blkXchg","?"};unsigned long long tot=0;for(int t=0;t<8;t++)tot+=PC[t][0];'
 'fprintf(fo,"PROF iters=%lld acc=%lld\\n",iters,acc);'
 'for(int t=0;t<8;t++)if(PN[t])fprintf(fo,"PROF type %-9s n=%llu share_n=%.3f cyc/move=%.0f share_cyc=%.3f acc=%.5f acc/Mcyc=%.1f\\n",nm[t],PN[t],(double)PN[t]/(double)iters,(double)PC[t][0]/PN[t],(double)PC[t][0]/tot,(double)PA[t]/PN[t],1e6*(double)PA[t]/PC[t][0]);'
 'if(PN[0])fprintf(fo,"PROF HBins stages cyc/move: prep=%.0f scan=%.0f sample=%.0f update=%.0f | survivors/move=%.1f\\n",(double)PC[0][1]/PN[0],(double)PC[0][2]/PN[0],(double)PC[0][3]/PN[0],(double)PC[0][4]/PN[0],ncSum/ncMoves);'
 'if(nHB)fprintf(fo,"PROF HBins per move: simd scanned R=%.1f (nominal %.1f, broke %.3f) L=%.1f (nominal %.1f, broke %.3f) scalar ranges %.2f/move nominal %.1f\\n",stR/nHB,nomR/nHB,brkR/nHB,stL/nHB,nomL/nHB,brkL/nHB,nScal/nHB,nomScal/nHB);'
 'if(nHB)fprintf(fo,"PROF HBins len1 %.3f len2-3 %.3f len4-8 %.3f len9-16 %.3f len17+ %.3f | ori1 passes/move %.3f simd calls/move %.3f\\n",lenH[0]/nHB,lenH[1]/nHB,lenH[2]/nHB,lenH[3]/nHB,lenH[4]/nHB,oriH/nHB,callsH/nHB);'
 'if(nHB)fprintf(fo,"PROF HBins right bound by: succ %.3f ownwin %.3f end %.3f | left bound by: pred %.3f ownwin %.3f begin %.3f\\n",bindSucc/nHB,bindWin/nHB,bindEnd/nHB,bindPred/nHB,bindWinL/nHB,bindBeg/nHB);'
 'for(int s=0;s<3;s++){fprintf(fo,"PROF accepted-disp>w type%d:",s);for(int k=0;k<NWB;k++){double a=0,b=0;for(int e=0;e<20;e++){a+=acD[s][e][k];b+=acN[s][e];}fprintf(fo," >%d:%.4f",WB[k],b>0?a/b:0);}fprintf(fo,"\\n");}'
 'for(int e=0;e<20;e++){fprintf(fo,"PROF el=%.2f acc HBins n=%.0f",e*0.05,acN[0][e]);for(int k=0;k<NWB;k++)fprintf(fo," >%d:%.4f",WB[k],acN[0][e]>0?acD[0][e][k]/acN[0][e]:0);'
 'if(pmass&&pmN[e]>0){fprintf(fo," | Pmove=%.4f massOut/move:",pmMove[e]/pmN[e]);for(int k=0;k<NWB;k++)fprintf(fo," >%d:%.4f",WB[k],pmOut[e][k]/pmMove[e]);}fprintf(fo,"\\n");}'
 'for(int e=0;e<20;e++){fprintf(fo,"PROF el=%.2f acc HBswap n=%.0f",e*0.05,acN[1][e]);for(int k=0;k<NWB;k++)fprintf(fo," >%d:%.4f",WB[k],acN[1][e]>0?acD[1][e][k]/acN[1][e]:0);fprintf(fo,"\\n");}}\n'
 'if(verbose)fprintf(stderr,"iters=%lld acc=%lld best=%.6f pts=%.6f feasible=%d\\n"')
rep('int nc=0,ncO0=0;double cut=-14.0*T;\nfor(int ori=0;ori<2;ori++){','int nc=0,ncO0=0;double cut=-14.0*T;int hotRep=0;unsigned long long hotT0=__rdtsc();\nhotAgain:;\nfor(int ori=0;ori<2;ori++){')
rep('pt2=__rdtsc();ncSum+=nc;ncMoves++;','pt2=__rdtsc();if(hotOn&&hotRep==0&&(iters&31)==0){hotRep=1;hotA+=pt2-hotT0;nc=0;ncO0=0;hotT0=__rdtsc();goto hotAgain;}if(hotRep==1){hotB+=pt2-hotT0;hotN++;hotRep=2;}ncSum+=nc;ncMoves++;')
src=src.replace('if(nHB)fprintf(fo,"PROF HBins len1','if(hotN)fprintf(fo,"PROF HOT scan cold=%.0f hot=%.0f cyc/move (n=%.0f)\\n",hotA/hotN,hotB/hotN,hotN);\nif(nHB)fprintf(fo,"PROF HBins len1',1)
open(sys.argv[2],'w').write(src)
print("ok")
