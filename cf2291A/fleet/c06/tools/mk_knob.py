#!/usr/bin/env python3
"""mk_knob.py SRC OUT [cpu]: experimental c06 build with env knobs (all inactive unless the c06 detector fires).
Detector: symC>0.3 -> power iteration on centred S+S^T (no RNG) -> labels; cK=1 assortative, 2 anti-assortative.
Knobs (env): KB base mult; KA0/KA1 adA0/adA1 mult; KLEN (1: odd->even lengths, 2: only 3->2 and long odd->even) for cK==2
(KLENW applies the same to cK==1); KHS/KHB pHS/pHB override; KH0/KH1 contrast homotopy (cK==1): V -= h*(blockmean-mean)*iv,
h = KH0*max(0,1-el/KH1); KLAM looseF-style cost weight log-multiplier (forces lamL; 0 = off); KT trace to stderr."""
import sys
src = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global src
    assert src.count(a) == cnt, (a[:60], src.count(a))
    src = src.replace(a, b)
if len(sys.argv) > 3 and sys.argv[3] == "cpu":
    rep("wallSlack=3.75", "wallSlack=100")
KN = 'static double kn(const char*k,double d){const char*v=getenv(k);return v?atof(v):d;}\n'
rep("int main(int argc,char**argv){", KN + "int main(int argc,char**argv){")
# detector + base knob (before T0/T1 are derived)
rep("bool gpSym=symC<=0.3;",
    "bool gpSym=symC<=0.3;\n"
    "int cK=0;static signed char cmL[MAXN];double cMw=0,cMb=0,cMm=0;\n"
    "if(symC>0.3){vector<double>v(n),w(n),rm(n,0);double gm2=0;for(int i=0;i<n;i++){for(int j=0;j<n;j++)if(j!=i)rm[i]+=W[i*ST+j].s+W[j*ST+i].s;rm[i]/=n;gm2+=rm[i]/n;}\n"
    "for(int i=0;i<n;i++)v[i]=(i*7919%13)-6.0;\n"
    "for(int it=0;it<12;it++){double vs=0,rv=0;for(int i=0;i<n;i++)vs+=v[i],rv+=rm[i]*v[i];for(int i=0;i<n;i++){double s=0;const SR*a=W+i*ST,*b=WT+i*ST;for(int j=0;j<n;j++)s+=(a[j].s+b[j].s)*v[j];w[i]=s-rm[i]*vs-rv+gm2*vs;}\n"
    "double nn=0;for(int i=0;i<n;i++)nn+=w[i]*w[i];nn=sqrt(nn)+1e-30;for(int i=0;i<n;i++)v[i]=w[i]/nn;}\n"
    "for(int i=0;i<n;i++)cmL[i]=v[i]>0;\n"
    "double sw=0,sb=0,cw=0,cb=0,s2=0;for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j){double s=W[i*ST+j].s;s2+=s*s;if(cmL[i]==cmL[j])sw+=s,cw++;else sb+=s,cb++;}\n"
    "if(cw>0&&cb>0){cMw=sw/cw;cMb=sb/cb;cMm=(sw+sb)/(cw+cb);double sd=sqrt(max(0.0,s2/(cw+cb)-cMm*cMm));if(fabs(cMw-cMb)>sd)cK=cMw>cMb?1:2;}}\n"
    "if(kn(\"KT\",0))fprintf(stderr,\"cK %d symC %.3f mw %.2f mb %.2f\\n\",cK,symC,cMw,cMb);\n"
    "if(cK){base*=kn(\"KB\",1);if(cK==1)base*=kn(\"KBW\",1);else base*=kn(\"KBA\",1);}\n"
    "const int kLen=cK==2?(int)kn(\"KLEN\",0):cK==1?(int)kn(\"KLENW\",0):0;const double kH0=cK==1?kn(\"KH0\",0):0,kH1=kn(\"KH1\",0.3);double hom=kH0,homV=-1;\n")
# Wait: WT is built before this point? check order at runtime (WT built right after initial order); assert below
rep("MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}",
    "MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}\n"
    "if(cK){adA0*=kn(\"KA0\",1);adA1*=kn(\"KA1\",1);pHS=(int)kn(\"KHS\",pHS);pHB=(int)kn(\"KHB\",pHB);if(kn(\"KLAM\",-1)>=0){lamL=kn(\"KLAM\",0);}}")
