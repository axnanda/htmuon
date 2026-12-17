#!/usr/bin/env python3
"""mk_soft.py SRC OUT [cpu]: r2 + soft windows/precedence phase (env SOFT=1 enables; experiment knobs SE, SW0, SW1, SR, SL).
Soft phase (el < SE): every iteration is a scalar heat-bath segment insertion (forward orientation, len <= SL, +-SR
positions) whose candidates are charged wP(el) per unit of violation: window overshoot of the movers (analytic per
position) and of every shifted agent (accumulated along the scan), and violated precedence pairs between movers and the
agents they pass (reduced DAG, which is violation-free iff the order is feasible). wP = base*SW0*(SW1/SW0)^(el/SE).
At el >= SE: hard mode (r2 unchanged) as soon as the state is feasible; wP grows x1.5 per check until then; fallback to
the feasible record after SE+0.1. Only feasible states are recorded (CB / consider / harvest re-validate)."""
import sys
src = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global src
    assert src.count(a) == cnt, (a[:70], src.count(a))
    src = src.replace(a, b)
if 'cpu' in sys.argv[3:]:
    rep("wallSlack=3.75", "wallSlack=100")
# globals: violation counter, dv store, segment marks
rep("static double curG,curE;static ll curC;", "static double curG,curE;static ll curC;static int vio=0;static int cDv[4*MAXN+16];static char inSeg[MAXN+2];")
# record only feasible states
rep("#define CB if(curC<=B){", "#define CB if(curC<=B&&!vio){")
rep("auto consider=[&](){\nif(curC>B)return;", "auto consider=[&](){\nif(curC>B||vio)return;")
rep("if(x&&curC<=B)hI(hR,hF,p);", "if(x&&curC<=B&&!vio)hI(hR,hF,p);")
# knobs + state (after T0/T1 are known; base is final there)
rep("double T=T0,invTc=1.0/T0;", "double T=T0,invTc=1.0/T0;\n"
    "auto knS=[&](const char*k,double d){const char*v=getenv(k);return v?atof(v):d;};\n"
    "bool softOn=knS(\"SOFT\",0)>0;const double sE=knS(\"SE\",0.6),sW0=knS(\"SW0\",0.01),sW1=knS(\"SW1\",30.0);const int sR=(int)knS(\"SR\",64),sL=(int)knS(\"SL\",4);double wP=base*sW0;\n"
    "auto ovf=[&](int x,int t){return t<lo[x]?lo[x]-t:(t>hi[x]?t-hi[x]:0);};\n")
# schedule: inside the el block, right after the harvest trigger line
rep("if(n>=200&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);",
    "if(n>=200&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);\n"
    "if(softOn){if(el<sE)wP=base*sW0*pow(sW1/sW0,el/sE);else if(!vio){softOn=false;rebuildAll();rebuildV();PF}"
    "else if(el>sE+0.1){if(haveBest)memcpy(p,bestP,sizeof(int)*(n+2));vio=0;softOn=false;rebuildAll();rebuildV();PF}else wP*=1.5;"
    "if(getenv(\"STR\")&&(int)(el*50)!=(int)((el-0.0001)*50))fprintf(stderr,\"SOFT el %.3f T %.2e wP %.2e vio %d G %.0f C/B %.5f bestF %.6f\\n\",el,T,wP,vio,curG,(double)curC/B,bestF);}")
