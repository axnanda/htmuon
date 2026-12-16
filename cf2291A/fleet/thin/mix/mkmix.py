#!/usr/bin/env python3
# mkmix.py SRC OUT : sol_merge_full.cpp (v3) + study knobs, all env-gated (unset = byte-identical behaviour):
#   TDUMP=file    write the controller's T/base trajectory: mean log(Tad/base) in 64 equal schedule bins (pre-quench)
#   TREPLAY=file  N>=200 (ada): replace the controller output by the dumped trajectory (log-linear between bin centres);
#                 the final quench (x qM for el > 1-qF) and the best-order restore are applied as usual
#   AOUT=file     per schedule bin: iterations and accepted moves (64 lines)
#   TFREQL=v      pickCut frequency (percent) after el >= MIXES (TFREQ before)
#   MIXE=w1,w23,wL,wS,wX  move-type weights (heat-bath insertion len1 / len2-3 / long draw / heat-bath swap / exact moves),
#                 applied to the base probabilities and renormalised; MIXL=... weights after el >= MIXES (two-phase)
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old); assert c == cnt, (old[:80], c); src = src.replace(old, new)
rep('int main(int argc,char**argv){',
    'static double tdS[64],tdN[64],trV[64];static bool trOn=false;static long long aIt[64],aAc[64],aLastIt=0,aLastAcc=0,mxCnt[5];\n'
    'int main(int argc,char**argv){')
# mix block after the mid gate settles pHB/pHS (pLq already declared)
rep('if(getenv("A0"))adA0=atof(getenv("A0"));',
    'bool mixOn=false,mixLate=false;double mixES=1.0,mwE[5]={1,1,1,1,1},mwL[5]={1,1,1,1,1};int mThrHB=0,mThrHBS=0,pLqM=pLq,mThr1=32;\n'
    'auto rdW=[&](const char*k,double*w){const char*s=getenv(k);if(!s)return false;for(int i=0;i<5;i++){w[i]=atof(s);s=strchr(s,\',\');if(!s)break;s++;}return true;};\n'
    'if(rdW("MIXE",mwE)){mixOn=true;for(int i=0;i<5;i++)mwL[i]=mwE[i];}\n'
    'if(rdW("MIXL",mwL))mixOn=true;\n'
    'if(getenv("MIXES"))mixES=atof(getenv("MIXES"));\n'    'int tfE=tryFreq,tfL=getenv("TFREQL")?atoi(getenv("TFREQL")):-1;\n'
    'auto mixUpd=[&](){if(!mixOn)return;const double*w=mixLate?mwL:mwE;\n'
    'double q=pLq/512.0,PH=pHB/100.0,PS=pHS/100.0,PX=max(0.0,1.0-PH-PS);\n'
    'double a1=PH*(1-q)/2*w[0],a23=PH*(1-q)/2*w[1],aL=PH*q*w[2],aS=PS*w[3],aX=PX*w[4],Z=a1+a23+aL+aS+aX;\n'
    'mThrHB=(int)(10000*(a1+a23+aL)/Z+0.5);mThrHBS=(int)(10000*(a1+a23+aL+aS)/Z+0.5);\n'
    'pLqM=a1+a23+aL>0?(int)(512*aL/(a1+a23+aL)+0.5):0;mThr1=a1+a23>0?(int)(64*a1/(a1+a23)+0.5):32;};\n'
    'mixUpd();\n'
    'const char*tdF=getenv("TDUMP"),*aoF=getenv("AOUT");\n'
    'if(getenv("TREPLAY")){FILE*f=fopen(getenv("TREPLAY"),"r");if(f){int k=0;while(k<64&&fscanf(f,"%lf",&trV[k])==1)k++;fclose(f);trOn=k==64;}if(!trOn)fprintf(stderr,"TREPLAY unreadable\\n");}\n'
    'if(getenv("A0"))adA0=atof(getenv("A0"));')
