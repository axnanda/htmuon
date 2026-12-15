import sys
s=open('sol_g4.cpp').read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a,s.count(a))
    s=s.replace(a,b)
rep("{double sS=0,sR=0;int cnt=0;for(int t=0;t<2000;t++){int a=rnk(n),b=rnk(n);if(a==b)continue;sS+=W[a*ST+b].s;sR+=W[a*ST+b].r;cnt++;}",
"bool spS=false;\n{double sS=0,sR=0;int cnt=0,zS=0;for(int t=0;t<2000;t++){int a=rnk(n),b=rnk(n);if(a==b)continue;sS+=W[a*ST+b].s;sR+=W[a*ST+b].r;zS+=W[a*ST+b].s==0;cnt++;}\nspS=zS*2>cnt;")
rep("static int gn[MAXN+1],cand[MAXN+1];static float gw[MAXN+1],ema[MAXN+1];bool glueOn=false;float GB=0;",
"static int gu[4*MAXN+4],gv[4*MAXN+4],cand[2][MAXN+1][2];static float gwt[4*MAXN+4],ema[2][MAXN+1][2],em2[2][MAXN+1][2];int gc=0;bool glueOn=false;float GB=0;")
rep("if(glueOn)for(int u=0;u<n;u++)if(gn[u]>=0){float b=GB*gw[u];V[lab[u]*ST+lab[gn[u]]]+=b;VT[lab[gn[u]]*ST+lab[u]]+=b;}",
"if(glueOn)for(int i=0;i<gc;i++){float b=GB*gwt[i];V[lab[gu[i]]*ST+lab[gv[i]]]+=b;VT[lab[gv[i]]*ST+lab[gu[i]]]+=b;}")
rep("double gE2=.1,fU=.13;GB=.3*base;\nfor(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}",
"""double gE2=param("E2",.1),fU=param("FU",.13);
double GB0=param("GBM",.3)*base*(spS?param("SPM",1):1)*(openRoute?param("GBO",1):mixed?param("GBX",1):param("GBC",1));GB=GB0;
if(verbose)fprintf(stderr,"fam sp=%d open=%d mixed=%d\\n",(int)spS,(int)openRoute,(int)mixed);
const int gK=param("K",1),gPred=param("PRED",0),gNS=param("NS",200),gTS=param("TSM",0),gQW=param("QW",0);
const float gD=param("DEC",.9),gD2=param("DS",.97),gRT=param("RTH",.15),gPT=param("PTH",.4),gA=param("TSA",.5),gW2=param("W2",1);
const float gGam=param("GAM",1);const double gR0=param("GR0",1),gR1=param("GR1",1);
const double gQM=param("QM",1),gRes=param("RES",0),fU2=param("FU2",0),gStep=param("STEP",.05);double gbar=0;bool gResOn=false;
memset(cand,-1,sizeof cand);memset(ema,0,sizeof ema);memset(em2,0,sizeof em2);
auto gUpd=[&](int*c,float*e,float*e2,int v){bool f=false;int wk=0;for(int k=0;k<gK;k++){e[k]*=gD;e2[k]*=gD2;if(c[k]==v&&v>=0){e[k]+=1-gD;e2[k]+=1-gD2;f=true;}if(e[k]<e[wk])wk=k;}
if(!f&&v>=0&&e[wk]<gRT){c[wk]=v;e[wk]=1-gD;e2[wk]=1-gD2;}};
auto gPres=[&](float a,float b){return gTS==1?gA*a+(1-gA)*b:gTS==2?min(a,b):gTS==3?max(a,b):a;};""")
rep("""if(gS&&(int)(el*200)!=lastEma){lastEma=(int)(el*200);
for(int x=1;x<n;x++){int u=p[x],v=p[x+1];if(cand[u]==v)ema[u]=ema[u]*.9f+.1f;else{ema[u]*=.9f;if(ema[u]<.15f){cand[u]=v;ema[u]=.1f;}}}
ema[p[n]]*=.9f;}""",
"""if(gS&&(int)(el*gNS)!=lastEma){lastEma=(int)(el*gNS);bool ok=true;
if(gQW){double g=scoreOf(curG,curE,curC)-bestF;if(g>0)g=0;ok=g>=gbar*gQM;gbar=gbar*.9+g*.1;}
if(ok){for(int x=1;x<=n;x++){int u=p[x],v=x<n?p[x+1]:-1;gUpd(cand[0][u],ema[0][u],em2[0][u],v);}
if(gPred)for(int x=1;x<=n;x++){int u=p[x],v=x>1?p[x-1]:-1;gUpd(cand[1][u],ema[1][u],em2[1][u],v);}}}""")
rep("""for(int u=0;u<n;u++){gn[u]=-1;if(cand[u]>=0&&ema[u]>=.4f){gn[u]=cand[u];gw[u]=(ema[u]-.4f)/.6f*.999f+.001f;}}
glueOn=true;rebuildV();gE2+=.05;""",
"""gc=0;for(int u=0;u<n;u++)for(int k=0;k<gK;k++){float pr=gPres(ema[0][u][k],em2[0][u][k]);if(cand[0][u][k]>=0&&pr>=gPT){gu[gc]=u;gv[gc]=cand[0][u][k];gwt[gc++]=((pr-gPT)/(1-gPT)*.999f+.001f)*(k&&ema[0][u][k]<ema[0][u][0]||!k&&gK>1&&ema[0][u][0]<ema[0][u][1]?gW2:1.f);}}
if(gPred)for(int v=0;v<n;v++)for(int k=0;k<gK;k++){float pr=gPres(ema[1][v][k],em2[1][v][k]);int u=cand[1][v][k];if(u>=0&&pr>=gPT){float w=(pr-gPT)/(1-gPT)*.999f+.001f,w0=0;
for(int j=0;j<gK;j++)if(cand[0][u][j]==v){float q=gPres(ema[0][u][j],em2[0][u][j]);if(q>=gPT)w0=(q-gPT)/(1-gPT)*.999f+.001f;}
if(w>w0){gu[gc]=u;gv[gc]=v;gwt[gc++]=w-w0;}}}
if(gGam!=1)for(int i=0;i<gc;i++)gwt[i]=powf(gwt[i],gGam);
GB=GB0*(gR0+(gR1-gR0)*(el-.1)/(.77));glueOn=true;rebuildV();gE2+=gStep;""")
rep("if(glueOn&&el>1.0-fU){glueOn=false;rebuildV();}",
"if(glueOn&&el>1.0-fU&&!gResOn){if(gRes>0){gResOn=true;GB=GB0*gRes;}else glueOn=false;rebuildV();}\nif(glueOn&&gResOn&&el>1.0-fU2){glueOn=false;rebuildV();}")
open(sys.argv[1],'w').write(s)
