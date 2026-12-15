import sys
s=open('sol_g3.cpp').read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a)); s=s.replace(a,b)
rep("static int gn[MAXN+1],snapP[MAXN+2];bool glueOn=false;float GB=0;",
    "static int gn[MAXN+1],snapP[MAXN+2],gAge[MAXN+1],cand[MAXN+1];static float gw[MAXN+1],ema[MAXN+1];bool glueOn=false;float GB=0;")
rep("V[lab[u]*ST+lab[gn[u]]]+=GB;VT[lab[gn[u]]*ST+lab[u]]+=GB;}",
    "float b=GB*gw[u];V[lab[u]*ST+lab[gn[u]]]+=b;VT[lab[gn[u]]*ST+lab[u]]+=b;}")
rep('double gRoll=param("GR",.1),gE1=param("E1",.25),gE2=param("E2",.35),fU=param("FU",.13);GB=param("GBM",.3)*base;',
'''double gRoll=param("GR",.1),gE1=param("E1",.25),gE2=param("E2",.35),fU=param("FU",.13);const double gbm=param("GBM",.3),gbt=param("GBT",0),gAgeK=param("AGE",0),gDec=param("DEC",2),emaK=param("EMA",0),emaD=param("EMD",.9),emaTh=param("ETH",.5),emaLo=param("ELO",.3);const int emaGr=param("EGR",0),useBest=param("BST",0),gAgeMode=param("AGM",0);GB=gbm*base;
int lastDec=-1,lastEma=-1;for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gAge[u]=0;gw[u]=1;ema[u]=0;}''')
rep("if(gS==1&&el>=gE1){memcpy(snapP,p,sizeof(int)*(n+2));gS=2;}",
'''if(gS){double sc=el>gDec?(1.0-fU-el)/(1.0-fU-gDec):1.0;if(sc<0)sc=0;GB=(float)((gbt>0?gbt*T:gbm*base)*sc);}
if(emaK>0&&gS&&gS<3&&el>=gE1&&(int)(el*emaK)!=lastEma){lastEma=(int)(el*emaK);
for(int x=1;x<n;x++){int u=p[x],v=p[x+1];if(cand[u]==v)ema[u]=ema[u]*emaD+(1-emaD);else{ema[u]*=emaD;if(ema[u]<emaLo){cand[u]=v;ema[u]=1-emaD;}}}ema[p[n]]*=emaD;}
if(gS==1&&el>=gE1){memcpy(snapP,p,sizeof(int)*(n+2));gS=2;}''')
rep('''static int sb[MAXN+1];for(int u=0;u<=n;u++)gn[u]=sb[u]=-1;
int ng=0;for(int x=1;x<n;x++)sb[snapP[x]]=snapP[x+1];
for(int x=1;x<n;x++)if(sb[p[x]]==p[x+1]){gn[p[x]]=p[x+1];ng++;}''',
'''static int sb[MAXN+1],og[MAXN+1];for(int u=0;u<=n;u++){og[u]=gn[u];gn[u]=sb[u]=-1;}
int ng=0;
if(emaK>0){for(int u=0;u<n;u++)if(cand[u]>=0&&ema[u]>=emaTh){gn[u]=cand[u];gw[u]=emaGr?(ema[u]-emaTh)/(1-emaTh)*.999f+.001f:1;ng++;}}
else{
const int*sp=useBest&&haveBest?bestP:snapP;
for(int x=1;x<n;x++)sb[sp[x]]=sp[x+1];
for(int x=1;x<n;x++)if(sb[p[x]]==p[x+1]){int u=p[x];gn[u]=p[x+1];ng++;
gAge[u]=og[u]==gn[u]?gAge[u]+1:1;
if(gAgeK>0){double w=gAgeMode?gAgeK+(1-gAgeK)*(gAge[u]-1)/3.0:gAgeK*gAge[u];gw[u]=w>1?1:w;}}
if(useBest==2&&haveBest){for(int x=1;x<n;x++)sb[bestP[x]]=bestP[x+1];for(int u=0;u<n;u++)if(gn[u]<0&&sb[u]>=0){/*none*/}}
}''')
rep("if((fabs(invQG/invV-1.0)>rebTh||(int)(el*20)!=lastReb)){",
    "if((fabs(invQG/invV-1.0)>rebTh||(int)(el*20)!=lastReb||(glueOn&&(gbt>0||el>gDec)&&(int)(el*100)!=lastDec))){lastDec=(int)(el*100);")
open('out/g4/v1.cpp','w').write(s)
