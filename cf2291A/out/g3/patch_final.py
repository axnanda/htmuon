import sys
s=open('sol_s8.cpp').read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a,s.count(a))
    s=s.replace(a,b)
rep("auto rebuildV=[&](){",
"static int gn[MAXN+1],snapP[MAXN+2];bool glueOn=false;float GB=0;\nauto rebuildV=[&](){")
rep("for(int x=0;x<=n;x++)eV[x]=V[pl[x]*ST+pl[x+1]];\n};",
"if(glueOn)for(int u=0;u<n;u++)if(gn[u]>=0){V[lab[u]*ST+lab[gn[u]]]+=GB;VT[lab[gn[u]]*ST+lab[u]]+=GB;}\nfor(int x=0;x<=n;x++)eV[x]=V[pl[x]*ST+pl[x+1]];\n};")
rep("const int pBlockEnd=100-pSw-pRv-pCy;",
"""const int pBlockEnd=100-pSw-pRv-pCy;
// soft backbone: edges that persist over a schedule window get a score bonus (loose instances only)
int gS=param("GATE",n>=200&&restricted*2<=n)&&haveStart;
double gRoll=param("GR",.1),gE1=param("E1",.25),gE2=param("E2",.35),fU=param("FU",.13);GB=param("GBM",.3)*base;""")
rep("""if(!ada){
if(qFrac>0)""","""if(gS==1&&el>=gE1){memcpy(snapP,p,sizeof(int)*(n+2));gS=2;}
else if(gS==2&&el>=gE2&&el<1.0-fU){
if(fast){
static int sb[MAXN+1];for(int u=0;u<=n;u++)gn[u]=sb[u]=-1;
int ng=0;for(int x=1;x<n;x++)sb[snapP[x]]=snapP[x+1];
for(int x=1;x<n;x++)if(sb[p[x]]==p[x+1]){gn[p[x]]=p[x+1];ng++;}
if(verbose){int hist[8]={},c=1;for(int x=1;x<=n;x++){if(x<n&&gn[p[x]]==p[x+1])c++;else{hist[c>7?7:c]++;c=1;}}
fprintf(stderr,"GLUE el=%.2f glued=%d/%d (%.3f) chains:",el,ng,n-1,(double)ng/(n-1));for(int t=1;t<8;t++)fprintf(stderr," %d",hist[t]);fprintf(stderr,"\\n");}
glueOn=true;rebuildV();gE2+=gRoll;memcpy(snapP,p,sizeof(int)*(n+2));
}else gS=3;
}
if(glueOn&&el>1.0-fU){glueOn=false;rebuildV();}
if(!ada){
if(qFrac>0)""")
rep("else if(!nf)fast=false;}","else if(!nf){fast=false;if(glueOn){glueOn=false;rebuildV();}}}")
open('sol_g3.cpp','w').write(s)
