#!/usr/bin/env python3
"""Builds fleet/lam/ev/sol_ev.cpp from sol_merge_full.cpp (claude/fleet-mid 90913ac) for panel briefs 1 and 4.

Brief 1 (deconfounded event-rate test):
  TDUMP=dir    : write dir/<n>_<L0>_<B>_<SEED>.T at the end of the run: 64 bins of el, geometric mean of the
                 controller temperature Tad/base per bin (pre-quench), plus a stats line (iterations, accepted events,
                 priority scans, priority events, floored edges). Behaviour unchanged.
  TREPLAY=dir  : N >= 200 only: read the same file name and replace the acceptance controller's temperature by the
                 log-linear interpolation of the table (bin centres (i+0.5)/64). Quench logic unchanged.
  N1=1         : sol_n1's selection: after every normal iteration PR (7) priority heat-bath insertion scans of length
                 1..PL (3); the segment is picked by a weighted tournament of PK (8) random starts with weight = stale
                 per-(length, agent) move probability (+PEPS); the probability is updated from every fast insertion
                 scan and reset to 1 around every accepted fast insertion. As in sol_n1, priority scans count neither
                 as iterations nor as accepted moves for the controller, unless N1CNT=1.
Brief 4 (vacancy floor): VF=1 with VK0 (kappa at el=VSTART), ramp to VKR*VK0 at VEND; floor
  V[a][b] -> max(V[a][b], v_ref - kappa*T), v_ref = median of the current path's V values, applied at every
  rebuildV while VSTART <= el < VEND (rebuilds happen at least every 0.05 of the schedule and on drift).
Defaults reproduce sol_merge_full exactly.
"""
import os
here = os.path.dirname(os.path.abspath(__file__))
src = open(os.path.join(here, 'sol_merge_full.cpp')).read()

def rep(old, new, cnt=1):
    global src
    k = src.count(old)
    assert k == cnt, (old[:80], k)
    src = src.replace(old, new)

# --- move probability of the last heat-bath sample (sol_n1) ---
rep("AVX2FN static int sampleAvx(int nc,double invT,double U){",
    "static double gPm=0;\nAVX2FN static int sampleAvx(int nc,double invT,double U){")
rep("double u=U*(tot0+S);", "gPm=S/(tot0+S);double u=U*(tot0+S);")
rep("for(int c=0;c<nc;c++){double z=(mx-cF[c])*invT;cF[c]=z>=15.9?0.0:(double)exptab[(int)(z*128.0)];tot+=cF[c];}",
    "for(int c=0;c<nc;c++){double z=(mx-cF[c])*invT;cF[c]=z>=15.9?0.0:(double)exptab[(int)(z*128.0)];tot+=cF[c];}\n"
    "{double st=mx*invT>=15.9?0.0:(double)exptab[(int)(mx*invT*128.0)];gPm=(tot-st)/tot;}")

# --- knobs (next to the bonus initialisation) ---
rep("int gS=n>=200&&haveStart,lastEma=-1;",
"""bool n1On=getenv("N1")&&atoi(getenv("N1"));int PR=(int)param("PR",7),PK=(int)param("PK",8),PL=(int)param("PL",3);double PEPS=param("PEPS",0.01);bool n1cnt=getenv("N1CNT")&&atoi(getenv("N1CNT"));if(PL>3)PL=3;if(PL<1)PL=1;
static float pst[4][512];for(int l=0;l<4;l++)for(int u=0;u<512;u++)pst[l][u]=1.0f;
int prioLeft=0;bool prio=false;ll prIt=0,prAcc=0;
const char*tdF=getenv("TDUMP");const char*trF=getenv("TREPLAY");static double tdS[64],trL[64];static ll tdN[64],tdE[64],tdI[64],tdLe=0,tdLi=0;bool trOn=false;
if(trF&&n>=200){char fn[600];snprintf(fn,sizeof fn,"%s/%d_%lld_%lld_%s.T",trF,n,(long long)L0,(long long)B,getenv("SEED")?getenv("SEED"):"0");FILE*f=fopen(fn,"r");
if(f){int ok=0;char ln[512];for(int i=0;i<64&&fgets(ln,sizeof ln,f);i++){int id;double ec,tb;if(sscanf(ln,"%d %lf %lf",&id,&ec,&tb)==3&&id==i&&tb>0){trL[i]=log(tb);ok++;}}fclose(f);trOn=ok==64;}
if(!trOn)fprintf(stderr,"TREPLAY: no table %s\\n",fn);}
bool vfOn=getenv("VF")&&atoi(getenv("VF"));double vK0=param("VK0",4.0),vKR=param("VKR",3.0),vSt=param("VSTART",0.05),vEnd=param("VEND",0.8);ll vfCnt=0,vfSamp=0;
int gS=n>=200&&haveStart,lastEma=-1;""")

