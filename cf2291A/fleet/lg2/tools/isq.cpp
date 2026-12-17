// isq: quench orders to inherent structures (zero-temperature local search: segment insertions len<=LMAX, swaps).
// usage: isq INST SNAPFILE OUTFILE [every=1] [LMAX=12]   (SNAPFILE lines: 8 header fields then the order, 1-based)
// OUTFILE lines: snapindex f_snapshot f_IS movesApplied then the IS order (1-based)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n,M;ll L0,B;vector<double>Q;vector<ll>O,PI,POUT;vector<float>S,R;vector<int>lo,hi;vector<vector<int>>pred,succ;double Qs;
static char*buf;size_t blen,bp;
void ws(){while(bp<blen&&(unsigned char)buf[bp]<=' ')bp++;}
ll ri(){ws();ll v=0;while(bp<blen&&buf[bp]>='0'&&buf[bp]<='9')v=v*10+(buf[bp++]-'0');return v;}
double rr(){ws();ll v=0;while(bp<blen&&buf[bp]>='0'&&buf[bp]<='9')v=v*10+(buf[bp++]-'0');double r=v;if(bp<blen&&buf[bp]=='.'){bp++;double f=.1;while(bp<blen&&buf[bp]>='0'&&buf[bp]<='9'){r+=f*(buf[bp++]-'0');f*=.1;}}return r;}
void load(const char*fn){FILE*f=fopen(fn,"rb");fseek(f,0,SEEK_END);blen=ftell(f);fseek(f,0,SEEK_SET);buf=(char*)malloc(blen+1);if(fread(buf,1,blen,f)!=blen)exit(2);fclose(f);bp=0;
n=ri();L0=ri();B=ri();Q.resize(n);O.resize(n+1);PI.resize(n+1);POUT.resize(n+1);Qs=0;
for(int i=0;i<n;i++){Q[i]=rr();O[i]=ri();PI[i]=ri();POUT[i]=ri();Qs+=Q[i];}
O[n]=PI[n]=POUT[n]=0;S.assign((n+1)*(n+1),0);R.assign((n+1)*(n+1),0);
for(int i=0;i<n;i++)for(int j=0;j<n;j++)S[i*(n+1)+j]=rr();
for(int i=0;i<n;i++)for(int j=0;j<n;j++)R[i*(n+1)+j]=rr();
M=ri();pred.assign(n+1,{});succ.assign(n+1,{});for(int e=0;e<M;e++){int u=ri()-1,v=ri()-1;succ[u].push_back(v);pred[v].push_back(u);}
lo.resize(n+1);hi.resize(n+1);for(int i=0;i<n;i++){lo[i]=ri();hi[i]=ri();}lo[n]=0;hi[n]=n+1;}
inline double s_(int a,int b){return S[a*(n+1)+b];}inline double r_(int a,int b){return R[a*(n+1)+b];}
int LMAX=12;
vector<int>p,pos;vector<ll>PO,PP;double G,E;ll C;
// cost-relevant prefix sums: PO[k]=sum_{j<k} O[p[j]], PP[k]=sum_{j<k} PI[p[j]], k=1..n+1
void rebuild(){pos.assign(n+1,0);PO.assign(n+3,0);PP.assign(n+3,0);G=E=0;C=0;ll T=L0;
for(int k=1;k<=n;k++){int a=p[k];pos[a]=k;PO[k+1]=PO[k]+O[a];PP[k+1]=PP[k]+PI[a];C+=PI[a]*T+POUT[a]*O[a];T+=O[a];}
for(int k=1;k<n;k++){G+=s_(p[k],p[k+1]);E+=r_(p[k],p[k+1]);}}
inline double F(double g,double e,ll c){return log(Qs+g)-(double)c/B-0.002*e;}
bool inX(int v,int a,int len){int q=pos[v];return q>=a&&q<a+len;}
// best improving insertion of segment [a,a+len-1]; returns gain and fills target q (insert after q)
double bestIns(int a,int len,int&bq){
 double f0=F(G,E,C),best=1e-12;bq=-1;int x0=p[a],x1=p[a+len-1],pv=p[a-1],nx=p[a+len];
 ll OX=PO[a+len]-PO[a],PX=PP[a+len]-PP[a];
 double rmS=s_(pv,nx)-s_(pv,x0)-s_(x1,nx),rmE=r_(pv,nx)-r_(pv,x0)-r_(x1,nx);
 // right moves
 int maxShR=INT_MAX,maxShL=INT_MAX;for(int t=a;t<a+len;t++){int v=p[t];maxShR=min(maxShR,hi[v]-t);maxShL=min(maxShL,t-lo[v]);}
 for(int q=a+len;q<=n;q++){int y=p[q];if(q-len<lo[y])break;bool bad=false;for(int u:pred[y])if(inX(u,a,len)){bad=true;break;}if(bad)break;
  if(q-(a+len-1)>maxShR)break;
  double dS=rmS+s_(y,x0)+s_(x1,p[q+1])-s_(y,p[q+1]),dE=rmE+r_(y,x0)+r_(x1,p[q+1])-r_(y,p[q+1]);
  ll OY=PO[q+1]-PO[a+len],PY=PP[q+1]-PP[a+len];ll dC=OY*PX-OX*PY;if(C+dC>B)continue;
  double g=F(G+dS,E+dE,C+dC)-f0;if(g>best){best=g;bq=q;}}
 for(int q=a-2;q>=0;q--){int y=p[q+1];if(q+1+len>hi[y])break;bool bad=false;for(int u:succ[y])if(inX(u,a,len)){bad=true;break;}if(bad)break;
  if(a-1-q>maxShL)break;
  double dS=rmS+s_(p[q],x0)+s_(x1,y)-s_(p[q],y),dE=rmE+r_(p[q],x0)+r_(x1,y)-r_(p[q],y);
  ll OY=PO[a]-PO[q+1],PY=PP[a]-PP[q+1];ll dC=OX*PY-OY*PX;if(C+dC>B)continue;
  double g=F(G+dS,E+dE,C+dC)-f0;if(g>best){best=g;bq=q;}}
 return best;}
