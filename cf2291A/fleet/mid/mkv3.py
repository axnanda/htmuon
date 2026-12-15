#!/usr/bin/env python3
# mkv3.py SRC DST : v2 knobs + heat-bath non-adjacent segment swap (PSS percent of iterations, SSL max length; default off)
import sys, subprocess
subprocess.run(['python3', 'mkv2.py', sys.argv[1], sys.argv[2]], check=True)
s = open(sys.argv[2]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a, s.count(a)); s = s.replace(a, b)
rep("int pHS=12;if(getenv(\"PHS\"))pHS=atoi(getenv(\"PHS\"));",
    "int pHS=12;if(getenv(\"PHS\"))pHS=atoi(getenv(\"PHS\"));int pSS=getenv(\"PSS\")?atoi(getenv(\"PSS\")):0,ssL=getenv(\"SSL\")?atoi(getenv(\"SSL\")):3;")
SS = r'''
if(typ2<pHB+pHS+pSS){
int L=2+(ssL>2?(int)rnk(ssL-1):0);
if(n<2*L+2)continue;
int a=1+rnk(n-L+1);
int mSr=1<<30,mSl=1<<30,succMinA=n+1,predMaxA=0;
for(int t=0;t<L;t++){int x=a+t,u=p[x];if(sr[x]<mSr)mSr=sr[x];if(sl[x]<mSl)mSl=sl[x];
for(int s2:succ[u]){int ps=pos[s2];if(ps>=a+L&&ps<succMinA)succMinA=ps;}
for(int s2:pred[u]){int ps=pos[s2];if(ps<a&&ps>predMaxA)predMaxA=ps;}}
const ll OAl=PO[a+L]-PO[a],PAl=PP[a+L]-PP[a];const double OA=(double)OAl,PA=(double)PAl;
const int Af=p[a],Al=p[a+L-1],pa1=p[a-1],paL=p[a+L];
const double eA=(double)eV[a-1]+eV[a+L-1];
bool overNow=curC>Bw;double slackB=(double)(Bw-curC)*invB;
int nc=0;double cut=-14.0*T;
const float*vRowPa1=V+lab[pa1]*ST,*vColPaL=VT+lab[paL]*ST,*vColAf=VT+lab[Af]*ST,*vRowAl=V+lab[Al]*ST;
{int bmax=min(n-L+1,succMinA-L);if(a+mSr<bmax)bmax=a+mSr;
for(int b=a+L+1;b<=bmax;b++){
int d=b-a;bool ok=true;for(int t=0;t<L;t++)if(sl[b+t]<d){ok=false;break;}
if(!ok)continue;
double OB=POd[b+L]-POd[b],PB=PPd[b+L]-PPd[b],OM=POd[b]-POd[a+L],PM=PPd[b]-PPd[a+L];
double ct=(OB*PM+OB*PA+OM*PA-OA*PM-OA*PB-OM*PB)*invB;
if(ct>slackB&&!overNow)continue;
double dF=(double)vRowPa1[pl[b]]+vColPaL[pl[b+L-1]]+vColAf[pl[b-1]]+vRowAl[pl[b+L]]-eA-eV[b-1]-eV[b+L-1]-ct;
if(dF>cut){bool ok2=true;for(int t=0;t<L&&ok2;t++)for(int s2:pred[p[b+t]]){int ps=pos[s2];if(ps>=a&&ps<b){ok2=false;break;}}
if(ok2){cq[nc]=b;cF[nc]=dF;nc++;}}
}}
{int bmin=max(1,predMaxA+1);if(a-mSl>bmin)bmin=a-mSl;
for(int b=a-L-1;b>=bmin;b--){
int d=a-b;bool ok=true;for(int t=0;t<L;t++)if(sr[b+t]<d){ok=false;break;}
if(!ok)continue;
double OB=POd[b+L]-POd[b],PB=PPd[b+L]-PPd[b],OM=POd[a]-POd[b+L],PM=PPd[a]-PPd[b+L];
double ct=(OA*PM+OA*PB+OM*PB-OB*PM-OB*PA-OM*PA)*invB;
if(ct>slackB&&!overNow)continue;
double dF=(double)vColAf[pl[b-1]]+vRowAl[pl[b+L]]+vRowPa1[pl[b]]+vColPaL[pl[b+L-1]]-eA-eV[b-1]-eV[b+L-1]-ct;
if(dF>cut){bool ok2=true;for(int t=0;t<L&&ok2;t++)for(int s2:succ[p[b+t]]){int ps=pos[s2];if(ps>=b+L&&ps<a+L){ok2=false;break;}}
if(ok2){cq[nc]=b;cF[nc]=dF;nc++;}}
}}
if(nc==0)continue;
int ch=sampleHB(nc,1.0/T,simd);
if(ch<0)continue;
int b=cq[ch];
int lo2=min(a,b),hi2=max(a,b);
ll OBl=PO[b+L]-PO[b],PBl=PP[b+L]-PP[b],dC;
if(b>a){ll OM=PO[b]-PO[a+L],PM=PP[b]-PP[a+L];dC=OBl*PM+OBl*PAl+OM*PAl-OAl*PM-OAl*PBl-OM*PBl;}
else{ll OM=PO[a]-PO[b+L],PM=PP[a]-PP[b+L];dC=OAl*PM+OAl*PBl+OM*PBl-OBl*PM-OBl*PAl-OM*PAl;}
if(!overNow&&curC+dC>Bw)continue;
acc++;
int ed[4]={a-1,a+L-1,b-1,b+L-1};
double oG=0,oE=0;for(int t=0;t<4;t++){oG+=eS[ed[t]];oE+=eR[ed[t]];}
for(int t=0;t<L;t++){int u=p[a+t];p[a+t]=p[b+t];p[b+t]=u;}
for(int x=lo2;x<hi2+L;x++){int v=p[x];pos[v]=x;pl[x]=lab[v];sl[x]=x-lo[v];sr[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];POd[x+1]=(double)PO[x+1];PPd[x+1]=(double)PP[x+1];}
double nG=0,nE=0;for(int t=0;t<4;t++){int e=ed[t];SR w=W[p[e]*ST+p[e+1]];eS[e]=w.s;eR[e]=w.r;eV[e]=V[pl[e]*ST+pl[e+1]];nG+=w.s;nE+=w.r;}
curG+=nG-oG;curE+=nE-oE;curC+=dC;
if(curC<=B){double f=scoreOf(curG,curE,curC);if(f>bestF){bestF=f;haveBest=true;memcpy(bestP,p,sizeof(int)*(n+2));}}
continue;
}
int i,j,k;'''
rep("\nint i,j,k;", SS)
open(sys.argv[2], 'w').write(s)