# --- priority iterations at the top of the loop ---
rep("while(true){\nif(phase0){", "while(true){\nif(prioLeft>0){prioLeft--;prio=true;goto body;}\nprio=false;\nif(phase0){")
rep("iters++;\nbody:;", "iters++;if(n1On&&PR>0&&!phase0&&fast&&simd&&hard)prioLeft=PR;\nbody:;")
rep("if(lenSel>n-1)lenSel=1;\nif(typ2<pHB&&lenSel==1&&useSkip&&(int)(r>>8&127)<skipRate){",
    "if(lenSel>n-1)lenSel=1;\nif(prio){typ2=0;lenSel=1+(int)rnk(PL);if(lenSel>n-1)lenSel=1;}\nif(!prio&&typ2<pHB&&lenSel==1&&useSkip&&(int)(r>>8&127)<skipRate){")

# --- fast insertion: tournament on stale move probability for priority scans ---
old_sel = """if(fast&&typ2<pHB){
int len=lenSel;
int a=startAt(len);
if((int)(r>>16&127)<tourP){int a2=startAt(len);{const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}
if(tourK>2){a2=startAt(len);const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}}
pickCut(a,len);lsP[len>3]++;
"""
new_sel = """if(fast&&typ2<pHB){
int len=lenSel;
int a=startAt(len);
if(prio){prIt++;double tw=0;const float*ps=pst[len];for(int t=0;t<PK;t++){int a2=startAt(len);double w=(double)ps[p[a2]]+PEPS;tw+=w;if((double)(rnd()>>11)*(1.0/9007199254740992.0)*tw<w)a=a2;}}
else{
if((int)(r>>16&127)<tourP){int a2=startAt(len);{const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}
if(tourK>2){a2=startAt(len);const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}}
pickCut(a,len);lsP[len>3]++;}
float*pslot=(n1On&&len<=PL)?&pst[len][p[a]]:nullptr;
"""
rep(old_sel, new_sel)
rep("if(nc==0)continue;\nint ch=sampleHB(nc,invTc,simd);\nif(ch<0)continue;\nint q=cq[ch],ori=ch>=ncO0;",
    "if(nc==0){if(pslot)*pslot=0;continue;}\nint ch=sampleHB(nc,invTc,simd);\nif(pslot)*pslot=(float)gPm;\nif(ch<0)continue;\nint q=cq[ch],ori=ch>=ncO0;")
rep("if(hard&&!overNow&&curC+dC>Bw)continue;\nacc++;lsA[len>3]++;\nif(q>=a+len){rotate(p+a,p+a+len,p+q+1);int cnt=q-a-len;",
    "if(hard&&!overNow&&curC+dC>Bw)continue;\nif(prio)prAcc++;else{acc++;lsA[len>3]++;}\nif(q>=a+len){rotate(p+a,p+a+len,p+q+1);int cnt=q-a-len;")
rep("if(k-1!=s0+len-1)setE(k-1);\ncurG+=newG-oldG;curE+=newE-oldE;curC+=dC;",
    """if(k-1!=s0+len-1)setE(k-1);
curG+=newG-oldG;curE+=newE-oldE;curC+=dC;
if(n1On){int z0=max(1,a-PL-1),z1=min(n,a+len+PL);for(int x=z0;x<=z1;x++){int u=p[x];for(int l=1;l<=PL;l++)pst[l][u]=1.0f;}
z0=max(1,s0-PL-1);z1=min(n,s0+len+PL);for(int x=z0;x<=z1;x++){int u=p[x];for(int l=1;l<=PL;l++)pst[l][u]=1.0f;}
if(q!=a-1){z0=max(1,min(i,k-1)-PL);z1=min(n,i+PL);for(int x=z0;x<=z1;x++){int u=p[x];for(int l=1;l<=PL;l++)pst[l][u]=1.0f;}z0=max(1,k-1-PL);z1=min(n,k+PL);for(int x=z0;x<=z1;x++){int u=p[x];for(int l=1;l<=PL;l++)pst[l][u]=1.0f;}}}""")

