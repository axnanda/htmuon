// lis: greedy single-agent insertion relinking A -> B along increasing LIS(A,B).
// Each move takes one agent outside the current LIS and inserts it, at the best-scoring feasible position,
// into the gap between its B-order LIS neighbours, so LIS grows by one per move (n - LIS moves in total).
// usage: lis INST A B [verbose] [blockmoves]
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n,M;ll L0,B;vector<double>Q;vector<ll>O,PI,PO;vector<float>S,R;vector<int>lo,hi;vector<vector<int>>pred,succ;double Qs;
static char*buf;size_t blen,bp;
void ws(){while(bp<blen&&(unsigned char)buf[bp]<=' ')bp++;}
ll ri(){ws();ll v=0;while(bp<blen&&buf[bp]>='0'&&buf[bp]<='9')v=v*10+(buf[bp++]-'0');return v;}
double rr(){ws();ll v=0;while(bp<blen&&buf[bp]>='0'&&buf[bp]<='9')v=v*10+(buf[bp++]-'0');double r=v;if(bp<blen&&buf[bp]=='.'){bp++;double f=.1;while(bp<blen&&buf[bp]>='0'&&buf[bp]<='9'){r+=f*(buf[bp++]-'0');f*=.1;}}return r;}
void load(const char*fn){FILE*f=fopen(fn,"rb");fseek(f,0,SEEK_END);blen=ftell(f);fseek(f,0,SEEK_SET);buf=(char*)malloc(blen+1);if(fread(buf,1,blen,f)!=blen)exit(2);fclose(f);bp=0;
n=ri();L0=ri();B=ri();Q.resize(n);O.resize(n+1);PI.resize(n+1);PO.resize(n+1);Qs=0;
for(int i=0;i<n;i++){Q[i]=rr();O[i]=ri();PI[i]=ri();PO[i]=ri();Qs+=Q[i];}
O[n]=PI[n]=PO[n]=0;
S.assign((n+1)*(n+1),0);R.assign((n+1)*(n+1),0);
for(int i=0;i<n;i++)for(int j=0;j<n;j++)S[i*(n+1)+j]=rr();
for(int i=0;i<n;i++)for(int j=0;j<n;j++)R[i*(n+1)+j]=rr();
M=ri();pred.assign(n,{});succ.assign(n,{});for(int e=0;e<M;e++){int u=ri()-1,v=ri()-1;succ[u].push_back(v);pred[v].push_back(u);}
lo.resize(n+1);hi.resize(n+1);for(int i=0;i<n;i++){lo[i]=ri();hi[i]=ri();}lo[n]=0;hi[n]=n+1;}
inline float s_(int a,int b){return S[a*(n+1)+b];}inline float r_(int a,int b){return R[a*(n+1)+b];}
vector<int> readOrder(const char*fn){FILE*f=fopen(fn,"r");vector<int>v(n+2);v[0]=v[n+1]=n;for(int k=1;k<=n;k++){int x;if(fscanf(f,"%d",&x)!=1){fprintf(stderr,"bad order %s\n",fn);exit(1);}v[k]=x-1;}fclose(f);return v;}
struct Sc{double G,E;ll C;double f;};
Sc score(const vector<int>&x){Sc s{0,0,0,0};ll T=L0;for(int k=1;k<=n;k++){int a=x[k];s.C+=PI[a]*T+PO[a]*O[a];T+=O[a];}
for(int k=1;k<n;k++){s.G+=s_(x[k],x[k+1]);s.E+=r_(x[k],x[k+1]);}
s.f=log(Qs+s.G)-(double)s.C/B-0.002*s.E;return s;}
int main(int argc,char**argv){
 load(argv[1]);auto X=readOrder(argv[2]);auto Bo=readOrder(argv[3]);int verb=argc>4?atoi(argv[4]):0;
 vector<int>bpos(n+1);for(int k=1;k<=n;k++)bpos[Bo[k]]=k;
 Sc s0=score(X),sB=score(Bo);double f0=s0.f;
 vector<double>prof{0};vector<int>mlen,mdist;vector<double>mdrop;int steps=0;
 vector<int>pa(n);for(int k=1;k<=n;k++)pa[X[k]]=k;
 vector<int>pB(n);for(int k=1;k<=n;k++)pB[Bo[k]]=k;
 vector<int>origDisp(n);for(int v=0;v<n;v++)origDisp[v]=abs(pa[v]-pB[v]);
 vector<int>movedDisp;
 while(true){
  // LIS of bpos along X (strictly increasing), with reconstruction
  vector<int>tailIdx,prevIdx(n+2,-1),tailVal;
  for(int k=1;k<=n;k++){int v=bpos[X[k]];int j=lower_bound(tailVal.begin(),tailVal.end(),v)-tailVal.begin();
   if(j==(int)tailVal.size()){tailVal.push_back(v);tailIdx.push_back(k);}else{tailVal[j]=v;tailIdx[j]=k;}prevIdx[k]=j?tailIdx[j-1]:-1;}
  int L=tailVal.size();if(L==n)break;
  vector<char>inL(n+2,0);for(int k=tailIdx.back();k>=1;k=prevIdx[k])inL[k]=1;
  // for each X position, LIS agents' positions sorted; for non-LIS v find LIS neighbours in B order
  vector<int>lisPos;for(int k=1;k<=n;k++)if(inL[k])lisPos.push_back(k);
  vector<int>lisB;for(int k:lisPos)lisB.push_back(bpos[X[k]]);
  // prefix sums
  vector<ll>Pc(n+2),Pp(n+2);Pc[1]=0;Pp[1]=0;for(int k=1;k<=n;k++){Pc[k+1]=Pc[k]+O[X[k]];Pp[k+1]=Pp[k]+PI[X[k]];}
  Sc cur=score(X);
  double best=-1e300;int ba=-1,bh=-1;
  for(int a=1;a<=n;a++){if(inL[a])continue;int v=X[a];int b=bpos[v];
   int j=lower_bound(lisB.begin(),lisB.end(),b)-lisB.begin(); // first LIS with B-pos > b
   int pL=j?lisPos[j-1]:0,pR=j<(int)lisPos.size()?lisPos[j]:n+1;
   // final position h for v after removal/insertion: v placed between X positions pL and pR (exclusive)
   // moving v from a to h: if h>a, agents a+1..h shift left; v ends at h. valid h range: if a<pL: h in [pL, pR-1]; if a>pR: h in [pL+1, pR]; else h in (pL..pR) excluding... (a inside gap: any h in [pL+1,pR-1])
   int hlo,hhi;if(a<pL){hlo=pL;hhi=pR-1;}else if(a>pR){hlo=pL+1;hhi=pR;}else{hlo=pL+1;hhi=pR-1;}
   int Ga=X[a-1],Gb=X[a+1];double rmS=-s_(Ga,v)-s_(v,Gb)+s_(Ga,Gb),rmE=-r_(Ga,v)-r_(v,Gb)+r_(Ga,Gb);
   // scan right
   if(hhi>a){bool ok=true;for(int h=a+1;h<=hhi&&ok;h++){int w=X[h];if(h-1<lo[w]){ok=false;break;} for(int s:pred[w])if(s==v){ok=false;break;} if(!ok)break;
     if(h<hlo)continue; if(h<lo[v]||h>hi[v])continue;
     int u1=X[h],u2=X[h+1];double dS=rmS+s_(u1,v)+s_(v,u2)-s_(u1,u2),dE=rmE+r_(u1,v)+r_(v,u2)-r_(u1,u2);
     // edges at sentinel are zero anyway (S row n is zero)
     ll sO=Pc[h+1]-Pc[a+1],sP=Pp[h+1]-Pp[a+1];ll dC=PI[v]*sO-O[v]*sP;if(cur.C+dC>B)continue;
     double f=log(Qs+cur.G+dS)-(double)(cur.C+dC)/B-0.002*(cur.E+dE);if(f>best){best=f;ba=a;bh=h;}}}
   if(hlo<a){bool ok=true;for(int h=a-1;h>=hlo&&ok;h--){int w=X[h];if(h+1>hi[w]){ok=false;break;} for(int s:succ[w])if(s==v){ok=false;break;} if(!ok)break;
     if(h>hhi)continue; if(h<lo[v]||h>hi[v])continue;
     int u1=X[h-1],u2=X[h];double dS=rmS+s_(u1,v)+s_(v,u2)-s_(u1,u2),dE=rmE+r_(u1,v)+r_(v,u2)-r_(u1,u2);
     ll sO=Pc[a]-Pc[h],sP=Pp[a]-Pp[h];ll dC=O[v]*sP-PI[v]*sO;if(cur.C+dC>B)continue;
     double f=log(Qs+cur.G+dS)-(double)(cur.C+dC)/B-0.002*(cur.E+dE);if(f>best){best=f;ba=a;bh=h;}}}
  }
  if(ba<0){printf("STUCK at step %d LIS %d\n",steps,L);break;}
  int v=X[ba];if(bh>ba){for(int k=ba;k<bh;k++)X[k]=X[k+1];X[bh]=v;}else{for(int k=ba;k>bh;k--)X[k]=X[k-1];X[bh]=v;}
  Sc ns=score(X);if(fabs(ns.f-best)>1e-6)printf("WARN delta mismatch %g %g\n",ns.f,best);
  steps++;prof.push_back(100*(ns.f-f0));mlen.push_back(1);mdist.push_back(abs(bh-ba));movedDisp.push_back(origDisp[v]);
  if(verb)printf("%4d agent %3d %3d->%3d  f %.4f%%\n",steps,v,ba,bh,100*(ns.f-f0));
 }
 double runmax=-1e300,bar=0,mn=1e300;for(double f:prof){runmax=max(runmax,f);bar=max(bar,runmax-f);mn=min(mn,f);}
 int d20=0,d50=0;for(int d:mdist){d20+=d>20;d50+=d>50;}
 printf("LISPATH moves %d gainB %.4f%% end %.4f%% min %.4f%% maxdrop %.4f%% dist>20 %d dist>50 %d end==B %d\n",steps,100*(sB.f-f0),prof.back(),mn,bar,d20,d50,(int)(X==Bo));
 printf("profile(%%):");for(int d=0;d<=10;d++){int k=(int)((prof.size()-1)*d/10);printf(" %.3f",prof[k]);}printf("\n");
 // where is the max drop: fraction along path
 {double rm=-1e300;int at=0;double bb=0;for(size_t k=0;k<prof.size();k++){rm=max(rm,prof[k]);if(rm-prof[k]>bb){bb=rm-prof[k];at=k;}}printf("maxdrop at step %d of %zu\n",at,prof.size()-1);}
 map<int,int>hd;for(int D:mdist){int b=D<=5?5:D<=20?20:D<=50?50:D<=100?100:D<=200?200:999;hd[b]++;}
 printf("disthist:");for(auto&[k,c]:hd)printf(" <=%d:%d",k,c);printf("\n");
}
