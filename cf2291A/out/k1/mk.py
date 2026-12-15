import sys
s=open('/home/user/htmuon/cf2291A/sol_g4.cpp').read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a,s.count(a))
    s=s.replace(a,b)
# knobs
rep("for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}",
"""for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}
int cyK=(int)param("CYK",1);double rh0=param("RH0",.4),rh1=param("RH1",.8),rhD=param("RHD",1),gbK=param("GBK",1),qW=param("QW",0),c0x=param("C0X",1);int rhB=(int)param("RHB",1);
bool cyOn=gS&&ada&&cyK>1;int cyI=0;double uS=0,TadS=-1,dAvg=-1;const double cyTot=1+(cyK-1)*(rh1-rh0)+(c0x-1)*rh1;
static int cbS[MAXN+1],cbC[MAXN+1];for(int u=0;u<=n;u++){cbS[u]=-1;cbC[u]=0;}double bbK=param("BBK",0);""")
rep("""double el=maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR;
if(el>=1.0){""","""double el=maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR;
uS=el;
if(cyOn&&el<1.0){
double u=el*cyTot,a1=rh1*c0x;uS=u;int c=u<a1?0:1+(int)((u-a1)/(rh1-rh0));if(c>cyK-1)c=cyK-1;
el=c==0?u/c0x:rh0+(u-a1-(c-1)*(rh1-rh0));
if(c==0&&TadS<0&&el>=rh0)TadS=Tad;
if(c!=cyI){cyI=c;
if(verbose)fprintf(stderr,"REHEAT %d el=%.3f cur=%.5f best=%.5f\\n",c,el,scoreOf(curG,curE,curC),bestF);
if(haveBest&&bbK>0){for(int x=1;x<n;x++){int a=bestP[x],b=bestP[x+1];if(cbS[a]==b)cbC[a]++;else{cbS[a]=b;cbC[a]=1;}}}
if(rhB&&haveBest){memcpy(p,bestP,sizeof(int)*(n+2));rebuildAll();invQG=1.0/(Qsum+curG+1e-6);rebuildV();for(int x=0;x<=n+1;x++){POd[x]=(double)PO[x];PPd[x]=(double)PP[x];}}
if(TadS>0)Tad=TadS;adIt=iters;adAcc=acc;
if(rhD!=1)for(int u=0;u<n;u++)ema[u]*=(float)rhD;
GB*=gbK;
}
}
if(el>=1.0){""")
rep("if(gS&&(int)(el*200)!=lastEma){lastEma=(int)(el*200);","""if(gS&&(int)(uS*200)!=lastEma){lastEma=(int)(uS*200);
float wq=1;if(qW>0){double d=bestF-scoreOf(curG,curE,curC);if(d<0)d=0;if(dAvg<0)dAvg=d;dAvg=dAvg*.9+d*.1;wq=(float)exp(-qW*(d/(dAvg+1e-12)-1));if(wq>3)wq=3;}
const float e1=.1f*wq>.5f?.5f:.1f*wq,e0=1-e1;""")
rep("if(cand[u]==v)ema[u]=ema[u]*.9f+.1f;else{ema[u]*=.9f;if(ema[u]<.15f){cand[u]=v;ema[u]=.1f;}}}\nema[p[n]]*=.9f;}",
    "if(cand[u]==v)ema[u]=ema[u]*e0+e1;else{ema[u]*=e0;if(ema[u]<.15f){cand[u]=v;ema[u]=e1;}}}\nema[p[n]]*=e0;}")
rep("if(gS&&el>=gE2&&el<1.0-fU){","if(gS&&uS>=gE2&&(el<1.0-fU||cyI<cyK-1)){")
rep("gw[u]=(ema[u]-.4f)/.6f*.999f+.001f;}}","gw[u]=(ema[u]-.4f)/.6f*.999f+.001f;if(bbK>0&&cbS[u]==cand[u]&&cbC[u]>=2)gw[u]*=1+(float)bbK;}}")
rep("if(glueOn&&el>1.0-fU){glueOn=false;rebuildV();}","if(glueOn&&el>1.0-fU&&cyI>=cyK-1){glueOn=false;rebuildV();Tad*=param(\"TRM\",1);}")
open(sys.argv[1],'w').write(s)