# --- controller: optional counting of priority events; temperature dump / replay ---
rep("""if(adIt<0||iters<adIt){adIt=iters;adAcc=acc;Tad=T0c;}
else if(iters-adIt>=adWin){
double rate=(double)(acc-adAcc)/(double)(iters-adIt);if(rate<1e-5)rate=1e-5;""",
"""const ll itC=iters+(n1cnt?prIt:0),acC=acc+(n1cnt?prAcc:0);
if(adIt<0||itC<adIt){adIt=itC;adAcc=acC;Tad=T0c;}
else if(itC-adIt>=adWin){
double rate=(double)(acC-adAcc)/(double)(itC-adIt);if(rate<1e-5)rate=1e-5;""")
rep("Tad*=exp(st);adIt=iters;adAcc=acc;", "Tad*=exp(st);adIt=itC;adAcc=acC;")
rep("""if(Tad>thi)Tad=thi;if(Tad<tlo)Tad=tlo;
T=Tad;""", """if(Tad>thi)Tad=thi;if(Tad<tlo)Tad=tlo;
if(trOn){double x=el*64.0-0.5;int i0=(int)floor(x);double fr=x-i0;if(i0<0){i0=0;fr=0;}if(i0>62){i0=62;fr=1;}Tad=base*exp(trL[i0]*(1-fr)+trL[i0+1]*fr);}
if(tdF){int b=(int)(el*64.0);if(b<0)b=0;if(b>63)b=63;tdS[b]+=log(Tad/base);tdN[b]++;ll e=acc+prAcc,sc=iters+prIt;tdE[b]+=e-tdLe;tdI[b]+=sc-tdLi;tdLe=e;tdLi=sc;}
T=Tad;""")

# --- dump at the end (after the output is written) ---
rep("fwrite(out.data(),1,out.size(),stdout);\nreturn 0;",
"""fwrite(out.data(),1,out.size(),stdout);fflush(stdout);
if(tdF&&ada){char fn[600];snprintf(fn,sizeof fn,"%s/%d_%lld_%lld_%s.T",tdF,n,(long long)L0,(long long)B,getenv("SEED")?getenv("SEED"):"0");FILE*f=fopen(fn,"w");
if(f){double last=-1e300;int first=-1;for(int i=0;i<64;i++)if(tdN[i]){first=i;break;}
for(int i=0;i<64;i++){double v;if(tdN[i])v=tdS[i]/tdN[i];else if(last>-1e299)v=last;else v=first>=0?tdS[first]/tdN[first]:log(0.2);last=v;fprintf(f,"%d %.5f %.6e %lld %lld %lld\\n",i,(i+0.5)/64.0,exp(v),(long long)tdN[i],(long long)tdE[i],(long long)tdI[i]);}
fprintf(f,"# iters %lld acc %lld prIt %lld prAcc %lld vfCnt %lld vfSamp %lld best %.6f\\n",iters,acc,prIt,prAcc,vfCnt,vfSamp,bestF);fclose(f);}}
return 0;""")


# --- Brief 4: vacancy floor inside rebuildV (fast linearised matrices only; exact moves use W) ---
rep("vMaxAbs=(float)(maxSabs*fabs((double)iv)",
"""(void)0;
if(vfAct&&!phase0){static float tv[MAXN+2];int m=0;for(int x=1;x<n;x++)tv[m++]=V[pl[x]*ST+pl[x+1]];if(m>2){nth_element(tv,tv+m/2,tv+m);float fl=tv[m/2]-(float)(vfK*T);vfFl=fl;
for(int i=0;i<n;i++){float*v=V+i*ST,*vt=VT+i*ST;for(int j=0;j<n;j++){if(v[j]<fl)v[j]=fl;if(vt[j]<fl)vt[j]=fl;}}
if(glueOn)for(int u=0;u<n;u++)if(gn[u]>=0){float b=GB*gw[u];V[lab[u]*ST+lab[gn[u]]]+=b;VT[lab[gn[u]]*ST+lab[u]]+=b;}
for(int x=0;x<=n;x++)eV[x]=V[pl[x]*ST+pl[x+1]];}}
vMaxAbs=(float)(maxSabs*fabs((double)iv)""")
# the bonus is added before the floor block in the original order; undo it there when the floor is active so that the
# floor acts on base values and the bonus is added once, on top
rep("if(glueOn)for(int u=0;u<n;u++)if(gn[u]>=0){float b=GB*gw[u];V[lab[u]*ST+lab[gn[u]]]+=b;VT[lab[gn[u]]*ST+lab[u]]+=b;}\nfor(int x=0;x<=n;x++)eV[x]=V[pl[x]*ST+pl[x+1]];\n(void)0;",
    "if(glueOn&&!(vfAct&&!phase0))for(int u=0;u<n;u++)if(gn[u]>=0){float b=GB*gw[u];V[lab[u]*ST+lab[gn[u]]]+=b;VT[lab[gn[u]]*ST+lab[u]]+=b;}\nfor(int x=0;x<=n;x++)eV[x]=V[pl[x]*ST+pl[x+1]];\n(void)0;")
