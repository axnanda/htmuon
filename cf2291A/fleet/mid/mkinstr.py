#!/usr/bin/env python3
# builds an instrumented copy of a solver: per move class x schedule decile: cycles, proposals, true dF up/down, best gains
import sys
src = open(sys.argv[1]).read().split('\n')
out = []
hdr = r'''
#include <x86intrin.h>
struct ICs{unsigned long long cyc;long long prop,nup,ndn;double up,dn,best;};
static ICs IC[12][10];static int lastMc=11,lastPh=0;static unsigned long long lastTs=0;static double lastF=0,lastBest=-1e300,elG=0;
static long long scanBlk[4],IC0[12],ICst[12],ICnc[12],skPos,skProp,skH[16],skFree,skFreePos,skZeroR,skZeroL,skZeroBoth,hopN,plainN,hopPin,hopDist,plainDist;static bool gZR;
static const char*mcName[12]={"skipHB","linHB1-3","linHBlong","exactHB","HBswap","nbBlockX","rndBlockX","3cycle","swap","reverse","phase0","overhead"};
'''
for i, l in enumerate(src, 1):
    if l.startswith('static float logtab[65536];'):
        out.append(l); out.append(hdr); continue
    if l.startswith('for(;q<=qmax;q+=8){'): out.append(l); out.append('scanBlk[0]++;'); continue
    if l.startswith('for(;q>=qmin;q-=8){'): out.append(l); out.append('scanBlk[1]++;'); continue
    if l.startswith('for(;b<=bhi;b+=8){'): out.append(l); out.append('scanBlk[2]++;'); continue
    if l.startswith('for(;bq>=blo;bq-=8){'): out.append(l); out.append('scanBlk[3]++;'); continue
    if i == 572 and l == 'while(true){':
        out.append(l)
        out.append('{unsigned long long ts=__rdtsc();double Fn=scoreOf(curG,curE,curC);ICs&c=IC[lastMc][lastPh];if(lastTs)c.cyc+=ts-lastTs;double d=Fn-lastF;if(d>1e-13){c.up+=d;c.nup++;}else if(d<-1e-13){c.dn+=d;c.ndn++;}if(haveBest&&bestF>lastBest&&lastBest>-1e200)c.best+=bestF-lastBest;lastBest=haveBest?bestF:-1e300;lastTs=ts;lastF=Fn;lastMc=11;}')
        continue
    if l.startswith('bool mixed=restricted*2<=n'):
        out.append(l); out.append('if(verbose)fprintf(stderr,"FLAGS restricted=%d pinned=%d deps=%d openRoute=%d mixed=%d\\n",restricted,pinned,dependencies,(int)openRoute,(int)mixed);'); continue
    if l.startswith('double el=maxIt>0?(double)iters/(double)maxIt'):
        out.append(l); out.append('elG=el;'); continue
    if l == 'body:;':
        out.append(l)
        out.append('{unsigned long long ts=__rdtsc();if(lastTs)IC[11][lastPh].cyc+=ts-lastTs;lastTs=ts;lastF=scoreOf(curG,curE,curC);lastBest=haveBest?bestF:-1e300;}')
        continue
    if l.startswith('if(lenSel>n-1)lenSel=1;'):
        out.append(l)
        out.append('{int mc;if(phase0)mc=10;else if(typ2<pHB&&lenSel==1&&useSkip&&(int)(r>>8&127)<skipRate)mc=0;else if(fast&&typ2<pHB)mc=lenSel>3?2:1;else if(typ2<pHB)mc=3;else if(typ2<pHB+pHS)mc=4;else if(typ<pBlockEnd)mc=(typ<pNb&&KN>0)?5:6;else if(typ<pBlockEnd+pCy)mc=7;else if(typ<pBlockEnd+pCy+pSw)mc=8;else mc=9;')
        out.append('int ph=(int)(elG*10);if(ph<0)ph=0;if(ph>9)ph=9;if(phase0)ph=0;lastMc=mc;lastPh=ph;IC[mc][ph].prop++;}')
        continue
    if l.startswith('if(verbose){double g=curG,e=curE;ll c=curC;rebuildAll();'):
        out.append(r'''{double totc=0;for(int a=0;a<12;a++)for(int b=0;b<10;b++)totc+=IC[a][b].cyc;
fprintf(stderr,"INSTR scanBlk insR %lld insL %lld swR %lld swL %lld\n",scanBlk[0],scanBlk[1],scanBlk[2],scanBlk[3]);
fprintf(stderr,"INSTR %-10s %6s %10s %9s %9s %11s %11s %10s | late(el>=0.6): %6s %9s %11s %10s\n","class","cyc%","prop","nup","ndn","sumUp","sumDn","best","cyc%","nup","sumUp","best");
for(int a=0;a<12;a++){ICs t{};ICs L{};for(int b=0;b<10;b++){ICs&c=IC[a][b];t.cyc+=c.cyc;t.prop+=c.prop;t.nup+=c.nup;t.ndn+=c.ndn;t.up+=c.up;t.dn+=c.dn;t.best+=c.best;if(b>=6){L.cyc+=c.cyc;L.prop+=c.prop;L.nup+=c.nup;L.up+=c.up;L.best+=c.best;}}
fprintf(stderr,"INSTR %-10s %6.2f %10lld %9lld %9lld %11.6f %11.6f %10.6f | %6.2f %9lld %11.6f %10.6f\n",mcName[a],100*t.cyc/totc,t.prop,t.nup,t.ndn,t.up,t.dn,t.best,100*L.cyc/totc,L.nup,L.up,L.best);}
for(int a=0;a<12;a++){long long pr=0;for(int b=0;b<10;b++)pr+=IC[a][b].prop;if(pr)fprintf(stderr,"INSTRHB %-10s prop %lld nc0 %.3f stay %.3f meanNc %.1f\n",mcName[a],pr,(double)IC0[a]/pr,(double)ICst[a]/pr,(double)ICnc[a]/pr);}
fprintf(stderr,"HOP chosen moves: hop %lld (over pinned %lld, mean dist %.1f) plain %lld (mean dist %.1f)\n",hopN,hopPin,(double)hopDist/max(1LL,hopN),plainN,(double)plainDist/max(1LL,plainN));fprintf(stderr,"ZERO R %.3f L %.3f both %.3f\n",(double)skZeroR/max(1LL,skProp),(double)skZeroL/max(1LL,skProp),(double)skZeroBoth/max(1LL,skProp));fprintf(stderr,"SKIP prop %lld posPerProp %.1f freeFrac %.3f freePosPerFreeProp %.1f hist:",skProp,(double)skPos/max(1LL,skProp),(double)skFree/max(1LL,skProp),(double)skFreePos/max(1LL,skFree));for(int b=0;b<16;b++)fprintf(stderr," %lld",skH[b]);fprintf(stderr,"\n");
for(int b=0;b<10;b++){fprintf(stderr,"INSTRPH %d",b);for(int a=0;a<12;a++)fprintf(stderr," %s:%lld/%.2e/%.2e",mcName[a],IC[a][b].nup,IC[a][b].up,IC[a][b].best);fprintf(stderr,"\n");}}''')
        out.append(l); continue
    if l.startswith('for(int q=a+1;q<=qmax;q++){') or l.startswith('for(int q=a-1;q>=qmin;q--){'):
        out.append(l); out.append('skPos++;if(lo[x]==1&&hi[x]==n)skFreePos++;'); continue
    if l.strip()=='if(dF>cut){cq[nc]=h;cF[nc]=dF;nc++;}':
        out.append('if(dF>cut){cq[nc]=h;cF[nc]=dF;nc++;skH[min(15,abs(h-a)/8)]++;}'); continue
    if l.startswith('int succMin=n+1,predMax=0;') and 'skProp' not in ''.join(out[-3:]):
        out.append(l); out.append('if(lastMc==0){skProp++;if(lo[x]==1&&hi[x]==n)skFree++;}'); continue
    if l.startswith('int qmax=min(min(n,succMin-1),hi[x]);'):
        out.append(l); out.append('gZR=qmax<=a;if(gZR)skZeroR++;'); continue
    if l.startswith('int qmin=max(max(1,predMax+1),lo[x]);'):
        out.append(l); out.append('if(qmin>=a){skZeroL++;if(gZR)skZeroBoth++;}'); continue
    if l.startswith('else{i=h;k=a+1;for(int t=h+1;t<=a;t++)tmpP[t]=naL[t];tmpP[h]=x;}'):
        out.append(l)
        out.append('{bool hop=false,pinx=false;if(h>a){for(int t=a;t<h;t++)if(tmpP[t]!=p[t+1]){hop=true;}for(int t=a+1;t<=h;t++)if(lo[p[t]]==hi[p[t]])pinx=true;}else{for(int t=h+1;t<=a;t++)if(tmpP[t]!=p[t-1]){hop=true;}for(int t=h;t<a;t++)if(lo[p[t]]==hi[p[t]])pinx=true;}if(hop){hopN++;hopDist+=abs(h-a);if(pinx)hopPin++;}else{plainN++;plainDist+=abs(h-a);}}')
        continue
    if l.strip()=='if(nc==0)continue;':
        out.append('ICnc[lastMc]+=nc;if(nc==0){IC0[lastMc]++;continue;}'); continue
    if l.strip()=='if(ch<0)continue;':
        out.append('if(ch<0){ICst[lastMc]++;continue;}'); continue
    out.append(l)
open(sys.argv[2], 'w').write('\n'.join(out))
