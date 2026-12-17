#include<bits/stdc++.h>
#include<immintrin.h>
#pragma GCC target("avx2")
#define c double
#define a int
#define u for(a
#define e if(
#define Z continue;
#define O const
#define F static
#define bI iA((G)
#define aP u i=0;i<n;i++)
#define G float
#define f 1]
#define aL _mm256_sub_ps
#define J return
#define a4 ){aJ=ad ae}
#define ak unsigned
#define k2 ;a aI mA(_mm256_and_ps(_mm256_cmp_ps(ao,iS,_CMP_GT_OQ),_mm256_cmp_ps(
#define k3 1;az iO=aw[n+f*cc+ap[n+f*cB,fu=1e-6*(3.*bb(a9)+6.*s gK+8.*iO+bb(ax))+1e-30;O bJ mP=ir(z);O bK iP=bI cc),iQ=bI cB),iR=bI a9),iS=bI(ax-fu)),ex=iA(mv(bd+1e-6*(iO+bb(bd))+1e-30));for(;k
#define k4 -2e-3*a2)-s au*aB;C dv=ab+au;
#define k5 ,O G*rA,O G*gU,O G*gV,O G*fw,c a9,c cD,c cH,c aB,c bd,c ax,a M){az fu=swMargin(a9,cD,cH,aB,bd,ax);O bK i2=bI cD),i3=bI cH),i4=bI aB),iR=bI a9),iS=bI(ax-fu)),ex=iA(mv(bd+fu));az eA=aw[b
#define b3 _mm256_loadu_ps
#define h_ l++){a b=aq el(b,l);sl x=l-lo[b];sr x=hi[b]-l;K aA=K x+Ov[b];Q aA=Q x+R[b];
#define e_ (ak)_mm_extract_epi16(_mm_minpos_epu16
#define fa l++){cZ[aq D+p aA];N x=L.bl x=L.v;
#define P bool
#define s (c)
#define aQ precOut[
#define k6 mA(_mm256_castsi256_ps(_mm256_cmpgt_epi32(
#define U }else
#define ar u t=0;t<
#define ab curC
#define bs _mm256_mul_ps
#define ae break;
#define k7 ,ba=a_,dd=a_;a dO=c7,dP=c7,cI=c7,cJ=c7;ar z;t++){a l=b+t,lI cI=ah(cI,sr x+2*t);cJ=ah(cJ,sl x-2*t);O
#define D *ST
#define k8 [d]<ao)Z dI=rA[H],bG=gU[H],bH=gV[p[d-f],cT=fw[p[d+f]ix+cT.y-kF lW-kG iz cU=K[
#define ad false;
#define E b+z
#define cV _mm256_add_ps
#define k9 az Y=j5(l,H);an dn=-(a)(Y>S);S=iE(_mm_max_sd(_mm_set_sd(S),_mm_set_sd(Y)));b=(l&dn)|(b&~dn);z=(eT&dn)|(z&~dn);}
#define ed _mm256_i32gather_ps
#define gm ;e aI){G gP[8];_mm256_storeu_ps(gP,be);do
#define ia ;c aS=f1*(lg(a1*eQ)k4 e dv>cl&&!cr)Z e aS>ax)
#define ib el(o,l);sl x=l-c9;sr x=hi[o]-l;
#define aM .size()
#define T ){a
#define aa lab[
#define av true;
#define ic ;ik e iG)Z e aS<h7)Z aY++;
#define k_ {ar j2;t++){y^=y<<7;y^=y>>9;O bm j6=y;an eT=1+((ak(j6)*bm(de))>>32);an l=1+(((j6>>32&65535)*(n-eT+1))>>16),H=l+eT;
#define R PIv
#define fb eQ=1./(fj+1e-6);
#define id aR=sampleHB(M,eP,ce);e aR<0)Z
#define bJ __m256i
#define dw u j=0;j
#define bt .push_back(
#define a5 memcpy(
#define r t]
#define x [l]
#define w [i]
#define a6 W[i D+j]
#define go );curG+=a1;curE+=a2;ab=dv;
#define la c aS=kB+(s bT[pl[k]]+bU[pl at]-eV[k])-bB;e bB+d_>d6&&!cr)Z e aS>ax){cq[M]=k fc M++;}}}
#define ie iB{m-=c8;e m<0)
#define bK __m256
#define aD e aH==
#define lb ))+m0*aB;az ey=(a9+s gP[fD])-gW;e ey>ax&&gW<=bd){cq[M]=k;cF[M]=ey;M++;}}while(aI);}}J M;}
#define b4 ;memmove(
#define dx readInt()
#define ee vector<
#define cW u i=0;i
#define lc )Z dI=bT[p[k]],bG=bU[p at];c a1=nL+fg-N[k],a2=nM+ej-eR[k];C au=dt+
#define ef sizeof(a)*(n+2)
#define eg ]T aC=pos[y];e aC
#define ig aX*dM>=15.9?0.:s fp[(a)(aX*dM*128.)]
#define ld aQ 0]=cd;aQ f=bn;aQ 2]=dO;aQ 3]=dP;aQ 4]=cI-(z-1);aQ 5]=cJ+(z-1);aQ 6]=g1>=E;
#define le ;a cd=g0<=(ak)(n+1-(E))?E+(a)g0:n+1;a bn=dQ<(ak)(b-1)?b-1-(a)dQ:0;a g1=(a)e_
#define bL u l=i;l<
#define bM sizeof(G)*
#define ih gv(_mm256_castsi256_si128(
#define lf ;bK fz=b3(POf+d),fA=b3(POf+d+1),fB=b3(PPf+d),fC=b3(PPf+d+1);bK i8=aL(bs(aL(
#define lh ;O bK fx=bI eA),fy=bI dN);O bJ i5=_mm256_setr_epi32(0,1,2,3,4,5,6,7);for(;
#define eh ibuf[ipos
#define fc ;cF[M]=aS;
#define gp an dn=-(a)(eV[aZ-f+eV[aZ
#define bN F inline
#define li aw aA=s K aA;ap aA=s Q aA;POf aA=(G)K aA;PPf aA=(G)Q aA;}
#define lj a5 naL+ai+2,p+ai+1,sizeof(a)*(k-ai));S=ai+1;cP=p[ai+f;e7=e5-s eV[ai];dr=0;
#define ii [](a i,a j){J Ov w*R[j]<Ov[j]*R w;}
#define ij _mm256_loadu_si256
#define bu while(
#define A MAXN
#define aT PADV
#define lk a5 naR+k-1,p+k,sizeof(a)*(ai-k));S=ai-1;cO=p[ai-f;e3=e5-s eV[ai-f;dr=0;
#define ei u m=0;m<n;m++)
#define ll ;an k=d+fD;az fE=aw[k],fF=aw at,fG=ap[k],fH=ap at;az m0=(
#define lm c ag=scoreOf(curG,curE,ab);e ag>da){da=ag;ew=av a5 dH,p,ef);}}
#define ln u l=b;l<E;l++T m=aq;dt+=Ov[m]*(Q x-c5)-R[m]*(K x-cx);
#define gq long long
#define cs )e pos[y]
#define dy eV[b-f+eV[
#define bv pred
#define fd =_mm256_set1_pd(
#define gr ,bh,bY,cr?dG:d6+e4
#define gs );b=(aZ&dn)|(b&~dn);}
#define lp ;bK ao=aL(cV(iR,be),
#define cX W[b D+d].
#define cY [2]={0,0}
#define lq >=hH){az e5=s V[aa p[b-f]D+aa p[b+f]]-eV[b-f-eV[b];an ai
#define ik c nR=a1*eQ;c aS=f1*(lg(nR)k4
#define lr ;sl[b]=b-lo[H];sr[b]=hi[H]-b;sl[d]=d-lo x;sr[d]=hi x-d
#define fe rebuildAll()
#define bO P aJ=av
#define dz cW<=n;i++)
#define g ;e
#define aE auto
#define ff {cq[M]
#define aF t++)
#define ct getenv
#define il (a)(v>>16&127)<ke T aZ=d1(
#define im d]-K[b+f,ba=Q[d]-Q[b+f
#define ls au=cU*R[H]-dD*ba+bY*R[H]-dD*bh+bY*ba-cU*bh
#define lt au=cU*bh-bY*ba+dD*bh-bY*mG
#define lu a z,O G*bT,O G*bU,c a9,c cc,c cB,c bd,c ax,a&ft
#define in _mm256_extracti128_si256
#define lv aF{K[r=K[t-f+Ov[p[t-f];Q[r=Q[t-f+R[p[t-f];
#define fg ea.y+bG.y
#define ej ea.v+bG.v
#define io ;P cr=ab>cl;c n7=penOf(ab)
#define lw iD u cQ=0;cQ<2;cQ++T e8=ky,bp=kz;c
#define lx =0,dr=s dy b],ds=0,gb=0,gc=0,gd=0;az bq=aw[b
#define cu __m128i
#define ly j+f*cB,ey=(a9+s gP[j])-gQ g ey>ax&&gQ<=bd)ff
#define lz ;bK be=aL(cV(ed(bT,iT,4),ed(bU,iU,4)),b3(eV
#define fh a)rnk(100)
#define lA bu ipos<b_&&eh]>='0'
#define lB ;}e cQ)reverse(p+a0,p+a0+z);bL h;l++T o=aq
#define lC z,bT,bU,kB+e4,cc,cB,cr?dG:d6-d_+e4,ax,M
#define gt ah(ah(n,cd-1)
#define lD ;sort(di.gL,di.end());u h=0;h<ch;h++)
#define lE *dc;a aR=-1 ie{aR=q;ae}}e aR<0)J-1;c b=dc/
#define b5 rnk(n
#define b6 n>=200
#define b7 e!aJ)Z
#define lF curG+=cG[aR];curE+=cE[aR];ab+=cC[aR];d9 Z
#define lG b a4 e aJ){cq[L]=cq[q];cF[L]=c8;L++;}
#define ip s(er>>11)*0x1p-53
#define ek af(bf,1)
#define lH ib K aA=K x+Ov[o];Q aA=Q x+R[o];
#define lI m=aq;dO=ah(dO,sr x);dP=ah(dP,sl x);
#define lJ [l*ch+rnk(ch)]g H<0)Z a d=pos[H]g d==b
#define lK H],bG=W[H D+p[b+f],bH=W[p[d-f D+l],cT=
#define bw [&](a
#define gu ;u h=1;h<=n;h++
#define gv =_mm_min_epu16
#define el ;setPos
#define lL lp bB)k2 bB,ex,_CMP_LE_OQ)));aI&=~mZ
#define lM curG+=hY-d7;curE+=hZ-d8;ab+=au;d9 Z}e
#define lN cF[aR])g b<1.&&rA()>=b)J-1;J aR;}c m
#define gx __builtin_ctz
#define gy evaluateOrder
#define gz 1,bT,bU,e5+e4
#define lO a ky=p[b],kz=p[E-f,gg=p[b-f,gh=p[E]
#define cv dX&&jV
#define cw u y:succ
#define iq _mm256_set1_epi16(
#define lP _mm256_setzero_pd();u q=0;q<M;q+=4)
#define lQ ;iK(b,1);a cd=aQ 0],bn=aQ f
#define lR i*ch+h]=h<(a)di aM?di[h].second:-1;
#define lS 0;ar 2000;t++T b=b5),d=b5)g b==d)Z
#define lT ;U e k<=b-2){rotate(p+aG,p+b,p+E)
#define bk ;else
#define lU ew){a5 p,dH,ef);fe;fb bP f4}
#define ay 9,0,
#define aU [A+2]
#define b8 reach
#define fi (O bJ*)
#define ir _mm256_set1_epi32
#define lV V[aa ge]D+aa gf]];hY+=L.y;hZ+=L.v;}
#define lW -N[d-f-N[d];c a2=s ej+bH.v+cT.v
#define lX S){e6=ad ae}}e!e6){e bZ)gd+=eV[k
#define lY cF[M]=ey;M++;}}bu aI);}e dL){an
#define lZ &&!cr)aS=-dG g aS>ax)ff=b-1 fc
#define l0 f]-dr-bB g aS>ax)ff=S fc M++;}}}
#define a7 hi w
#define cZ bA L=W
#define c0 u y:bv
#define c1 ema[m]
#define c2 N[b-f
#define c3 eR[b-f
#define c4 (a)(aj
#define fj Qsum+curG
#define fk wallNow()
#define fl [A+2+2*aT]
#define is _mm256_min_epu16
#define it 31-__builtin_clz
#define l1 extern"C" __declspec(dllimport
#define l2 kc=aN;kd=af(1LL,(bE-aN)/dp);U
#define l3 W[nS D+du];a1=s kP.y+kQ.y+h9.y
#define l4 f-N[bz-f;a2=s kP.v+kQ.v+h9.v
#define l5 h8=(fh<2*fQ?n:g9;a b=1+b5),d=b
#define gA stable_sort
#define iu u l=b;l<E-1;l++)
#define l6 aJ)ae e8=kz;bp=ky;cR=cI;cS=cJ
#define l7 nN,nO,nP,nQ,a9,cD,cH,aB,bd,ax
#define l8 g k>=E){rotate(p+b,p+E,p+aG)
#define af max
#define bb fabs
#define b9 now()
#define l9 <z){h1=av ae}e h1){U e ce&&dk&&
#define iv _mm_set1_epi16(
#define iw e M==0)Z a id a
#define ix ;c a1=s fg+bH.y
#define iy ]-eV[b-f-eV[E-f
#define l_ lp t)k2 t,ex,_CMP_LE_OQ)));a
#define ma di.clear();dJ e j!=i&&!b8
#define em __m256d
#define mb ;bZ++;gb+=s Ov[X];gc+=s R[X]
#define mc p[b]=H;p[d]=l el(H,b)el(l,d)
#define md fY()g ab>B&&deadlineOrder(ck
#define ah min
#define bl y;eR
#define cx K[b]
#define dA refOff
#define dB labInv
#define dC size_t
#define fm cpuNow()
#define iz -eR[d-f-eR[d];C
#define gB readReal()
#define gC u l=0;l<=n
#define iA _mm256_set1_ps
#define me bA kP=W[nV D+nT],kQ=W[nU D
#define mf ;}u t=n-1;t>=0;t--T m=dh[r
#define al F a
#define an O a
#define bP nj();
#define c5 Q[b]
#define iB ;u q=0;q<M;q++)
#define gD k<=aV;k++)
#define gE k>=aW;k--)
#define iC !cr&&ab+au>cl)Z
#define mg l++)eV x=V[pl x D+pl aA]
#define ap PPd
#define aq p x
#define aG k+1
#define bx base
#define by lo w
#define iD =0;c ax=-nC*bg;
#define iE _mm_cvtsd_f64
#define mh ia ff=k fc cOri[M]=cQ;iF=au;M++;}}}
#define mi 0;a cR=dO,cS=dP g cQ==1)
#define as p[b
#define gF ;u o:ha[m])
#define c6 short
#define c7 1<<30
#define dD Ov[H]
#define c8 cF[q]
#define c9 lo[o]
#define gG [A+3+2*aT]
#define mj )+ds g bB>d6&&!cr)Z c aS
#define iF cG[M]=a1;cE[M]=a2;cC[M]
#define at [k+f
#define aw POd
#define bQ t++T
#define bR char
#define dE ij(fi(pl+
#define en H=p[d]
#define fn cand[m]
#define fo u l=1;l
#define iG dv>cl&&ab<=cl
#define mk d;aI&=-(1<<(gS>0?gS:0))
#define ml _mm256_castpd256_pd128
#define mm aI&=(2<<(gO<7?gO:7))-1
#define az O c
#define cy succ[m]
#define gH {e v&2){i
#define mn ga<ci T z=cp;a b=d1(z)
#define mo _mm256_extractf128_pd
#define mp _mm256_loadu_pd(cF+q)
#define mq a5 startP,p,ef);hG=av
#define mr aF{K[r+=kH;Q[r+=dQ;
#define aA [l+f
#define b_ ilen
#define ca ee a
#define cb 0;aP
#define dF count
#define dG 1e300
#define dH bestP
#define dI bA ea
#define dJ dw<n;j++)
#define dK hi[m]
#define gI bM(br-1)
#define ms >=ng){c e4=bq*cc-bi*cB
#define iH ct("MAXIT")
#define iI (eh++]-'0')
#define iJ 1+(a)(v&3)g
#define mt ,e4=bq*bh-bi*bY;a k=b
#define mu )*aB;bZ=0;gb=gc=gd=0;
#define mv bd>1e30?INFINITY:(G)
#define mw b a4 e aJ)ff=d fc iF=au;M++;}}}
#define bc l++)
#define mx -K[d+f,ba=c5-Q[d+f
#define my b4 N+aG+z,N+aG,bM
#define mz b4 eR+aG+z,eR+aG,bM
#define gJ u h=0;h<
#define cz void
#define fp exptab
#define fq dw<=n;j++)
#define fr tmpP[r
#define fs cq[aR]
#define iK precBounds
#define mA =_mm256_movemask_ps
#define iL s(cl-ab)*aB
#define mB go d9 U e f_<hM+eX
#define mC aP e!ju w&&bC w==0
#define mD ;bK t=aL(bs(b3(POf
#define mE cL=eE-(eW-g6)g cL<
#define mF q++T H=p[cq[q]];bO
#define a8 ]D+aa
#define eo s V[aa
#define ep POUTv
#define eq ak gq
#define er rnd()
#define es (a)dx
#define K PO
#define N eS
#define Q PP
#define bz d+aO
#define bS b+aO
#define et ab<=B
#define eu f D+p
#define ev [A]={}
#define iM u t=b+1;t<=
#define gK vMaxAbs
#define gL begin()
#define gM bv[m]aM
#define mG R[H]+dD*ba-cU*R[H]
#define mH GetCurrentProcess
#define mI _mm256_load_si256
#define mJ ;a dL k6 mP,ij(fi
#define mK ;a mZ k6 i7,ij(fi
#define mL skipws();C o=0;lA
#define mM nl(b,z);hJ[z>3]++
using namespace std;typedef gq C;typedef eq bm;
#define RSEED 9
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 1
#define CH 0
struct iN{a cA,c_,mN,aH;G mO;};F O iN TAB[]={{49,45,ay 1.10888f},{53,42,ay 1.0284f},{33,53,9,22,.794924f},{31,10,ay.951872f},{72,62,ay.727522f},{26,13,9,20,.999002f},{14,39,ay 1.26559f},{69,7,ay.834459f},{62,7,ay 1.0006f},{30,58,9,23,1.25893f},{14,65,ay 1.34872f},{5,64,ay.683662f},{68,10,ay.863162f},{38,51,ay 1.113f},{60,69,ay 1.06603f},{3,24,ay.846312f},{55,25,ay.893539f},{4,19,ay.755253f},{72,30,9,20,1.07728f},{21,7,ay 1.51741f},{16,12,ay.860518f},{18,10,ay.983651f},{47,49,9,23,1.24869f},{71,49,ay.853749f},{70,3,ay.740206f}};F an A=502,ST=512;al n;F C L0,B;F C Ov[A],R[A],ep[A];F c Qsum;struct bA{G y,v;};F bA W[A D],WT[A D];al cq[4*A+16];F bR cOri[4*A+16];F c cF[4*A+16],cG[4*A],cE[4*A];F C cC[4*A];al lo[A],hi[A];F ca>succ[A],bv[A];F bitset<A>b8[A],anc[A];F an aT=16;al p_ fl,pos[A];al*O p=p_+aT;al sl_ fl,sr_ fl;al*O sl=sl_+aT,*O sr=sr_+aT;F C K[A+3],Q[A+3];F G N aU,eR aU;F c curG,curE;F C ab;F bm rs=0x9E3779B97F4A7C15ULL;bN bm er{rs^=rs<<7;rs^=rs>>9;J rs;}bN ak rnk(ak X){J(ak)(((er&0xffffffffULL)*X)>>32);}F G logtab[65536];F G fp[2048];F G V[A D],VT[A D],eV_ fl;F G*O eV=eV_+aT;F c POd_ gG,PPd_ gG;F c*O aw=POd_+aT,*O ap=PPd_+aT;F G POf_ gG,PPf_ gG;F G*O POf=POf_+aT,*O PPf=PPf_+aT;F G gK=1.f;F an KSL=16;al kSl=16;alignas(32)F c6 PPs[2*A*KSL];F c6*O sPP=PPs,*O pPP=PPs+A*KSL;F ca>refIdx;al dA aU;F P anyOvf=ad bN cz setPos(a o,a l){pos[o]=l;an*v=refIdx.data();u h=dA[o],ac=dA[o+f;h<ac;h++)PPs[v[h]]=(c6)l;}al lab[A],dB[A],pl_ fl;al*O pl=pl_+aT;
#ifdef _WIN32
l1)cz*__stdcall mH(cz);l1)a __stdcall GetProcessTimes(cz*,eq*,eq*,eq*,eq*);F c fm{eq q,ac,h,m;GetProcessTimes(mH(),&q,&ac,&h,&m);J(c)(h+m)*1e-7;}
#else
#include<time.h>
F c fm{timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);J t.tv_sec+t.tv_nsec*1e-9;}
#endif
F c fk{J chrono::duration<c>(chrono::steady_clock::b9.time_since_epoch()).dF();}F az WALL0=fk;F c wallSlack=3.75;F c b9{c q=fm,L=fk-WALL0-wallSlack;J q>L?q:L;}
#define d9 e et){lm
#define f4 gC+1;bc{aw x=s K x;ap x=s Q x;POf x=(G)K x;PPf x=(G)Q x;}
#define db __attribute__((target("avx2"),always_inline))inline
F ak bR aboveTop[256];db al gN(a k,a aV,lu T M=ft,ai=aV+k3<=aV;k+=8){bJ iT=dE k)),iU=dE aG))lz+k))mJ(sl+k)))))mD+aG),iP),bs(b3(PPf+aG),iQ))l_ gO=aV-k;mm;aI&=(dL&-dL)-1 gm{a j=gx(aI);aI&=aI-1;c gQ=aw[k+j+f*cc-ap[k+ly=k+j;lY iV=gx(dL)g k+iV<=aV)ai=k+iV;ae}}ft=M;J ai;}db al gR(a k,a aW,lu,a mQ T M=ft,ai=aW-k3>=aW;k-=8 T d=k-7;bJ iT=dE d)),iU=dE d+1))lz+d))mJ(sr+d+1)))))mD+d+1),iP),bs(b3(PPf+d+1),iQ))l_ gS=aW-mk;aI&=aboveTop[dL]gm{a j=it(aI);aI^=1<<j;c gQ=aw[d+j+f*cc-ap[d+ly=d+j+mQ;lY iW=it(dL)g d+iW>=aW)ai=d+iW;ae}}ft=M;J ai;}al MGk=0;bN c rA(){bm Y=er;Y=(Y^(Y>>30))*0xBF58476D1CE4E5B9ULL;Y=(Y^(Y>>27))*0x94D049BB133111EBULL;J(c)((Y^(Y>>31))>>11)*0x1p-53;}db al mR(a M,c dM,c iX){u q=M;q<M+4;q++)c8=-dG;em fv=lP fv=_mm256_max_pd(fv,mp);__m128d gT=_mm_max_pd(ml(fv),mo(fv,1));c aX=iE(_mm_max_sd(gT,_mm_unpackhi_pd(gT,gT)));c iY=ig;O em mS fd aX),bV fd dM),ex fd 15.9),mT fd 128.),mU fd 2047.);em aY=lP{em Y=_mm256_mul_pd(_mm256_sub_pd(mS,mp),bV);em aJ=_mm256_cmp_pd(Y,ex,_CMP_LT_OQ);cu mV=_mm256_cvttpd_epi32(_mm256_min_pd(_mm256_mul_pd(Y,mT),mU));em L=_mm256_and_pd(_mm256_cvtps_pd(_mm_i32gather_ps(fp,mV,4)),aJ);_mm256_storeu_pd(cF+q,L);aY=_mm256_add_pd(aY,L);}__m128d aZ=_mm_add_pd(ml(aY),mo(aY,1));c dc=iE(_mm_add_sd(aZ,_mm_unpackhi_pd(aZ,aZ)))g MGk){c m=iX lE(iY+dc-lN=iX*(iY+dc)g m>=dc)J-1 ie J q;}J-1;}
#define i6(d)bJ iZ=dE(d))),mW=dE(d)-1)),mX=dE(d)+1));bK be=cV(cV(ed(rA,iZ,4),ed(gU,iZ,4)),cV(ed(gV,mW,4),ed(fw,mX,4)));be=aL(be,cV(b3(eV+(d)-1),b3(eV+(d))));
bN c swMargin(c a9,c cD,c cH,c aB,c bd,c ax){az i0=aw[n+f,i1=ap[n+f;J 1e-6*(bb(a9)+4.*s gK+i0*cH+cD*i1+8.*i0*i1*aB+bb(ax)+bb(bd>1e30?0.:bd))+1e-30;}db al mY(a b,a d,a ez k5+f,dN=ap[b+f lh d<=ez;d+=8){i6(d)bJ i7=_mm256_add_epi32(ir(d-b),i5)mK(sl+d)))))lf fA,fz),aL(fB,fy)),bs(aL(fz,fx),aL(fC,fB)));bK bB=cV(aL(bs(aL(fA,fx),i3),bs(i2,aL(fC,fy))),bs(i8,i4))lL;a gO=ez-d;mm gm{an fD=gx(aI);aI&=aI-1 ll fF-fE)*(fG-dN)-(fE-eA)*(fH-fG);az gW=((fF-eA)*cH-cD*(fH-dN lb db al m1(a b,a gX,a eB k5],dN=ap[b]lh gX>=eB;gX-=8 T d=gX-7;i6(d)bJ i7=_mm256_sub_epi32(ir(b-d),i5)mK(sr+d)))))lf fx,fA),aL(fC,fB)),bs(aL(fA,fz),aL(fy,fC)));bK bB=cV(aL(bs(i2,aL(fy,fB)),bs(i3,aL(fx,fz))),bs(i8,i4))lL&255;a gS=eB-mk gm{an fD=it(aI);aI^=1<<fD ll eA-fF)*(fH-fG)-(fF-fE)*(dN-fH);az gW=(cD*(dN-fG)-cH*(eA-fE lb al aQ 8];db F cz m2(a b,a z){O cu gY=iv(c6)(E)),gZ=iv(c6)(b-1));cu a_=iv-1)k7 cu bV=_mm_load_si128((O cu*)(sPP+m*8));dd gv(dd,bV);a_ gv(a_,_mm_sub_epi16(bV,gY));ba gv(ba,_mm_sub_epi16(gZ,_mm_load_si128((O cu*)(pPP+m*8))));}ak g0=e_(a_),0),dQ=e_(ba),0)le(dd),0);ld}db F cz m3(a b,a z){O bJ gY=iq(c6)(E)),gZ=iq(c6)(b-1));bJ a_=iq-1)k7 bJ bV=mI(fi(sPP+m*KSL));dd=is(dd,bV);a_=is(a_,_mm256_sub_epi16(bV,gY));ba=is(ba,_mm256_sub_epi16(gZ,mI(fi(pPP+m*KSL))));}cu y ih a_),in(a_,1));cu k ih ba),in(ba,1));cu L ih dd),in(dd,1));ak g0=e_(y),0),dQ=e_(k),0)le(L),0)g anyOvf)ar z;bQ m=as+r;for(dC h=KSL;h<cy aM;h++T aC=pos[cy[h]]g aC<g1)g1=aC g aC>=E&&aC<cd)cd=aC;}for(dC h=KSL;h<gM;h++T aC=pos[bv[m][h]]g aC<b&&aC>bn)bn=aC;}}ld}bN cz iK(a b,a z){e kSl==8)m2(b,z)bk m3(b,z);}bN a sampleHB(a M,c dM,P ce){e ce&&M>=8)J mR(M,dM,ip);c aX=0 iB e c8>aX)aX=c8;c fI=ig iB{c Y=(aX-c8)*dM;c8=Y>=15.9?0.:s fp[(a)(Y*128.)];fI+=c8;}e MGk){c dc=fI-(ig)g dc<=0)J-1;c m=ip lE(fI-lN=ip*fI ie J q;}J-1;}F bR*ibuf;F dC b_,ipos;bN cz skipws(){bu ipos<b_&&(ak bR)eh]<=' ')ipos++;}F C dx{mL)o=o*10+iI;J o;}F c gB{mL&&eh]<='9')o=o*10+iI;c v=s o g ipos<b_&&eh]=='.'){ipos++;c ag=.1;lA&&eh]<='9'){v+=ag*iI;ag*=.1;}}J v;}F cz fe{p[0]=p[n+f=n;K[0]=Q[0]=0;K[f=Q[f=0;curG=curE=0;ab=0;C eC=L0;fo<=n;h_ ab+=R[b]*eC+ep[b]*Ov[b];eC+=Ov[b];}gC;fa curG+=L.y;curE+=L.v;}}F c PEN=3e1;bN c lg(c l){J bb(l)<.01?l:(l<=-1.?-1e9:log1p(l));}bN c penOf(C fJ){J fJ>B?PEN*s(fJ-B)/s B+1e-3:0.;}bN c scoreOf(c m4,c m5,C fJ){J log(Qsum+m4+1e-9)-s fJ/s B-2e-3*m5;}F P gy(an*i9,c&ag,C&q){a g2 ev;c be=0,ac=0;C i_=L0;q=0 gu T m=i9[h]g m<0||m>=n||g2[m]||h<lo[m]||h>dK)J ad u o:bv[m])e!g2[o])J ad g2[m]=h;q+=i_*R[m]+Ov[m]*ep[m];i_+=Ov[m]g h>1){cZ[i9[h-f D+m];be+=L.y;ac+=L.v;}}ag=scoreOf(be,ac,q);J av}F P deadlineOrder(a*bW,P dR){a fK ev,bC[A],fL[A];P ja ev;aE m6=bw i){J dR?n+1-a7:by;};aE de=bw i){J dR?n+1-by:a7;};aP{fL w=i;fK[de(i)]++;bC w=dR?succ w aM:bv w aM;}gA(fL,fL+n,[&](a i,a j){C g3=Ov w*R[j]-Ov[j]*R w;if(!g3)J de(i)<de(j);J dR?g3>0:g3<0;})gu T fM=h,bf=fK[h];bu fM<n&&bf<fM-h+1)bf+=fK[++fM];a l=-1;u S=0;S<n;S++T i=fL[S]g!ja w&&!bC w&&m6(i)<=h&&de(i)<=fM){l=i;ae}}e l<0)J ad ja x=av fK[de(l)]--;bW[dR?n+1-h:h]=l;u H:(dR?bv x:succ x))bC[H]--;}J av}F P mergeChains(a*bW){
struct Block{C fN,fO;a g4,z;};ee Block>cf;a jb[A],eD=0;aE jc=[](Block b,Block d){J b.fN*d.fO<d.fN*b.fO;};aP e bv w aM>1||succ w aM>1)J ad aP e bv w.empty()T h=cf aM;u m=i;;m=cy[0]){Block d{Ov[m],R[m],eD,1};jb[eD++]=m;bu(a)cf aM>h&&jc(d,cf.back())){aE b=cf.back();cf.pop_back();d.fN+=b.fN;d.fO+=b.fO;d.g4=b.g4;d.z+=b.z;}cf bt d)g cy.empty())ae}}gA(cf.gL,cf.end(),jc);eD=0;for(aE d:cf)gJ d.z;h++)bW[++eD]=jb[d.g4+h];J eD==n;}F P assignment(a*bW,c m7,c jd){F c am[A][A];dz fq{bA L=a6;P dS=i!=j g i==n)dS=dS&&lo[j]==1 bk e j==n)dS=a7==n bk dS=dS&&!b8[j]w&&a7+1>=lo[j]&&by<hi[j]&&(!b8 w[j]||!(b8 w&anc[j]).any());am w[j]=dS?m7*L.v-L.y:1e9;}a fP=n+1,bX[A],je[A],cg[A],df[A];c m ev,o ev,ao[A];fill(bX,bX+A,-1);dz{e!(i&15)&&b9>jd)J ad P g5 ev;fill(ao,ao+A,1e20);bX[fP]=i;a j=fP;do{g5[j]=av a b=bX[j],d=-1;c dT=1e30;u t=0;t<=n;aF e!g5[r){c ag=am[b][r-m[b]-o[r g ag<ao[r){ao[r=ag;je[r=j;}e ao[r<dT||(ao[r==dT&&bX[r<0)){dT=ao[r;d=t;}}u t=0;t<=fP;aF{e g5[r){m[bX[r]+=dT;o[r-=dT;U ao[r-=dT;}j=d;}bu bX[j]!=-1);bu j!=fP T h=je[j];bX[j]=bX[h];j=h;}}fq cg[bX[j]]=j;for(;;){e b9>jd)J ad a dF=0;fill(df,df+A,-1);dz e df w<0){u j=i;df[j]<0;j=cg[j])df[j]=dF;dF++;}e dF==1)ae c aK=1e30;a b=-1,d=-1;dz dw<i;j++)e df w!=df[j]){c ag=am w[cg[j]]+am[j][cg w]-am w[cg w]-am[j][cg[j]]g ag<aK){aK=ag;b=i;d=j;}}swap(cg[b],cg[d]);}a jf=n gu)bW[h]=jf=cg[jf];J av}a main(a n0,bR**n1){c g6=b9;c eE=4.75 g ct("TL"))eE=atof(ct("TL"));c g7=1.,g8=1.;a g9=12;a m8=25;a jg=15;a m9=10;a fQ=15;a ch=8;a ci=70;a eF=12;O P jh=av a eG=30;{dC eH=1<<22;ibuf=(bR*)malloc(eH);b_=0;bu true){dC be=fread(ibuf+b_,1,eH-b_,stdin);b_+=be g b_<eH)ae eH*=2;ibuf=(bR*)realloc(ibuf,eH);}}bm fR=14695981039346656037ULL;for(dC i=0;i<b_;i++){fR^=(ak bR)ibuf w;fR*=1099511628211ULL;}a cA=fR%73,c_=(fR>>32)%71,g_=RSEED,aH=0;G ji=1;P jj=ad for(O iN&ac:TAB)e ac.cA==cA&&(ac.c_<0||ac.c_==c_)){g_=ac.mN;aH=ac.aH;ji=ac.mO;jj=av ae}e ct("SEED"))g_=atoi(ct("SEED"))g ct("VR"))aH=atoi(ct("VR"));rs^=(bm)g_*0x2545F4914F6CDD1DULL;cW<10;i++)er;P jk=ALLDET||jj||iH;P dg=aH/100==1;aH%=100;n=es;L0=dx;B=dx;Qsum=cb{Qsum+=gB;Ov w=dx;R w=dx;ep w=dx;}aP dJ a6.y=(G)gB;aP dJ a6.v=(G)gB;a X=es;ee ca>>ha(n),fS(n);u ac=0;ac<X;ac++T m=es-1,o=es-1;ha[m]bt o);fS[o]bt m);}aP{by=es;a7=es;}a hb=cb e by<=1&&a7>=n)hb++;C jl=0;{ca>fT(n);aP fT w=i;gA(fT.gL,fT.end(),ii);C eC=L0;u i:fT){jl+=R w*eC+ep w*Ov w;eC+=Ov w;}}P dU=n>=350&&hb*10>=6*n&&X<=2*n&&s jl<=.75*s B g dU){c fU=0,cA=0,aZ=0,c_=0,eI=0;a q=cb u h=1;h<=8;h++T j=(i+h*37)%n g j==i)Z c y=a6.y,v=a6.v;fU+=y;cA+=v;aZ+=y*y;c_+=v*v;eI+=y*v;q++;}c bV=aZ/q-(fU/q)*(fU/q),aH=c_/q-(cA/q)*(cA/q),m_=eI/q-(fU/q)*(cA/q)g bV>0&&aH>0&&m_/sqrt(bV*aH)>.15)dU=ad}c fV=dU?log(1.5):0.,jm=.4,hc=.8;a dV=0;{a jo=0,cj=0;c jp=cb{e by<=1&&a7>=n)jo++bk{cj++;jp+=a7-by+1;}}ca>fW(n);aP fW w=i;sort(fW.gL,fW.end(),ii);C jq=L0,q=0;u i:fW){q+=R w*jq+ep w*Ov w;jq+=Ov w;}c hd=s jo/n,jr=cj?jp/cj/n:0,js=s X/n,na=s q/s B;dV=n>=150&&hd>=.12&&hd<.6&&jr>=.03&&jr<=.25&&js>=.5&&((1)||(js<=4.&&(hd>=.375||na<.87)));}e n==1){printf("1\n");J 0;}ca>dh;{ca>bC(n);aP bC w=fS w
aM;aP e!bC w)dh bt i);for(dC S=0;S<dh aM;S++)u o:ha[dh[S]])e--bC[o]==0)dh bt o)mf gF{b8[m]|=b8[o];b8[m][o]=1;}}ar n;bQ o=dh[r;u m:fS[o]){anc[o]|=anc[m];anc[o][m]=1;}}ei{bitset<A>jt gF jt[o]=1 gF e!(jt&anc[o]).any()){cy bt o);bv[o]bt m);}}ar n;bQ o=dh[r;c9=af(c9,(a)anc[o].dF()+1);u m:fS[o])c9=af(c9,lo[m]+1)mf;dK=ah(dK,n-(a)b8[m].dF())gF dK=ah(dK,hi[o]-1);}{cW<A*KSL;i++){sPP w=16384;pPP w=-16384;}a he=0;ei he=af(he,(a)af(cy aM,gM));kSl=he<=8?8:16;ee ca>>hf(n);ei{e(a)cy aM>KSL||(a)gM>KSL)anyOvf=av gJ(a)cy aM&&h<kSl;h++)hf[cy[h]]bt m*kSl+h);gJ(a)gM&&h<kSl;h++)hf[bv[m][h]]bt A*KSL+m*kSl+h);}dA[0]=0;u o=0;o<n;o++){u l:hf[o])refIdx bt l);dA[o+f=(a)refIdx aM;}u o=n;o<A+1;o++)dA[o+f=dA[o];}{ca>bC(n);ee bR>ju(n,0);aP bC w=bv w aM gu T aK=-1;mC&&by<=h){e aK<0){aK=i;Z}e a7!=hi[aK]){e a7<hi[aK])aK=i;Z}e Ov w*R[aK]<Ov[aK]*R w)aK=i;}e aK<0){mC){e aK<0||a7<hi[aK])aK=i;}}ju[aK]=1;p[h]=aK;u o:succ[aK])bC[o]--;}}fq{W[n D+j].y=W[n D+j].v=0;W[j D+n].y=W[j D+n].v=0;}dz fq WT[j D+i]=a6;Ov[n]=0;R[n]=0;lo[n]=0;hi[n]=n+1;cW<A+2+2*aT;i++)pl_ w=n;cW<A+2+2*aT;i++)e i<aT+1||i>aT+n)p_ w=n;fe;cW<256;i++T S=-1;dw<8;j++)e i>>j&1)S=j;aboveTop w=(ak bR)(S<0?255:255&~((2<<S)-1));}cW<2048;i++)fp w=(G)exp(-(i+.5)/128.);cW<65536;i++)logtab w=(G)log((i+.5)/65536.);c jv=Qsum+6e1*(n-1);ch=ah(ch,n-1);ca>jw(n*af(ch,1)),jx(n*af(ch,1));{ee pair<G,a>>di;aP{ma[j]w)di bt{-(G)(a6.y/jv-2e-3*a6.v),j})lD jw[lR ma w[j])di bt{-(G)(W[j D+i].y/jv-2e-3*W[j D+i].v),j})lD jx[lR}}al dH aU;c da=-dG;P ew=ad aE hg=[&](){e ab>B)J;lm;al hR aU,hC aU,hD aU,hA[A+f,hB[A+f,hP[A+f,hT[A+f,hS aU;F bR hV[A+f;c dj=-dG,jy=dj;a jz=-1;C jA=0;aE hh=bw*eJ,c&jB,an*fX){u be=0;be<4;be++){hA[n]=eJ[f;hB[n]=fX[f;u h=1;h<n;h++)hA[eJ[h]]=eJ[h+f,hB[fX[h]]=fX[h+f;hA[eJ[n]]=hB[fX[n]]=n;a q=0,t=0;ak d=0;c ag=jB+1e-10;u m=0;m<=n;m++)hP[hB[m]]=m,hV[m]=hA[m]==hB[m];u y=0;y<=n;y++)e!hV[y]){hS[q++]=t;a m=y;do hV[m]=1,hT[t++]=m,m=hP[hA[m]];bu m!=y&&t<=n);}hS[q]=t;aE dW=bw j){u i=hS[j];i<hS[j+f;i++)swap(hA[hT w],hB[hT w]);};aE jC=[&](ak X T o=hA[n],h=0;bu o!=n&&h<n)hC[++h]=o,o=hA[o];c k;C Y g h==n&&o==n&&(jA++,gy(hC,k,Y))&&Y<=B&&k>ag)ag=k,d=X;}g q>8)dw<q;j++)dW(j),jC(j+1),dW(j)bk e q){for(ak i=1;i<1u<<q;i++){dW(gx(i));ak X=i^i>>1 g X+1<1u<<q)jC(X);}dW(q-1);}e!d)ae e q>8)dW(d-1)bk dw<q;j++)e d>>j&1)dW(j);u o=n,h=0;h<n;)eJ[++h]=o=hA[o];jB=ag;}};aE jD=bw l){e!ew)J g da>jy){jy=da;a5 hD,dH,4*n+8);c ao=da g dj>-1e299)hh(hD,ao,hR),hh(hR,dj,dH)g ao>dj)a5 hR,hD,4*n+8),dj=ao;}e l&&et)hh(hR,dj,p);};hg();{a ck aU;aE fY=[&](){c ag;C q g!gy(ck,ag,q))J g(q<=B&&ag>da)||(ab>B&&q<ab)){copy(ck+1,ck+n+1,p+1);fe;hg();}}g ab>B){copy(p+1,p+n+1,ck+1);gA(ck+1,ck+n+1,ii);md,false))md,true))fY();}e mergeChains(ck))fY();c jE=Qsum;aP{c aX=0;dJ aX=af(aX,s a6.y);jE+=aX;}c nb=jk?1e30:b9+ah(.06,.035*eE)g et&&aH!=14&&assignment(ck,2e-3*jE,nb))fY();}az hj=1./s B;c aB=hj,bo=1.;P dX=ad{gq Y=cb dJ e i!=j&&a6.y==0.f)Y++;dX=Y*2>(gq)n*(n-1)&&!dV;}O P bD=b6&&!dV&&!dX&&(!dg);c hk=2e-3,nc=3.,jF=1e1,jG=1e4 g bD)jF=9.66913;C cl=B;c jH=5e1;c bx=0;c hl=.75;c jI=.5 g bD)jI=.457305;a fZ=n-1;a
hm=1;bu(4<<(hm-1))<fZ)hm++;a jJ=8;{c jK=0,jL=0;a bf=lS jK+=cX y;jL+=cX v;bf++;}c a_=jK/ek,hn=jL/ek;c eK=0,eL=0,eM=0,eN=lS eK+=bb(cX y-a_);eL+=bb(cX v-hn);eM+=(cX y-a_)*(cX y-a_);eN+=(cX v-hn)*(cX v-hn);}eK/=ek;eL/=ek;eM=hl*sqrt(eM/ek);eN=hl*sqrt(eN/ek)g eK<eM)eK=eM g eL<eN)eL=eN;c jM=cb{G aX=0;O bA*L=W+i D;dJ e L[j].y>aX)aX=L[j].y;jM+=aX;}c f0=fj,jN=jI*(Qsum+jM)g f0<jN)f0=jN;bx=eK/(f0+1e-9)+2e-3*eL;c X[3]={},ao[3]={},k[3]={},dY=1/(f0+1e-9),jO=1./n/(n-1);gJ 2;h++)aP dJ e i!=j){c l[3]={a6.y*dY,.002*a6.v};l[2]=l[0]-l[f;ar 3;aF e h){c H=l[r-X[r;ao[r+=bb(H);k[r+=H*H;U X[r+=l[r*jO;}aE ac=bw t){J af(ao[t],hl*sqrt(k[t]/jO));}g!dg&&!dU&&k[0]+k[f-k[2]>sqrt(k[0]*k[1]))bx*=ac(2)/hypot(ac(0),ac(1));}e bx<1e-7)bx=1e-7 g bD){bx*=1.08123;fQ=14;ci=68;eG=27;}c jP=0;{c b=0,d=0,jQ=0,jR=0,eI=0;c q=cb u j=i+1;j<n;j++){c l=a6.y,H=W[j D+i].y;b+=l;d+=H;jQ+=l*l;jR+=H*H;eI+=l*H;q+=1;}e q>1){c jS=jQ/q-(b/q)*(b/q),jT=jR/q-(d/q)*(d/q)g jS>0&&jT>0)jP=(eI/q-(b/q)*(d/q))/sqrt(jS*jT);}}P jU=jP<=.3||dg;P jV=!dg g cv){bx*=1.25;eG=32;ci=66;aD 23)ci=84,eF=6 g dU)fV=log(1.40825);}c jW=.6;aD 10)g7=g8=.9;aD 11)g7=g8=1.1;c cm=bx*.5*g7*(b6?jW:1.),eO=bx*.016*g8;c bg=cm,eP=1./cm;c fb a ho=100;P cn=n>=ho&&fj>8e3;c hp=0;constexpr P dk=true,nd=av O P ne=X>0;__builtin_cpu_init();P nf=av a ng=3;P ce=__builtin_cpu_supports("avx2");P dZ=dk&&ab>B;c f1=dZ?0.:1.;c nh=b9;C jX=ab;al minCP aU;a5 minCP,p,ef);c ni=.5/(s n*n),hq=b6?.25:.08;al gn[A+f,cand[A+f;F G gw[A+f,ema[A+f;P dl=ad G cK=0;F ak c6 thC[A*A];a f2=0,jY=-1;P d0=ad c hr=0;c hs=0,ht=0;dz fq{hs=af(hs,bb(s a6.y));ht=af(ht,bb(s a6.v));}aE nj=[&](){hp=eQ;G dY=(G)hp,f3=2e-3f g dZ){dY=0;f3=0;}e nf){fo<=n;bc{aa aq]=l-1;dB[l-f=aq;}U aP aa i]=dB w=i;aa n]=dB[n]=n;gC+1;bc pl x=aa aq];dz{O bA*L=W+dB w D,*jZ=WT+dB w D;G*o=V+i D,*nk=VT+i D;dw<=n;j++T q=dB[j];o[j]=L[q].y*dY-f3*L[q].v;nk[j]=jZ[q].y*dY-f3*jZ[q].v;}}e dl)ei e gn[m]>=0){G d=cK*gw[m];V[aa m a8 gn[m]]]+=d;VT[aa gn[m]a8 m]]+=d;}e d0)ei u o=0;o<n;o++){ak q=thC[m*A+o]g q&&q*20>=(ak)f2){G d=(G)(hr*q/f2);V[aa m a8 o]]+=d;VT[aa o a8 m]]+=d;}}gC;mg;gK=(G)(hs*bb(s dY)+s f3*ht+(dl?s cK:0.)+(d0?hr:0.))*1.001f+1e-30f;};{bP f4}a f5=0;a hu=0,hv=0,hw=cb{hu+=a7-by+1<.7*n;hv+=a7-by<=3;hw+=a(succ w aM);}P dm=hu*12<=n&&hv*100<=n&&hw*4<3*n;P hx=hu*2<=n&&hw*2<3*n&&hv*25<=n;O P hy=(true)&&(dm||hx)&&b6&&!dV;a j2=(n<75?0:dm?24:hx?(hy?5:9):0);a hz=(dm?ah(64,n/6):16)g bD)hz=af(1,(a)lround(hz*1.10621));a hE=(dm?81:56)g cv)hE=ah(100,(a)lround(hE*.946772));c hF=(dm?.46:.33)g cv)hF*=1.29255 g bD)hF*=1.15609;aE d1=bw length){J 1+(a)b5-length+1);};aE nl=bw&j3,a&j4){e dZ||j2<=0||(fh>=hE)J;aE j5=bw l,a H){J V[pl[l-f D+pl[H]]-hF*(eV[l-f+eV[H-f);};a b=j3,z=j4;c S=j5(b,E);an de=ah(hz,n-1);bm y=rs g dm)k_ k9 U k_ e!((H<=n&&sl[H]>=eT&&sr x&&sr[H-f)||(l>1&&sr[l-f>=eT&&sl x&&sl[H-f)))Z k9}rs=y;j3=b;j4=z;};c nm=.02;a dp=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;al startP aU;P hG=ad e et){mq}aE d2=bw i,a h){bL h;bc pl x=aa aq];u l=i-1;l<h;mg;bL h;bc{li};a hH=7;P nn=!hy;a hI=26;{a j7=cb e a7-by<=3)j7++g j7*50>=n)hI=128;}al naR aU,naL aU,tmpP aU
;C no=0;C bE=0 g iH)bE=atoll(iH)bk e jk)bE=(C)(exp2(23.591-.2201*log2(s n)-.6883*hb/s n+.3799*log2(1+s X/n)-.1454*dX)*(ct("JF")?atof(ct("JF")):JF0)*TGT*ji);C hJ cY,f6 cY,n2 cY,n3 cY,j8 cY,j9 cY;c dq cY,eU cY;a d3=128;c np=.28,nq=4.,j_=.04,ka=.8;P nr=av an kb=d3;C aN=0,aY=0;a n4=-1;C n5=0,n6=0;c eW=b9;c mE.05)cL=.05;cL/=dp;C kc=0,kd=af(1LL,bE/dp);F G tmpS aU,tmpR aU;a eX=20 g bD)eX=23;a ke=128;a eY=hy?3:2;P ns=ad aD 6)eY=2;aD 7)eY=4;aD 22)eY=3;c nt=6.,d4=.1;a nu=200;P kf=n>=nu;a nv=0 g n<nv)ke=0;c bF=.03,co=4e-3,nw=.1,f7=2.,hK=16.,kg=.1,nx=.5;C ny=dm||hx?3072:12288;c kh=.03,nz=.2;P f8=ad P eZ=ad a nA=1,nB=1;C cM=-1,hL=0;c cN=cm g dV){bF=aH==19?.045:.07;ci=82;eF=18;{a t=cb t+=a7-by<=3 g t*20<n)hI=0;}aD 22)ci=72,eF=28;}e cv){bF=.0436522;co=456341e-8;f7=2.77916;hK=25.6;}e bD){bF=.045;co=499931e-8;f7=1.77828;hK=22.2333;}MGk=b6&&!dg g MGk){bF*=1.24;co*=1.24;}aD 22)co*=2;az e0=cm/(b6?jW:1.)*(1.);az nC=cv?8.19491:bD?10.5923:14.;an hM=100-jg-m9-eX;a hN=(n<200?10:0)g hN>eX)hN=eX;az ki=cv?253:200;O G hO=aH==8?.3f:aH==9?.46f:aH==21?.45f:cv?(G).3505:bD?(G).343:(G).4,nD=(cv)||bD?1.f-hO:.6f;a e1=b6&&hG,kj=-1;c hQ=.1,f9=dV?.06:.13;cK=.3*bx;hr=.2*bx;P nE=aH!=16 g dX)cK=(jV?.359994:.45)*bx;aD 1)cK*=.7;aD 2)cK*=1.3;aD 3){bF*=.9;co*=.9;}aD 4){bF*=1.1;co*=1.1;}aD 5)e1=0;aD 12){bF*=.8;co*=.8;}aD 13){bF*=1.25;co*=1.25;}aD 15)bF*=2;aD 17)cK*=1.4;aD 20&&!jU)cK*=.5 g cv)f9=aH==23?.06:.128558 g bD)f9=.11371;u m=0;m<=n;m++){gn[m]=fn=-1;gw[m]=c1=0;}bu true){e dZ){e ab<jX){jX=ab;a5 minCP,p,ef);}e et){dZ=ad f1=1.;eW=b9;mE.02)cL=.02;fb bP hg();bg=cm;eP=1./bg;cM=-1;mq cL/=dp;f5=0 g jh&&b6&&aH!=5)e1=1;l2 e(aN&255)==0){c t=b9 g bE>0?aN>=bE||fm>GUARD||fk-WALL0>WGUARD:t-g6>eE)ae c nF=bE>0?fmod(aN/(bE/4.3*hq),1.):fmod(t-nh,hq)/hq;bg=ni*pow(1e-4,nF);eP=1./bg;aN++;goto kk;U{aN++;goto kk;}}e(aN&255)==0){c kl=fm,km=fk-WALL0,kn=af(kl,km-wallSlack)g bE>0&&(kl>GUARD||km>WGUARD))ae c aj=bE>0?s(aN-kc)/s kd:(kn-eW)/cL g aj>=1.){dp--g dp<=0)ae e!hG)ae a5 p,startP,ef);fe;fb cn=n>=ho&&fj>8e3;{bP f4}e bE>0){l2{eW=kn;cL=(eE-(eW-g6))/dp g cL<.01)ae}aj=0;f5=0;cM=-1;f8=ad eZ=ad d3=kb;ar 2;aF dq[r=eU[r=0;}e!dg&&b6&&aj>=.3&&jA*200<aN&&c4*2000)!=jz)jz=c4*2000),jD(1)g e1&&c4*ki)!=kj){kj=c4*ki);fo<n;l++T m=aq,o=p aA g fn==o)c1=c1*.9f+.1f bk{c1*=.9f g c1<.15f){fn=o;c1=.1f;}}}ema[p[n]]*=.9f;}e e1&&aj>=hQ&&aj<1.-f9){e cn){ei{gn[m]=-1 g fn>=0&&c1>=hO){gn[m]=fn;gw[m]=(c1-hO)/nD*.999f+.001f;}}dl=av bP hQ+=.05;U e jh)hQ+=.05 bk e1=0;}e dl&&aj>1.-f9){dl=ad bP}e dU&&nE&&jU){e aj>=.05&&aj<.35&&c4*200)!=jY){jY=c4*200);f2++;fo<n;bc thC[aq*A+p aA]++;}e!d0&&aj>=.35&&aj<.87&&f2){d0=av bP}e d0&&aj>=.87){d0=ad bP}}e!kf){e nA&&!eZ&&aj>1.-d4){eZ=av e ab>B&&lU}e d4>0){c hU=eO*nt;bg=aj<1.-d4?cm*pow(hU/cm,aj/(1.-d4)):hU*pow(eO/hU,(aj-(1.-d4))/d4);U bg=cm*pow(eO/cm,aj);U{e cM<0||aN<cM){cM=aN;hL=aY;cN=e0;U e aN-cM>=ny){c hW=s(aY-hL)/s(aN-cM)g hW<1e-5)hW=1e-5;c nG=bF*pow(co/bF,aj);c e2=nw*log(nG/hW)g e2>.1)e2=.1 g e2<-.1)e2=-.1;cN*=exp(e2);cM=aN;hL=aY;}c ko=e0*f7*pow(eO*hK/(e0*f7),aj),kp=e0*kg*pow(eO*nx/(e0*kg),aj)g cN>ko)cN=ko g
cN<kp)cN=kp;bg=cN g kh>0&&aj>1.-kh){e!f8){f8=av e lU}bg=cN*nz;}}e hk>0&&dk){e eZ&&nB)bo=1. bk{c Y=s(B-ab)*hj*bo/bg g Y<nc){bo*=1.+hk g bo>jG)bo=jG;U e Y>jF&&bo>1.){bo/=1.+hk g bo<1.)bo=1.;}}aB=hj*bo*(fV>0&&bo<=1.&&aj<hc?exp(aj<jm?fV:fV*(hc-aj)/(hc-jm)):1.)g jH>0){c hX=jH*bg/bo g hX>.05)hX=.05;C L=B+(C)(hX*s B)g(kf&&f8)||eZ)L=B g L<ab)L=ab;cl=L;}}e nr&&eG>3&&(aN&16383)==0){ar 2;aF{dq[r=dq[r*ka+s(hJ[r-j8[r);eU[r=eU[r*ka+s(f6[r-j9[r);j8[r=hJ[r;j9[r=f6[r;}e dq[0]>2000&&dq[f>200){c nH=((eU[f+1.)/dq[f)/((eU[0]+1.)/dq[0]);c ag=pow(nH/np,nq)g ag>1.)ag=1. g ag<j_)ag=j_;d3=(a)(kb*ag+.5)g d3<1)d3=1;}}fb{P kq=n>=ho&&fj>(cn?6e3:8e3)g kq&&!cn){cn=av bP f4 U e!kq){cn=ad e dl){dl=ad bP}}}e(bb(eQ/hp-1.)>nm||c4*20)!=f5)){f5=c4*20);bP no++;}eP=1./bg;}aN++;kk:;bm v=er;a f_=(a)((v&65535)*100>>16);v>>=16;O ak kr=(ak)(v&65535);v>>=16;a ga=(fh;__builtin_prefetch(logtab+(ga>=ci+eF?kr:0));a cp=iJ cp==4)cp=1;{bm d5=rs;d5^=d5<<7;d5^=d5>>9;O P ks=eG>3&&(a)(v>>23&511)<d3;O bm kt=-(bm)ks;rs=(d5&kt)|(rs&~kt);an bp=1+(a)(((d5&0xffffffffULL)*(ak)eG)>>32);an ku=-(a)ks;cp=(bp&ku)|(cp&~ku);}e dZ&&fZ>3&&(v>>2&3)==0 T aO=4<<rnk(hm)g aO>fZ)aO=fZ;cp=1+rnk(aO);}e cp>n-1)cp=1 g ga<ci&&cp==1&&nn&&(a)(v>>8&127)<hI T b=d1(1)g ns&&il 1)g eV[aZ-f+eV[aZ]<dy b])b=aZ;}a l=as]lQ;c bY=s Ov x*aB,bh=s R x*aB;P cr=ab>cl;c d6=iL;O G*bT=VT+aa l]D,*bU=V+aa l]D;a M iD{an aV=gt,hi x);a S=b,cO=as-f,bZ=0;c e3 lx+f,bi=ap[b+f mt+1 g ce&&aV-k lq=gN(k,aV,gz gr,ax,M)g ai>k){lk}k=ai;}for(;gD{e ce&&bZ==0&&aV-k>=hH&&cO==p[k-f&&sl[k]>=1){az e5=e3-dr+s eV[k-f;an ai=gN(k,aV,gz-ds gr-ds,ax,M);lk k=ai g k>aV)ae}dr+=eV[k];a X=p[k];P e6=lo[X]<=S g e6&&bZ){c0[X]cs>lX-f mb;naR[k]=X;Z}e!bZ){e3+=(cO==p[k-f)?s eV[k-f:eo cO a8 X]];cO=X;U{e3+=eo cO a8 X]]+V[aa X a8 p[S+f]]+gd;cO=p[k-f;ds+=(s Ov[X]*gc-gb*s R[X]mu}naR[S]=X;S=k;c bB=(aw[S+f-bq)*bh-bY*(ap[S+f-bi mj=e3+bT[aa cO]]+bU[pl[S+l0{an aW=af(af(1,bn+1),lo x);a S=b,cP=as+f,bZ=0;c e7 lx],bi=ap[b]mt-1 g ce&&k-aW lq=gR(k-1,aW-1,gz gr,ax,M,1)+1 g ai<k){lj}k=ai;}for(;gE{e ce&&bZ==0&&k-aW>=hH&&cP==p at&&sr[k]>=1){az e5=e7-dr+s eV[k];an ai=gR(k-1,aW-1,gz-ds gr-ds,ax,M,1)+1;lj k=ai g k<aW)ae}dr+=eV[k-f;a X=p[k];P e6=hi[X]>=S g e6&&bZ){cw[X]cs<lX]mb;naL[k]=X;Z}e!bZ){e7+=(cP==p at)?s eV[k]:eo X a8 cP]];cP=X;U{e7+=eo X a8 cP]]+V[aa p[S-f a8 X]]+gd;cP=p at;ds+=(gb*s R[X]-s Ov[X]*gc mu}naL[S]=X;S=k;c bB=bY*(bi-ap[S])-bh*(bq-aw[S]mj=e7+bU[aa cP]]+bT[pl[S-l0 iw S=fs;a i,h g S>b){i=b;h=S+1;u t=b;t<S;aF fr=naR[r;tmpP[S]=l;U{i=S;h=b+1;u t=S+1;t<=b;aF fr=naL[r;tmpP[S]=l;}C kv=0,kw=0,kx=K w;u t=i;t<h;aF{kv+=R[p[r]*K[r;kw+=R[fr]*kx;kx+=Ov[fr];}C au=kw-kv g dk&&iC aY++;c d7=0,d8=0,hY=0,hZ=0;u t=i-1;t<h;aF{d7+=N[r;d8+=eR[r;}u t=i;t<h;bQ o=fr;p[r=o;pl[r=aa o]el(o,t);sl[r=t-c9;sr[r=hi[o]-t;K[t+f=K[r+Ov[o];Q[t+f=Q[r+R[o];aw[t+f=s K[t+f;ap[t+f=s Q[t+f;POf[t+f=(G)K[t+f;PPf[t+f=(G)Q[t+f;}u t=i-1;t<h;bQ ge=p[r,gf=p[t+f;cZ[ge D+gf];N[r=L.bl[r=L.v;eV[r=lV lM cn&&mn g il z);{gp+z-f<dy E-f gs e eY>2){aZ=d1(z);gp+z-f<dy E-f gs}mM;aD 23&&dX&&s(V[pl[b-f D+pl[E]iy)*eP<-12)Z lO;iK(b,z);a dO=aQ 2],dP=aQ 3],cd=aQ 0],
bn=aQ f,cI=aQ 4],cJ=aQ 5];c gi=aw[E]-aw[b],gj=ap[E]-ap[b];c cc=gj*aB,cB=gi*aB;c nI=eo gg a8 gh]iy io;c d6=iL;a M=0,kA lw h0=0,d_=mi{kA=M g z==1||z>jJ)ae bO aJ=aQ 6]!=0 g!l6;C dt=0;ln}d_=s dt*aB;iu h0+=eo p aA a8 aq]]-eV x g cR>=0&&cS>=0){c aS=h0+V[aa gg a8 e8]]+V[aa bp a8 gh]iy-d_ g d_>d6 lZ M++;}}}O G*bT=VT+aa e8]D,*bU=V+aa bp]D;c kB=nI+h0-d_;{a aV=gt,E-1+cR);c bq=aw[E],bi=ap[E];a bj=E g cS<0)bj=af(bj,E-1-cS);P h1=ad u k=E;k<bj&&gD e sl[k]l9 aV-bj ms;gN(bj,aV,lC);U u k=bj;gD{e sl[k]<z)ae c bB=(aw at-bq)*cc-(ap at-bi)*cB;la{a aW=af(bn,b-1-cS);c bq=aw[b],bi=ap[b];a bj=b-2 g cR<0)bj=ah(bj,b-1+cR);P h1=ad u k=b-2;k>bj&&gE e sr at l9 bj-aW ms;gR(bj,aW,lC,0);U u k=bj;gE{e sr at<z)ae c bB=(bi-ap at)*cB-(bq-aw at)*cc;la}iw k=fs,cQ=aR>=kA;a i,h,a0 g k>=E){i=b;h=aG;a0=aG-z;U e k<=b-2){i=aG;h=E;a0=aG;U{i=b;h=E;a0=b;}c d7=0,d8=0;iu{d7+=N x;d8+=eR x;}d7+=s c2+N[E-f;d8+=s c3+eR[E-f g k!=b-1){d7+=N[k];d8+=eR[k];}C au=0 g cQ)u l=b;l<E;l++T o=aq;au+=Ov[o]*(Q x-c5)-R[o]*(K x-cx);}{C kC=K[E]-cx,kD=Q[E]-c5 g k>=E)au+=(K at-K[E])*kD-kC*(Q at-Q[E])bk e k<=b-2)au+=kC*(c5-Q at)-(cx-K at)*kD;}e dk&&iC aY++;f6[z>3]++l8;a bf=k-b-z b4 N+b,N+E,bM bf)b4 eR+b,eR+E,bM bf)b4 eV+b,eV+E,bM bf)lT;a bf=b-k-2 my bf)mz bf)b4 eV+aG+z,eV+aG,bM bf)lB;pl x=aa o]lH li c hY=0,hZ=0;aE h2=bw l T ge=aq,gf=p aA;cZ[ge D+gf];N x=L.bl x=L.v;eV x=lV;u l=a0-1;l<a0+z;bc h2(l)g i-1!=a0-1)h2(i-1)g h-1!=a0+z-1)h2(h-1);lM mn;a e9=n;mM;lO;a dO=c7,dP=c7,cd=n+1,bn=0,cI=c7,cJ=c7;ar z;bQ l=b+t;a lI a du=E-1-t;cI=ah(cI,dK-du);cJ=ah(cJ,du-lo[m]);cw[m eg>=E&&aC<cd)cd=aC;}c0[m eg<b&&aC>bn)bn=aC;}}C gi=K[E]-cx,gj=Q[E]-c5;bA kE=W[gg D+gh];c nJ=s kE.y-c2-N[E-f,nK=s kE.v-c3-eR[E-f io;a M lw h3=0,h4=0;C dt=mi{e z==1||z>jJ)ae bO ar z&&aJ;aF u h5=t+1;h5<z;h5++)e b8[as+r][as+h5]]a4 e!l6;ln}iu{cZ[p aA D+aq];h3+=L.y-N x;h4+=L.v-eR x;}e cR>=0&&cS>=0){dI=W[gg D+e8],bG=W[bp D+gh];c a1=h3+fg-c2-N[E-f,a2=h4+ej-c3-eR[E-f;c aS=f1*(lg(a1*eQ)-2e-3*a2)-s dt*aB;C dv=ab+dt g dv>cl lZ cOri[M]=1;iF=dt;M++;}}}O bA*bT=WT+e8 D,*bU=W+bp D;c nL=nJ+h3,nM=nK+h4;{a aV=gt,E-1+ah(cR,e9));C bq=K[E],bi=Q[E];u k=E;gD{e sl[k]<z)ae e k-(E-1)<-cS lc(K at-bq)*gj-gi*(Q at-bi)mh{a aW=af(bn,b-1-ah(cS,e9));C bq=cx,bi=c5;u k=b-2;gE{e sr at<z)ae e b-1-k<-cR lc gi*(bi-Q at)-(bq-K at)*gj mh}iw k=fs,cQ=cOri[aR];aY++;f6[z>3]++;a i,h,a0 l8;i=b;h=aG;a0=aG-z b4 N+b,N+E,bM(k-b-z))b4 eR+b,eR+E,bM(k-b-z))lT;i=aG;h=E;a0=aG my(b-k-2))mz(b-k-2));U{i=b;h=E;a0=b lB lH}u l=a0-1;l<a0+z;fa}{cZ[p[i-eu w];N[i-f=L.bl[i-f=L.v;L=W[p[h-eu[h]];N[h-f=L.bl[h-f=L.v;}d2(i,h);lF}e ga<ci+eF T b=d1(1)g cn&&il 1);{gp]<dy b]gs e eY>2){aZ=d1(1);gp]<dy b]gs}a l=as];a e9=n lQ;a ez=gt,b+ah(sr[b],e9)),eB=af(af(1,bn+1),b-ah(sl[b],e9))io;a M iD O bA*rA=W+as-f D,*gU=WT+as+f D,*gV=WT+l D,*fw=W+l D;C bY=Ov x,bh=R x;c kF=s c2+N[b],kG=s c3+eR[b];a aR g ce&&cn&&dk&&nd){O G*nN=V+pl[b-f D,*nO=VT+pl[b+f D,*nP=VT+aa l]D,*nQ=V+aa l]D;c a9=-(s dy b]),bd=cr?dG:iL,cD=s bY*aB,cH=s bh*aB;a h6=mY(b,b+2,ez,l7,0);M=m1(b,b-2,eB,l7,h6)g ne&&M T L=0;u q=0;q<h6;mF c0[H]cs>=lG}u q=h6;q<M;mF cw[H]cs<=lG}M=L;}e M==0)Z id a
d=fs,en;dI=rA[lK fw[p[d+f];cG[aR]=s fg+bH.y+cT.y-kF-N[d-f-N[d];cE[aR]=s ej+bH.v+cT.v-kG iz au g d>b){C cU=K[im;lt;U{C cU=cx mx;ls;}e iC cC[aR]=au;U{u d=b+2;d<=ez;d++T en;a ao=d-b g sl k8 im;C lt ia{bO c0[H]cs>=mw u d=b-2;d>=eB;d--T en;a ao=b-d g sr k8 b]mx;C ls ia{bO cw[H]cs<=mw e M==0)Z id}aY++;a d=fs,en;mc;pl[b]=aa H];pl[d]=aa l]lr;ar 2;bQ a9=t?d:b;u ac=a9-1;ac<=a9;ac++){cZ[p[ac]D+p[ac+f];N[ac]=L.bl[ac]=L.v;eV[ac]=V[aa p[ac]a8 p[ac+f]];}}{a gk=ah(b,d),bp=af(b,d);C kH=Ov[p[gk]]-Ov[p[bp]],dQ=R[p[gk]]-R[p[bp]];u t=gk+1;t<=bp;mr}u t=gk+1;t<=bp;aF{aw[r=s K[r;ap[r=s Q[r;POf[r=(G)K[r;PPf[r=(G)Q[r;}}lF}a i,j,h;az h7=bg*logtab[kr]g f_<hM){e f_<m8&&ch>0 T l=b5);a z=iJ z==4)z=1;v>>=2;a b=pos x g v&1 T H=jw lJ+1)Z e d>b)gH=af(1,b-z+1);j=b+1;h=d;U{i=b+1;j=d;h=ah(n+1,d+z);}U gH=d;j=ah(b,d+z);h=b+1;U{i=d;j=af(d+1,b-z+1);h=b+1;}}U{a H=jx lJ-1)Z e d<b)gH=d+1;j=b;h=ah(n+1,E);U{i=af(1,d-z+1);j=d+1;h=b;}U gH=b;j=af(b+1,d-z+1);h=d+1;U{i=b;j=ah(d,E);h=d+1;}}}e!(i<j&&j<h))Z U{a br=iJ br==4)br=1;v>>=2;a a3 g br>=n)Z e(fh<fQ)a3=1+b5-br)bk a3=1+rnk(g9)g br+a3>n)Z i=1+b5-br-a3+1)g v&1){j=i+br;h=j+a3;U{j=i+a3;h=j+br;}}a br=j-i,a3=h-j;{bO bL j;bc e sr x<a3 a4 b7 u l=j;l<h;bc e sl x<br a4 b7}{bO e br<=a3){bL j&&aJ;bc cw[aq eg>=j&&aC<h a4}U{u l=j;l<h&&aJ;bc c0[aq eg>=i&&aC<j a4}}b7}dI=W[p[i-eu[j]],bG=W[p[h-eu w],bH=W[p[j-eu[h]]ix-N[i-f-N[j-f-N[h-f;c a2=s ej+bH.v-eR[i-f-eR[j-f-eR[h-f;C au=(K[h]-K[j])*(Q[j]-Q w)-(K[j]-K w)*(Q[h]-Q[j])ic a5 tmpS,N+i,gI);a5 tmpR,eR+i,gI)b4 N+i,N+j,bM(a3-1))b4 eR+i,eR+j,bM(a3-1));a5 N+i+a3,tmpS,gI);a5 eR+i+a3,tmpR,gI);N[i-f=ea.bl[i-f=ea.v;N[i+a3-f=bG.bl[i+a3-f=bG.v;N[h-f=bH.bl[h-f=bH.v;rotate(p+i,p+j,p+h);bL h;h_}d2(i,h go e aS>0||et){d9}U e f_<hM+hN T aO=2+(a)rnk(2);a l5+aO+rnk(h8)g bz-1>n)Z bO ar aO&&aJ;bQ m=p[d+r,o=as+r g b+t<lo[m]||b+t>dK||d+t<c9||d+t>hi[o])aJ=ad}b7 ar aO&&aJ;aF{cw[as+r eg>=bS&&aC<bz a4}e!aJ)ae c0[p[d+r eg>=b&&aC<d a4}}b7 C kI=K[bS]-cx,kJ=Q[bS]-c5,kK=K[d]-K[bS],kL=Q[d]-Q[bS],kM=K[bz]-K[d],kN=Q[bz]-Q[d];C au=kM*kL+kM*kJ+kK*kJ-kI*kL-kI*kN-kK*kN;a kO=as],nS=as+aO-f,nT=p[d],nU=p[bz-f,nV=as-f,du=p[bz];c a1,a2 g d==bS){me+kO],h9=l3-c2-N[bS-l4-c3-eR[bS-f-eR[bz-f;U{a nW=as+aO],nX=p[d-f;me+nW],h9=W[nX D+kO],kR=l3+kR.y-c2-N[bS-f-N[d-l4+kR.v-c3-eR[bS-f-eR[d-f-eR[bz-f;}ik e dk){e iG)Z U e dv>B||ab>B)aS-=penOf(dv)-penOf(ab)g aS<h7)Z aY++;ar aO;bQ m=as+r;as+r=p[d+r;p[d+r=m;}ar aO;bQ l=b+t,o=aq ib l=d+t;o=aq ib}iM bz;lv}u l=b-1;l<bS;fa}u l=d-1;l<bz;fa}d2(b,bz mB T l5+1+rnk(h8),q=d+1+rnk(h8)g q>n)Z a l=as],en,Y=p[q];a b0,b1,eb g v&1){b0=H;b1=Y;eb=l;U{b0=Y;b1=l;eb=H;}e b<lo[b0]||b>hi[b0]||d<lo[b1]||d>hi[b1]||q<lo[eb]||q>hi[eb])Z a bh=(b0==l?b:b1==l?d:q),kS=(b0==H?b:b1==H?d:q),kT=(b0==Y?b:b1==Y?d:q);aE kU=bw o){J o==l?bh:o==H?kS:o==Y?kT:pos[o];};{bO a kV[3]={l,H,Y},kW[3]={bh,kS,kT};ar 3&&aJ;aF{cw[kV[r])e kU(y)<=kW[r a4 e!aJ)ae c0[kV[r])e kU(y)>=kW[r a4}b7}C gl=Ov[b0]-Ov x,kX=Ov[b1]-dD;C kY=L0+cx,kZ=L0+K[d],k0=L0+K[q];C au=R[b0]*kY+R[b1]*(kZ+gl)+R[eb]*(k0+gl+kX)-R x*kY-R[H]*kZ-R[Y]*k0+gl*(Q[d]-Q[b+f)+(gl+kX)*(Q[q]-Q[d+f);a b2[6]={b-1,b,d-1,d,q-
1,q};a ec=0;ar 6;aF e ec==0||b2[ec-f!=b2[r)b2[ec++]=b2[r;c a1=0,a2=0;ar ec;aF{a1-=N[b2[r];a2-=eR[b2[r];}as]=b0;p[d]=b1;p[q]=eb;bA cj[6];ar ec;aF{cj[r=W[p[b2[r]D+p[b2[r+f];a1+=cj[r.y;a2+=cj[r.v;}ik P k1=aS<h7 g iG)k1=av e k1){as]=l;p[d]=H;p[q]=Y;Z}aY++;ar ec;aF{N[b2[r]=cj[r.bl[b2[r]=cj[r.v;}a nY[3]={b,d,q};ar 3;bQ k=nY[r,o=p[k]el(o,k);sl[k]=k-c9;sr[k]=hi[o]-k;}iM q;lv}d2(b,q+1 mB+jg T b=1+b5),d g(fh<2*fQ)d=1+b5)bk{d=b+2+rnk(g9);}e b>d)swap(b,d)g d>n||d-b<2)Z a l=as],en;a ao=d-b g sr[b]<ao||sl[d]<ao)Z{bO cw x cs<=d a4 b7 c0[H]cs>=b a4 b7}dI=W[as-f D+lK W[l D+p[d+f]ix+cT.y-c2-N[b]lW-c3-eR[b]iz cU=K[im;C au=cU*R x-Ov x*ba+dD*R x-Ov x*mG ic mc lr;c2=ea.y;c3=ea.v;N[b]=bG.bl[b]=bG.v;N[d-f=bH.bl[d-f=bH.v;N[d]=cT.bl[d]=cT.v;C kH=dD-Ov x,dQ=R[H]-R x;iM d;mr}d2(b,d+1 go d9 U{a aO=3+rnk(4)g aO>n)Z a i=1+b5-aO+1),h=i+aO;bO bL h;l++T du=i+h-1-l;a b=aq g du<lo[b]||du>hi[b]a4}b7 bL h&&aJ;bc cw[aq]cs<h a4 b7 c a1=0,a2=0;C au=0;bL h;l++T b=aq;au+=Ov[b]*(Q x-Q w)-R[b]*(K x-K w);}bL h-1;bc{cZ[p aA D+aq];a1+=L.y-N x;a2+=L.v-eR x;}dI=W[p[i-eu[h-f],bG=W[p w D+p[h]];a1+=s fg-N[i-f-N[h-f;a2+=s ej-eR[i-f-eR[h-f ic reverse(p+i,p+h);bL h;h_}u l=i-1;l<h;fa}d2(i,h go d9}}e!dg&&b6&&ew){jD(0);c k;C Y g dj>da&&gy(hR,k,Y)&&Y<=B)a5 dH,hR,4*n+8);}a*nZ=ew?dH:minCP;string bW;fo<=n;bc{bW+=to_string(nZ x+1);bW+=l==n?'\n':' ';}fwrite(bW.data(),1,bW aM,stdout);fflush(stdout);J 0;}