# globals for the floor (declared before rebuildV)
rep("auto rebuildV=[&](){", "static bool vfAct=false;static double vfK=0;static float vfFl=-1e30f;static ll dcCnt=0;\nauto rebuildV=[&](){")
# activation in the check block (before any rebuild of this check), with a rebuild on every state change
rep("if(gS&&(int)(el*200)!=lastEma){lastEma=(int)(el*200);",
"""if(vfOn){bool na=el>=vSt&&el<vEnd;vfK=vK0*(1.0+(vKR-1.0)*min(1.0,max(0.0,(el-vSt)/(vEnd-vSt))));if(na!=vfAct){vfAct=na;rebuildV();}
if(vfAct){int c=0;for(int x=1;x<n;x++)c+=eV[x]<=vfFl+1e-12f&&!(glueOn&&gn[p[x]]==p[x+1]);vfCnt+=c;vfSamp++;if(tdF){int b=(int)(el*64.0);if(b<0)b=0;if(b>63)b=63;tdFl[b]+=c;}}
if(el>=vEnd&&sEb<0){sEb=curG/(n-1);rEb=curE/(n-1);}}
if(gS&&(int)(el*200)!=lastEma){lastEma=(int)(el*200);""")
rep("static ll tdN[64],tdE[64],tdI[64],tdLe=0,tdLi=0;", "static ll tdN[64],tdE[64],tdI[64],tdLe=0,tdLi=0,tdFl[64],tdDc[64],tdLd=0;double sEb=-1,rEb=-1;")
# decile changes per accepted fast insertion
rep("for(int x=i;x<k;x++){int v=p[x];pl[x]=lab[v];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];POd[x+1]=(double)PO[x+1];PPd[x+1]=(double)PP[x+1];POf[x+1]=(float)PO[x+1];PPf[x+1]=(float)PP[x+1];}\ndouble newG=0,newE=0;",
    "for(int x=i;x<k;x++){int v=p[x];dcCnt+=(pos[v]*10/n)!=(x*10/n);pl[x]=lab[v];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];POd[x+1]=(double)PO[x+1];PPd[x+1]=(double)PP[x+1];POf[x+1]=(float)PO[x+1];PPf[x+1]=(float)PP[x+1];}\ndouble newG=0,newE=0;")
rep("tdI[b]+=sc-tdLi;tdLe=e;tdLi=sc;}", "tdI[b]+=sc-tdLi;tdLe=e;tdLi=sc;tdDc[b]+=dcCnt-tdLd;tdLd=dcCnt;}")
rep('fprintf(f,"%d %.5f %.6e %lld %lld %lld\\n",i,(i+0.5)/64.0,exp(v),(long long)tdN[i],(long long)tdE[i],(long long)tdI[i]);',
    'fprintf(f,"%d %.5f %.6e %lld %lld %lld %lld %lld\\n",i,(i+0.5)/64.0,exp(v),(long long)tdN[i],(long long)tdE[i],(long long)tdI[i],(long long)tdFl[i],(long long)tdDc[i]);')
rep('fprintf(f,"# iters %lld acc %lld prIt %lld prAcc %lld vfCnt %lld vfSamp %lld best %.6f\\n",iters,acc,prIt,prAcc,vfCnt,vfSamp,bestF);',
    '{double g=0,e=0;for(int x=1;x<n;x++){SR w=W[bestP[x]*ST+bestP[x+1]];g+=w.s;e+=w.r;}fprintf(f,"# iters %lld acc %lld prIt %lld prAcc %lld vfCnt %lld vfSamp %lld dc %lld best %.6f sEb %.3f rEb %.4f sEe %.3f rEe %.4f\\n",iters,acc,prIt,prAcc,vfCnt,vfSamp,dcCnt,bestF,sEb,rEb,g/(n-1),e/(n-1));}')

open(os.path.join(here, 'sol_ev.cpp'), 'w').write(src)
print('wrote sol_ev.cpp', len(src))
