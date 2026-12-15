// pairs INSTANCE ORDER : local-optimality diagnosis of a (budget-feasible) order.
// Enumerates all single-agent insertion moves (agent at a -> position q), computes exact dC, dG, dE, and reports:
//  - improving feasible single moves (should be ~0 at the end of an anneal)
//  - improving but budget-blocked single moves (gain>0, cost increase > slack)
//  - best improving PAIR: blocked move + disjoint cost-decreasing compensator with combined cost within slack
// Objective F = ln(Q+G) - C/B - 0.002E (exact, not linearized, for single moves; pair gain uses ln of summed dG).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n,m;ll L0,B;vector<ll>O,PI,PO_;vector<double>q;vector<float>S,R;vector<int>lo,hi;vector<vector<int>>suc,pre;
int main(int argc,char**argv){
    FILE*f=fopen(argv[1],"r");if(fscanf(f,"%d %lld %lld",&n,&L0,&B)!=3)return 2;
    O.resize(n);PI.resize(n);PO_.resize(n);q.resize(n);double Q=0;
    for(int i=0;i<n;i++){if(fscanf(f,"%lf %lld %lld %lld",&q[i],&O[i],&PI[i],&PO_[i])!=4)return 2;Q+=q[i];}
    S.resize((size_t)n*n);R.resize((size_t)n*n);
    for(size_t i=0;i<(size_t)n*n;i++){double x;if(fscanf(f,"%lf",&x)!=1)return 2;S[i]=x;}
    for(size_t i=0;i<(size_t)n*n;i++){double x;if(fscanf(f,"%lf",&x)!=1)return 2;R[i]=x;}
    if(fscanf(f,"%d",&m)!=1)return 2;suc.resize(n);pre.resize(n);
    for(int e=0;e<m;e++){int u,v;if(fscanf(f,"%d %d",&u,&v)!=2)return 2;u--;v--;suc[u].push_back(v);pre[v].push_back(u);}
    lo.resize(n);hi.resize(n);for(int i=0;i<n;i++)if(fscanf(f,"%d %d",&lo[i],&hi[i])!=2)return 2;fclose(f);
    vector<int>p(n+2);FILE*g=fopen(argv[2],"r");for(int k=1;k<=n;k++)if(fscanf(g,"%d",&p[k])!=1)return 2;fclose(g);
    for(int k=1;k<=n;k++)p[k]--;
    // sentinel n: zero edges
    auto s=[&](int a,int b)->double{if(a<0||b<0)return 0;return S[(size_t)a*n+b];};
    auto r=[&](int a,int b)->double{if(a<0||b<0)return 0;return R[(size_t)a*n+b];};
    p[0]=-1;p[n+1]=-1;vector<int>pos(n);for(int k=1;k<=n;k++)pos[p[k]]=k;
    vector<ll>PO(n+2,0),PP(n+2,0);for(int k=1;k<=n;k++){PO[k+1]=PO[k]+O[p[k]];PP[k+1]=PP[k]+PI[p[k]];}
    ll C=0;{ll T=L0;for(int k=1;k<=n;k++){int a=p[k];C+=PI[a]*T+PO_[a]*O[a];T+=O[a];}}
    double G=0,E=0;for(int k=1;k<n;k++){G+=s(p[k],p[k+1]);E+=r(p[k],p[k+1]);}
    double QG=Q+G;ll slack=B-C;
    printf("C/B=%.6f slack/B=%.2e S/e=%.2f R/e=%.4f\n",(double)C/B,(double)slack/B,G/(n-1),E/(n-1));
    struct Mv{double dq;ll dc;int l,r;int a,qq;};vector<Mv>mv;
    // insertion of agent x at position a to final position t (t != a); range [min,max]
    for(int a=1;a<=n;a++){
        int x=p[a];
        // move right: x ends at position t>a; agents at a+1..t shift left by one
        {
            int succMin=n+1;for(int v:suc[x])succMin=min(succMin,pos[v]);
            ll dO=0,dP=0; // sums over agents a+1..t
            for(int t=a+1;t<=n;t++){
                int y=p[t];
                if(t>=succMin)break; if(t-1<lo[y])break; if(t>hi[x])break;
                dO+=O[y];dP+=PI[y];
                // cost: x moves after agents a+1..t: x's input increases by dO, each y's input decreases by O[x]
                ll dc=PI[x]*dO-O[x]*dP;
                if(t<lo[x])continue;
                double dg=-s(p[a-1],x)-s(x,p[a+1])+s(p[a-1],p[a+1]) - s(y,p[t+1]) + s(y,x)+s(x,p[t+1]);
                double de=-r(p[a-1],x)-r(x,p[a+1])+r(p[a-1],p[a+1]) - r(y,p[t+1]) + r(y,x)+r(x,p[t+1]);
                if(t==a+1){ // adjacent swap: edges p[a-1]-x-y-p[a+2] -> p[a-1]-y-x-p[a+2]
                    dg=-s(p[a-1],x)-s(x,y)-s(y,p[a+2])+s(p[a-1],y)+s(y,x)+s(x,p[a+2]);
                    de=-r(p[a-1],x)-r(x,y)-r(y,p[a+2])+r(p[a-1],y)+r(y,x)+r(x,p[a+2]);
                }
                double dq=log1p(dg/QG)-0.002*de;
                mv.push_back({dq,dc,a-1,t+1,a,t});
            }
        }
        {
            int predMax=0;for(int v:pre[x])predMax=max(predMax,pos[v]);
            ll dO=0,dP=0;
            for(int t=a-1;t>=1;t--){
                int y=p[t];
                if(t<=predMax)break; if(t+1>hi[y])break; if(t<lo[x])break;
                dO+=O[y];dP+=PI[y];
                ll dc=O[x]*dP-PI[x]*dO;
                if(t>hi[x])continue;
                if(t==a-1)continue; // same as right-swap counted above
                double dg=-s(p[a-1],x)-s(x,p[a+1])+s(p[a-1],p[a+1]) - s(p[t-1],y) + s(p[t-1],x)+s(x,y);
                double de=-r(p[a-1],x)-r(x,p[a+1])+r(p[a-1],p[a+1]) - r(p[t-1],y) + r(p[t-1],x)+r(x,y);
                double dq=log1p(dg/QG)-0.002*de;
                mv.push_back({dq,dc,t-1,a+1,a,t});
            }
        }
    }
    // verify a sample of moves exactly
    int nimpF=0,nimpB=0;double bestF=0,bestB=0;
    vector<int>blocked,comp;
    for(int i=0;i<(int)mv.size();i++){
        double gain=mv[i].dq-(double)mv[i].dc/B;
        if(gain>1e-12){ if(mv[i].dc<=slack){nimpF++;bestF=max(bestF,gain);} else {nimpB++;bestB=max(bestB,gain);blocked.push_back(i);} }
        if(mv[i].dc<0)comp.push_back(i);
    }
    printf("moves=%zu improving-feasible=%d (best %.2e) improving-blocked=%d (best %.2e) compensators=%zu\n",mv.size(),nimpF,bestF,nimpB,bestB,comp.size());
    // pair search: for each blocked move, best compensator with dc<=slack-dc_b and disjoint range (gap>=1)
    sort(comp.begin(),comp.end(),[&](int a,int b){return mv[a].dc<mv[b].dc;});
    // for speed: sort compensators by gain descending, scan
    vector<int>compG=comp;sort(compG.begin(),compG.end(),[&](int a,int b){return mv[a].dq-(double)mv[a].dc/B>mv[b].dq-(double)mv[b].dc/B;});
    sort(blocked.begin(),blocked.end(),[&](int a,int b){return mv[a].dq-(double)mv[a].dc/B>mv[b].dq-(double)mv[b].dc/B;});
    int npair=0;double bestP=0;int bi=-1,bc=-1;
    // also: Lagrangian view - best pair gain under price mu: report the distribution
    for(int bb=0;bb<(int)blocked.size()&&bb<4000;bb++){
        const Mv&b=mv[blocked[bb]];double gb=b.dq-(double)b.dc/B;ll need=b.dc-slack;
        for(int cc:compG){const Mv&c=mv[cc];double gc=c.dq-(double)c.dc/B;if(gb+gc<=1e-12)break;
            if(-c.dc<need)continue;
            if(!(c.r<b.l||b.r<c.l))continue;
            npair++;if(gb+gc>bestP){bestP=gb+gc;bi=blocked[bb];bc=cc;}break;}
    }
    printf("improving pairs (first compensator per blocked move, top 4000 blocked)=%d best pair gain=%.3e (%.4f%% pts)\n",npair,bestP,100*bestP);
    if(bi>=0)printf("  best: blocked a=%d->%d dq=%.2e dc/B=%.2e ; comp a=%d->%d dq=%.2e dc/B=%.2e\n",mv[bi].a,mv[bi].qq,mv[bi].dq,(double)mv[bi].dc/B,mv[bc].a,mv[bc].qq,mv[bc].dq,(double)mv[bc].dc/B);
}
