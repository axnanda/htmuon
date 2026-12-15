#!/usr/bin/env python3
# builds gx.cpp (diagnostic build) from sol_merge_full.cpp; every hook is default-off (output identical without env)
import sys
src=open('sol_merge_full.cpp').read()
def rep(old,new,cnt=1):
    global src
    k=src.count(old)
    assert k==cnt,(old,k)
    src=src.replace(old,new)
# 1) guide file, window restriction / pinning after precedence tightening; gates keep the original windows lo0/hi0
old="for(int t=n-1;t>=0;t--){int u=topo[t];hi[u]=min(hi[u],n-(int)reach[u].count());for(int v:rs0[u])hi[u]=min(hi[u],hi[v]-1);}\n"
rep(old,old+r'''static int lo0[MAXN],hi0[MAXN];for(int i=0;i<n;i++){lo0[i]=lo[i];hi0[i]=hi[i];}
static int gperm[MAXN+2],gpos[MAXN];bool haveGuide=false;
if(getenv("GUIDE")){FILE*gf=fopen(getenv("GUIDE"),"r");if(gf){int ok=1;for(int k=1;k<=n;k++){int v;if(fscanf(gf,"%d",&v)!=1){ok=0;break;}gperm[k]=v-1;gpos[v-1]=k;}fclose(gf);haveGuide=ok;}}
if(haveGuide){
 if(getenv("RESTK")){int K=atoi(getenv("RESTK"));for(int i=0;i<n;i++){lo[i]=max(lo[i],gpos[i]-K);hi[i]=min(hi[i],gpos[i]+K);}}
 if(getenv("PINLO")){int a=atoi(getenv("PINLO")),b=atoi(getenv("PINHI"));for(int k=a;k<=b&&k<=n;k++){int v=gperm[k];lo[v]=hi[v]=k;}}
 if(getenv("PINSET")){FILE*pf=fopen(getenv("PINSET"),"r");int v;while(pf&&fscanf(pf,"%d",&v)==1){v--;lo[v]=hi[v]=gpos[v];}if(pf)fclose(pf);}
 for(int t=0;t<n;t++){int v=topo[t];for(int u:rp0[v])lo[v]=max(lo[v],lo[u]+1);}
 for(int t=n-1;t>=0;t--){int u=topo[t];for(int v:rs0[u])hi[u]=min(hi[u],hi[v]-1);}
}
''')
rep("restricted+=hi[i]-lo[i]+1<.70*n;","restricted+=hi0[i]-lo0[i]+1<.70*n;")
rep("pinned+=hi[i]-lo[i]<=3;","pinned+=hi0[i]-lo0[i]<=3;")
rep("int skipRate=26;{int tight=0;for(int i=0;i<n;i++)if(hi[i]-lo[i]<=3)tight++;","int skipRate=26;{int tight=0;for(int i=0;i<n;i++)if(hi0[i]-lo0[i]<=3)tight++;")
rep("{int t=0;for(int i=0;i<n;i++)t+=hi[i]-lo[i]<=3;if(!getenv(\"SKIPRATE\")","{int t=0;for(int i=0;i<n;i++)t+=hi0[i]-lo0[i]<=3;if(!getenv(\"SKIPRATE\")")
# 2) guide edge bonus in V/VT (heat-bath moves): GEB*base on guide edges (subset GEFRAC, hashed with GESEED), active until GEEND
rep("static int gn[MAXN+1],cand[MAXN+1];","static bool geOn=false;double geB=0,geEnd=0.87,geFrac=1.0;unsigned geSeed=1;static char geSel[MAXN+2];\nstatic int gn[MAXN+1],cand[MAXN+1];")
rep("if(glueOn)for(int u=0;u<n;u++)if(gn[u]>=0){float b=GB*gw[u];V[lab[u]*ST+lab[gn[u]]]+=b;VT[lab[gn[u]]*ST+lab[u]]+=b;}",
    "if(glueOn)for(int u=0;u<n;u++)if(gn[u]>=0){float b=GB*gw[u];V[lab[u]*ST+lab[gn[u]]]+=b;VT[lab[gn[u]]*ST+lab[u]]+=b;}\nif(geOn)for(int k=1;k<n;k++)if(geSel[k]){int u=gperm[k],v=gperm[k+1];float b=(float)geB;V[lab[u]*ST+lab[v]]+=b;VT[lab[v]*ST+lab[u]]+=b;}")
