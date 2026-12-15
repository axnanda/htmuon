// Count improving non-adjacent block swaps X Y Z -> Z Y X (|X|,|Z| in 1..LX, |Y| in 1..LY) in a finished order.
// Exact objective (log(Q+G) - C/B - 0.002E), exact windows (range-min slack) and precedence.  usage: bswap INST ORDER [LX LY]
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int n; ll L0,B; vector<double>Q; vector<ll>O,PI,PO; vector<float>S,R; vector<int>lo,hi; vector<vector<int>>suc;
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); double x; fscanf(f,"%d %lld %lld",&n,&L0,&B);
  Q.resize(n);O.resize(n);PI.resize(n);PO.resize(n);double Qs=0;
  for(int i=0;i<n;i++){fscanf(f,"%lf %lld %lld %lld",&Q[i],&O[i],&PI[i],&PO[i]);Qs+=Q[i];}
  S.resize((n+1)*(n+1));R.resize((n+1)*(n+1));
  for(int i=0;i<n;i++)for(int j=0;j<n;j++){fscanf(f,"%lf",&x);S[i*(n+1)+j]=x;}
  for(int i=0;i<n;i++)for(int j=0;j<n;j++){fscanf(f,"%lf",&x);R[i*(n+1)+j]=x;}
  int m;fscanf(f,"%d",&m);suc.assign(n,{});for(int e=0;e<m;e++){int u,v;fscanf(f,"%d %d",&u,&v);suc[u-1].push_back(v-1);}
  lo.resize(n);hi.resize(n);for(int i=0;i<n;i++)fscanf(f,"%d %d",&lo[i],&hi[i]);fclose(f);
  int LX=argc>3?atoi(argv[3]):30,LY=argc>4?atoi(argv[4]):60;
  vector<int>p(n+2,n),pos(n);FILE*g=fopen(argv[2],"r");for(int k=1;k<=n;k++){int v;fscanf(g,"%d",&v);p[k]=v-1;pos[v-1]=k;}fclose(g);
  auto Sv=[&](int a,int b){return (a==n||b==n)?0.0:(double)S[a*(n+1)+b];};auto Rv=[&](int a,int b){return (a==n||b==n)?0.0:(double)R[a*(n+1)+b];};
  vector<ll>PO_(n+2,0),PP(n+2,0);for(int k=1;k<=n;k++){PO_[k+1]=PO_[k]+O[p[k]];PP[k+1]=PP[k]+PI[p[k]];}
  double G=0,E=0;for(int k=1;k<n;k++){G+=Sv(p[k],p[k+1]);E+=Rv(p[k],p[k+1]);}
  ll C=0,T=L0;for(int k=1;k<=n;k++){C+=PI[p[k]]*T+PO[p[k]]*O[p[k]];T+=O[p[k]];}
  vector<int>sl(n+2,1<<29),sr(n+2,1<<29);for(int k=1;k<=n;k++){sl[k]=k-lo[p[k]];sr[k]=hi[p[k]]-k;}
  // sparse tables for range min of sl, sr
  int LG=1;while((1<<LG)<=n+2)LG++;vector<vector<int>>tl(LG,vector<int>(n+2)),tr(LG,vector<int>(n+2));
  for(int k=0;k<n+2;k++){tl[0][k]=sl[k];tr[0][k]=sr[k];}
  for(int j=1;j<LG;j++)for(int k=0;k+(1<<j)<=n+2;k++){tl[j][k]=min(tl[j-1][k],tl[j-1][k+(1<<(j-1))]);tr[j][k]=min(tr[j-1][k],tr[j-1][k+(1<<(j-1))]);}
  auto rmq=[&](vector<vector<int>>&t,int a,int b){if(a>b)return 1<<29;int j=31-__builtin_clz(b-a+1);return min(t[j][a],t[j][b-(1<<j)+1]);};
  // minSucc position for each position: min pos of successors of p[k]
  vector<int>ms(n+2,n+5);for(int k=1;k<=n;k++)for(int v:suc[p[k]])ms[k]=min(ms[k],pos[v]);
  vector<vector<int>>tm(LG,vector<int>(n+2));for(int k=0;k<n+2;k++)tm[0][k]=ms[k];
  for(int j=1;j<LG;j++)for(int k=0;k+(1<<j)<=n+2;k++)tm[j][k]=min(tm[j-1][k],tm[j-1][k+(1<<(j-1))]);
  double F0=log(Qs+G)-(double)C/B-0.002*E,QG=Qs+G;
  long long cand=0,imp=0,feasImp=0,bBud=0,bWX=0,bWZ=0,bWY=0,bPr=0;double best=0;int ba=0,bb=0,bc=0,bd=0;
  for(int a=1;a<=n;a++)for(int lx=1;lx<=LX;lx++){int b=a+lx;if(b>n)break;
    for(int ly=1;ly<=LY;ly++){int c=b+ly;if(c>n)break;
      for(int lz=1;lz<=LX;lz++){int d=c+lz;if(d>n+1)break;
        cand++;
        ll OX=PO_[b]-PO_[a],PX=PP[b]-PP[a],OY=PO_[c]-PO_[b],PY=PP[c]-PP[b],OZ=PO_[d]-PO_[c],PZ=PP[d]-PP[c];
        ll dC=(OY*PX-OX*PY)+(OZ*PY-OY*PZ)+(OZ*PX-OX*PZ);
        int pa=p[a-1],xa=p[a],xb=p[b-1],ya=p[b],yb=p[c-1],za=p[c],zb=p[d-1],pd=p[d];
        double dG=Sv(pa,za)+Sv(zb,ya)+Sv(yb,xa)+Sv(xb,pd)-Sv(pa,xa)-Sv(xb,ya)-Sv(yb,za)-Sv(zb,pd);
        double dE=Rv(pa,za)+Rv(zb,ya)+Rv(yb,xa)+Rv(xb,pd)-Rv(pa,xa)-Rv(xb,ya)-Rv(yb,za)-Rv(zb,pd);
        double dF=log1p(dG/QG)-0.002*dE-(double)dC/B;
        if(dF<=1e-12)continue;
        imp++;
        if(C+dC>B){bBud++;continue;}
        // windows: X shifts right by ly+lz, Z left by lx+ly, Y by lz-lx
        if(rmq(tr,a,b-1)<ly+lz){bWX++;continue;}if(rmq(tl,c,d-1)<lx+ly){bWZ++;continue;}
        if(lz>lx){if(rmq(tr,b,c-1)<lz-lx){bWY++;continue;}}else if(lx>lz){if(rmq(tl,b,c-1)<lx-lz){bWY++;continue;}}
        // precedence: no successor of X or Y members inside later blocks (X->Y, X->Z, Y->Z)
        if(rmq(tm,a,b-1)<d||rmq(tm,b,c-1)<d){bPr++;continue;}
        feasImp++;if(dF>best){best=dF;ba=a;bb=b;bc=c;bd=d;}
      }}}
  printf("blocked: budget %lld, window X %lld, window Z %lld, window Y %lld, precedence %lld\n",bBud,bWX,bWZ,bWY,bPr);printf("%s: F=%.6f candidates=%lld improving(unconstrained)=%lld feasible improving=%lld best dF=%.6f (%.3f%%) at a=%d |X|=%d |Y|=%d |Z|=%d\n",argv[2],F0,cand,imp,feasImp,best,100*best,ba,bb-ba,bc-bb,bd-bc);
}
