import sys
s=open('sol_s8.cpp').read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a,s.count(a))
    s=s.replace(a,b)
# decls before rebuildV
rep("auto rebuildV=[&](){",
"static int gn[MAXN+1],parP[2][MAXN+2];bool glueOn=false;const float GB=1.0f,GH=0.5f;\nauto rebuildV=[&](){")
rep("for(int x=0;x<=n;x++)eV[x]=V[pl[x]*ST+pl[x+1]];\n};",
"if(glueOn)for(int u=0;u<n;u++)if(gn[u]>=0){V[lab[u]*ST+lab[gn[u]]]+=GB;VT[lab[gn[u]]*ST+lab[u]]+=GB;}\nfor(int x=0;x<=n;x++)eV[x]=V[pl[x]*ST+pl[x+1]];\n};")
rep("const int pBlockEnd=100-pSw-pRv-pCy;",
"""const int pBlockEnd=100-pSw-pRv-pCy;
bool gGate=n>=(int)param("GN",200)&&restricted*4<=n&&haveStart&&maxIt==0&&fast;if(getenv("GATE"))gGate=atoi(getenv("GATE"))!=0&&haveStart&&maxIt==0;
int nPar=gGate?(int)param("NPAR",2):0,stage=0,gMode=param("GLUE",1),gK=param("GK",2);
double fP=param("FP",.22),EL0=0,gEL=param("EL0",.3),fU=param("FU",.13),parF[2];
if(nPar)SA_DUR*=fP;""")
rep("""if(el>=1.0){
runsLeft--;""","""if(el>=1.0&&stage<nPar){
memcpy(parP[stage],bestP,sizeof(int)*(n+2));parF[stage]=bestF;stage++;
if(stage<nPar){memcpy(p,startP,sizeof(int)*(n+2));bestF=-1e300;haveBest=false;SA_DUR=fP*(TL-(SA_START-T_START))/(1.0-fP*(stage-1)>0?1.0:1.0);}
else{
int b=nPar>1&&parF[1]>parF[0];
memcpy(p,parP[b],sizeof(int)*(n+2));bestF=parF[b];memcpy(bestP,p,sizeof(int)*(n+2));
static int sb[MAXN+1];for(int u=0;u<=n;u++)gn[u]=sb[u]=-1;
int ng=0;
if(nPar>1){for(int x=1;x<n;x++)sb[parP[1-b][x]]=parP[1-b][x+1];for(int x=1;x<n;x++)if(sb[p[x]]==p[x+1]){gn[p[x]]=p[x+1];ng++;}}
else for(int x=1;x<n;x++){int u=p[x],v=p[x+1];bool f1=false,f2=false;for(int t=0;t<gK&&t<KN;t++){f1|=nbS[u*KN+t]==v;f2|=nbP[v*KN+t]==u;}if(gMode==2?f1&&f2:gMode==3?f1||f2:f1){gn[u]=v;ng++;}}
if(verbose){int hist[8]={},c=1;for(int x=1;x<=n;x++){if(x<n&&gn[p[x]]==p[x+1])c++;else{hist[c>7?7:c]++;c=1;}}
fprintf(stderr,"GLUE parents %.6f %.6f glued=%d/%d (%.3f) chains:",parF[0],nPar>1?parF[1]:0.,ng,n-1,(double)ng/(n-1));for(int t=1;t<8;t++)fprintf(stderr," %d",hist[t]);fprintf(stderr,"\\n");}
glueOn=gMode!=0;EL0=gEL;SA_DUR=TL-(tnow-T_START);
}
rebuildAll();invQG=1.0/(Qsum+curG+1e-6);consider();
fast=n>=fastN&&Qsum+curG>8000.0;if(!fast)glueOn=false;{rebuildV();for(int x=0;x<=n+1;x++){POd[x]=(double)PO[x];PPd[x]=(double)PP[x];}}
SA_START=tnow;el=0;lastReb=0;adIt=-1;qDone=false;pLq=pLq0;for(int t=0;t<2;t++)lsEP[t]=lsEA[t]=0;
}
if(el>=1.0){
runsLeft--;""")
rep("""if(!ada){
if(qFrac>0)""","""if(glueOn&&el>1.0-fU){glueOn=false;rebuildV();if(verbose)fprintf(stderr,"UNGLUE best=%.6f\\n",bestF);}
el=EL0+(1.0-EL0)*el;
if(!ada){
if(qFrac>0)""")
rep("else if(!nf)fast=false;}","else if(!nf){fast=false;if(glueOn){glueOn=false;rebuildV();}}}")
# skip move
rep("""int x=p[a];
int succMin=n+1,predMax=0;
for(int s:succ[x]){int ps=pos[s];if(ps<succMin)succMin=ps;}
for(int s:pred[x]){int ps=pos[s];if(ps>predMax)predMax=ps;}
double ox=(double)Ov[x]*invB,px=(double)PIv[x]*invB;""","""if(glueOn&&eV[a-1]+eV[a]>GH)continue;
int x=p[a];
int succMin=n+1,predMax=0;
for(int s:succ[x]){int ps=pos[s];if(ps<succMin)succMin=ps;}
for(int s:pred[x]){int ps=pos[s];if(ps>predMax)predMax=ps;}
double ox=(double)Ov[x]*invB,px=(double)PIv[x]*invB;""")
# fast HB
rep("""pickCut(a,len);lsP[len>3]++;
int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
int mSr=1<<30,mSl=1<<30,succMin=n+1,predMax=0,mSrR=1<<30,mSlR=1<<30;
for(int t=0;t<len;t++){int x=a+t;int u=p[x];
mSr=min(mSr,sr[x]);mSl=min(mSl,sl[x]);
int nx=a+len-1-t;mSrR=min(mSrR,hi[u]-nx);mSlR=min(mSlR,nx-lo[u]);
for(int s:succ[u]){int ps=pos[s];if(ps>=a+len&&ps<succMin)succMin=ps;}
for(int s:pred[u]){int ps=pos[s];if(ps<a&&ps>predMax)predMax=ps;}}
double POS=""","""pickCut(a,len);
if(glueOn){while(eV[a-1]>GH){a--;len++;}while(eV[a+len-1]>GH)len++;}
lsP[len>3]++;
int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];
int mSr=1<<30,mSl=1<<30,succMin=n+1,predMax=0,mSrR=1<<30,mSlR=1<<30;
for(int t=0;t<len;t++){int x=a+t;int u=p[x];
mSr=min(mSr,sr[x]);mSl=min(mSl,sl[x]);
int nx=a+len-1-t;mSrR=min(mSrR,hi[u]-nx);mSlR=min(mSlR,nx-lo[u]);
for(int s:succ[u]){int ps=pos[s];if(ps>=a+len&&ps<succMin)succMin=ps;}
for(int s:pred[u]){int ps=pos[s];if(ps<a&&ps>predMax)predMax=ps;}}
double POS=""")
# swap HB
rep("""if(tourK>2){a2=startAt(1);if(eV[a2-1]+eV[a2]<eV[a-1]+eV[a])a=a2;}}
int x=p[a];
int D=n;""","""if(tourK>2){a2=startAt(1);if(eV[a2-1]+eV[a2]<eV[a-1]+eV[a])a=a2;}}
if(glueOn&&eV[a-1]+eV[a]>GH)continue;
int x=p[a];
int D=n;""")
rep("int la=j-i,lb=k-j;\n{bool ok=true;for(int x=i;x<j;x++)if(sr[x]<lb)","int la=j-i,lb=k-j;\nif(glueOn&&eV[i-1]+eV[j-1]+eV[k-1]>GH)continue;\n{bool ok=true;for(int x=i;x<j;x++)if(sr[x]<lb)")
rep("if(c>n)continue;\nint x=p[a],y=p[b],z=p[c];","if(c>n)continue;\nif(glueOn&&eV[a-1]+eV[a]+eV[b-1]+eV[b]+eV[c-1]+eV[c]>GH)continue;\nint x=p[a],y=p[b],z=p[c];")
rep("if(b>n||b-a<2)continue;\nint x=p[a],y=p[b];int d=b-a;","if(b>n||b-a<2)continue;\nif(glueOn&&eV[a-1]+eV[a]+eV[b-1]+eV[b]>GH)continue;\nint x=p[a],y=p[b];int d=b-a;")
rep("int i=1+rnk(n-L+1),k=i+L;\nbool ok=true;","int i=1+rnk(n-L+1),k=i+L;\nbool ok=true;\nif(glueOn)for(int x=i-1;x<k;x++)if(eV[x]>GH)ok=false;\nif(!ok)continue;")
open('sol_g3.cpp','w').write(s)