# homotopy in rebuildV (after the base V fill, before glue)
rep("if(glueOn)for(int u=0;u<n;u++)if(gn[u]>=0){float b=GB*gw[u];",
    "if(hom!=0){homV=hom;float dw=(float)(hom*(cMw-cMm))*iv,db=(float)(hom*(cMb-cMm))*iv;for(int i=0;i<=n;i++){int ci=labInv[i]<n?cmL[labInv[i]]:-1;if(ci<0)continue;float*v=V+i*ST,*vt=VT+i*ST;for(int j=0;j<=n;j++){int u=labInv[j];if(u>=n)continue;float d=cmL[u]==ci?dw:db;v[j]-=d;vt[j]-=d;}}}else homV=0;\n"
    "if(glueOn)for(int u=0;u<n;u++)if(gn[u]>=0){float b=GB*gw[u];")
# homotopy schedule + trace, at the el block (after the harvest line)
rep("if(n>=200&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);",
    "if(n>=200&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);\n"
    "if(kH0!=0){hom=kH0*max(0.0,1.0-el/kH1);if(fabs(hom-homV)>0.02||(hom==0&&homV!=0)){rebuildV();}}\n"
    "if(kn(\"KT\",0)&&(int)(el*100)!=(int)((el-1e-9)*100)+0){}")
# lenSel knob
rep("if(phase0&&p0Len>3&&(r>>2&3)==0){int L=4<<rnk(p0Lev);if(L>p0Len)L=p0Len;lenSel=1+rnk(L);}",
    "if(phase0&&p0Len>3&&(r>>2&3)==0){int L=4<<rnk(p0Lev);if(L>p0Len)L=p0Len;lenSel=1+rnk(L);}\n"
    "if(kLen&&!phase0){if(kLen==1){if(lenSel&1)lenSel++;}else if(kLen==2){if(lenSel>1&&(lenSel&1))lenSel--;}else if(kLen==3){if(lenSel==3)lenSel=2;}if(lenSel>lenMax&&lenMax>3)lenSel=lenMax&~1;}")
rep("+(thOn?thB:0.0))*1.001f+1e-30f;", "+(thOn?thB:0.0)+fabs(hom)*fabs(cMw-cMb)*fabs((double)iv))*1.001f+1e-30f;")
rep("if(sparseS)GB=(tl6?0.359994:0.45)*base;", "if(sparseS)GB=(tl6?0.359994:0.45)*base;if(cK){GB*=kn(\"KGB\",1);if(kn(\"KGS\",1)==0)gS=0;fU=kn(\"KFU\",fU);}")
rep("const float gThr=sparseS&&tl6?", "float gThr=sparseS&&tl6?")
rep("if(sparseS&&tl6)fU=0.128558;if(ldF)fU=0.11371;", "if(sparseS&&tl6)fU=0.128558;if(ldF)fU=0.11371;if(cK){fU=kn(\"KFU\",fU);if(kn(\"KGT\",-1)>0){gThr=(float)kn(\"KGT\",0);gDen=1.0f-gThr;}qF=kn(\"KQF\",qF);qM=kn(\"KQM\",qM);if(kn(\"KMG\",1)==0&&MGk){MGk=0;adA0/=1.24;adA1/=1.24;}}")
rep("for(int u=0;u<n;u++){gn[u]=-1;if(cand[u]>=0&&ema[u]>=gThr){gn[u]=cand[u];", "for(int u=0;u<n;u++){gn[u]=-1;if(cand[u]>=0&&ema[u]>=gThr&&!(kGX&&cK&&((cK==1)==(cmL[u]!=cmL[cand[u]])))){gn[u]=cand[u];")
rep("const int kLen=", "const int kGX=(int)kn(\"KGX\",0);const int kLen=")
rep("if(cK){GB*=kn(\"KGB\",1);", "if(cK){gE2=kn(\"KGE\",gE2);GB*=kn(\"KGB\",1);")
rep("if(cand[u]==v)ema[u]=ema[u]*.9f+.1f;else{ema[u]*=.9f;", "if(cand[u]==v)ema[u]=ema[u]*kEm+(1-kEm);else{ema[u]*=kEm;")
rep("const int kGX=", "const float kEm=cK?(float)kn(\"KEMA\",.9):.9f;const int kGX=")
rep("if(cK){base*=kn(\"KB\",1);", "if(cK==2&&kn(\"KG60\",0)>0)gpSym=true;if(cK==1&&kn(\"KG60W\",0)>0)gpSym=true;if(cK){base*=kn(\"KB\",1);")
rep("int tries=(n<75?0:openRoute?24:mixed?(scanDef?5:9):0);", "int tries=(n<75?0:openRoute?24:mixed?(scanDef?5:9):0);if(cK)tries=(int)kn(\"KTRY\",tries);")
rep("int tourK=scanDef?3:2;bool tourHop=false;", "int tourK=scanDef?3:2;bool tourHop=false;if(cK){tourK=(int)kn(\"KTK\",tourK);weight*=kn(\"KWT\",1);}")
open(sys.argv[2], "w").write(src)