rep("+(glueOn?(double)GB:0.0))*1.001f","+(glueOn?(double)GB:0.0)+(geOn?geB:0.0))*1.001f")
# enable before first rebuildV
rep("{rebuildV();for(int x=0;x<=n+1;x++){POd[x]=(double)PO[x];PPd[x]=(double)PP[x];POf[x]=(float)PO[x];PPf[x]=(float)PP[x];}}\nint lastReb=0;",
    r'''if(haveGuide&&getenv("GEB")){geB=atof(getenv("GEB"))*base;if(getenv("GEEND"))geEnd=atof(getenv("GEEND"));if(getenv("GEFRAC"))geFrac=atof(getenv("GEFRAC"));if(getenv("GESEED"))geSeed=atoi(getenv("GESEED"));
 for(int k=1;k<n;k++){unsigned h=(unsigned)k*2654435761u^geSeed*40503u;h^=h>>13;h*=2246822519u;h^=h>>16;geSel[k]=(h&0xffffff)<geFrac*16777216.0;}geOn=geB>0;}
{rebuildV();for(int x=0;x<=n+1;x++){POd[x]=(double)PO[x];PPd[x]=(double)PP[x];POf[x]=(float)PO[x];PPf[x]=(float)PP[x];}}
int lastReb=0;''')
rep("if(glueOn&&el>1.0-fU){glueOn=false;rebuildV();}","if(glueOn&&el>1.0-fU){glueOn=false;rebuildV();}\nif(geOn&&el>=geEnd){geOn=false;rebuildV();}\nif(snapP&&(int)(el*snapK)!=snapLast&&el<1.0){snapLast=(int)(el*snapK);char fn[512];snprintf(fn,512,\"%s_%03d.txt\",snapP,snapLast);FILE*sf=fopen(fn,\"w\");if(sf){for(int x=1;x<=n;x++)fprintf(sf,\"%d \",p[x]+1);fprintf(sf,\"\\n%.9f %.9f %lld %lld\\n\",curG,curE,curC,iters);fclose(sf);}}")
rep("int gS=n>=200&&haveStart,lastEma=-1;","int gS=n>=200&&haveStart,lastEma=-1;const char*snapP=getenv(\"SNAP\");int snapLast=-1,snapK=getenv(\"SNAPK\")?atoi(getenv(\"SNAPK\")):20;")
# 3) constant cost-weight multiplier LAMC (whole run) and R-weight multiplier is not touched
rep("invB=invB0*mu*(lamL>0&&mu<=1.0&&el<lamE?exp(el<lamP?lamL:lamL*(lamE-el)/(lamE-lamP)):1.0);",
    "invB=invB0*mu*lamC*(lamL>0&&mu<=1.0&&el<lamE?exp(el<lamP?lamL:lamL*(lamE-el)/(lamE-lamP)):1.0);")
rep("const double invB0=1.0/(double)B;double invB=invB0,mu=1.0;","const double invB0=1.0/(double)B;double invB=invB0,mu=1.0;double lamC=getenv(\"LAMC\")?atof(getenv(\"LAMC\")):1.0;")
# 4) INIT=file start (must be valid for the windows), OUTCUR=1 prints the current state instead of the best
rep("for(int j=0;j<=n;j++){W[n*ST+j].s=W[n*ST+j].r=0;W[j*ST+n].s=W[j*ST+n].r=0;}",
    "if(getenv(\"INIT\")){FILE*f=fopen(getenv(\"INIT\"),\"r\");if(f){for(int k=1;k<=n;k++){int v;if(fscanf(f,\"%d\",&v)==1)p[k]=v-1;}fclose(f);}}\nfor(int j=0;j<=n;j++){W[n*ST+j].s=W[n*ST+j].r=0;W[j*ST+n].s=W[j*ST+n].r=0;}")
rep("int*outP=haveBest?bestP:minCP;","int*outP=haveBest?bestP:minCP;if(getenv(\"OUTCUR\")&&curC<=B)outP=p;")
open('gx.cpp','w').write(src)
print('ok',len(src))
# ---- gx2 additions: ELOFF (schedule offset, for resuming a snapshot with INIT), TAD0 (initial controller T in base units),
# snapshot stores T/base; MEMF: save/restore the persistence memory (cand, ema) with the snapshot
src2=src
def rep2(old,new,cnt=1):
    global src2
    k=src2.count(old); assert k==cnt,(old,k); src2=src2.replace(old,new)
