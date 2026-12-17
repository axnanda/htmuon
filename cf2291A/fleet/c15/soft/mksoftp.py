#!/usr/bin/env python3
"""mksoftp.py SRC DST: on top of mksoft.py output, optional soft PRECEDENCE (env SOFTP=1, weight SPF x window weight).
During the soft phase lo/hi = [1,n] (no blocking at all); violated reduced precedence pairs are penalised with
wPen*SPF per pair; the scan range is the whole chain; record and hard switch require both violation counts = 0."""
import sys
s = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global s
    assert s.count(old) == cnt, (old[:90], s.count(old))
    s = s.replace(old, new)
rep('static long long curViol=0;', 'static long long curViol=0,curViolP=0;static int evC[MAXN+4];')
rep('#define CB if(curC<=B&&curViol==0){', '#define CB if(curC<=B&&curViol==0&&curViolP==0){')
# env
rep('const bool SOFTLOG=EV("SOFTLOG",0)>0;', 'const bool SOFTLOG=EV("SOFTLOG",0)>0;const bool SOFTP=EV("SOFTP",0)>0;const double SPF=EV("SPF",10.0);'
    'auto vpR=[&](int i0,int k0){long long c=0;for(int x=i0;x<k0;x++){int u=p[x];for(int s2:succ[u])if(pos[s2]<x)c++;for(int r2:pred[u]){int pr=pos[r2];if((pr<i0||pr>=k0)&&pr>x)c++;}}return c;};')
# activation: relaxed bounds [1,n] when SOFTP
rep('for(int i=0;i<n;i++){lo[i]=plo[i];hi[i]=phi[i];}rebuildAll();',
    'for(int i=0;i<n;i++){lo[i]=SOFTP?1:plo[i];hi[i]=SOFTP?n:phi[i];}rebuildAll();')
# log + hard switch conditions include precedence violations
rep('fprintf(stderr,"soft el %.3f viol %lld score', 'fprintf(stderr,"soft el %.3f violP %lld viol %lld score')
rep('el,curViol,scoreOf(curG,curE,curC),T,wPen);', 'el,curViolP,curViol,scoreOf(curG,curE,curC),T,wPen);')
rep('if((el>=SEH&&curViol==0)||el>=SE2){', 'if((el>=SEH&&curViol==0&&curViolP==0)||el>=SE2){')
rep('if(curViol>0){sFallback=1;', 'if(curViol>0||curViolP>0){sFallback=1;')
rep('rebuildAll();invQG=1.0/(Qsum+curG+1e-6);{rebuildV();PF}curViol=0;\nif(SOFTLOG)', 'rebuildAll();invQG=1.0/(Qsum+curG+1e-6);{rebuildV();PF}curViol=0;curViolP=0;\nif(SOFTLOG)', 0) if False else None
s = s.replace('{rebuildV();PF}curViol=0;if(SOFTLOG)fprintf(stderr,"soft->hard', '{rebuildV();PF}curViol=0;curViolP=0;if(SOFTLOG)fprintf(stderr,"soft->hard')
assert 'curViolP=0;if(SOFTLOG)fprintf(stderr,"soft->hard' in s
# scan: right side
old = '{int qmax=min(min(n,succMin-1),a+len-1+mSr);double bo=POd[a+len],bp=PPd[a+len];int sh=0;\n'
new = ('double wPP=wPen*SPF;if(SOFTP){for(int t=0;t<len;t++){int u=p[a+t];for(int s2:succ[u]){int ps=pos[s2];if(ps>=a+len)evC[ps]++;else if(ps<a)evC[ps]--;}'
       'for(int r2:pred[u]){int pr=pos[r2];if(pr>=a+len)evC[pr]--;else if(pr<a)evC[pr]++;}}}\n'
       '{int qmax=SOFTP?n:min(min(n,succMin-1),a+len-1+mSr);double bo=POd[a+len],bp=PPd[a+len];int sh=0,pp=0;\n')
rep(old, new)
rep('for(int q=a+len;q<=qmax;q++){if(sl[q]<len)break;{int y=p[q];sh+=vI(rlo[y],rhi[y],q-len)-vI(rlo[y],rhi[y],q);}\n',
    'for(int q=a+len;q<=qmax;q++){if(sl[q]<len)break;{int y=p[q];sh+=vI(rlo[y],rhi[y],q-len)-vI(rlo[y],rhi[y],q);}pp+=evC[q];\n')
# both dF lines get the precedence term (two occurrences)
rep('-ct-wPen*(double)(sh+mem-mem0);if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}}}\n', '-ct-wPen*(double)(sh+mem-mem0)-wPP*(double)pp;if(dF>cut){cq[nc]=q;cF[nc]=dF;nc++;}}}\n', 2)
# left side
rep('{int qmin=max(predMax,a-1-mSl);double bo=POd[a],bp=PPd[a];int sh=0;\n', '{int qmin=SOFTP?0:max(predMax,a-1-mSl);double bo=POd[a],bp=PPd[a];int sh=0,pp=0;\n')
rep('for(int q=a-2;q>=qmin;q--){if(sr[q+1]<len)break;{int y=p[q+1];sh+=vI(rlo[y],rhi[y],q+1+len)-vI(rlo[y],rhi[y],q+1);}\n',
    'for(int q=a-2;q>=qmin;q--){if(sr[q+1]<len)break;{int y=p[q+1];sh+=vI(rlo[y],rhi[y],q+1+len)-vI(rlo[y],rhi[y],q+1);}pp+=evC[q+1];\n')
# clear events after the scan
rep('ncO0=nc;}else\n', 'if(SOFTP)for(int t=0;t<len;t++){int u=p[a+t];for(int s2:succ[u])evC[pos[s2]]=0;for(int r2:pred[u])evC[pos[r2]]=0;}ncO0=nc;}else\n')
# apply bookkeeping
rep('long long vO_=0;if(softOn)for(int x=i;x<k;x++)vO_+=vioA(p[x],x);', 'long long vO_=0,vpO_=0;if(softOn){for(int x=i;x<k;x++)vO_+=vioA(p[x],x);if(SOFTP)vpO_=vpR(i,k);}')
rep('curViol+=vN_-vO_;}', 'curViol+=vN_-vO_;if(SOFTP)curViolP+=vpR(i,k)-vpO_;}')
# SOFTP at w=0: the normal AVX path with precedence bounds removed
rep('int mSr=precOut[2],mSl=precOut[3],succMin=precOut[0],predMax=precOut[1],mSrR=precOut[4],mSlR=precOut[5];\ndouble POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a];',
    'int mSr=precOut[2],mSl=precOut[3],succMin=precOut[0],predMax=precOut[1],mSrR=precOut[4],mSlR=precOut[5];if(softOn&&SOFTPX){succMin=n+1;predMax=0;precOut[6]=1;}\ndouble POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a];')
open(sys.argv[2], 'w').write(s)
print('ok', len(s))