# the soft move, right after the length selection
rep("if(lenSel>n-1)lenSel=1;", "if(lenSel>n-1)lenSel=1;\n"
    "if(softOn&&!phase0){int len=min(lenSel,sL);if(len>n-1)len=1;int a=startAt(len);\n"
    "if((int)(r>>16&127)<tourP){int a2=startAt(len);if(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1])a=a2;}\n"
    "int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];\n"
    "for(int t=0;t<len;t++)inSeg[p[a+t]]=1;int ovOld=0;for(int t=0;t<len;t++)ovOld+=ovf(p[a+t],a+t);\n"
    "double POS=POd[a+len]-POd[a],PPS=PPd[a+len]-PPd[a],aP=PPS*invB,bO=POS*invB;\n"
    "double baseV=(double)V[lab[prevN]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1];bool overNow=curC>Bw;double slackB=(double)(Bw-curC)*invB;\n"
    "int nc=0;double cut=-cutK*T;const float*rowT=VT+lab[fN]*ST,*row=V+lab[lN]*ST;\n"
    "{double bo=POd[a+len],bp=PPd[a+len];int sh=0,pr=0;int qmax=min(n,a+len-1+sR);\n"
    "for(int q=a+len;q<=qmax;q++){int y=p[q];sh+=ovf(y,q-len)-ovf(y,q);for(int u:pred[y])pr+=inSeg[u];for(int v:succ[y])pr-=inSeg[v];\n"
    "int d=q-(a+len-1),mem=-ovOld;for(int t=0;t<len;t++)mem+=ovf(p[a+t],a+t+d);\n"
    "double ct=(POd[q+1]-bo)*aP-(PPd[q+1]-bp)*bO;if(ct>slackB&&!overNow)continue;int dv=sh+pr+mem;\n"
    "double dF=baseV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct-wP*dv;if(dF>cut){cq[nc]=q;cF[nc]=dF;cDv[nc]=dv;nc++;}}}\n"
    "{double bo=POd[a],bp=PPd[a];int sh=0,pr=0;int qmin=max(0,a-1-sR);\n"
    "for(int q=a-2;q>=qmin;q--){int y=p[q+1];sh+=ovf(y,q+1+len)-ovf(y,q+1);for(int v:succ[y])pr+=inSeg[v];for(int u:pred[y])pr-=inSeg[u];\n"
    "int d=(q+1)-a,mem=-ovOld;for(int t=0;t<len;t++)mem+=ovf(p[a+t],a+t+d);\n"
    "double ct=(bp-PPd[q+1])*bO-(bo-POd[q+1])*aP;if(ct>slackB&&!overNow)continue;int dv=sh+pr+mem;\n"
    "double dF=baseV+((double)rowT[pl[q]]+row[pl[q+1]]-eV[q])-ct-wP*dv;if(dF>cut){cq[nc]=q;cF[nc]=dF;cDv[nc]=dv;nc++;}}}\n"
    "for(int t=0;t<len;t++)inSeg[p[a+t]]=0;\n"
    "if(nc==0)continue;int ch=sampleHB(nc,invTc,simd);if(ch<0)continue;int q=cq[ch],dvC=cDv[ch];\n"
    "int i,k,s0;if(q>=a+len){i=a;k=q+1;s0=q+1-len;}else{i=q+1;k=a+len;s0=q+1;}\n"
    "double oldG=0,oldE=0;for(int x=a;x<a+len-1;x++){oldG+=eS[x];oldE+=eR[x];}oldG+=(double)eS[a-1]+eS[a+len-1];oldE+=(double)eR[a-1]+eR[a+len-1];oldG+=eS[q];oldE+=eR[q];\n"
    "ll dC=0;{ll POSl=PO[a+len]-PO[a],PPSl=PP[a+len]-PP[a];if(q>=a+len)dC+=(PO[q+1]-PO[a+len])*PPSl-POSl*(PP[q+1]-PP[a+len]);else dC+=POSl*(PP[a]-PP[q+1])-(PO[a]-PO[q+1])*PPSl;}\n"
    "if(!overNow&&curC+dC>Bw)continue;acc++;lsA[len>3]++;vio+=dvC;\n"
    "if(q>=a+len){rotate(p+a,p+a+len,p+q+1);int cnt=q-a-len;memmove(eS+a,eS+a+len,sizeof(float)*cnt);memmove(eR+a,eR+a+len,sizeof(float)*cnt);memmove(eV+a,eV+a+len,sizeof(float)*cnt);}\n"
    "else{rotate(p+q+1,p+a,p+a+len);int cnt=a-q-2;memmove(eS+q+1+len,eS+q+1,sizeof(float)*cnt);memmove(eR+q+1+len,eR+q+1,sizeof(float)*cnt);memmove(eV+q+1+len,eV+q+1,sizeof(float)*cnt);}\n"
    "for(int x=i;x<k;x++){int v=p[x];pl[x]=lab[v];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];POd[x+1]=(double)PO[x+1];PPd[x+1]=(double)PP[x+1];POf[x+1]=(float)PO[x+1];PPf[x+1]=(float)PP[x+1];}\n"
    "double newG=0,newE=0;auto setE=[&](int x){int u1=p[x],u2=p[x+1];SR w=W[u1*ST+u2];eS[x]=w.s;eR[x]=w.r;eV[x]=V[lab[u1]*ST+lab[u2]];newG+=w.s;newE+=w.r;};\n"
    "for(int x=s0-1;x<s0+len;x++)setE(x);if(i-1!=s0-1)setE(i-1);if(k-1!=s0+len-1)setE(k-1);\n"
    "curG+=newG-oldG;curE+=newE-oldE;curC+=dC;\nCB\ncontinue;}\n")
open(sys.argv[2], "w").write(src)