rep2("double el=maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR;","double el=elOff+(1.0-elOff)*(maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR);")
rep2("if(adIt<0||iters<adIt){adIt=iters;adAcc=acc;Tad=T0c;}","if(adIt<0||iters<adIt){adIt=iters;adAcc=acc;Tad=tad0>0?tad0*base:T0c;tad0=-1;}")
rep2("int gS=n>=200&&haveStart,lastEma=-1;","double elOff=getenv(\"ELOFF\")?atof(getenv(\"ELOFF\")):0.0,tad0=getenv(\"TAD0\")?atof(getenv(\"TAD0\")):-1;\nint gS=n>=200&&haveStart,lastEma=-1;")
rep2("fprintf(sf,\"\\n%.9f %.9f %lld %lld\\n\",curG,curE,curC,iters);","fprintf(sf,\"\\n%.9f %.9f %lld %lld %.6f\\n\",curG,curE,curC,iters,T/base);for(int u=0;u<n;u++)fprintf(sf,\"%d %.4f \",cand[u],ema[u]);fprintf(sf,\"\\n\");")
# memory restore from INIT file (if it carries the snapshot memory lines)
rep2("for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}",
     "for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}\nif(getenv(\"INIT\")&&getenv(\"MEMF\")){FILE*f=fopen(getenv(\"INIT\"),\"r\");if(f){int v;for(int k=0;k<n;k++)if(fscanf(f,\"%d\",&v)!=1)break;double a1,a2,a5;long long a3,a4;if(fscanf(f,\"%lf %lf %lld %lld %lf\",&a1,&a2,&a3,&a4,&a5)==5){for(int u=0;u<n;u++){int c;float e;if(fscanf(f,\"%d %f\",&c,&e)!=2)break;cand[u]=c;ema[u]=e;}if(gS){gE2=.1;while(gE2<elOff)gE2+=.05;}lastEma=(int)(elOff*200);}fclose(f);}}")
open('gx2.cpp','w').write(src2)
print('ok2',len(src2))
# ---- gx3: EDGEF=file of "u v w" lines (1-based agents, weight w): bonus GEB*base*w on those edges (until GEEND); works without GUIDE
src3=src2
def rep3(old,new,cnt=1):
    global src3
    k=src3.count(old); assert k==cnt,(old,k); src3=src3.replace(old,new)
rep3("static bool geOn=false;","static vector<int>efU,efV;static vector<float>efW;\nstatic bool geOn=false;")
rep3("if(geOn)for(int k=1;k<n;k++)if(geSel[k]){","if(geOn)for(size_t k=0;k<efU.size();k++){int u=efU[k],v=efV[k];float b=(float)(geB*efW[k]);V[lab[u]*ST+lab[v]]+=b;VT[lab[v]*ST+lab[u]]+=b;}\nif(geOn&&haveGuide)for(int k=1;k<n;k++)if(geSel[k]){")
rep3("if(haveGuide&&getenv(\"GEB\")){","if(getenv(\"EDGEF\")&&getenv(\"GEB\")){FILE*f=fopen(getenv(\"EDGEF\"),\"r\");int u,v;float w;while(f&&fscanf(f,\"%d %d %f\",&u,&v,&w)==3){efU.push_back(u-1);efV.push_back(v-1);efW.push_back(w);}if(f)fclose(f);geB=atof(getenv(\"GEB\"))*base;if(getenv(\"GEEND\"))geEnd=atof(getenv(\"GEEND\"));geOn=geB>0;}\nif(haveGuide&&getenv(\"GEB\")){")
open('gx3.cpp','w').write(src3)
print('ok3',len(src3))
# ---- gx4: edge-value floor during the formative phase. FLQ = quantile of the current path's edge values used as floor,
# FLA = slope below the floor (0 = hard floor), held until FLM, then q ramps linearly to 0 at FLE (floor off afterwards)
src4=src3
def rep4(old,new,cnt=1):
    global src4
    k=src4.count(old); assert k==cnt,(old,k); src4=src4.replace(old,new)
rep4("static vector<int>efU,efV;","static double flQ=-1,flA=0,flS=0,flM=0.3,flE=0.6,flQc=-1;static float flTmp[MAXN+2];\nstatic vector<int>efU,efV;")
rep4("float iv=(float)invV,rm=0.002f;if(phase0){iv=0;rm=0;}",
     "float iv=(float)invV,rm=0.002f;if(phase0){iv=0;rm=0;}\nfloat flo=-1e30f,fla=(float)flA;if(flQc>0&&!phase0){int c=0;for(int x=1;x<n;x++){SR w=W[p[x]*ST+p[x+1]];flTmp[c++]=w.s*iv-rm*w.r;}int k=(int)(flQc*(c-1));nth_element(flTmp,flTmp+k,flTmp+c);flo=flTmp[k];}")
