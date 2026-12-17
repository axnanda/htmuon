#!/usr/bin/env python3
"""mksoft.py SRC DST: soft RAW windows with an annealed penalty (env SOFT=1), on top of the env-knob experiment build.
Precedence stays hard (sl/sr use precedence-only propagated bounds during the soft phase); evaluateOrder always uses the
true bounds; the record (CB) only takes orders with zero window violation and cost<=B. Soft phase: fast insertion
heat-bath only (scalar scan with exact member + shift penalty terms, no reversal); other move types skipped.
Schedule: w = 0 for el<SE0, geometric SW0*base -> SW1*base on [SE0,SE1], then x10 per 0.05 el until violations are 0;
at SE2 fall back to the best feasible order. Env: SOFT SE0 SE1 SE2 SW0 SW1 SOFTLOG."""
import sys
s = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global s
    assert s.count(old) == cnt, (old[:80], s.count(old))
    s = s.replace(old, new)
# globals
rep('static double RW=0.002;', 'static double RW=0.002;static int rlo[MAXN+2],rhi[MAXN+2],tlo[MAXN+2],thi[MAXN+2],plo[MAXN+2],phi[MAXN+2];static long long curViol=0;static bool softOn=false;\n'
    'static inline int vioA(int u,int x){int l=rlo[u],h=rhi[u];return (l>x?l-x:0)+(x>h?x-h:0);}')
# evaluateOrder on true bounds
rep('if(u<0||u>=n||loc[u]||k<lo[u]||k>hi[u])return false;', 'if(u<0||u>=n||loc[u]||k<tlo[u]||k>thi[u])return false;')
# record only feasible
rep('#define CB if(curC<=B){', '#define CB if(curC<=B&&curViol==0){')
# raw windows
rep('for(int i=0;i<n;i++){lo[i]=(int)readInt();hi[i]=(int)readInt();}', 'for(int i=0;i<n;i++){lo[i]=(int)readInt();hi[i]=(int)readInt();rlo[i]=lo[i];rhi[i]=hi[i];}')
# precedence-only bounds before propagation, true bounds after
old = 'for(int t=0;t<n;t++){int v=topo[t];lo[v]=max(lo[v],(int)anc[v].count()+1);'
rep(old, 'for(int i=0;i<n;i++){plo[i]=1;phi[i]=n;}for(int t=0;t<n;t++){int v=topo[t];plo[v]=max(plo[v],(int)anc[v].count()+1);for(int u:rp0[v])plo[v]=max(plo[v],plo[u]+1);}'
         'for(int t=n-1;t>=0;t--){int u=topo[t];phi[u]=min(phi[u],n-(int)reach[u].count());for(int v:rs0[u])phi[u]=min(phi[u],phi[v]-1);}\n' + old)
old = 'for(int t=n-1;t>=0;t--){int u=topo[t];hi[u]=min(hi[u],n-(int)reach[u].count());for(int v:rs0[u])hi[u]=min(hi[u],hi[v]-1);}'
rep(old, old + 'for(int i=0;i<n;i++){tlo[i]=lo[i];thi[i]=hi[i];}')
# soft control in the periodic block (before the harvest trigger)
old = 'if(n>=200&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);'
ctl = ('if(SOFTE&&!softDone){'
       'if(!softOn){softOn=true;for(int i=0;i<n;i++){lo[i]=plo[i];hi[i]=phi[i];}rebuildAll();invQG=1.0/(Qsum+curG+1e-6);{rebuildV();PF}curViol=0;for(int x=1;x<=n;x++)curViol+=vioA(p[x],x);}'
       'wPen=el<SE0?0.0:SW0*base*pow(SW1/SW0,min(1.0,(el-SE0)/(SE1-SE0)));if(el>=SE1)wPen*=pow(10.0,(el-SE1)/0.05);'
       'if(SOFTLOG&&(int)(el*40)!=sLogL){sLogL=(int)(el*40);fprintf(stderr,"soft el %.3f viol %lld score %.6f T %.3g w %.3g\\n",el,curViol,scoreOf(curG,curE,curC),T,wPen);}'
       'if((el>=SEH&&curViol==0)||el>=SE2){softOn=false;softDone=true;sElHard=el;for(int i=0;i<n;i++){lo[i]=tlo[i];hi[i]=thi[i];}'
       'if(curViol>0){sFallback=1;if(haveBest)memcpy(p,bestP,sizeof(int)*(n+2));else memcpy(p,startP,sizeof(int)*(n+2));}'
       'rebuildAll();invQG=1.0/(Qsum+curG+1e-6);{rebuildV();PF}curViol=0;'
       'if(SOFTLOG)fprintf(stderr,"soft->hard at el %.3f fallback %d score %.6f best %.6f\\n",el,sFallback,scoreOf(curG,curE,curC),bestF);}}\n')
