// rl: analysis of two orders A (start) and B (target) on one instance.
// usage: rl INST A.out B.out [mode]
// prints: components, per-bucket decomposition, displacement, B-block structure of A, greedy feasible relinking path A->B.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n,M;ll L0,B;vector<double>Q;vector<ll>O,PI,PO;vector<float>S,R;vector<int>lo,hi;vector<vector<int>>pred,succ;double Qs;
static char*buf;size_t blen,bp;
void ws(){while(bp<blen&&(unsigned char)buf[bp]<=' ')bp++;}
ll ri(){ws();ll v=0;while(bp<blen&&buf[bp]>='0'&&buf[bp]<='9')v=v*10+(buf[bp++]-'0');return v;}
double rr(){ws();ll v=0;while(bp<blen&&buf[bp]>='0'&&buf[bp]<='9')v=v*10+(buf[bp++]-'0');double r=v;if(bp<blen&&buf[bp]=='.'){bp++;double f=.1;while(bp<blen&&buf[bp]>='0'&&buf[bp]<='9'){r+=f*(buf[bp++]-'0');f*=.1;}}return r;}
void load(const char*fn){FILE*f=fopen(fn,"rb");fseek(f,0,SEEK_END);blen=ftell(f);fseek(f,0,SEEK_SET);buf=(char*)malloc(blen+1);fread(buf,1,blen,f);fclose(f);bp=0;
n=ri();L0=ri();B=ri();Q.resize(n);O.resize(n+1);PI.resize(n+1);PO.resize(n+1);Qs=0;
for(int i=0;i<n;i++){Q[i]=rr();O[i]=ri();PI[i]=ri();PO[i]=ri();Qs+=Q[i];}
O[n]=PI[n]=PO[n]=0;
S.assign((n+1)*(n+1),0);R.assign((n+1)*(n+1),0);
for(int i=0;i<n;i++)for(int j=0;j<n;j++)S[i*(n+1)+j]=rr();
for(int i=0;i<n;i++)for(int j=0;j<n;j++)R[i*(n+1)+j]=rr();
M=ri();pred.assign(n,{});succ.assign(n,{});for(int e=0;e<M;e++){int u=ri()-1,v=ri()-1;succ[u].push_back(v);pred[v].push_back(u);}
lo.resize(n+1);hi.resize(n+1);for(int i=0;i<n;i++){lo[i]=ri();hi[i]=ri();}}
inline float s_(int a,int b){return S[a*(n+1)+b];}inline float r_(int a,int b){return R[a*(n+1)+b];}
vector<int> readOrder(const char*fn){FILE*f=fopen(fn,"r");vector<int>v(n+2);v[0]=v[n+1]=n;for(int k=1;k<=n;k++){int x;if(fscanf(f,"%d",&x)!=1){fprintf(stderr,"bad order %s\n",fn);exit(1);}v[k]=x-1;}fclose(f);return v;}
struct Sc{double G,E;ll C;double f;};
Sc score(const vector<int>&x){Sc s{0,0,0,0};ll T=L0;for(int k=1;k<=n;k++){int a=x[k];s.C+=PI[a]*T+PO[a]*O[a];T+=O[a];}
for(int k=1;k<n;k++){s.G+=s_(x[k],x[k+1]);s.E+=r_(x[k],x[k+1]);}
s.f=log(Qs+s.G)-(double)s.C/B-0.002*s.E;return s;}
bool feasible(const vector<int>&x){vector<int>ps(n);for(int k=1;k<=n;k++){int a=x[k];if(k<lo[a]||k>hi[a])return false;ps[a]=k;}
for(int u=0;u<n;u++)for(int v:succ[u])if(ps[u]>=ps[v])return false;return true;}
int main(int argc,char**argv){
 load(argv[1]);auto A=readOrder(argv[2]);auto Bo=readOrder(argv[3]);int mode=argc>4?atoi(argv[4]):0;
 Sc sa=score(A),sb=score(Bo);
 printf("A: G %.1f E %.3f C/B %.5f f %.6f feas %d\n",sa.G,sa.E,(double)sa.C/B,sa.f,(int)feasible(A));
 printf("B: G %.1f E %.3f C/B %.5f f %.6f feas %d\n",sb.G,sb.E,(double)sb.C/B,sb.f,(int)feasible(Bo));
 double QG=Qs+0.5*(sa.G+sb.G);
 printf("gain%% total %.4f = S %.4f  E %.4f  cost %.4f   (S in log: %.4f)\n",100*(sb.f-sa.f),100*(sb.G-sa.G)/QG,-100*0.002*(sb.E-sa.E),-100*(double)(sb.C-sa.C)/B,100*(log(Qs+sb.G)-log(Qs+sa.G)));
 // per-bucket decomposition (10 buckets of positions): edge k belongs to bucket of position k (edge k,k+1)
 {int nb=10;vector<double>dS(nb),dE(nb),dC(nb);
  auto acc=[&](const vector<int>&x,double sg){ll T=L0;for(int k=1;k<=n;k++){int a=x[k];int b=(k-1)*nb/n;dC[b]+=sg*(double)(PI[a]*T+PO[a]*O[a])/B;T+=O[a];if(k<n){dS[b]+=sg*s_(x[k],x[k+1]);dE[b]+=sg*r_(x[k],x[k+1]);}}};
  acc(Bo,1);acc(A,-1);
  printf("bucket   dS(B-A)   dE(B-A)  dC/B(B-A)   gain%%(S,E,C)\n");
  for(int b=0;b<nb;b++)printf("%2d %9.1f %9.3f %10.5f   %7.4f %7.4f %7.4f\n",b,dS[b],dE[b],dC[b],100*dS[b]/QG,-0.2*dE[b],-100*dC[b]);}
 // displacement
 {vector<int>pa(n),pb(n);for(int k=1;k<=n;k++){pa[A[k]]=k;pb[Bo[k]]=k;}
  int c5=0,c20=0,c50=0,c100=0;double md=0;for(int v=0;v<n;v++){int d=abs(pa[v]-pb[v]);md+=d;c5+=d>5;c20+=d>20;c50+=d>50;c100+=d>100;}
  printf("displacement: mean %.1f  >5 %d  >20 %d  >50 %d  >100 %d\n",md/n,c5,c20,c50,c100);
  // common directed edges
  set<pair<int,int>>eb;for(int k=0;k<=n;k++)eb.insert({Bo[k],Bo[k+1]});int ce=0;for(int k=0;k<=n;k++)ce+=eb.count({A[k],A[k+1]});
  int ceu=0;{set<pair<int,int>>ebu;for(int k=1;k<n;k++){int a=Bo[k],b=Bo[k+1];ebu.insert({min(a,b),max(a,b)});}for(int k=1;k<n;k++){int a=A[k],b=A[k+1];ceu+=ebu.count({min(a,b),max(a,b)});}}
  printf("common directed edges (incl. sentinels) %d of %d; undirected inner %d of %d\n",ce,n+1,ceu,n-1);}
 if(mode==1)return 0;
 // greedy relinking A -> B by block joins
 vector<int>X=A;vector<int>bposB(n+1);for(int k=0;k<=n+1;k++)if(k>=1&&k<=n)bposB[Bo[k]]=k; // B-position
 auto bnext=[&](int a){/* B-successor of agent a; a==n as left sentinel */ if(a==n)return Bo[1]; int k=bposB[a];return Bo[k+1];};
 double f0=sa.f,fmin=f0,fmax=f0;int steps=0;vector<double>prof{f0};
 printf("path: step len dist jumped  f-fA(%%)  newBedges\n");
 vector<array<double,4>>mv;
 while(true){
  // blocks of X: X[i..j] with all consecutive pairs B-edges. position 0 and n+1 sentinel
  vector<int>bs,be;int i=1;
  // start: left sentinel block includes X[1..] if X[1]==Bo[1]
  int st=1;while(st<=n&&X[st]==bnext(X[st-1]))st++; // agents fixed to left sentinel: 1..st-1
  if(st>n)break;
  i=st;while(i<=n){int j=i;while(j<n&&X[j+1]==bnext(X[j]))j++;bs.push_back(i);be.push_back(j);i=j+1;}
  // the last block might connect to right sentinel: if X[n]'s B-successor is sentinel and block ends at n -> fixed; treat as non-movable? allow moves anyway except it is still a block
  double best=-1e300;vector<int>bestX;int bl=0,bd=0,bj=0,bnew=0;
  vector<int>pos(n+1);for(int k=1;k<=n;k++)pos[X[k]]=k;pos[n]=0;
  for(size_t t=0;t<bs.size();t++){
   int a=bs[t],b=be[t],len=b-a+1;int first=X[a],last=X[b];
   if(b==n&&bnext(last)==n&&0)continue;
   // target 1: after B-predecessor of first
   int bpF=bposB[first];int predA=bpF==1?n:Bo[bpF-1];
   int succB=bnext(last);
   for(int side=0;side<2;side++){
    int ins; // insert block so that it starts at position after removal
    vector<int>Y;Y.reserve(n+2);
    // build Y = X without block, then insert
    vector<int>Z;Z.reserve(n+2);for(int k=0;k<=n+1;k++)if(k<a||k>b)Z.push_back(X[k]);
    int at=-1; // index in Z after which to insert
    if(side==0){for(size_t k=0;k<Z.size();k++)if(Z[k]==predA){at=k;break;} if(predA==n)at=0;}
    else{ if(succB==n)at=(int)Z.size()-2; else for(size_t k=0;k<Z.size();k++)if(Z[k]==succB){at=k-1;break;}}
    if(at<0||at>=(int)Z.size()-1)continue;
    Y.assign(Z.begin(),Z.begin()+at+1);for(int k=a;k<=b;k++)Y.push_back(X[k]);Y.insert(Y.end(),Z.begin()+at+1,Z.end());
    if((int)Y.size()!=n+2||Y==X)continue;
    if(!feasible(Y))continue;
    Sc sy=score(Y);
    if(sy.C>B)continue;
    if(sy.f>best){best=sy.f;bestX=Y;bl=len;int np=at+1;/*new start pos*/ bd=np>a?np-a:(a-np);bj=bd;}
   }
  }
  if(bestX.empty()){printf("STUCK at step %d blocks %zu\n",steps,bs.size());break;}
  // count B-edges gained
  auto cntB=[&](const vector<int>&x){int c=0;for(int k=0;k<=n;k++)c+=x[k+1]==(x[k]==n?Bo[1]:bnext(x[k]));return c;};
  int before=cntB(X);X=bestX;int after=cntB(X);steps++;
  prof.push_back(best);fmin=min(fmin,best);fmax=max(fmax,best);
  mv.push_back({(double)bl,(double)bd,best,(double)(after-before)});
  if(mode==2)printf("%4d %4d %4d %4d %9.4f %d\n",steps,bl,bd,bj,100*(best-f0),after-before);
 }
 // summary of path
 int nb=steps;double sl=0;int l1=0,lbig=0,dbig=0;for(auto&m:mv){sl+=m[0];l1+=m[0]==1;lbig+=m[0]>=10;dbig+=m[1]>20;}
 // barrier: max over k of (max_{j<=k} f_j - f_k) i.e. largest drop from a running max
 double runmax=-1e300,bar=0;for(double f:prof){runmax=max(runmax,f);bar=max(bar,runmax-f);}
 printf("PATH moves %d  meanlen %.1f  len1 %d  len>=10 %d  dist>20 %d  fA %.6f fend %.6f fB %.6f  min %.4f%%  max %.4f%%  maxdrop %.4f%%  end==B %d\n",
  nb,nb?sl/nb:0,l1,lbig,dbig,f0,prof.back(),sb.f,100*(fmin-f0),100*(fmax-f0),100*bar,(int)(X==Bo));
 // profile at deciles
 printf("profile(%%):");for(int d=0;d<=10;d++){int k=(int)((prof.size()-1)*d/10);printf(" %.3f",100*(prof[k]-f0));}printf("\n");
 // move length histogram and distance
 map<int,int>hl;for(auto&m:mv){int L=(int)m[0];int b=L<=1?1:L<=2?2:L<=4?4:L<=8?8:L<=16?16:L<=32?32:L<=64?64:999;hl[b]++;}
 printf("lenhist:");for(auto&[k,v]:hl)printf(" <=%d:%d",k,v);printf("\n");
 map<int,int>hd;for(auto&m:mv){int D=(int)m[1];int b=D<=5?5:D<=20?20:D<=50?50:D<=100?100:D<=200?200:999;hd[b]++;}
 printf("disthist:");for(auto&[k,v]:hd)printf(" <=%d:%d",k,v);printf("\n");
}