rep4("v[j]=w[c].s*iv-rm*w[c].r;vt[j]=wt[c].s*iv-rm*wt[c].r;",
     "float a1=w[c].s*iv-rm*w[c].r,a2=wt[c].s*iv-rm*wt[c].r;if(a1<flo)a1=flo+fla*(a1-flo);if(a2<flo)a2=flo+fla*(a2-flo);v[j]=a1;vt[j]=a2;")
# schedule: set flQc from el at each (iters&255) check; rebuild when it changes by >= 0.01 (piggyback on 5% rebuilds otherwise)
rep4("if(geOn&&el>=geEnd){geOn=false;rebuildV();}",
     "if(geOn&&el>=geEnd){geOn=false;rebuildV();}\nif(flQ>0){double q=el<flS?-1:(el<flM?flQ:(el<flE?flQ*(flE-el)/(flE-flM):-1));if(fabs(q-flQc)>=0.01||(q<0&&flQc>0)){flQc=q;rebuildV();}}")
rep4("int gS=n>=200&&haveStart,lastEma=-1;","if(getenv(\"FLQ\")){flQ=atof(getenv(\"FLQ\"));if(getenv(\"FLA\"))flA=atof(getenv(\"FLA\"));if(getenv(\"FLM\"))flM=atof(getenv(\"FLM\"));if(getenv(\"FLS\"))flS=atof(getenv(\"FLS\"));if(getenv(\"FLE\"))flE=atof(getenv(\"FLE\"));}\nint gS=n>=200&&haveStart,lastEma=-1;")
open('gx4.cpp','w').write(src4)
print('ok4',len(src4))
# ---- gx5: TFZA/TFZB: freeze the acceptance controller's T during el in [TFZA,TFZB); TFAR/FARD: heat-bath weights of candidates
# more than FARD positions away use temperature TFAR*T (insertion, hop and swap scans), active for el in [TFS,TFE)
src5=src4
def rep5(old,new,cnt=1):
    global src5
    k=src5.count(old); assert k==cnt,(old,k); src5=src5.replace(old,new)
rep5("static double flQ=-1,","static double tfzA=-1,tfzB=-1,tfar=1.0,tfarI=1.0,tfS=0,tfE=1;static int farD=15;static bool tfOn=false;\nstatic double flQ=-1,")
rep5("Tad*=exp(st);adIt=iters;adAcc=acc;","if(!(el>=tfzA&&el<tfzB))Tad*=exp(st);adIt=iters;adAcc=acc;")
rep5("int gS=n>=200&&haveStart,lastEma=-1;","if(getenv(\"TFZA\")){tfzA=atof(getenv(\"TFZA\"));tfzB=atof(getenv(\"TFZB\"));}if(getenv(\"TFAR\")){tfar=atof(getenv(\"TFAR\"));tfarI=1.0/tfar;if(getenv(\"FARD\"))farD=atoi(getenv(\"FARD\"));if(getenv(\"TFS\"))tfS=atof(getenv(\"TFS\"));if(getenv(\"TFE\"))tfE=atof(getenv(\"TFE\"));}\nint gS=n>=200&&haveStart,lastEma=-1;")
rep5("if(geOn&&el>=geEnd){geOn=false;rebuildV();}","if(geOn&&el>=geEnd){geOn=false;rebuildV();}\ntfOn=tfar!=1.0&&el>=tfS&&el<tfE;")
# hop path (first), fast insertion (second), fast swap (third)
src5=src5.replace("if(nc==0)continue;\nint ch=sampleHB(nc,invTc,simd);","if(nc==0)continue;\nif(tfOn)for(int c=0;c<nc;c++){int d=cq[c]>a?cq[c]-a:a-cq[c];if(d>farD)cF[c]*=tfarI;}\nint ch=sampleHB(nc,invTc,simd);")
assert src5.count("if(tfOn)for(int c=0;c<nc;c++)")==3, src5.count("if(tfOn)for(int c=0;c<nc;c++)")
rep5("nc=w;}\nif(nc==0)continue;\nch=sampleHB(nc,invTc,simd);","nc=w;}\nif(nc==0)continue;\nif(tfOn)for(int c=0;c<nc;c++){int d=cq[c]>a?cq[c]-a:a-cq[c];if(d>farD)cF[c]*=tfarI;}\nch=sampleHB(nc,invTc,simd);")
open('gx5.cpp','w').write(src5)
print('ok5',len(src5))
# ---- gx6: ASC multiplies the acceptance targets A0 and A1 (after family defaults); ASCE: el after which ASC no longer applies
src6=src5
def rep6(old,new,cnt=1):
    global src6
    k=src6.count(old); assert k==cnt,(old,k); src6=src6.replace(old,new)
