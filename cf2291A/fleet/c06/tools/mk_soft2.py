#!/usr/bin/env python3
"""mk_soft2.py SRC OUT [cpu]: r2 + soft windows/precedence phase, distance-based penalties (env SOFT=1 enables).
Violation amount (integer, 0 iff feasible): sum over agents of window overshoot (positions outside [lo,hi]) plus, for every
reduced precedence edge u->v, the inversion distance max(0, pos u - pos v).
Soft phase (el < SE): every iteration is a scalar heat-bath segment insertion (forward orientation, len <= SL, +-SR
positions). Candidate penalty = wP * (change of the violation amount), exact: movers' window term analytic per position,
shifted agents' window term accumulated along the scan, movers' edges re-evaluated per position, shifted agents' edges
to non-movers accumulated along the scan (edges between two shifted agents cancel). wP = base*SW0*(SW1/SW0)^(el/SE).
At el >= SE: exact recount; hard mode (r2 unchanged) as soon as the amount is 0; until then wP x1.5 per check;
after SE+SX fall back to the feasible record. Only feasible states are recorded."""
import sys
src = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global src
    assert src.count(a) == cnt, (a[:70], src.count(a))
    src = src.replace(a, b)
if 'cpu' in sys.argv[3:]:
    rep("wallSlack=3.75", "wallSlack=100")
rep("static double curG,curE;static ll curC;",
    "static double curG,curE;static ll curC;static long long vio=0;static int cDv[4*MAXN+16];static char inSeg[MAXN+2];"
    "static int sEz[256],sEp[256],sEk[256];")
rep("#define CB if(curC<=B){", "#define CB if(curC<=B&&!vio){")
rep("auto consider=[&](){\nif(curC>B)return;", "auto consider=[&](){\nif(curC>B||vio)return;")
rep("if(x&&curC<=B)hI(hR,hF,p);", "if(x&&curC<=B&&!vio)hI(hR,hF,p);")
rep("double T=T0,invTc=1.0/T0;", "double T=T0,invTc=1.0/T0;\n"
    "auto knS=[&](const char*k,double d){const char*v=getenv(k);return v?atof(v):d;};\n"
    "bool softOn=knS(\"SOFT\",0)>0;const double sE=knS(\"SE\",0.6),sW0=knS(\"SW0\",0.01),sW1=knS(\"SW1\",30.0),sX=knS(\"SX\",0.15);"
    "const int sR=(int)knS(\"SR\",64),sL=(int)knS(\"SL\",4);double wP=base*sW0;\n"
    "auto ovf=[&](int x,int t)->long long{return t<lo[x]?lo[x]-t:(t>hi[x]?t-hi[x]:0);};\n"
    "auto amt=[&](int px,int py)->long long{return px>py?px-py:0;};\n"
    "auto vioCount=[&]()->long long{long long s=0;for(int x=1;x<=n;x++)s+=ovf(p[x],x);for(int u=0;u<n;u++)for(int v:succ[u])s+=amt(pos[u],pos[v]);return s;};\n")
rep("if(n>=200&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);",
    "if(n>=200&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);\n"
    "if(softOn){if(el<sE)wP=base*sW0*pow(sW1/sW0,el/sE);else{long long vc=vioCount();if(vc!=vio){if(getenv(\"STR\"))fprintf(stderr,\"SOFT vio mismatch %lld vs %lld\\n\",vio,vc);vio=vc;}"
    "if(!vio){softOn=false;rebuildAll();rebuildV();PF}"
    "else if(el>sE+sX){if(haveBest)memcpy(p,bestP,sizeof(int)*(n+2));softOn=false;rebuildAll();vio=0;rebuildV();PF}else wP*=1.5;}"
    "if(getenv(\"STR\")&&(int)(el*50)!=(int)((el-0.0001)*50))fprintf(stderr,\"SOFT el %.3f T %.2e wP %.2e vio %lld G %.0f C/B %.5f bestF %.6f\\n\",el,T,wP,vio,curG,(double)curC/B,bestF);}")