void applyIns(int a,int len,int q){vector<int>seg(p.begin()+a,p.begin()+a+len);
 if(q>=a+len){for(int k=a;k+len<=q;k++)p[k]=p[k+len];for(int t=0;t<len;t++)p[q-len+1+t]=seg[t];}
 else{for(int k=a-1;k>=q+1;k--)p[k+len]=p[k];for(int t=0;t<len;t++)p[q+1+t]=seg[t];}
 rebuild();}
double bestSwap(int a,int&bb){double f0=F(G,E,C),best=1e-12;bb=-1;int x=p[a];
 for(int b=a+2;b<=n;b++){int y=p[b];if(b>hi[x]||a<lo[y])continue;bool bad=false;
  for(int u:succ[x])if(pos[u]>a&&pos[u]<=b){bad=true;break;} if(!bad)for(int u:pred[y])if(pos[u]>=a&&pos[u]<b){bad=true;break;} if(bad)continue;
  double dS=s_(p[a-1],y)+s_(y,p[a+1])+s_(p[b-1],x)+s_(x,p[b+1])-s_(p[a-1],x)-s_(x,p[a+1])-s_(p[b-1],y)-s_(y,p[b+1]);
  double dE=r_(p[a-1],y)+r_(y,p[a+1])+r_(p[b-1],x)+r_(x,p[b+1])-r_(p[a-1],x)-r_(x,p[a+1])-r_(p[b-1],y)-r_(y,p[b+1]);
  ll OY=PO[b]-PO[a+1],PY=PP[b]-PP[a+1];ll dC=(OY*PI[x]-O[x]*PY)+(O[y]*PY-OY*PI[y])+(O[y]*PI[x]-O[x]*PI[y]);if(C+dC>B)continue;
  double g=F(G+dS,E+dE,C+dC)-f0;if(g>best){best=g;bb=b;}}
 return best;}
int quench(mt19937&rng){int moves=0;bool imp=true;vector<int>ord(n);iota(ord.begin(),ord.end(),1);
 while(imp){imp=false;shuffle(ord.begin(),ord.end(),rng);
  for(int a:ord){for(int len=1;len<=LMAX&&a+len-1<=n;len++){int q;double g=bestIns(a,len,q);if(q>=0){applyIns(a,len,q);moves++;imp=true;}}
   int b;double g=bestSwap(a,b);if(b>=0){swap(p[a],p[b]);rebuild();moves++;imp=true;}}}
 return moves;}
int main(int argc,char**argv){load(argv[1]);FILE*fo=fopen(argv[3],"w");int every=argc>4?atoi(argv[4]):1;if(argc>5)LMAX=atoi(argv[5]);
 ifstream in(argv[2]);string line;int idx=0;mt19937 rng(12345);
 while(getline(in,line)){if(idx++%every){continue;}istringstream ss(line);vector<string>h(8);for(auto&x:h)ss>>x;p.assign(n+2,n);for(int k=1;k<=n;k++){int v;ss>>v;p[k]=v-1;}
  rebuild();double f0=F(G,E,C);int mv=quench(rng);
  fprintf(fo,"%d %.8f %.8f %d",idx-1,f0,F(G,E,C),mv);for(int k=1;k<=n;k++)fprintf(fo," %d",p[k]+1);fprintf(fo,"\n");fflush(fo);}
}