rep6('if(getenv("A0"))adA0=atof(getenv("A0"));','double aSc=getenv("ASC")?atof(getenv("ASC")):1.0,aScE=getenv("ASCE")?atof(getenv("ASCE")):2.0;\nif(getenv("A0"))adA0=atof(getenv("A0"));')
rep6("double tgt=adA0*pow(adA1/adA0,el);","double tgt=adA0*pow(adA1/adA0,el)*(el<aScE?aSc:1.0);")
open('gx6.cpp','w').write(src6)
print('ok6',len(src6))
# ---- gx7: TFZM: multiply T once when the freeze starts (frozen level = TFZM * controller T at TFZA);
# TOA/TOP: multiplicative T oscillation T*(1+TOA*sin(2*pi*el/TOP)) for el in [0.05,0.85)
src7=src6
def rep7(old,new,cnt=1):
    global src7
    k=src7.count(old); assert k==cnt,(old,k); src7=src7.replace(old,new)
rep7("if(!(el>=tfzA&&el<tfzB))Tad*=exp(st);adIt=iters;adAcc=acc;","if(!(el>=tfzA&&el<tfzB))Tad*=exp(st);else if(!tfzDone){Tad*=tfzM;tfzDone=true;}adIt=iters;adAcc=acc;")
rep7("static double tfzA=-1,","static bool tfzDone=false;static double tfzM=1.0,toA=0,toP=0.1;\nstatic double tfzA=-1,")
rep7("if(getenv(\"TFZA\")){tfzA=atof(getenv(\"TFZA\"));tfzB=atof(getenv(\"TFZB\"));}","if(getenv(\"TFZA\")){tfzA=atof(getenv(\"TFZA\"));tfzB=atof(getenv(\"TFZB\"));if(getenv(\"TFZM\"))tfzM=atof(getenv(\"TFZM\"));}if(getenv(\"TOA\")){toA=atof(getenv(\"TOA\"));if(getenv(\"TOP\"))toP=atof(getenv(\"TOP\"));}")
rep7("T=Tad;\nif(qF>0&&el>1.0-qF){","T=Tad;if(toA>0&&el>=0.05&&el<0.85)T*=1.0+toA*sin(6.283185307*el/toP);\nif(qF>0&&el>1.0-qF){")
open('gx7.cpp','w').write(src7)
print('ok7',len(src7))
# ---- gx8: RELOC=1 prints accepted-move counts by type (ins, swap, hop) x displacement class (<=15, 16-40, >40) x el decile
src8=src7
def rep8(old,new,cnt=1):
    global src8
    k=src8.count(old); assert k==cnt,(old,k); src8=src8.replace(old,new)
rep8("static bool tfzDone=false;","static long long rcnt[3][3][10];static int curDec=0;\n#define rcAdd(t,d) rcnt[t][(d)<=15?0:(d)<=40?1:2][curDec]++\nstatic bool tfzDone=false;")
rep8("if(geOn&&el>=geEnd){geOn=false;rebuildV();}","if(geOn&&el>=geEnd){geOn=false;rebuildV();}\ncurDec=el<0?0:el>=1?9:(int)(el*10);")
rep8("if(hard&&!overNow&&curC+dC>Bw)continue;\nacc++;lsA[len>3]++;\nif(q>=a+len){rotate(p+a,p+a+len,p+q+1);int cnt=q-a-len;",
     "if(hard&&!overNow&&curC+dC>Bw)continue;\nacc++;lsA[len>3]++;rcAdd(0,q>=a+len?q-(a+len-1):q<=a-2?a-1-q:0);\nif(q>=a+len){rotate(p+a,p+a+len,p+q+1);int cnt=q-a-len;")
