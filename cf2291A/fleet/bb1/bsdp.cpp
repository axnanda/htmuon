// bsdp INSTANCE ORDER K [passes] [out] : Balas-Simonetti bounded-displacement DP polish of a feasible order.
// Neighbourhood BS(K): all orders where reference index i precedes j whenever j >= i+K (each agent moves < K).
// DP maximises  sum_edges (S/QG0 - 0.002 R) - lam * sum_a pin_a*T_a / B  exactly over that neighbourhood
// (windows + precedence enforced; prefix T exact from the placed set). lam is bisected (>=1) so that Cost <= B.
// Every candidate order is re-evaluated exactly; the best feasible F = ln(Q+G) - C/B - 0.002E is kept.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n,m;ll L0,B;vector<ll>O,PI,POUT;double Qs;vector<float>S,R;vector<int>lo,hi;vector<vector<int>>pre;
struct Ev{double F,G,E;ll C;bool ok;};
Ev evalOrder(const vector<int>&o){ // o[1..n] agent ids
    Ev e{0,0,0,0,true};vector<int>pos(n,0);
    for(int k=1;k<=n;k++){int a=o[k];if(pos[a]||k<lo[a]||k>hi[a])e.ok=false;pos[a]=k;}
    for(int a=0;a<n;a++)for(int u:pre[a])if(pos[u]>=pos[a])e.ok=false;
    ll T=L0;for(int k=1;k<=n;k++){int a=o[k];e.C+=PI[a]*T+POUT[a]*O[a];T+=O[a];if(k<n){e.G+=S[(size_t)a*n+o[k+1]];e.E+=R[(size_t)a*n+o[k+1]];}}
    if(e.C>B)e.ok=false;
    e.F=log(Qs+e.G+1e-9)-(double)e.C/(double)B-0.002*e.E;return e;
}
int K;
// DP arrays: index (m, mask, d) with m in [1,n+1], mask < 2^(K-1), d in [0,2K) meaning last = m-K+d
vector<double>val;vector<unsigned char>bpd;double lastDPval;
inline size_t ix(int m,int mask,int d){return ((size_t)m*(1u<<(K-1))+mask)*(2*K)+d;}
vector<int> runDP(const vector<int>&r,double lam,double invQG){
    int NM=1<<(K-1),D=2*K;
    size_t tot=(size_t)(n+2)*NM*D;
    val.assign(tot,-1e300);bpd.assign(tot,255);
    vector<ll>POr(n+2,0);for(int i=1;i<=n;i++)POr[i]=POr[i-1]+O[r[i]]; // POr[i] = sum O of ref 1..i
    // predecessor masks relative to reference index: predRel[c] bit u-1 set if r[c-u] is a direct pred of r[c] (u=1..K-1)
    vector<int>refPos(n+1);for(int i=1;i<=n;i++)refPos[r[i]]=i;
    vector<unsigned>predRel(n+2,0);vector<char>predFar(n+2,0);
    for(int c=1;c<=n;c++)for(int u:pre[r[c]]){int j=refPos[u];if(j>=c){fprintf(stderr,"ref infeasible\n");exit(1);}if(c-j<=K-1)predRel[c]|=1u<<(c-j-1);}
    auto agent=[&](int idx){return (idx<1||idx>n)?n:r[idx];};
    auto ev=[&](int a,int b)->double{if(a==n||b==n)return 0;return S[(size_t)a*n+b]*invQG-0.002*R[(size_t)a*n+b];};
    // start: m=1, mask=0, last=index 0 (sentinel): d = 0-(1-K) = K-1
    val[ix(1,0,K-1)]=0;
    for(int mm=1;mm<=n;mm++)for(int mask=0;mask<NM;mask++){
        int pc=__builtin_popcount(mask);int t=(mm-1)+pc+1; // position to fill
        if(t>n)continue;
        // T before position t
        double Tsum=(double)L0+(double)POr[mm-1];for(int b=0;b<K-1;b++)if(mask>>b&1){int idx=mm+1+b;if(idx>n){Tsum=-1;break;}Tsum+=(double)O[r[idx]];}
        if(Tsum<0)continue;
        for(int d=0;d<D;d++){double v=val[ix(mm,mask,d)];if(v<-1e299)continue;int last=mm-K+d;int la=agent(last);
            for(int c=mm;c<=mm+K-1&&c<=n;c++){
                if(c>mm&&(mask>>(c-mm-1)&1))continue;
                int a=r[c];if(t<lo[a]||t>hi[a])continue;
                // precedence: preds with ref index in [mm, c-1] must be placed
                unsigned pr=predRel[c];bool ok=true;
                for(unsigned q=pr;q;q&=q-1){int u=__builtin_ctz(q)+1;int j=c-u;if(j<mm)continue;if(j==mm){ok=false;break;}if(!(mask>>(j-mm-1)&1)){ok=false;break;}}
                if(!ok)continue;
                double nv=v+ev(la,a)-lam*(double)PI[a]*Tsum/(double)B;
                int m2,mask2;
                if(c==mm){int s=__builtin_ctz(~(unsigned)mask);m2=mm+s+1;mask2=mask>>(s+1);}else{m2=mm;mask2=mask|(1<<(c-mm-1));}
                int d2=c-(m2-K);
                size_t k2=ix(m2,mask2,d2);
                if(nv>val[k2]){val[k2]=nv;bpd[k2]=(unsigned char)d;}
            }}
    }
    // terminal: m=n+1, mask=0, any d
    int bd=-1;double bv=-1e300;for(int d=0;d<D;d++){double v=val[ix(n+1,0,d)];if(v>bv){bv=v;bd=d;}}
    lastDPval=bv;vector<int>out(n+2,n);if(bd<0)return {};
    int mm=n+1,mask=0,d=bd;
    for(int t=n;t>=1;t--){
        int c=mm-K+d;out[t]=r[c];int pd=bpd[ix(mm,mask,d)];
        // previous state
        int pm,pmask;
        if(c<mm){pm=c;// indices c+1..mm-1 placed, mm unplaced, mm+1.. per mask
            pmask=0;for(int j=c+1;j<=c+K-1;j++){bool pl;if(j<mm)pl=true;else if(j==mm)pl=false;else pl=(mask>>(j-mm-1))&1;if(pl)pmask|=1<<(j-c-1);}
        }else{pm=mm;pmask=mask&~(1<<(c-mm-1));}
        mm=pm;mask=pmask;d=pd;
    }
    return out;
}
int main(int argc,char**argv){
    if(argc<4){fprintf(stderr,"usage: bsdp INST ORDER K [passes] [outfile]\n");return 2;}
    FILE*f=fopen(argv[1],"r");if(fscanf(f,"%d %lld %lld",&n,&L0,&B)!=3)return 2;
    O.resize(n);PI.resize(n);POUT.resize(n);Qs=0;
    for(int i=0;i<n;i++){double q;if(fscanf(f,"%lf %lld %lld %lld",&q,&O[i],&PI[i],&POUT[i])!=4)return 2;Qs+=q;}
    S.resize((size_t)n*n);R.resize((size_t)n*n);
    for(size_t i=0;i<(size_t)n*n;i++){double x;if(fscanf(f,"%lf",&x)!=1)return 2;S[i]=x;}
    for(size_t i=0;i<(size_t)n*n;i++){double x;if(fscanf(f,"%lf",&x)!=1)return 2;R[i]=x;}
    if(fscanf(f,"%d",&m)!=1)return 2;pre.resize(n);
    for(int e=0;e<m;e++){int u,v;if(fscanf(f,"%d %d",&u,&v)!=2)return 2;pre[v-1].push_back(u-1);}
    lo.resize(n);hi.resize(n);for(int i=0;i<n;i++)if(fscanf(f,"%d %d",&lo[i],&hi[i])!=2)return 2;fclose(f);
    vector<int>r(n+2,n);FILE*g=fopen(argv[2],"r");for(int k=1;k<=n;k++){if(fscanf(g,"%d",&r[k])!=1)return 2;r[k]--;}fclose(g);
    K=atoi(argv[3]);
    if(argc>4&&string(argv[4])=="bf"){
        int bad=0;
        for(double lam:{0.0,1.0,3.0,20.0}){
            double invQG=1.0/(Qs+evalOrder(r).G);
            vector<int>o=runDP(r,lam,invQG);double dpv=o.empty()?-1e300:lastDPval;
            vector<int>refPos(n);for(int i=1;i<=n;i++)refPos[r[i]]=i;
            vector<int>perm(n);iota(perm.begin(),perm.end(),0);double bfv=-1e300;
            do{ vector<int>q(n+2,n);for(int k=0;k<n;k++)q[k+1]=perm[k];
                bool ok=true;vector<int>pos(n);for(int k=1;k<=n;k++){pos[q[k]]=k;if(k<lo[q[k]]||k>hi[q[k]])ok=false;}
                if(!ok)continue;for(int a=0;a<n;a++)for(int u:pre[a])if(pos[u]>=pos[a])ok=false;if(!ok)continue;
                for(int x=0;x<n&&ok;x++)for(int y=0;y<n;y++)if(refPos[y]>=refPos[x]+K&&pos[y]<pos[x]){ok=false;break;}
                if(!ok)continue;
                double v=0;ll T=L0;for(int k=1;k<=n;k++){int a=q[k];if(k>1)v+=S[(size_t)q[k-1]*n+a]*invQG-0.002*R[(size_t)q[k-1]*n+a];v-=lam*(double)PI[a]*(double)T/(double)B;T+=O[a];}
                bfv=max(bfv,v);
            }while(next_permutation(perm.begin(),perm.end()));
            double dpEval=-1e300;if(!o.empty()){double v=0;ll T=L0;for(int k=1;k<=n;k++){int a=o[k];if(k>1)v+=S[(size_t)o[k-1]*n+a]*invQG-0.002*R[(size_t)o[k-1]*n+a];v-=lam*(double)PI[a]*(double)T/(double)B;T+=O[a];}dpEval=v;}
            bool mism=fabs(dpv-bfv)>1e-9*max(1.0,fabs(bfv))||fabs(dpEval-dpv)>1e-9*max(1.0,fabs(bfv));
            if(mism)bad++;
            printf("K=%d lam=%g dp=%.12f dpEval=%.12f bf=%.12f %s\n",K,lam,dpv,dpEval,bfv,mism?"MISMATCH":"ok");
        }
        return bad?1:0;
    }
    int passes=argc>4?atoi(argv[4]):1;
    Ev e0=evalOrder(r);printf("ref: F=%.6f C/B=%.6f S/e=%.3f R/e=%.4f ok=%d\n",e0.F,(double)e0.C/B,e0.G/(n-1),e0.E/(n-1),(int)e0.ok);
    if(!e0.ok)return 1;
    vector<int>best=r;Ev eb=e0;auto t0=chrono::steady_clock::now();
    for(int ps=0;ps<passes;ps++){
        double invQG=1.0/(Qs+eb.G);
        vector<int>cur=best;Ev ec=eb;bool imp=false;
        // lam=1 first
        auto tryLam=[&](double lam)->ll{vector<int>o=runDP(cur,lam,invQG);if(o.empty())return LLONG_MAX;Ev e=evalOrder(o);
            if(e.ok&&e.F>eb.F+1e-12){eb=e;best=o;imp=true;}
            ll C=0;{ll T=L0;for(int k=1;k<=n;k++){C+=PI[o[k]]*T+POUT[o[k]]*O[o[k]];T+=O[o[k]];}}return C;};
        ll c1=tryLam(1.0);
        if(c1>B){double lo_=1.0,hi_=2.0;while(tryLam(hi_)>B&&hi_<1e6){lo_=hi_;hi_*=2;}
            for(int it=0;it<14;it++){double mid=(lo_+hi_)/2;if(tryLam(mid)>B)lo_=mid;else hi_=mid;}}
        double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
        printf("pass %d: F=%.6f (%+.4f%%) C/B=%.6f S/e=%.3f R/e=%.4f pts=%.4f t=%.1fs\n",ps+1,eb.F,100*(eb.F-e0.F),(double)eb.C/B,eb.G/(n-1),eb.E/(n-1),100*exp(eb.F)/(Qs+100.0*(n-1)),el);
        if(!imp)break;
    }
    if(argc>5){FILE*w=fopen(argv[5],"w");for(int k=1;k<=n;k++)fprintf(w,"%d%c",best[k]+1,k==n?'\n':' ');fclose(w);}
}
