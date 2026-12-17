// bsdp INST OUT K [passes]: Balas-Simonetti DP polish of a feasible order (exact objective within |displacement|<K neighbourhood,
// ln(Q+G) linearised at the current den, re-evaluated exactly). Prints gain per pass.
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int N; ll L0; ll B; vector<double> Q; vector<ll> O,pin,pout; vector<vector<float>> S,R; int M; vector<vector<int>> preds; vector<int> lo,hi;
double Qs;
bool evalOrd(const vector<int>&o,double&F,double&G,double&E,double&C){
  int n=o.size(); if(n!=N) return false; vector<int> pos(N,-1);
  for(int k=0;k<N;k++){ if(o[k]<0||o[k]>=N||pos[o[k]]>=0) return false; pos[o[k]]=k; }
  for(int v=0;v<N;v++) for(int u:preds[v]) if(pos[u]>=pos[v]) return false;
  for(int i=0;i<N;i++) if(pos[i]+1<lo[i]||pos[i]+1>hi[i]) return false;
  long double T=L0,c=0; G=0;E=0; for(int k=0;k<N;k++){ int a=o[k]; c+=(long double)pin[a]*T+(long double)pout[a]*O[a]; T+=O[a]; if(k+1<N){G+=S[a][o[k+1]];E+=R[a][o[k+1]];} }
  C=(double)c; if(C>(double)B) return false;
  F=log(Qs+G)-C/(double)B-0.002*E; return true;
}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); if(fscanf(f,"%d %lld %lld",&N,&L0,&B)!=3) return 1;
  Q.resize(N);O.resize(N);pin.resize(N);pout.resize(N);
  for(int i=0;i<N;i++) if(fscanf(f,"%lf %lld %lld %lld",&Q[i],&O[i],&pin[i],&pout[i])!=4) return 1;
  S.assign(N,vector<float>(N)); R=S;
  for(auto&r:S) for(auto&x:r){double y; if(fscanf(f,"%lf",&y)!=1) return 1; x=y;}
  for(auto&r:R) for(auto&x:r){double y; if(fscanf(f,"%lf",&y)!=1) return 1; x=y;}
  if(fscanf(f,"%d",&M)!=1) return 1; preds.assign(N,{});
  for(int e=0;e<M;e++){int u,v; if(fscanf(f,"%d %d",&u,&v)!=2) return 1; preds[v-1].push_back(u-1);}
  lo.resize(N);hi.resize(N); for(int i=0;i<N;i++) if(fscanf(f,"%d %d",&lo[i],&hi[i])!=2) return 1;
  fclose(f);
  Qs=0; for(double q:Q) Qs+=q;
  vector<int> o; { FILE*g=fopen(argv[2],"r"); int x; while(fscanf(g,"%d",&x)==1) o.push_back(x-1); fclose(g);}
  int K=atoi(argv[3]); int passes=argc>4?atoi(argv[4]):10;
  double F0,G,E,C; if(!evalOrd(o,F0,G,E,C)){ printf("input invalid\n"); return 1; }
  printf("start F %.6f (G %.1f E %.3f C/B %.5f)\n",F0,G,E,C/B);
  double Fcur=F0;
  int NB=K-1, NX=1<<NB, ND=2*K;
  for(int ps=0;ps<passes;ps++){
    auto t0=chrono::steady_clock::now();
    double den=Qs+G; double iden=1.0/den;
    vector<int> r=o; // reference
    vector<int> ridx(N); for(int k=0;k<N;k++) ridx[r[k]]=k;
    // pred masks in reference index space
    vector<vector<int>> pr(N); for(int k=0;k<N;k++){ for(int u:preds[r[k]]) pr[k].push_back(ridx[u]); }
    vector<double> prefO(N+1,0); for(int k=0;k<N;k++) prefO[k+1]=prefO[k]+O[r[k]];
    size_t NS=(size_t)(N+1)*NX*ND;
    vector<double> dp(NS,-INFINITY); vector<short> bp(NS,-1);
    auto id=[&](int m,int X,int d){ return ((size_t)m*NX+X)*ND+d; };
    // initial: m=0,X=0,last=-1 -> d = last-m+K = K-1
    dp[id(0,0,K-1)]=0;
    double invB=1.0/(double)B;
    for(int m=0;m<N;m++) for(int X=0;X<NX;X++){
      // placed count
      int t=m+__builtin_popcount(X);
      // must have X bits only within range < N
      if(X && m+1+(31-__builtin_clz(X))>=N) continue;
      double T=(double)L0+prefO[m]; for(int b=X;b;b&=b-1){ int j=__builtin_ctz(b)+1; T+=O[r[m+j]]; }
      for(int d=0;d<ND;d++){
        double cur=dp[id(m,X,d)]; if(cur==-INFINITY) continue;
        int last=m+d-K; // reference index of last placed (-1 = none)
        int la=last>=0?r[last]:-1;
        for(int j=0;j<K;j++){ int y=m+j; if(y>=N) break; if(j>0 && (X>>(j-1)&1)) continue;
          int ay=r[y];
          if(t+1<lo[ay]||t+1>hi[ay]) continue;
          bool ok=true; for(int p:pr[y]){ if(p<m) continue; if(p==m){ok=false;break;} if(!(X>>(p-m-1)&1)){ok=false;break;} } if(!ok) continue;
          double val=-((double)pin[ay]*T+(double)pout[ay]*O[ay])*invB;
          if(la>=0) val+=S[la][ay]*iden-0.002*R[la][ay];
          int m2=m,X2=X;
          if(j==0){ // advance m
            m2=m+1; int Xs=X; while(Xs&1){Xs>>=1;m2++;} X2=Xs>>1; // consume bits
            // careful: X bit0 <-> m+1. after placing m, first unplaced is m+1+trailing ones of X
          } else X2=X|(1<<(j-1));
          int d2=y-m2+K; if(d2<0||d2>=ND) continue; // last must be within [m2-K, m2+K-1]
          size_t k2=id(m2,X2,d2); double nv=cur+val;
          if(nv>dp[k2]){ dp[k2]=nv; bp[k2]=(short)last; }
        }
      }
    }
    // best end state m=N, X=0
    double best=-INFINITY; int bd=-1; for(int d=0;d<ND;d++){ double v=dp[id(N,0,d)]; if(v>best){best=v;bd=d;} }
    if(bd<0){ printf("pass %d: no end state\n",ps); break; }
    // reconstruct: walk back
    vector<char> placed(N,1); vector<int> rev; int last=N+bd-K; 
    for(int step=0;step<N;step++){
      // current state from placed set
      int m=0; while(m<N&&placed[m]) m++; int X=0; for(int j=1;j<K&&m+j<N;j++) if(placed[m+j]) X|=1<<(j-1);
      int d=last-m+K; size_t k=id(m,X,d); int pl=bp[k];
      rev.push_back(last); placed[last]=0; last=pl;
    }
    reverse(rev.begin(),rev.end());
    vector<int> no(N); for(int k=0;k<N;k++) no[k]=r[rev[k]];
    double F1,G1,E1,C1; bool ok=evalOrd(no,F1,G1,E1,C1);
    double ms=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
    int moved=0; for(int k=0;k<N;k++) if(no[k]!=o[k]) moved++;
    printf("pass %d K=%d: %s F %.6f (gain %+.4f%%) moved %d  %.2fs\n",ps,K,ok?"ok":"INVALID",ok?F1:0,ok?100*(F1-Fcur):0,moved,ms);
    if(!ok||F1<=Fcur+1e-12) break;
    o=no; Fcur=F1; G=G1;E=E1;C=C1;
  }
  printf("total gain %+.4f%%\n",100*(Fcur-F0));
  if(getenv("BSOUT")){ FILE*g=fopen(getenv("BSOUT"),"w"); for(int k=0;k<N;k++) fprintf(g,"%d ",o[k]+1); fprintf(g,"\n"); fclose(g);}
}