rep8("}\nacc++;\nint b=cq[ch],y=p[b];\np[a]=y;p[b]=x;","}\nacc++;\nint b=cq[ch],y=p[b];rcAdd(1,b>a?b-a:a-b);\np[a]=y;p[b]=x;")
rep8("if(hard&&!overNow&&curC+dC>Bw)continue;\nacc++;\ndouble oldG=0,oldE=0,newG=0,newE=0;","if(hard&&!overNow&&curC+dC>Bw)continue;\nacc++;rcAdd(2,h>a?h-a:a-h);\ndouble oldG=0,oldE=0,newG=0,newE=0;")
rep8("int*outP=haveBest?bestP:minCP;","if(getenv(\"RELOC\")){for(int t=0;t<3;t++)for(int d=0;d<3;d++){fprintf(stderr,\"RC %d %d\",t,d);for(int k=0;k<10;k++)fprintf(stderr,\" %lld\",rcnt[t][d][k]);fprintf(stderr,\"\\n\");}fprintf(stderr,\"RCIT %lld\\n\",iters);}\nint*outP=haveBest?bestP:minCP;")
open('gx8.cpp','w').write(src8)
print('ok8',len(src8))
# ---- gx9: schedule warp. raw fraction t (time or iterations) -> el: el = t*WEW/WTW for t<WTW, then linear to 1 (only main SA, n>=200 single run)
src9=src8
def rep9(old,new,cnt=1):
    global src9
    k=src9.count(old); assert k==cnt,(old,k); src9=src9.replace(old,new)
rep9("double el=elOff+(1.0-elOff)*(maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR);",
     "double el=elOff+(1.0-elOff)*(maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR);if(wTW>0&&el<1.0)el=el<wTW?el*wEW/wTW:wEW+(el-wTW)*(1.0-wEW)/(1.0-wTW);")
rep9("static bool tfzDone=false;","static double wTW=-1,wEW=0.3;\nstatic bool tfzDone=false;")
rep9("int gS=n>=200&&haveStart,lastEma=-1;","if(getenv(\"WTW\")){wTW=atof(getenv(\"WTW\"));if(getenv(\"WEW\"))wEW=atof(getenv(\"WEW\"));}\nint gS=n>=200&&haveStart,lastEma=-1;")
open('gx9.cpp','w').write(src9)
print('ok9',len(src9))
# ---- gxa: thermal candidate set. Sample the current path's edges every 0.5% of el during [THS,THW); afterwards every edge seen in
# >= THC of the samples gets bonus THB*base*freq in V until THE.
srca=src9
def repa(old,new,cnt=1):
    global srca
    k=srca.count(old); assert k==cnt,(old,k); srca=srca.replace(old,new)
repa("static double wTW=-1,wEW=0.3;","static double wTW=-1,wEW=0.3;static unsigned short*thCnt=nullptr;static int thN=0,thLast=-1;static double thS=0.05,thW=-1,thC=0.2,thB=0.2,thE=0.87;static bool thOn=false;")
repa("if(geOn&&haveGuide)for(int k=1;k<n;k++)if(geSel[k]){",
     "if(thOn&&thN>0)for(int u=0;u<n;u++)for(int v=0;v<n;v++){unsigned c=thCnt[u*MAXN+v];if(c&&c>=thC*thN){float b=(float)(thB*base*c/thN);V[lab[u]*ST+lab[v]]+=b;VT[lab[v]*ST+lab[u]]+=b;}}\nif(geOn&&haveGuide)for(int k=1;k<n;k++)if(geSel[k]){")
repa("+(geOn?geB:0.0))*1.001f","+(geOn?geB:0.0)+(thOn?thB*base:0.0))*1.001f")
repa("curDec=el<0?0:el>=1?9:(int)(el*10);",
     "curDec=el<0?0:el>=1?9:(int)(el*10);\nif(thW>0){if(el>=thS&&el<thW&&(int)(el*200)!=thLast){thLast=(int)(el*200);thN++;for(int x=1;x<n;x++)thCnt[p[x]*MAXN+p[x+1]]++;}\nif(!thOn&&el>=thW&&el<thE&&thN>0){thOn=true;rebuildV();}if(thOn&&el>=thE){thOn=false;rebuildV();}}")
repa("if(getenv(\"WTW\")){","if(getenv(\"THW\")){thW=atof(getenv(\"THW\"));if(getenv(\"THS\"))thS=atof(getenv(\"THS\"));if(getenv(\"THC\"))thC=atof(getenv(\"THC\"));if(getenv(\"THB\"))thB=atof(getenv(\"THB\"));if(getenv(\"THE\"))thE=atof(getenv(\"THE\"));thCnt=(unsigned short*)calloc(MAXN*MAXN,2);}\nif(getenv(\"WTW\")){")
open('gxa.cpp','w').write(srca)
print('oka',len(srca))