SOFT = r'''
if(softOn&&!phase0){int len=min(lenSel,sL);if(len>n-1)len=1;int a=startAt(len);
if((int)(r>>16&127)<tourP){int a2=startAt(len);if(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1])a=a2;}
int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
for(int t=0;t<len;t++)inSeg[p[a+t]]=1;
long long ovOld=0;for(int t=0;t<len;t++)ovOld+=ovf(p[a+t],a+t);
int nE=0;
for(int t=0;t<len&&nE<240;t++){int m=p[a+t];
for(int u:pred[m])if(!inSeg[u]&&nE<240){sEz[nE]=u;sEp[nE]=a+t;sEk[nE]=0;nE++;}
for(int v:succ[m])if(!inSeg[v]&&nE<240){sEz[nE]=v;sEp[nE]=a+t;sEk[nE]=1;nE++;}}
long long eOld=0;for(int e=0;e<nE;e++){int pz=pos[sEz[e]],pm=sEp[e];eOld+=sEk[e]?amt(pm,pz):amt(pz,pm);}
double POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a],aP=PPS*invB,bO=POS*invB;
double baseV=(double)V[lab[prevN]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1];bool overNow=curC>Bw;double slackB=(double)(Bw-curC)*invB;
int nc=0;double cut=-cutK*T;const float*rowT=VT+lab[fN]*ST,*row=V+lab[lN]*ST;
{double bo=POd[a+len],bp=PPd[a+len];long long sh=0,ps=0;int qmax=min(n,a+len-1+sR);
for(int q=a+len;q<=qmax;q++){int y=p[q];sh+=ovf(y,q-len)-ovf(y,q);
for(int u:pred[y])if(!inSeg[u]){int pu=pos[u];if(pu>=a+len&&pu<q)ps-=amt(pu-len,q)-amt(pu,q);else ps+=amt(pu,q-len)-amt(pu,q);}
for(int v:succ[y])if(!inSeg[v]){int pv=pos[v];if(pv>=a+len&&pv<q)ps-=amt(q,pv-len)-amt(q,pv);else ps+=amt(q-len,pv)-amt(q,pv);}
int d=q-(a+len-1);long long mem=-ovOld;for(int t=0;t<len;t++)mem+=ovf(p[a+t],a+t+d);
long long em=-eOld;for(int e=0;e<nE;e++){int pz=pos[sEz[e]];if(pz>=a+len&&pz<=q)pz-=len;int pm=sEp[e]+d;em+=sEk[e]?amt(pm,pz):amt(pz,pm);}
double ct=(POd[q+1]-bo)*aP-(PPd[q+1]-bp)*bO;if(ct>slackB&&!overNow)continue;long long dv=sh+ps+mem+em;
double dF=baseV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct-wP*(double)dv;if(dF>cut){cq[nc]=q;cF[nc]=dF;cDv[nc]=(int)dv;nc++;}}}
{double bo=POd[a],bp=PPd[a];long long sh=0,ps=0;int qmin=max(0,a-1-sR);
for(int q=a-2;q>=qmin;q--){int py=q+1,y=p[py];sh+=ovf(y,py+len)-ovf(y,py);
for(int u:pred[y])if(!inSeg[u]){int pu=pos[u];if(pu>py&&pu<a)ps-=amt(pu+len,py)-amt(pu,py);else ps+=amt(pu,py+len)-amt(pu,py);}
for(int v:succ[y])if(!inSeg[v]){int pv=pos[v];if(pv>py&&pv<a)ps-=amt(py,pv+len)-amt(py,pv);else ps+=amt(py+len,pv)-amt(py,pv);}
int d=(q+1)-a;long long mem=-ovOld;for(int t=0;t<len;t++)mem+=ovf(p[a+t],a+t+d);
long long em=-eOld;for(int e=0;e<nE;e++){int pz=pos[sEz[e]];if(pz>=q+1&&pz<=a-1)pz+=len;int pm=sEp[e]+d;em+=sEk[e]?amt(pm,pz):amt(pz,pm);}
double ct=(bp-PPd[q+1])*bO-(bo-POd[q+1])*aP;if(ct>slackB&&!overNow)continue;long long dv=sh+ps+mem+em;
double dF=baseV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct-wP*(double)dv;if(dF>cut){cq[nc]=q;cF[nc]=dF;cDv[nc]=(int)dv;nc++;}}}
for(int t=0;t<len;t++)inSeg[p[a+t]]=0;
if(nc==0)continue;int ch=sampleHB(nc,invTc,simd);if(ch<0)continue;int q=cq[ch],dvC=cDv[ch];
int i,k,s0;if(q>=a+len){i=a;k=q+1;s0=q+1-len;}else{i=q+1;k=a+len;s0=q+1;}
double oldG=0,oldE=0;for(int x=a;x<a+len-1;x++){oldG+=eS[x];oldE+=eR[x];}oldG+=(double)eS[a-1]+eS[a+len-1];oldE+=(double)eR[a-1]+eR[a+len-1];oldG+=eS[q];oldE+=eR[q];
ll dC=0;{ll POSl=PO[a+len]-PO[a],PPSl=PP[a+len]-PP[a];if(q>=a+len)dC+=(PO[q+1]-PO[a+len])*PPSl-POSl*(PP[q+1]-PP[a+len]);else dC+=POSl*(PP[a]-PP[q+1])-(PO[a]-PO[q+1])*PPSl;}
if(!overNow&&curC+dC>Bw)continue;acc++;lsA[len>3]++;vio+=dvC;
if(q>=a+len){rotate(p+a,p+a+len,p+q+1);int cnt=q-a-len;memmove(eS+a,eS+a+len,sizeof(float)*cnt);memmove(eR+a,eR+a+len,sizeof(float)*cnt);memmove(eV+a,eV+a+len,sizeof(float)*cnt);}
else{rotate(p+q+1,p+a,p+a+len);int cnt=a-q-2;memmove(eS+q+1+len,eS+q+1,sizeof(float)*cnt);memmove(eR+q+1+len,eR+q+1,sizeof(float)*cnt);memmove(eV+q+1+len,eV+q+1,sizeof(float)*cnt);}
for(int x=i;x<k;x++){int v=p[x];pl[x]=lab[v];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];POd[x+1]=(double)PO[x+1];PPd[x+1]=(double)PP[x+1];POf[x+1]=(float)PO[x+1];PPf[x+1]=(float)PP[x+1];}
double newG=0,newE=0;auto setE=[&](int x){int u1=p[x],u2=p[x+1];SR w=W[u1*ST+u2];eS[x]=w.s;eR[x]=w.r;eV[x]=V[lab[u1]*ST+lab[u2]];newG+=w.s;newE+=w.r;};
for(int x=s0-1;x<s0+len;x++)setE(x);if(i-1!=s0-1)setE(i-1);if(k-1!=s0+len-1)setE(k-1);
curG+=newG-oldG;curE+=newE-oldE;curC+=dC;
CB
continue;}
'''
rep("if(lenSel>n-1)lenSel=1;", "if(lenSel>n-1)lenSel=1;" + SOFT)
open(sys.argv[2], "w").write(src)