rep(old, ctl + old)
# env + state before the main loop
old = 'for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}'
rep(old, old + 'const bool SOFTE=EV("SOFT",0)>0;const double SE0=EV("SE0",0.05),SE1=EV("SE1",0.5),SE2=EV("SE2",0.65),SW0=EV("SW0",0.01),SW1=EV("SW1",10.0);'
         'const bool SOFTLOG=EV("SOFTLOG",0)>0;const double SEH=EV("SEH",SE1);const bool SOFTPX=EV("SOFTP",0)>0;bool softDone=false;double wPen=0,sElHard=-1;int sFallback=0,sLogL=-1;static int sOff[64],sLo[64],sHi[64];')
# soft phase: insertion only
rep('int typ2=(int)rnk(100);', 'int typ2=(int)rnk(100);if(softOn){if(!fast)continue;typ2=0;}')
# soft scan in the fast insertion branch
old = 'int nc=0,ncO0=0;double cut=-cutK*T;\nfor(int ori=0;ori<2;ori++){\nint f2=fN,l2=lN;double iV=0,iCt=0;'
assert s.count(old) == 1, 'fast ori anchor'
scan = ('int nc=0,ncO0=0;double cut=-cutK*T;\n'
        'if(softOn&&(wPen>0||SOFTPX)){int mk_=0;for(int t=0;t<len&&mk_<64;t++){int u=p[a+t];if(rlo[u]>1||rhi[u]<n){sOff[mk_]=a+t;sLo[mk_]=rlo[u];sHi[mk_]=rhi[u];mk_++;}}\n'
        'auto vI=[&](int l_,int h_,int x){return (l_>x?l_-x:0)+(x>h_?x-h_:0);};int mem0=0;for(int k2=0;k2<mk_;k2++)mem0+=vI(sLo[k2],sHi[k2],sOff[k2]);\n'
        'const float*rowT=VT+lab[fN]*ST,*row=V+lab[lN]*ST;\n'
        '{int qmax=min(min(n,succMin-1),a+len-1+mSr);double bo=POd[a+len],bp=PPd[a+len];int sh=0;\n'
        'for(int q=a+len;q<=qmax;q++){if(sl[q]<len)break;{int y=p[q];sh+=vI(rlo[y],rhi[y],q-len)-vI(rlo[y],rhi[y],q);}\n'
        'int d=q-(a+len-1),mem=0;for(int k2=0;k2<mk_;k2++)mem+=vI(sLo[k2],sHi[k2],sOff[k2]+d);\n'
        'double ct=(POd[q+1]-bo)*aP-(PPd[q+1]-bp)*bO;if(ct>slackB&&!overNow)continue;\n'
        'double dF=baseV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct-wPen*(double)(sh+mem-mem0);if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}}}\n'
        '{int qmin=max(predMax,a-1-mSl);double bo=POd[a],bp=PPd[a];int sh=0;\n'
        'for(int q=a-2;q>=qmin;q--){if(sr[q+1]<len)break;{int y=p[q+1];sh+=vI(rlo[y],rhi[y],q+1+len)-vI(rlo[y],rhi[y],q+1);}\n'
        'int d=q+1-a,mem=0;for(int k2=0;k2<mk_;k2++)mem+=vI(sLo[k2],sHi[k2],sOff[k2]+d);\n'
        'double ct=(bp-PPd[q+1])*bO-(bo-POd[q+1])*aP;if(ct>slackB&&!overNow)continue;\n'
        'double dF=baseV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct-wPen*(double)(sh+mem-mem0);if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}}}\n'
        'ncO0=nc;}else\n'
        'for(int ori=0;ori<2;ori++){\nint f2=fN,l2=lN;double iV=0,iCt=0;')
s = s.replace(old, scan)
# violation bookkeeping on apply (fast branch only)
old = 'acc++;lsA[len>3]++;\nif(q>=a+len){rotate(p+a,p+a+len,p+q+1);int cnt=q-a-len;\nmemmove(eS+a,eS+a+len,sizeof(float)*cnt);memmove(eR+a,eR+a+len,sizeof(float)*cnt);memmove(eV+a,eV+a+len'
rep(old, old.replace('acc++;lsA[len>3]++;\n', 'acc++;lsA[len>3]++;long long vO_=0;if(softOn)for(int x=i;x<k;x++)vO_+=vioA(p[x],x);\n'))
rep('double newG=0,newE=0;', 'if(softOn){long long vN_=0;for(int x=i;x<k;x++)vN_+=vioA(p[x],x);curViol+=vN_-vO_;}double newG=0,newE=0;')
# keep the linearised (fast) path on during the soft phase (sparse instances start below the 8000 threshold)
rep('{bool nf=n>=fastN&&Qsum+curG>(fast?6000.0:8000.0);', '{bool nf=n>=fastN&&(softOn||Qsum+curG>(fast?6000.0:8000.0));')
rep('if(!softOn){softOn=true;', 'if(!softOn){softOn=true;if(n>=fastN&&!fast){fast=true;}')
# end-of-run diagnostics
old = 'int*outP=haveBest?bestP:minCP;'
rep(old, 'if(SOFTE&&SOFTLOG)fprintf(stderr,"soft end: hard at el %.3f fallback %d iters %lld\\n",sElHard,sFallback,iters);' + old)
open(sys.argv[2], 'w').write(s)
print('ok', len(s))