# per-bin acceptance + phase switch, right after the restart block of the controller
rep('if(gS&&(int)(el*200)!=lastEma){',
    '{int b=el<0?0:el>=1?63:(int)(el*64);aIt[b]+=iters-aLastIt;aAc[b]+=acc-aLastAcc;aLastIt=iters;aLastAcc=acc;}\n'
    'if((mixOn||tfL>=0)&&(el>=mixES)!=mixLate){mixLate=el>=mixES;mixUpd();if(tfL>=0)tryFreq=mixLate?tfL:tfE;}\n'
    'if(gS&&(int)(el*200)!=lastEma){')
rep('if(Tad>thi)Tad=thi;if(Tad<tlo)Tad=tlo;\nT=Tad;\n',
    'if(Tad>thi)Tad=thi;if(Tad<tlo)Tad=tlo;\n'
    'if(trOn){double x=el*64-0.5;int k=(int)floor(x);if(k<0)k=0;if(k>62)k=62;double fr=x-k;if(fr<0)fr=0;if(fr>1)fr=1;Tad=base*exp(trV[k]*(1-fr)+trV[k+1]*fr);}\n'
    'if(tdF){int b=el<0?0:el>=1?63:(int)(el*64);tdS[b]+=log(Tad/base);tdN[b]++;}\n'
    'T=Tad;\n')
rep('pLq=(int)(pLq0*f+0.5);if(pLq<1)pLq=1;\n', 'pLq=(int)(pLq0*f+0.5);if(pLq<1)pLq=1;mixUpd();\n')
rep('fqDone=false;pLq=pLq0;for(int t=0;t<2;t++)lsEP[t]=lsEA[t]=0;\n', 'fqDone=false;pLq=pLq0;mixUpd();for(int t=0;t<2;t++)lsEP[t]=lsEA[t]=0;\n')
# selection
rep('int typ2=(int)rnk(100);\n', 'int typ2=(int)rnk(mixOn?10000:100);if(mixOn)typ2=typ2<mThrHB?0:typ2<mThrHBS?pHB:100;\n')
rep('int lenSel=1+(int)(r&3);if(lenSel==4)lenSel=1;\n',
    'int lenSel=1+(int)(r&3);if(lenSel==4)lenSel=1;if(mixOn){int u6=(int)((r&3)|((r>>4&15)<<2));lenSel=u6<mThr1?1:2+(u6&1);}bool tkL=false;\n')
rep('const bool tk=lenMax>3&&(int)(r>>23&511)<pLq;', 'const bool tk=lenMax>3&&(int)(r>>23&511)<(mixOn?pLqM:pLq);tkL=tk;')
rep('if(lenSel>n-1)lenSel=1;\n', 'if(lenSel>n-1)lenSel=1;\nmxCnt[typ2<pHB?(tkL?2:lenSel==1?0:1):typ2<pHB+pHS?3:4]++;\n')
# outputs
rep('if(verbose)fprintf(stderr,"rebuilds=%lld\\n",nRebuild);',
    'if(verbose)fprintf(stderr,"rebuilds=%lld\\n",nRebuild);\n'
    'if(verbose){long long t=0;for(int i=0;i<5;i++)t+=mxCnt[i];fprintf(stderr,"MIX sel len1 %.4f len23 %.4f long %.4f swap %.4f exact %.4f (mixOn=%d thr %d %d pLqM %d thr1 %d)\\n",mxCnt[0]/(double)t,mxCnt[1]/(double)t,mxCnt[2]/(double)t,mxCnt[3]/(double)t,mxCnt[4]/(double)t,(int)mixOn,mThrHB,mThrHBS,pLqM,mThr1);}\n'
    'if(tdF){FILE*f=fopen(tdF,"w");if(f){double v[64];int lastb=-1;for(int b=0;b<64;b++)if(tdN[b]>0){v[b]=tdS[b]/tdN[b];if(lastb<0)for(int c=0;c<b;c++)v[c]=v[b];lastb=b;}else if(lastb>=0)v[b]=v[lastb];if(lastb<0)for(int b=0;b<64;b++)v[b]=log(0.2);for(int b=0;b<64;b++)fprintf(f,"%.9f\\n",v[b]);fclose(f);}}\n'
    'if(aoF){FILE*f=fopen(aoF,"w");if(f){for(int b=0;b<64;b++)fprintf(f,"%lld %lld\\n",aIt[b],aAc[b]);fclose(f);}}')
open(sys.argv[2], 'w').write(src)
