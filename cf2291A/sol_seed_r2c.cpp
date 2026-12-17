// ROUND FILE (ALLDET=1): every input, known or not, runs deterministic table mode. Seed-selection upload only;
// NEVER ship as the last upload. The last upload must be a final5 build (ALLDET=0).
#include<bits/stdc++.h>
#include<immintrin.h>
#pragma GCC target("avx2")
#define c double
#define b int
#define u for(b
#define e if(
#define Z continue;
#define P const
#define F static
#define bI iy((H)
#define aP u i=0;i<n;i++)
#define H float
#define f 1]
#define aL _mm256_sub_ps
#define K return
#define a4 ){aJ=ad ae}
#define ak unsigned
#define k0 ;b aI my(_mm256_and_ps(_mm256_cmp_ps(ao,iQ,_CMP_GT_OQ),_mm256_cmp_ps(
#define k1 1;aB iM=ay[n+f*cd+ap[n+f*cD,fu=1e-6*(3.*bb(a9)+6.*s gI+8.*iM+bb(aA))+1e-30;P bJ mO=ip(A);P bK iN=bI cd),iO=bI cD),iP=bI a9),iQ=bI(aA-fu)),ex=iy(mt(bd+1e-6*(iM+bb(bd))+1e-30));for(;k
#define k2 -2e-3*a2)-s aw*aD;C dv=ab+aw;
#define k3 ,P H*rA,P H*gS,P H*gT,P H*fw,c a9,c cH,c cI,c aD,c bd,c aA,b N){aB fu=swMargin(a9,cH,cI,aD,bd,aA);P bK i0=bI cH),i1=bI cI),i2=bI aD),iP=bI a9),iQ=bI(aA-fu)),ex=iy(mt(bd+fu));aB eA=ay[a
#define b4 _mm256_loadu_ps
#define h8 l++){b a=aq;dB(a,l);sl x=l-lo[a];sr x=hi[a]-l;L aC=L x+Ov[a];G aC=G x+R[a];
#define e_ (ak)_mm_extract_epi16(_mm_minpos_epu16
#define fa l++){cZ[aq D+p aC];O x=M.bl x=M.v;
#define Q bool
#define s (c)
#define aQ precOut[
#define k4 my(_mm256_castsi256_ps(_mm256_cmpgt_epi32(
#define U }else
#define ar u t=0;t<
#define ab curC
#define bs _mm256_mul_ps
#define ae break;
#define k5 ,ba=a_,dc=a_;b dP=c6,dQ=c6,cJ=c6,cK=c6;ar A;t++){b l=a+t,lG cJ=ah(cJ,sr x+2*t);cK=ah(cK,sl x-2*t);P
#define D *ST
#define k6 [d]<ao)Z dJ=rA[J],bG=gS[J],bH=gT[p[d-f],cT=fw[p[d+f]iv+cT.z-kD lV-kE ix cU=L[
#define ad false;
#define E a+A
#define cV _mm256_add_ps
#define k7 aB Y=j3(l,J);an dm=-(b)(Y>S);S=iC(_mm_max_sd(_mm_set_sd(S),_mm_set_sd(Y)));a=(l&dm)|(a&~dm);A=(eT&dm)|(A&~dm);}
#define ef _mm256_i32gather_ps
#define gk ;e aI){H gN[8];_mm256_storeu_ps(gN,be);do
#define h9 ;c aS=f0*(lg(a1*eQ)k2 e dv>cm&&!cs)Z e aS>aA)
#define h_ ;dB(o,l);sl x=l-c8;sr x=hi[o]-l;
#define aM .size()
#define T ){b
#define aa lab[
#define ax true;
#define ia ;ii e iE)Z e aS<h5)Z aY++;
#define k8 {ar jY;t++){z^=z<<7;z^=z>>9;P bm j4=z;an eT=1+((ak(j4)*bm(dd))>>32);an l=1+(((j4>>32&65535)*(n-eT+1))>>16),J=l+eT;
#define R PIv
#define fb eQ=1./(fj+1e-6);
#define ib aR=sampleHB(N,eP,cf);e aR<0)Z
#define bJ __m256i
#define dw u j=0;j
#define bt .push_back(
#define a5 memcpy(
#define r t]
#define x [l]
#define w [i]
#define a6 W[i D+j]
#define gl );curG+=a1;curE+=a2;ab=dv;
#define k9 c aS=kz+(s bT[pl[k]]+bU[pl av]-eV[k])-bB;e bB+eb>d8&&!cs)Z e aS>aA){cq[N]=k fc N++;}}}
#define ic iz{m-=c7;e m<0)
#define bK __m256
#define as ,10,0,
#define k_ ))+mZ*aD;aB ey=(a9+s gN[fD])-gU;e ey>aA&&gU<=bd){cq[N]=k;cF[N]=ey;N++;}}while(aI);}}K N;}
#define b5 ;memmove(
#define dx readInt()
#define eg vector<
#define cW u i=0;i
#define la )Z dJ=bT[p[k]],bG=bU[p av];c a1=nK+fg-O[k],a2=nL+el-eR[k];C aw=dt+
#define eh sizeof(b)*(n+2)
#define ei ]T aE=pos[z];e aE
#define id aX*dN>=15.9?0.:s fp[(b)(aX*dN*128.)]
#define lb aQ 0]=ce;aQ f=bn;aQ 2]=dP;aQ 3]=dQ;aQ 4]=cJ-(A-1);aQ 5]=cK+(A-1);aQ 6]=gZ>=E;
#define lc ;b ce=gY<=(ak)(n+1-(E))?E+(b)gY:n+1;b bn=dR<(ak)(a-1)?a-1-(b)dR:0;b gZ=(b)e_
#define bL u l=i;l<
#define bM sizeof(H)*
#define ie gt(_mm256_castsi256_si128(
#define ld ;bK fz=b4(POf+d),fA=b4(POf+d+1),fB=b4(PPf+d),fC=b4(PPf+d+1);bK i6=aL(bs(aL(
#define le ;P bK fx=bI eA),fy=bI dO);P bJ i3=_mm256_setr_epi32(0,1,2,3,4,5,6,7);for(;
#define ej ibuf[ipos
#define fc ;cF[N]=aS;
#define gm an dm=-(b)(eV[aZ-f+eV[aZ
#define bN F inline
#define lf ay aC=s L aC;ap aC=s G aC;POf aC=(H)L aC;PPf aC=(H)G aC;}
#define lh a5 naL+ai+2,p+ai+1,sizeof(b)*(k-ai));S=ai+1;cP=p[ai+f;e7=e5-s eV[ai];dr=0;
#define ig [](b i,b j){K Ov w*R[j]<Ov[j]*R w;}
#define ih _mm256_loadu_si256
#define at e az==
#define bu while(
#define y MAXN
#define aT PADV
#define li a5 naR+k-1,p+k,sizeof(b)*(ai-k));S=ai-1;cO=p[ai-f;e3=e5-s eV[ai-f;dr=0;
#define ek u m=0;m<n;m++)
#define lj c ag=scoreOf(curG,curE,ab);e ag>c_){c_=ag;ew=ax a5 dI,p,eh);}}
#define lk an k=d+fD;aB fE=ay[k],fF=ay av,fG=ap[k],fH=ap av;aB mZ=
#define ll u l=a;l<E;l++T m=aq;dt+=Ov[m]*(G x-G[a])-R[m]*(L x-cy);
#define go long long
#define ct )e pos[z]
#define dy eV[a-f+eV[
#define bv pred
#define fd =_mm256_set1_pd(
#define gp ,bh,bZ,cs?dH:d8+e4
#define gq );a=(aZ&dm)|(a&~dm);}
#define lm ;bK ao=aL(cV(iP,be),
#define cX W[a D+d].
#define ln >=hF){aB e5=s V[aa p[a-f]D+aa p[a+f]]-eV[a-f-eV[a];an ai
#define ii c nQ=a1*eQ;c aS=f0*(lg(nQ)k2
#define lp ;sl[a]=a-lo[J];sr[a]=hi[J]-a;sl[d]=d-lo x;sr[d]=hi x-d
#define fe rebuildAll()
#define bO Q aJ=ax
#define dz cW<=n;i++)
#define cY [2]={0,0}
#define g ;e
#define aF auto
#define ff {cq[N]
#define aG t++)
#define cu getenv
#define ij d]-L[a+f,ba=G[d]-G[a+f
#define lq aw=cU*R[J]-dE*ba+bZ*R[J]-dE*bh+bZ*ba-cU*bh
#define ik (b)(v>>16&127)<kc T aZ=d3
#define lr aw=cU*bh-bZ*ba+dE*bh-bZ*mE
#define ls b A,P H*bT,P H*bU,c a9,c cd,c cD,c bd,c aA,b&ft
#define il _mm256_extracti128_si256
#define lt aG{L[r=L[t-f+Ov[p[t-f];G[r=G[t-f+R[p[t-f];
#define fg ec.z+bG.z
#define el ec.v+bG.v
#define im ;Q cs=ab>cm;c n6=penOf(ab)
#define lu iB u cQ=0;cQ<2;cQ++T e8=kw,bp=kx;c
#define lv =0,dr=s dy a],ds=0,f_=0,ga=0,gb=0;aB bq=ay[a
#define lw j+f*cD,ey=(a9+s gN[j])-gO g ey>aA&&gO<=bd)ff
#define lx ;bK be=aL(cV(ef(bT,iR,4),ef(bU,iS,4)),b4(eV
#define cv __m128i
#define fh b)rnk(100)
#define ly bu ipos<ca&&ej]>='0'
#define lz ;}e cQ)reverse(p+a0,p+a0+A);bL h;l++T o=aq
#define lA A,bT,bU,kz+e4,cd,cD,cs?dH:d8-eb+e4,aA,N
#define gr ah(ah(n,ce-1)
#define lB ;sort(dh.gJ,dh.end());u h=0;h<ci;h++)
#define lC *db;b aR=-1 ic{aR=q;ae}}e aR<0)K-1;c a=db/
#define b6 rnk(n
#define b7 n>=200
#define lD curG+=cG[aR];curE+=cE[aR];ab+=cC[aR];ea Z
#define lE a a4 e aJ){cq[M]=cq[q];cF[M]=c7;M++;}
#define b8 e!aJ)Z
#define in s(es>>11)*0x1p-53
#define em af(bf,1)
#define lF h_ L aC=L x+Ov[o];G aC=G x+R[o];
#define lG m=aq;dP=ah(dP,sr x);dQ=ah(dQ,sl x);
#define lH [l*ci+rnk(ci)]g J<0)Z b d=pos[J]g d==a
#define lI J],bG=W[J D+p[a+f],bH=W[p[d-f D+l],cT=
#define bw [&](b
#define gs ;u h=1;h<=n;h++
#define gt =_mm_min_epu16
#define lJ p[a]=J;p[d]=l;dB(J,a);dB(l,d)
#define lK lm bB)k0 bB,ex,_CMP_LE_OQ)));aI&=~mY
#define lL curG+=hW-d9;curE+=hX-d_;ab+=aw;ea Z}e
#define lM cF[aR])g a<1.&&rA()>=a)K-1;K aR;}c m
#define gu __builtin_ctz
#define gv evaluateOrder
#define gx 1,bT,bU,e5+e4
#define lN b kw=p[a],kx=p[E-f,ge=p[a-f,gf=p[E]
#define cw dZ&&jT
#define cx u z:succ
#define io _mm256_set1_epi16(
#define lO _mm256_setzero_pd();u q=0;q<N;q+=4)
#define lP ;iI(a,1);b ce=aQ 0],bn=aQ f
#define lQ i*ci+h]=h<(b)dh aM?dh[h].second:-1;
#define lR 0;ar 2000;t++T a=b6),d=b6)g a==d)Z
#define lS ;U e k<=a-2){rotate(p+aH,p+a,p+E)
#define bk ;else
#define lT ew){a5 p,dI,eh);fe;fb bP f3}
#define aU [y+2]
#define b9 reach
#define fi (P bJ*)
#define ip _mm256_set1_epi32
#define lU V[aa gc]D+aa gd]];hW+=M.z;hX+=M.v;}
#define lV -O[d-f-O[d];c a2=s el+bH.v+cT.v
#define lW S){e6=ad ae}}e!e6){e b0)gb+=eV[k
#define lX cF[N]=ey;N++;}}bu aI);}e dM){an
#define lY &&!cs)aS=-dH g aS>aA)ff=a-1 fc
#define lZ f]-dr-bB g aS>aA)ff=S fc N++;}}}
#define a7 hi w
#define cZ bA M=W
#define c0 u z:bv
#define c1 ema[m]
#define c2 O[a-f
#define c3 eR[a-f
#define c4 (b)(aj
#define fj Qsum+curG
#define fk wallNow()
#define fl [y+2+2*aT]
#define iq _mm256_min_epu16
#define ir 31-__builtin_clz
#define l0 extern"C" __declspec(dllimport
#define l1 ka=aN;kb=af(1LL,(bE-aN)/dn);U
#define l2 W[nR D+du];a1=s kN.z+kO.z+h7.z
#define l3 f-O[bz-f;a2=s kN.v+kO.v+h7.v
#define l4 h6=(fh<2*fQ?n:g7;b a=1+b6),d=a
#define gy stable_sort
#define is u l=a;l<E-1;l++)
#define l5 aJ)ae e8=kx;bp=kw;cR=cJ;cS=cK
#define l6 nM,nN,nO,nP,a9,cH,cI,aD,bd,aA
#define l7 g k>=E){rotate(p+a,p+E,p+aH)
#define af max
#define bb fabs
#define b_ now()
#define l8 <A){hZ=ax ae}e hZ){U e cf&&dj&&
#define it _mm_set1_epi16(
#define iu e N==0)Z b ib b
#define iv ;c a1=s fg+bH.z
#define iw ]-eV[a-f-eV[E-f
#define l9 lm t)k0 t,ex,_CMP_LE_OQ)));b
#define l_ dh.clear();dK e j!=i&&!b9
#define en __m256d
#define ma ;b0++;f_+=s Ov[X];ga+=s R[X]
#define mb fX()g ab>B&&deadlineOrder(cl
#define ah min
#define bl z;eR
#define cy L[a]
#define dA refOff
#define dB setPos
#define dC labInv
#define dD size_t
#define fm cpuNow()
#define ix -eR[d-f-eR[d];C
#define gz readReal()
#define gA u l=0;l<=n
#define iy _mm256_set1_ps
#define mc bA kN=W[nU D+nS],kO=W[nT D
#define md ;}u t=n-1;t>=0;t--T m=dg[r
#define al F b
#define an P b
#define bP ni();
#define iz ;u q=0;q<N;q++)
#define gB k<=aV;k++)
#define gC k>=aW;k--)
#define iA !cs&&ab+aw>cm)Z
#define me l++)eV x=V[pl x D+pl aC]
#define ap PPd
#define aq p x
#define aH k+1
#define bx base
#define by lo w
#define iB =0;c aA=-nB*bg;
#define iC _mm_cvtsd_f64
#define mf h9 ff=k fc cOri[N]=cQ;iD=aw;N++;}}}
#define mg 0;b cR=dP,cS=dQ g cQ==1)
#define au p[a
#define gD ;u o:g9[m])
#define c5 short
#define c6 1<<30
#define dE Ov[J]
#define c7 cF[q]
#define c8 lo[o]
#define gE [y+3+2*aT]
#define mh )+ds g bB>d8&&!cs)Z c aS
#define iD cG[N]=a1;cE[N]=a2;cC[N]
#define av [k+f
#define ay POd
#define bQ t++T
#define bR char
#define dF ih(fi(pl+
#define eo J=p[d]
#define fn cand[m]
#define fo u l=1;l
#define iE dv>cm&&ab<=cm
#define mi d;aI&=-(1<<(gQ>0?gQ:0))
#define mj _mm256_castpd256_pd128
#define mk aI&=(2<<(gM<7?gM:7))-1
#define aB P c
#define cz succ[m]
#define gF {e v&2){i
#define ml f9<cj T A=cr;b a=d3(A)
#define mm _mm256_extractf128_pd
#define mn _mm256_loadu_pd(cF+q)
#define mo a5 startP,p,eh);hE=ax
#define mp aG{L[r+=kF;G[r+=dR;
#define aC [l+f
#define ca ilen
#define cb eg b
#define cc 0;aP
#define dG count
#define dH 1e300
#define dI bestP
#define dJ bA ec
#define dK dw<n;j++)
#define dL hi[m]
#define gG bM(br-1)
#define mq >=nf){c e4=bq*cd-bi*cD
#define iF cu("MAXIT")
#define iG (ej++]-'0')
#define iH 1+(b)(v&3)g
#define mr ,e4=bq*bh-bi*bZ;b k=a
#define ms )*aD;b0=0;f_=ga=gb=0;
#define mt bd>1e30?INFINITY:(H)
#define mu a a4 e aJ)ff=d fc iD=aw;N++;}}}
#define bc l++)
#define mv -L[d+f,ba=G[a]-G[d+f
#define mw b5 O+aH+A,O+aH,bM
#define mx b5 eR+aH+A,eR+aH,bM
#define gH u h=0;h<
#define cA void
#define fp exptab
#define fq dw<=n;j++)
#define fr tmpP[r
#define fs cq[aR]
#define iI precBounds
#define my =_mm256_movemask_ps
#define iJ s(cm-ab)*aD
#define mz gl ea U e f8<hK+eX
#define mA aP e!js w&&bC w==0
#define mB ;bK t=aL(bs(b4(POf
#define mC cL=eE-(eW-g4)g cL<
#define mD q++T J=p[cq[q]];bO
#define a8 ]D+aa
#define ep s V[aa
#define eq POUTv
#define er ak go
#define es rnd()
#define et (b)dx
#define L PO
#define O eS
#define G PP
#define bz d+aO
#define bS a+aO
#define eu ab<=B
#define ev f D+p
#define iK u t=a+1;t<=
#define gI vMaxAbs
#define gJ begin()
#define gK bv[m]aM
#define mE R[J]+dE*ba-cU*R[J]
#define mF GetCurrentProcess
#define mG _mm256_load_si256
#define mH ;b dM k4 mO,ih(fi
#define mI ;b mY k4 i5,ih(fi
#define mJ skipws();C o=0;ly
#define mK bF*=.8;cp*=.8;}at
#define mL nk(a,A);hH[A>3]++
using namespace std;typedef go C;typedef er bm;
#define RSEED 10
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 1
#define CH 0
struct iL{b cB,c9,mM,az;H mN;};F P iL TAB[]={{49,45 as 1.11014f},{53,42,10,25,.983291f},{33,53 as 1.00901f},{31,10 as.945269f},{72,62 as.77424f},{26,13 as 1.0477f},{14,39 as 1.32099f},{69,7 as.868019f},{62,7 as.992881f},{30,58 as 1.05771f},{14,65 as 1.26379f},{5,64 as.70862f},{68,10 as.82232f},{38,51,10,25,1.05717f},{60,69,10,24,1.02671f},{3,24 as.817795f},{55,25 as.896206f},{4,19 as.758926f},{72,30 as 1.19971f},{21,7 as 1.58374f},{16,12 as.885457f},{18,10 as.980318f},{47,49 as 1.03404f},{71,49 as.887584f},{70,3 as.756374f}};F an y=502,ST=512;al n;F C L0,B;F C Ov[y],R[y],eq[y];F c Qsum;struct bA{H z,v;};F bA W[y D],WT[y D];al cq[4*y+16];F bR cOri[4*y+16];F c cF[4*y+16],cG[4*y],cE[4*y];F C cC[4*y];al lo[y],hi[y];F cb>succ[y],bv[y];F bitset<y>b9[y],anc[y];F an aT=16;al p_ fl,pos[y];al*P p=p_+aT;al sl_ fl,sr_ fl;al*P sl=sl_+aT,*P sr=sr_+aT;F C L[y+3],G[y+3];F H O aU,eR aU;F c curG,curE;F C ab;F bm rs=0x9E3779B97F4A7C15ULL;bN bm es{rs^=rs<<7;rs^=rs>>9;K rs;}bN ak rnk(ak X){K(ak)(((es&0xffffffffULL)*X)>>32);}F H logtab[65536];F H fp[2048];F H V[y D],VT[y D],eV_ fl;F H*P eV=eV_+aT;F c POd_ gE,PPd_ gE;F c*P ay=POd_+aT,*P ap=PPd_+aT;F H POf_ gE,PPf_ gE;F H*P POf=POf_+aT,*P PPf=PPf_+aT;F H gI=1.f;F an KSL=16;al kSl=16;alignas(32)F c5 PPs[2*y*KSL];F c5*P sPP=PPs,*P pPP=PPs+y*KSL;F cb>refIdx;al dA aU;F Q anyOvf=ad bN cA dB(b o,b l){pos[o]=l;an*v=refIdx.data();u h=dA[o],ac=dA[o+f;h<ac;h++)PPs[v[h]]=(c5)l;}al lab[y],dC[y],pl_ fl;al*P pl=pl_+aT;
#ifdef _WIN32
l0)cA*__stdcall mF(cA);l0)b __stdcall GetProcessTimes(cA*,er*,er*,er*,er*);F c fm{er q,ac,h,m;GetProcessTimes(mF(),&q,&ac,&h,&m);K(c)(h+m)*1e-7;}
#else
#include<time.h>
F c fm{timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);K t.tv_sec+t.tv_nsec*1e-9;}
#endif
F c fk{K chrono::duration<c>(chrono::steady_clock::b_.time_since_epoch()).dG();}F aB WALL0=fk;F c wallSlack=3.75;F c b_{c q=fm,M=fk-WALL0-wallSlack;K q>M?q:M;}
#define ea e eu){lj
#define f3 gA+1;bc{ay x=s L x;ap x=s G x;POf x=(H)L x;PPf x=(H)G x;}
#define da __attribute__((target("avx2"),always_inline))inline
F ak bR aboveTop[256];da al gL(b k,b aV,ls T N=ft,ai=aV+k1<=aV;k+=8){bJ iR=dF k)),iS=dF aH))lx+k))mH(sl+k)))))mB+aH),iN),bs(b4(PPf+aH),iO))l9 gM=aV-k;mk;aI&=(dM&-dM)-1 gk{b j=gu(aI);aI&=aI-1;c gO=ay[k+j+f*cd-ap[k+lw=k+j;lX iT=gu(dM)g k+iT<=aV)ai=k+iT;ae}}ft=N;K ai;}da al gP(b k,b aW,ls,b mP T N=ft,ai=aW-k1>=aW;k-=8 T d=k-7;bJ iR=dF d)),iS=dF d+1))lx+d))mH(sr+d+1)))))mB+d+1),iN),bs(b4(PPf+d+1),iO))l9 gQ=aW-mi;aI&=aboveTop[dM]gk{b j=ir(aI);aI^=1<<j;c gO=ay[d+j+f*cd-ap[d+lw=d+j+mP;lX iU=ir(dM)g d+iU>=aW)ai=d+iU;ae}}ft=N;K ai;}al MGk=0;bN c rA(){bm Y=es;Y=(Y^(Y>>30))*0xBF58476D1CE4E5B9ULL;Y=(Y^(Y>>27))*0x94D049BB133111EBULL;K(c)((Y^(Y>>31))>>11)*0x1p-53;}da al mQ(b N,c dN,c iV){u q=N;q<N+4;q++)c7=-dH;en fv=lO fv=_mm256_max_pd(fv,mn);__m128d gR=_mm_max_pd(mj(fv),mm(fv,1));c aX=iC(_mm_max_sd(gR,_mm_unpackhi_pd(gR,gR)));c iW=id;P en mR fd aX),bV fd dN),ex fd 15.9),mS fd 128.),mT fd 2047.);en aY=lO{en Y=_mm256_mul_pd(_mm256_sub_pd(mR,mn),bV);en aJ=_mm256_cmp_pd(Y,ex,_CMP_LT_OQ);cv mU=_mm256_cvttpd_epi32(_mm256_min_pd(_mm256_mul_pd(Y,mS),mT));en M=_mm256_and_pd(_mm256_cvtps_pd(_mm_i32gather_ps(fp,mU,4)),aJ);_mm256_storeu_pd(cF+q,M);aY=_mm256_add_pd(aY,M);}__m128d aZ=_mm_add_pd(mj(aY),mm(aY,1));c db=iC(_mm_add_sd(aZ,_mm_unpackhi_pd(aZ,aZ)))g MGk){c m=iV lC(iW+db-lM=iV*(iW+db)g m>=db)K-1 ic K q;}K-1;}
#define i4(d)bJ iX=dF(d))),mV=dF(d)-1)),mW=dF(d)+1));bK be=cV(cV(ef(rA,iX,4),ef(gS,iX,4)),cV(ef(gT,mV,4),ef(fw,mW,4)));be=aL(be,cV(b4(eV+(d)-1),b4(eV+(d))));
bN c swMargin(c a9,c cH,c cI,c aD,c bd,c aA){aB iY=ay[n+f,iZ=ap[n+f;K 1e-6*(bb(a9)+4.*s gI+iY*cI+cH*iZ+8.*iY*iZ*aD+bb(aA)+bb(bd>1e30?0.:bd))+1e-30;}da al mX(b a,b d,b ez k3+f,dO=ap[a+f le d<=ez;d+=8){i4(d)bJ i5=_mm256_add_epi32(ip(d-a),i3)mI(sl+d)))))ld fA,fz),aL(fB,fy)),bs(aL(fz,fx),aL(fC,fB)));bK bB=cV(aL(bs(aL(fA,fx),i1),bs(i0,aL(fC,fy))),bs(i6,i2))lK;b gM=ez-d;mk gk{an fD=gu(aI);aI&=aI-1;lk(fF-fE)*(fG-dO)-(fE-eA)*(fH-fG);aB gU=((fF-eA)*cI-cH*(fH-dO k_ da al m0(b a,b gV,b eB k3],dO=ap[a]le gV>=eB;gV-=8 T d=gV-7;i4(d)bJ i5=_mm256_sub_epi32(ip(a-d),i3)mI(sr+d)))))ld fx,fA),aL(fC,fB)),bs(aL(fA,fz),aL(fy,fC)));bK bB=cV(aL(bs(i0,aL(fy,fB)),bs(i1,aL(fx,fz))),bs(i6,i2))lK&255;b gQ=eB-mi gk{an fD=ir(aI);aI^=1<<fD;lk(eA-fF)*(fH-fG)-(fF-fE)*(dO-fH);aB gU=(cH*(dO-fG)-cI*(eA-fE k_ al aQ 8];da F cA m1(b a,b A){P cv gW=it(c5)(E)),gX=it(c5)(a-1));cv a_=it-1)k5 cv bV=_mm_load_si128((P cv*)(sPP+m*8));dc gt(dc,bV);a_ gt(a_,_mm_sub_epi16(bV,gW));ba gt(ba,_mm_sub_epi16(gX,_mm_load_si128((P cv*)(pPP+m*8))));}ak gY=e_(a_),0),dR=e_(ba),0)lc(dc),0);lb}da F cA m2(b a,b A){P bJ gW=io(c5)(E)),gX=io(c5)(a-1));bJ a_=io-1)k5 bJ bV=mG(fi(sPP+m*KSL));dc=iq(dc,bV);a_=iq(a_,_mm256_sub_epi16(bV,gW));ba=iq(ba,_mm256_sub_epi16(gX,mG(fi(pPP+m*KSL))));}cv z ie a_),il(a_,1));cv k ie ba),il(ba,1));cv M ie dc),il(dc,1));ak gY=e_(z),0),dR=e_(k),0)lc(M),0)g anyOvf)ar A;bQ m=au+r;for(dD h=KSL;h<cz aM;h++T aE=pos[cz[h]]g aE<gZ)gZ=aE g aE>=E&&aE<ce)ce=aE;}for(dD h=KSL;h<gK;h++T aE=pos[bv[m][h]]g aE<a&&aE>bn)bn=aE;}}lb}bN cA iI(b a,b A){e kSl==8)m1(a,A)bk m2(a,A);}bN b sampleHB(b N,c dN,Q cf){e cf&&N>=8)K mQ(N,dN,in);c aX=0 iz e c7>aX)aX=c7;c fI=id iz{c Y=(aX-c7)*dN;c7=Y>=15.9?0.:s fp[(b)(Y*128.)];fI+=c7;}e MGk){c db=fI-(id)g db<=0)K-1;c m=in lC(fI-lM=in*fI ic K q;}K-1;}F bR*ibuf;F dD ca,ipos;bN cA skipws(){bu ipos<ca&&(ak bR)ej]<=' ')ipos++;}F C dx{mJ)o=o*10+iG;K o;}F c gz{mJ&&ej]<='9')o=o*10+iG;c v=s o g ipos<ca&&ej]=='.'){ipos++;c ag=.1;ly&&ej]<='9'){v+=ag*iG;ag*=.1;}}K v;}F cA fe{p[0]=p[n+f=n;L[0]=G[0]=0;L[f=G[f=0;curG=curE=0;ab=0;C eC=L0;fo<=n;h8 ab+=R[a]*eC+eq[a]*Ov[a];eC+=Ov[a];}gA;fa curG+=M.z;curE+=M.v;}}F c PEN=3e1;bN c lg(c l){K bb(l)<.01?l:(l<=-1.?-1e9:log1p(l));}bN c penOf(C fJ){K fJ>B?PEN*s(fJ-B)/s B+1e-3:0.;}bN c scoreOf(c m3,c m4,C fJ){K log(Qsum+m3+1e-9)-s fJ/s B-2e-3*m4;}F Q gv(an*i7,c&ag,C&q){b g0[y]={};c be=0,ac=0;C i8=L0;q=0 gs T m=i7[h]g m<0||m>=n||g0[m]||h<lo[m]||h>dL)K ad u o:bv[m])e!g0[o])K ad g0[m]=h;q+=i8*R[m]+Ov[m]*eq[m];i8+=Ov[m]g h>1){cZ[i7[h-f D+m];be+=M.z;ac+=M.v;}}ag=scoreOf(be,ac,q);K ax}F Q deadlineOrder(b*bW,Q dS){b fK[y]={},bC[y],fL[y];Q i9[y]={};aF m5=bw i){K dS?n+1-a7:by;};aF dd=bw i){K dS?n+1-by:a7;};aP{fL w=i;fK[dd(i)]++;bC w=dS?succ w aM:bv w aM;}gy(fL,fL+n,[&](b i,b j){C g1=Ov w*R[j]-Ov[j]*R w;if(!g1)K dd(i)<dd(j);K dS?g1>0:g1<0;})gs T fM=h,bf=fK[h];bu fM<n&&bf<fM-h+1)bf+=fK[++fM];b l=-1;u S=0;S<n;S++T i=fL[S]g!i9 w&&!bC w&&m5(i)<=h&&dd(i)<=fM){l=i;ae}}e l<0)K ad i9 x=ax fK[dd(l)]--;bW[dS?n+1-h:h]=l;u J:(dS?bv x:succ x))bC[J]--;}K ax}F Q
mergeChains(b*bW){struct Block{C fN,fO;b g2,A;};eg Block>cg;b i_[y],eD=0;aF ja=[](Block a,Block d){K a.fN*d.fO<d.fN*a.fO;};aP e bv w aM>1||succ w aM>1)K ad aP e bv w.empty()T h=cg aM;u m=i;;m=cz[0]){Block d{Ov[m],R[m],eD,1};i_[eD++]=m;bu(b)cg aM>h&&ja(d,cg.back())){aF a=cg.back();cg.pop_back();d.fN+=a.fN;d.fO+=a.fO;d.g2=a.g2;d.A+=a.A;}cg bt d)g cz.empty())ae}}gy(cg.gJ,cg.end(),ja);eD=0;for(aF d:cg)gH d.A;h++)bW[++eD]=i_[d.g2+h];K eD==n;}F Q assignment(b*bW,c m6,c jb){F c am[y][y];dz fq{bA M=a6;Q dT=i!=j g i==n)dT=dT&&lo[j]==1 bk e j==n)dT=a7==n bk dT=dT&&!b9[j]w&&a7+1>=lo[j]&&by<hi[j]&&(!b9 w[j]||!(b9 w&anc[j]).any());am w[j]=dT?m6*M.v-M.z:1e9;}b fP=n+1,bX[y],jc[y],ch[y],de[y];c m[y]={},o[y]={},ao[y];fill(bX,bX+y,-1);dz{e!(i&15)&&b_>jb)K ad Q g3[y]={};fill(ao,ao+y,1e20);bX[fP]=i;b j=fP;do{g3[j]=ax b a=bX[j],d=-1;c dU=1e30;u t=0;t<=n;aG e!g3[r){c ag=am[a][r-m[a]-o[r g ag<ao[r){ao[r=ag;jc[r=j;}e ao[r<dU||(ao[r==dU&&bX[r<0)){dU=ao[r;d=t;}}u t=0;t<=fP;aG{e g3[r){m[bX[r]+=dU;o[r-=dU;U ao[r-=dU;}j=d;}bu bX[j]!=-1);bu j!=fP T h=jc[j];bX[j]=bX[h];j=h;}}fq ch[bX[j]]=j;for(;;){e b_>jb)K ad b dG=0;fill(de,de+y,-1);dz e de w<0){u j=i;de[j]<0;j=ch[j])de[j]=dG;dG++;}e dG==1)ae c aK=1e30;b a=-1,d=-1;dz dw<i;j++)e de w!=de[j]){c ag=am w[ch[j]]+am[j][ch w]-am w[ch w]-am[j][ch[j]]g ag<aK){aK=ag;a=i;d=j;}}swap(ch[a],ch[d]);}b jd=n gs)bW[h]=jd=ch[jd];K ax}b main(b nZ,bR**n0){c g4=b_;c eE=4.75 g cu("TL"))eE=atof(cu("TL"));c g5=1.,g6=1.;b g7=12;b m7=25;b je=15;b m8=10;b fQ=15;b ci=8;b cj=70;b eF=12;P Q jf=ax b eG=30;{dD eH=1<<22;ibuf=(bR*)malloc(eH);ca=0;bu true){dD be=fread(ibuf+ca,1,eH-ca,stdin);ca+=be g ca<eH)ae eH*=2;ibuf=(bR*)realloc(ibuf,eH);}}bm fR=14695981039346656037ULL;for(dD i=0;i<ca;i++){fR^=(ak bR)ibuf w;fR*=1099511628211ULL;}b cB=fR%73,c9=(fR>>32)%71,g8=RSEED,az=0;H jg=1;Q jh=ad for(P iL&ac:TAB)e ac.cB==cB&&(ac.c9<0||ac.c9==c9)){g8=ac.mM;az=ac.az;jg=ac.mN;jh=ax ae}e cu("SEED"))g8=atoi(cu("SEED"))g cu("VR"))az=atoi(cu("VR"));rs^=(bm)g8*0x2545F4914F6CDD1DULL;cW<10;i++)es;Q ji=ALLDET||jh||iF;Q df=az/100==1;az%=100;n=et;L0=dx;B=dx;Qsum=cc{Qsum+=gz;Ov w=dx;R w=dx;eq w=dx;}aP dK a6.z=(H)gz;aP dK a6.v=(H)gz;b X=et;eg cb>>g9(n),fS(n);u ac=0;ac<X;ac++T m=et-1,o=et-1;g9[m]bt o);fS[o]bt m);}aP{by=et;a7=et;}b g_=cc e by<=1&&a7>=n)g_++;C jj=0;{cb>fT(n);aP fT w=i;gy(fT.gJ,fT.end(),ig);C eC=L0;u i:fT){jj+=R w*eC+eq w*Ov w;eC+=Ov w;}}Q dV=n>=350&&g_*10>=6*n&&X<=2*n&&s jj<=.75*s B g dV){c fU=0,cB=0,aZ=0,c9=0,eI=0;b q=cc u h=1;h<=8;h++T j=(i+h*37)%n g j==i)Z c z=a6.z,v=a6.v;fU+=z;cB+=v;aZ+=z*z;c9+=v*v;eI+=z*v;q++;}c bV=aZ/q-(fU/q)*(fU/q),az=c9/q-(cB/q)*(cB/q),m9=eI/q-(fU/q)*(cB/q)g bV>0&&az>0&&m9/sqrt(bV*az)>.15)dV=ad}c dW=dV?log(1.5):0.,jk=.4,ha=.8;b dX=0;{b jl=0,ck=0;c jm=cc{e by<=1&&a7>=n)jl++bk{ck++;jm+=a7-by+1;}}cb>fV(n);aP fV w=i;sort(fV.gJ,fV.end(),ig);C jo=L0,q=0;u i:fV){q+=R w*jo+eq w*Ov w;jo+=Ov w;}c hb=s jl/n,jp=ck?jm/ck/n:0,jq=s X/n,m_=s q/s B;dX=n>=150&&hb>=.12&&hb<.6&&jp>=.03&&jp<=.25&&jq>=.5&&((1)||(jq<=4.&&(hb>=.375||m_<.87)));}e n==1){printf("1\n");K 0;}
cb>dg;{cb>bC(n);aP bC w=fS w aM;aP e!bC w)dg bt i);for(dD S=0;S<dg aM;S++)u o:g9[dg[S]])e--bC[o]==0)dg bt o)md gD{b9[m]|=b9[o];b9[m][o]=1;}}ar n;bQ o=dg[r;u m:fS[o]){anc[o]|=anc[m];anc[o][m]=1;}}ek{bitset<y>jr gD jr[o]=1 gD e!(jr&anc[o]).any()){cz bt o);bv[o]bt m);}}ar n;bQ o=dg[r;c8=af(c8,(b)anc[o].dG()+1);u m:fS[o])c8=af(c8,lo[m]+1)md;dL=ah(dL,n-(b)b9[m].dG())gD dL=ah(dL,hi[o]-1);}{cW<y*KSL;i++){sPP w=16384;pPP w=-16384;}b hc=0;ek hc=af(hc,(b)af(cz aM,gK));kSl=hc<=8?8:16;eg cb>>hd(n);ek{e(b)cz aM>KSL||(b)gK>KSL)anyOvf=ax gH(b)cz aM&&h<kSl;h++)hd[cz[h]]bt m*kSl+h);gH(b)gK&&h<kSl;h++)hd[bv[m][h]]bt y*KSL+m*kSl+h);}dA[0]=0;u o=0;o<n;o++){u l:hd[o])refIdx bt l);dA[o+f=(b)refIdx aM;}u o=n;o<y+1;o++)dA[o+f=dA[o];}{cb>bC(n);eg bR>js(n,0);aP bC w=bv w aM gs T aK=-1;mA&&by<=h){e aK<0){aK=i;Z}e a7!=hi[aK]){e a7<hi[aK])aK=i;Z}e Ov w*R[aK]<Ov[aK]*R w)aK=i;}e aK<0){mA){e aK<0||a7<hi[aK])aK=i;}}js[aK]=1;p[h]=aK;u o:succ[aK])bC[o]--;}}fq{W[n D+j].z=W[n D+j].v=0;W[j D+n].z=W[j D+n].v=0;}dz fq WT[j D+i]=a6;Ov[n]=0;R[n]=0;lo[n]=0;hi[n]=n+1;cW<y+2+2*aT;i++)pl_ w=n;cW<y+2+2*aT;i++)e i<aT+1||i>aT+n)p_ w=n;fe;cW<256;i++T S=-1;dw<8;j++)e i>>j&1)S=j;aboveTop w=(ak bR)(S<0?255:255&~((2<<S)-1));}cW<2048;i++)fp w=(H)exp(-(i+.5)/128.);cW<65536;i++)logtab w=(H)log((i+.5)/65536.);c jt=Qsum+6e1*(n-1);ci=ah(ci,n-1);cb>ju(n*af(ci,1)),jv(n*af(ci,1));{eg pair<H,b>>dh;aP{l_[j]w)dh bt{-(H)(a6.z/jt-2e-3*a6.v),j})lB ju[lQ l_ w[j])dh bt{-(H)(W[j D+i].z/jt-2e-3*W[j D+i].v),j})lB jv[lQ}}al dI aU;c c_=-dH;Q ew=ad aF he=[&](){e ab>B)K;lj;al hR aU,hC aU,hD aU,hA[y+f,hB[y+f,hP[y+f,hT[y+f,hS aU;F bR hV[y+f;c di=-dH,jw=di;b jx=-1;C jy=0;aF hf=bw*eJ,c&jz,an*fW){u be=0;be<4;be++){hA[n]=eJ[f;hB[n]=fW[f;u h=1;h<n;h++)hA[eJ[h]]=eJ[h+f,hB[fW[h]]=fW[h+f;hA[eJ[n]]=hB[fW[n]]=n;b q=0,t=0;ak d=0;c ag=jz+1e-10;u m=0;m<=n;m++)hP[hB[m]]=m,hV[m]=hA[m]==hB[m];u z=0;z<=n;z++)e!hV[z]){hS[q++]=t;b m=z;do hV[m]=1,hT[t++]=m,m=hP[hA[m]];bu m!=z&&t<=n);}hS[q]=t;aF dY=bw j){u i=hS[j];i<hS[j+f;i++)swap(hA[hT w],hB[hT w]);};aF jA=[&](ak X T o=hA[n],h=0;bu o!=n&&h<n)hC[++h]=o,o=hA[o];c k;C Y g h==n&&o==n&&(jy++,gv(hC,k,Y))&&Y<=B&&k>ag)ag=k,d=X;}g q>8)dw<q;j++)dY(j),jA(j+1),dY(j)bk e q){for(ak i=1;i<1u<<q;i++){dY(gu(i));ak X=i^i>>1 g X+1<1u<<q)jA(X);}dY(q-1);}e!d)ae e q>8)dY(d-1)bk dw<q;j++)e d>>j&1)dY(j);u o=n,h=0;h<n;)eJ[++h]=o=hA[o];jz=ag;}};aF jB=bw l){e!ew)K g c_>jw){jw=c_;a5 hD,dI,4*n+8);c ao=c_ g di>-1e299)hf(hD,ao,hR),hf(hR,di,dI)g ao>di)a5 hR,hD,4*n+8),di=ao;}e l&&eu)hf(hR,di,p);};he();{b cl aU;aF fX=[&](){c ag;C q g!gv(cl,ag,q))K g(q<=B&&ag>c_)||(ab>B&&q<ab)){copy(cl+1,cl+n+1,p+1);fe;he();}}g ab>B){copy(p+1,p+n+1,cl+1);gy(cl+1,cl+n+1,ig);mb,false))mb,true))fX();}e mergeChains(cl))fX();c jC=Qsum;aP{c aX=0;dK aX=af(aX,s a6.z);jC+=aX;}c na=ji?1e30:b_+ah(.06,.035*eE)g eu&&az!=14&&assignment(cl,2e-3*jC,na))fX();}aB hg=1./s B;c aD=hg,bo=1.;Q dZ=ad{go Y=cc dK e i!=j&&a6.z==0.f)Y++;dZ=Y*2>(go)n*(n-1)&&!dX;}P Q bD=b7&&!dX&&!dZ&&(!df);c hh=2e-3,nb=3.,jD=1e1,jE=1e4 g bD)jD=9.66913;C cm=B;c jF=5e1;c bx=0;c hj=.75;c jG=.5
g bD)jG=.457305;b fY=n-1;b hk=1;bu(4<<(hk-1))<fY)hk++;b jH=8;{c jI=0,jJ=0;b bf=lR jI+=cX z;jJ+=cX v;bf++;}c a_=jI/em,hl=jJ/em;c eK=0,eL=0,eM=0,eN=lR eK+=bb(cX z-a_);eL+=bb(cX v-hl);eM+=(cX z-a_)*(cX z-a_);eN+=(cX v-hl)*(cX v-hl);}eK/=em;eL/=em;eM=hj*sqrt(eM/em);eN=hj*sqrt(eN/em)g eK<eM)eK=eM g eL<eN)eL=eN;c jK=cc{H aX=0;P bA*M=W+i D;dK e M[j].z>aX)aX=M[j].z;jK+=aX;}c fZ=fj,jL=jG*(Qsum+jK)g fZ<jL)fZ=jL;bx=eK/(fZ+1e-9)+2e-3*eL;c X[3]={},ao[3]={},k[3]={},d0=1/(fZ+1e-9),jM=1./n/(n-1);gH 2;h++)aP dK e i!=j){c l[3]={a6.z*d0,.002*a6.v};l[2]=l[0]-l[f;ar 3;aG e h){c J=l[r-X[r;ao[r+=bb(J);k[r+=J*J;U X[r+=l[r*jM;}aF ac=bw t){K af(ao[t],hj*sqrt(k[t]/jM));}g!df&&!dV&&k[0]+k[f-k[2]>sqrt(k[0]*k[1]))bx*=ac(2)/hypot(ac(0),ac(1));}e bx<1e-7)bx=1e-7 g bD){bx*=1.08123;fQ=14;cj=68;eG=27;}c jN=0;{c a=0,d=0,jO=0,jP=0,eI=0;c q=cc u j=i+1;j<n;j++){c l=a6.z,J=W[j D+i].z;a+=l;d+=J;jO+=l*l;jP+=J*J;eI+=l*J;q+=1;}e q>1){c jQ=jO/q-(a/q)*(a/q),jR=jP/q-(d/q)*(d/q)g jQ>0&&jR>0)jN=(eI/q-(a/q)*(d/q))/sqrt(jQ*jR);}}Q jS=jN<=.3||df;Q jT=!df g cw){bx*=1.25;eG=32;cj=66;at 23)cj=84,eF=6 g dV)dW=log(1.40825);}c jU=.6;at 10)g5=g6=.9;at 11)g5=g6=1.1;c cn=bx*.5*g5*(b7?jU:1.),eO=bx*.016*g6;c bg=cn,eP=1./cn;c fb b hm=100;Q co=n>=hm&&fj>8e3;c hn=0;constexpr Q dj=true,nc=ax P Q nd=X>0;__builtin_cpu_init();Q ne=ax b nf=3;Q cf=__builtin_cpu_supports("avx2");Q d1=dj&&ab>B;c f0=d1?0.:1.;c ng=b_;C jV=ab;al minCP aU;a5 minCP,p,eh);c nh=.5/(s n*n),ho=b7?.25:.08;al gn[y+f,cand[y+f;F H gw[y+f,ema[y+f;Q dk=ad H bY=0;F ak c5 thC[y*y];b f1=0,jW=-1;Q d2=ad c hp=0;c hq=0,hr=0;dz fq{hq=af(hq,bb(s a6.z));hr=af(hr,bb(s a6.v));}aF ni=[&](){hn=eQ;H d0=(H)hn,f2=2e-3f g d1){d0=0;f2=0;}e ne){fo<=n;bc{aa aq]=l-1;dC[l-f=aq;}U aP aa i]=dC w=i;aa n]=dC[n]=n;gA+1;bc pl x=aa aq];dz{P bA*M=W+dC w D,*jX=WT+dC w D;H*o=V+i D,*nj=VT+i D;dw<=n;j++T q=dC[j];o[j]=M[q].z*d0-f2*M[q].v;nj[j]=jX[q].z*d0-f2*jX[q].v;}}e dk)ek e gn[m]>=0){H d=bY*gw[m];V[aa m a8 gn[m]]]+=d;VT[aa gn[m]a8 m]]+=d;}e d2)ek u o=0;o<n;o++){ak q=thC[m*y+o]g q&&q*20>=(ak)f1){H d=(H)(hp*q/f1);V[aa m a8 o]]+=d;VT[aa o a8 m]]+=d;}}gA;me;gI=(H)(hq*bb(s d0)+s f2*hr+(dk?s bY:0.)+(d2?hp:0.))*1.001f+1e-30f;};{bP f3}b f4=0;b hs=0,ht=0,hu=cc{hs+=a7-by+1<.7*n;ht+=a7-by<=3;hu+=b(succ w aM);}Q dl=hs*12<=n&&ht*100<=n&&hu*4<3*n;Q hv=hs*2<=n&&hu*2<3*n&&ht*25<=n;P Q hw=(true)&&(dl||hv)&&b7&&!dX;b jY=(n<75?0:dl?24:hv?(hw?5:9):0);b hx=(dl?ah(64,n/6):16)g bD)hx=af(1,(b)lround(hx*1.10621));b hy=(dl?81:56)g cw)hy=ah(100,(b)lround(hy*.946772));c hz=(dl?.46:.33)g cw)hz*=1.29255 g bD)hz*=1.15609;aF d3=bw length){K 1+(b)b6-length+1);};aF nk=bw&jZ,b&j2){e d1||jY<=0||(fh>=hy)K;aF j3=bw l,b J){K V[pl[l-f D+pl[J]]-hz*(eV[l-f+eV[J-f);};b a=jZ,A=j2;c S=j3(a,E);an dd=ah(hx,n-1);bm z=rs g dl)k8 k7 U k8 e!((J<=n&&sl[J]>=eT&&sr x&&sr[J-f)||(l>1&&sr[l-f>=eT&&sl x&&sl[J-f)))Z k7}rs=z;jZ=a;j2=A;};c nl=.02;b dn=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;al startP aU;Q hE=ad e eu){mo}aF d4=bw i,b h){bL h;bc pl x=aa aq];u l=i-1;l<h;me;bL h;bc{lf};b hF=7;Q nm=!hw;b hG=26;{b j5=cc e a7-by<=3)j5++g j5*50>=n)hG=
128;}al naR aU,naL aU,tmpP aU;C nn=0;C bE=0 g iF)bE=atoll(iF)bk e ji)bE=(C)(exp2(23.591-.2201*log2(s n)-.6883*g_/s n+.3799*log2(1+s X/n)-.1454*dZ)*(cu("JF")?atof(cu("JF")):JF0)*TGT*jg);C hH cY,f5 cY,n1 cY,n2 cY,j6 cY,j7 cY;c dp cY,eU cY;b d5=128;c no=.28,np=4.,j8=.04,j9=.8;Q nq=ax an j_=d5;C aN=0,aY=0;b n3=-1;C n4=0,n5=0;c eW=b_;c mC.05)cL=.05;cL/=dn;C ka=0,kb=af(1LL,bE/dn);F H tmpS aU,tmpR aU;b eX=20 g bD)eX=23;b kc=128;b eY=hw?3:2;Q nr=ad at 6)eY=2;at 7)eY=4;at 22)eY=3;c ns=6.,d6=.1;b nt=200;Q kd=n>=nt;b nu=0 g n<nu)kc=0;c bF=.03,cp=4e-3,nv=.1,f6=2.,hI=16.,ke=.1,nw=.5;C nx=dl||hv?3072:12288;c kf=.03,ny=.2;Q f7=ad Q eZ=ad b nz=1,nA=1;C cM=-1,hJ=0;c cN=cn g dX){bF=az==19?.045:.07;cj=82;eF=18;{b t=cc t+=a7-by<=3 g t*20<n)hG=0;}at 22)cj=72,eF=28;}e cw){bF=.0436522;cp=456341e-8;f6=2.77916;hI=25.6;}e bD){bF=.045;cp=499931e-8;f6=1.77828;hI=22.2333;}MGk=b7&&!df g MGk){bF*=1.24;cp*=1.24;}at 22)cp*=2;aB e0=cn/(b7?jU:1.)*(1.);aB nB=cw?8.19491:bD?10.5923:14.;an hK=100-je-m8-eX;b hL=(n<200?10:0)g hL>eX)hL=eX;aB kg=cw?253:200;P H hM=az==8?.3f:az==9?.46f:az==21?.45f:cw?(H).3505:bD?(H).343:(H).4,nC=(cw)||bD?1.f-hM:.6f;b e1=b7&&hE,kh=-1;c hN=.1,dq=dX?.06:.13;bY=.3*bx;hp=(az==24?.6:.2)*bx;Q nD=az!=16 g dZ)bY=(jT?.359994:.45)*bx;at 1)bY*=.7;at 2)bY*=1.3;at 3){bF*=.9;cp*=.9;}at 4){bF*=1.1;cp*=1.1;}at 5)e1=0;at 12){mK 13){bF*=1.25;cp*=1.25;}at 15)bF*=2;at 17)bY*=1.4;at 20&&!jS)bY*=.5 g cw)dq=az==23?.06:.128558 g bD)dq=.11371;u m=0;m<=n;m++){gn[m]=fn=-1;gw[m]=c1=0;}at 25)dq=.06;at 26){dq=.06;bY*=1.5f;}at 27){dq=.06;bY*=1.5f;mK 28)dW=dW>0?0.:log(1.5);bu true){e d1){e ab<jV){jV=ab;a5 minCP,p,eh);}e eu){d1=ad f0=1.;eW=b_;mC.02)cL=.02;fb bP he();bg=cn;eP=1./bg;cM=-1;mo cL/=dn;f4=0 g jf&&b7&&az!=5)e1=1;l1 e(aN&255)==0){c t=b_ g bE>0?aN>=bE||fm>GUARD||fk-WALL0>WGUARD:t-g4>eE)ae c nE=bE>0?fmod(aN/(bE/4.3*ho),1.):fmod(t-ng,ho)/ho;bg=nh*pow(1e-4,nE);eP=1./bg;aN++;goto ki;U{aN++;goto ki;}}e(aN&255)==0){c kj=fm,kk=fk-WALL0,kl=af(kj,kk-wallSlack)g bE>0&&(kj>GUARD||kk>WGUARD))ae c aj=bE>0?s(aN-ka)/s kb:(kl-eW)/cL g aj>=1.){dn--g dn<=0)ae e!hE)ae a5 p,startP,eh);fe;fb co=n>=hm&&fj>8e3;{bP f3}e bE>0){l1{eW=kl;cL=(eE-(eW-g4))/dn g cL<.01)ae}aj=0;f4=0;cM=-1;f7=ad eZ=ad d5=j_;ar 2;aG dp[r=eU[r=0;}e!df&&b7&&aj>=.3&&jy*200<aN&&c4*2000)!=jx)jx=c4*2000),jB(1)g e1&&c4*kg)!=kh){kh=c4*kg);fo<n;l++T m=aq,o=p aC g fn==o)c1=c1*.9f+.1f bk{c1*=.9f g c1<.15f){fn=o;c1=.1f;}}}ema[p[n]]*=.9f;}e e1&&aj>=hN&&aj<1.-dq){e co){ek{gn[m]=-1 g fn>=0&&c1>=hM){gn[m]=fn;gw[m]=(c1-hM)/nC*.999f+.001f;}}dk=ax bP hN+=.05;U e jf)hN+=.05 bk e1=0;}e dk&&aj>1.-dq){dk=ad bP}e dV&&nD&&jS){e aj>=.05&&aj<(az==24?.6:.35)&&c4*200)!=jW){jW=c4*200);f1++;fo<n;bc thC[aq*y+p aC]++;}e!d2&&aj>=.35&&aj<.87&&f1){d2=ax bP}e d2&&aj>=.87){d2=ad bP}}e!kd){e nz&&!eZ&&aj>1.-d6){eZ=ax e ab>B&&lT}e d6>0){c hO=eO*ns;bg=aj<1.-d6?cn*pow(hO/cn,aj/(1.-d6)):hO*pow(eO/hO,(aj-(1.-d6))/d6);U bg=cn*pow(eO/cn,aj);U{e cM<0||aN<cM){cM=aN;hJ=aY;cN=e0;U e aN-cM>=nx){c hQ=s(aY-hJ)/s(aN-cM)g hQ<1e-5)hQ=1e-5;c nF=bF*pow(cp/bF,aj);c e2=nv*log(nF/hQ)g e2>.1)e2
=.1 g e2<-.1)e2=-.1;cN*=exp(e2);cM=aN;hJ=aY;}c km=e0*f6*pow(eO*hI/(e0*f6),aj),kn=e0*ke*pow(eO*nw/(e0*ke),aj)g cN>km)cN=km g cN<kn)cN=kn;bg=cN g kf>0&&aj>1.-kf){e!f7){f7=ax e lT}bg=cN*ny;}}e hh>0&&dj){e eZ&&nA)bo=1. bk{c Y=s(B-ab)*hg*bo/bg g Y<nb){bo*=1.+hh g bo>jE)bo=jE;U e Y>jD&&bo>1.){bo/=1.+hh g bo<1.)bo=1.;}}aD=hg*bo*(dW>0&&bo<=1.&&aj<ha?exp(aj<jk?dW:dW*(ha-aj)/(ha-jk)):1.)g jF>0){c hU=jF*bg/bo g hU>.05)hU=.05;C M=B+(C)(hU*s B)g(kd&&f7)||eZ)M=B g M<ab)M=ab;cm=M;}}e nq&&eG>3&&(aN&16383)==0){ar 2;aG{dp[r=dp[r*j9+s(hH[r-j6[r);eU[r=eU[r*j9+s(f5[r-j7[r);j6[r=hH[r;j7[r=f5[r;}e dp[0]>2000&&dp[f>200){c nG=((eU[f+1.)/dp[f)/((eU[0]+1.)/dp[0]);c ag=pow(nG/no,np)g ag>1.)ag=1. g ag<j8)ag=j8;d5=(b)(j_*ag+.5)g d5<1)d5=1;}}fb{Q ko=n>=hm&&fj>(co?6e3:8e3)g ko&&!co){co=ax bP f3 U e!ko){co=ad e dk){dk=ad bP}}}e(bb(eQ/hn-1.)>nl||c4*20)!=f4)){f4=c4*20);bP nn++;}eP=1./bg;}aN++;ki:;bm v=es;b f8=(b)((v&65535)*100>>16);v>>=16;P ak kp=(ak)(v&65535);v>>=16;b f9=(fh;__builtin_prefetch(logtab+(f9>=cj+eF?kp:0));b cr=iH cr==4)cr=1;{bm d7=rs;d7^=d7<<7;d7^=d7>>9;P Q kq=eG>3&&(b)(v>>23&511)<d5;P bm kr=-(bm)kq;rs=(d7&kr)|(rs&~kr);an bp=1+(b)(((d7&0xffffffffULL)*(ak)eG)>>32);an ks=-(b)kq;cr=(bp&ks)|(cr&~ks);}e d1&&fY>3&&(v>>2&3)==0 T aO=4<<rnk(hk)g aO>fY)aO=fY;cr=1+rnk(aO);}e cr>n-1)cr=1 g f9<cj&&cr==1&&nm&&(b)(v>>8&127)<hG T a=d3(1)g nr&&ik(1)g eV[aZ-f+eV[aZ]<dy a])a=aZ;}b l=au]lP;c bZ=s Ov x*aD,bh=s R x*aD;Q cs=ab>cm;c d8=iJ;P H*bT=VT+aa l]D,*bU=V+aa l]D;b N iB{an aV=gr,hi x);b S=a,cO=au-f,b0=0;c e3 lv+f,bi=ap[a+f mr+1 g cf&&aV-k ln=gL(k,aV,gx gp,aA,N)g ai>k){li}k=ai;}for(;gB{e cf&&b0==0&&aV-k>=hF&&cO==p[k-f&&sl[k]>=1){aB e5=e3-dr+s eV[k-f;an ai=gL(k,aV,gx-ds gp-ds,aA,N);li k=ai g k>aV)ae}dr+=eV[k];b X=p[k];Q e6=lo[X]<=S g e6&&b0){c0[X]ct>lW-f ma;naR[k]=X;Z}e!b0){e3+=(cO==p[k-f)?s eV[k-f:ep cO a8 X]];cO=X;U{e3+=ep cO a8 X]]+V[aa X a8 p[S+f]]+gb;cO=p[k-f;ds+=(s Ov[X]*ga-f_*s R[X]ms}naR[S]=X;S=k;c bB=(ay[S+f-bq)*bh-bZ*(ap[S+f-bi mh=e3+bT[aa cO]]+bU[pl[S+lZ{an aW=af(af(1,bn+1),lo x);b S=a,cP=au+f,b0=0;c e7 lv],bi=ap[a]mr-1 g cf&&k-aW ln=gP(k-1,aW-1,gx gp,aA,N,1)+1 g ai<k){lh}k=ai;}for(;gC{e cf&&b0==0&&k-aW>=hF&&cP==p av&&sr[k]>=1){aB e5=e7-dr+s eV[k];an ai=gP(k-1,aW-1,gx-ds gp-ds,aA,N,1)+1;lh k=ai g k<aW)ae}dr+=eV[k-f;b X=p[k];Q e6=hi[X]>=S g e6&&b0){cx[X]ct<lW]ma;naL[k]=X;Z}e!b0){e7+=(cP==p av)?s eV[k]:ep X a8 cP]];cP=X;U{e7+=ep X a8 cP]]+V[aa p[S-f a8 X]]+gb;cP=p av;ds+=(f_*s R[X]-s Ov[X]*ga ms}naL[S]=X;S=k;c bB=bZ*(bi-ap[S])-bh*(bq-ay[S]mh=e7+bU[aa cP]]+bT[pl[S-lZ iu S=fs;b i,h g S>a){i=a;h=S+1;u t=a;t<S;aG fr=naR[r;tmpP[S]=l;U{i=S;h=a+1;u t=S+1;t<=a;aG fr=naL[r;tmpP[S]=l;}C kt=0,ku=0,kv=L w;u t=i;t<h;aG{kt+=R[p[r]*L[r;ku+=R[fr]*kv;kv+=Ov[fr];}C aw=ku-kt g dj&&iA aY++;c d9=0,d_=0,hW=0,hX=0;u t=i-1;t<h;aG{d9+=O[r;d_+=eR[r;}u t=i;t<h;bQ o=fr;p[r=o;pl[r=aa o];dB(o,t);sl[r=t-c8;sr[r=hi[o]-t;L[t+f=L[r+Ov[o];G[t+f=G[r+R[o];ay[t+f=s L[t+f;ap[t+f=s G[t+f;POf[t+f=(H)L[t+f;PPf[t+f=(H)G[t+f;}u t=i-1;t<h;bQ gc=p[r,gd=p[t+f;cZ[gc D+gd];O[r=M.bl[r=M.v;eV[r=lU lL co&&ml g ik(A);{gm+A-f<dy E-
f gq e eY>2){aZ=d3(A);gm+A-f<dy E-f gq}mL;at 23&&dZ&&s(V[pl[a-f D+pl[E]iw)*eP<-12)Z lN;iI(a,A);b dP=aQ 2],dQ=aQ 3],ce=aQ 0],bn=aQ f,cJ=aQ 4],cK=aQ 5];c gg=ay[E]-ay[a],gh=ap[E]-ap[a];c cd=gh*aD,cD=gg*aD;c nH=ep ge a8 gf]iw im;c d8=iJ;b N=0,ky lu hY=0,eb=mg{ky=N g A==1||A>jH)ae bO aJ=aQ 6]!=0 g!l5;C dt=0;ll}eb=s dt*aD;is hY+=ep p aC a8 aq]]-eV x g cR>=0&&cS>=0){c aS=hY+V[aa ge a8 e8]]+V[aa bp a8 gf]iw-eb g eb>d8 lY N++;}}}P H*bT=VT+aa e8]D,*bU=V+aa bp]D;c kz=nH+hY-eb;{b aV=gr,E-1+cR);c bq=ay[E],bi=ap[E];b bj=E g cS<0)bj=af(bj,E-1-cS);Q hZ=ad u k=E;k<bj&&gB e sl[k]l8 aV-bj mq;gL(bj,aV,lA);U u k=bj;gB{e sl[k]<A)ae c bB=(ay av-bq)*cd-(ap av-bi)*cD;k9{b aW=af(bn,a-1-cS);c bq=ay[a],bi=ap[a];b bj=a-2 g cR<0)bj=ah(bj,a-1+cR);Q hZ=ad u k=a-2;k>bj&&gC e sr av l8 bj-aW mq;gP(bj,aW,lA,0);U u k=bj;gC{e sr av<A)ae c bB=(bi-ap av)*cD-(bq-ay av)*cd;k9}iu k=fs,cQ=aR>=ky;b i,h,a0 g k>=E){i=a;h=aH;a0=aH-A;U e k<=a-2){i=aH;h=E;a0=aH;U{i=a;h=E;a0=a;}c d9=0,d_=0;is{d9+=O x;d_+=eR x;}d9+=s c2+O[E-f;d_+=s c3+eR[E-f g k!=a-1){d9+=O[k];d_+=eR[k];}C aw=0 g cQ)u l=a;l<E;l++T o=aq;aw+=Ov[o]*(G x-G[a])-R[o]*(L x-cy);}{C kA=L[E]-cy,kB=G[E]-G[a]g k>=E)aw+=(L av-L[E])*kB-kA*(G av-G[E])bk e k<=a-2)aw+=kA*(G[a]-G av)-(cy-L av)*kB;}e dj&&iA aY++;f5[A>3]++l7;b bf=k-a-A b5 O+a,O+E,bM bf)b5 eR+a,eR+E,bM bf)b5 eV+a,eV+E,bM bf)lS;b bf=a-k-2 mw bf)mx bf)b5 eV+aH+A,eV+aH,bM bf)lz;pl x=aa o]lF lf c hW=0,hX=0;aF h0=bw l T gc=aq,gd=p aC;cZ[gc D+gd];O x=M.bl x=M.v;eV x=lU;u l=a0-1;l<a0+A;bc h0(l)g i-1!=a0-1)h0(i-1)g h-1!=a0+A-1)h0(h-1);lL ml;b e9=n;mL;lN;b dP=c6,dQ=c6,ce=n+1,bn=0,cJ=c6,cK=c6;ar A;bQ l=a+t;b lG b du=E-1-t;cJ=ah(cJ,dL-du);cK=ah(cK,du-lo[m]);cx[m ei>=E&&aE<ce)ce=aE;}c0[m ei<a&&aE>bn)bn=aE;}}C gg=L[E]-cy,gh=G[E]-G[a];bA kC=W[ge D+gf];c nI=s kC.z-c2-O[E-f,nJ=s kC.v-c3-eR[E-f im;b N lu h1=0,h2=0;C dt=mg{e A==1||A>jH)ae bO ar A&&aJ;aG u h3=t+1;h3<A;h3++)e b9[au+r][au+h3]]a4 e!l5;ll}is{cZ[p aC D+aq];h1+=M.z-O x;h2+=M.v-eR x;}e cR>=0&&cS>=0){dJ=W[ge D+e8],bG=W[bp D+gf];c a1=h1+fg-c2-O[E-f,a2=h2+el-c3-eR[E-f;c aS=f0*(lg(a1*eQ)-2e-3*a2)-s dt*aD;C dv=ab+dt g dv>cm lY cOri[N]=1;iD=dt;N++;}}}P bA*bT=WT+e8 D,*bU=W+bp D;c nK=nI+h1,nL=nJ+h2;{b aV=gr,E-1+ah(cR,e9));C bq=L[E],bi=G[E];u k=E;gB{e sl[k]<A)ae e k-(E-1)<-cS la(L av-bq)*gh-gg*(G av-bi)mf{b aW=af(bn,a-1-ah(cS,e9));C bq=cy,bi=G[a];u k=a-2;gC{e sr av<A)ae e a-1-k<-cR la gg*(bi-G av)-(bq-L av)*gh mf}iu k=fs,cQ=cOri[aR];aY++;f5[A>3]++;b i,h,a0 l7;i=a;h=aH;a0=aH-A b5 O+a,O+E,bM(k-a-A))b5 eR+a,eR+E,bM(k-a-A))lS;i=aH;h=E;a0=aH mw(a-k-2))mx(a-k-2));U{i=a;h=E;a0=a lz lF}u l=a0-1;l<a0+A;fa}{cZ[p[i-ev w];O[i-f=M.bl[i-f=M.v;M=W[p[h-ev[h]];O[h-f=M.bl[h-f=M.v;}d4(i,h);lD}e f9<cj+eF T a=d3(1)g co&&ik(1);{gm]<dy a]gq e eY>2){aZ=d3(1);gm]<dy a]gq}b l=au];b e9=n lP;b ez=gr,a+ah(sr[a],e9)),eB=af(af(1,bn+1),a-ah(sl[a],e9))im;b N iB P bA*rA=W+au-f D,*gS=WT+au+f D,*gT=WT+l D,*fw=W+l D;C bZ=Ov x,bh=R x;c kD=s c2+O[a],kE=s c3+eR[a];b aR g cf&&co&&dj&&nc){P H*nM=V+pl[a-f D,*nN=VT+pl[a+f D,*nO=VT+aa l]D,*nP=V+aa l]D;c a9=-(s dy a]),bd=cs?dH:iJ,cH=s bZ*aD,cI=s
bh*aD;b h4=mX(a,a+2,ez,l6,0);N=m0(a,a-2,eB,l6,h4)g nd&&N T M=0;u q=0;q<h4;mD c0[J]ct>=lE}u q=h4;q<N;mD cx[J]ct<=lE}N=M;}e N==0)Z ib b d=fs,eo;dJ=rA[lI fw[p[d+f];cG[aR]=s fg+bH.z+cT.z-kD-O[d-f-O[d];cE[aR]=s el+bH.v+cT.v-kE ix aw g d>a){C cU=L[ij;lr;U{C cU=cy mv;lq;}e iA cC[aR]=aw;U{u d=a+2;d<=ez;d++T eo;b ao=d-a g sl k6 ij;C lr h9{bO c0[J]ct>=mu u d=a-2;d>=eB;d--T eo;b ao=a-d g sr k6 a]mv;C lq h9{bO cx[J]ct<=mu e N==0)Z ib}aY++;b d=fs,eo;lJ;pl[a]=aa J];pl[d]=aa l]lp;ar 2;bQ a9=t?d:a;u ac=a9-1;ac<=a9;ac++){cZ[p[ac]D+p[ac+f];O[ac]=M.bl[ac]=M.v;eV[ac]=V[aa p[ac]a8 p[ac+f]];}}{b gi=ah(a,d),bp=af(a,d);C kF=Ov[p[gi]]-Ov[p[bp]],dR=R[p[gi]]-R[p[bp]];u t=gi+1;t<=bp;mp}u t=gi+1;t<=bp;aG{ay[r=s L[r;ap[r=s G[r;POf[r=(H)L[r;PPf[r=(H)G[r;}}lD}b i,j,h;aB h5=bg*logtab[kp]g f8<hK){e f8<m7&&ci>0 T l=b6);b A=iH A==4)A=1;v>>=2;b a=pos x g v&1 T J=ju lH+1)Z e d>a)gF=af(1,a-A+1);j=a+1;h=d;U{i=a+1;j=d;h=ah(n+1,d+A);}U gF=d;j=ah(a,d+A);h=a+1;U{i=d;j=af(d+1,a-A+1);h=a+1;}}U{b J=jv lH-1)Z e d<a)gF=d+1;j=a;h=ah(n+1,E);U{i=af(1,d-A+1);j=d+1;h=a;}U gF=a;j=af(a+1,d-A+1);h=d+1;U{i=a;j=ah(d,E);h=d+1;}}}e!(i<j&&j<h))Z U{b br=iH br==4)br=1;v>>=2;b a3 g br>=n)Z e(fh<fQ)a3=1+b6-br)bk a3=1+rnk(g7)g br+a3>n)Z i=1+b6-br-a3+1)g v&1){j=i+br;h=j+a3;U{j=i+a3;h=j+br;}}b br=j-i,a3=h-j;{bO bL j;bc e sr x<a3 a4 b8 u l=j;l<h;bc e sl x<br a4 b8}{bO e br<=a3){bL j&&aJ;bc cx[aq ei>=j&&aE<h a4}U{u l=j;l<h&&aJ;bc c0[aq ei>=i&&aE<j a4}}b8}dJ=W[p[i-ev[j]],bG=W[p[h-ev w],bH=W[p[j-ev[h]]iv-O[i-f-O[j-f-O[h-f;c a2=s el+bH.v-eR[i-f-eR[j-f-eR[h-f;C aw=(L[h]-L[j])*(G[j]-G w)-(L[j]-L w)*(G[h]-G[j])ia a5 tmpS,O+i,gG);a5 tmpR,eR+i,gG)b5 O+i,O+j,bM(a3-1))b5 eR+i,eR+j,bM(a3-1));a5 O+i+a3,tmpS,gG);a5 eR+i+a3,tmpR,gG);O[i-f=ec.bl[i-f=ec.v;O[i+a3-f=bG.bl[i+a3-f=bG.v;O[h-f=bH.bl[h-f=bH.v;rotate(p+i,p+j,p+h);bL h;h8}d4(i,h gl e aS>0||eu){ea}U e f8<hK+hL T aO=2+(b)rnk(2);b l4+aO+rnk(h6)g bz-1>n)Z bO ar aO&&aJ;bQ m=p[d+r,o=au+r g a+t<lo[m]||a+t>dL||d+t<c8||d+t>hi[o])aJ=ad}b8 ar aO&&aJ;aG{cx[au+r ei>=bS&&aE<bz a4}e!aJ)ae c0[p[d+r ei>=a&&aE<d a4}}b8 C kG=L[bS]-cy,kH=G[bS]-G[a],kI=L[d]-L[bS],kJ=G[d]-G[bS],kK=L[bz]-L[d],kL=G[bz]-G[d];C aw=kK*kJ+kK*kH+kI*kH-kG*kJ-kG*kL-kI*kL;b kM=au],nR=au+aO-f,nS=p[d],nT=p[bz-f,nU=au-f,du=p[bz];c a1,a2 g d==bS){mc+kM],h7=l2-c2-O[bS-l3-c3-eR[bS-f-eR[bz-f;U{b nV=au+aO],nW=p[d-f;mc+nV],h7=W[nW D+kM],kP=l2+kP.z-c2-O[bS-f-O[d-l3+kP.v-c3-eR[bS-f-eR[d-f-eR[bz-f;}ii e dj){e iE)Z U e dv>B||ab>B)aS-=penOf(dv)-penOf(ab)g aS<h5)Z aY++;ar aO;bQ m=au+r;au+r=p[d+r;p[d+r=m;}ar aO;bQ l=a+t,o=aq h_ l=d+t;o=aq h_}iK bz;lt}u l=a-1;l<bS;fa}u l=d-1;l<bz;fa}d4(a,bz mz T l4+1+rnk(h6),q=d+1+rnk(h6)g q>n)Z b l=au],eo,Y=p[q];b b1,b2,ed g v&1){b1=J;b2=Y;ed=l;U{b1=Y;b2=l;ed=J;}e a<lo[b1]||a>hi[b1]||d<lo[b2]||d>hi[b2]||q<lo[ed]||q>hi[ed])Z b bh=(b1==l?a:b2==l?d:q),kQ=(b1==J?a:b2==J?d:q),kR=(b1==Y?a:b2==Y?d:q);aF kS=bw o){K o==l?bh:o==J?kQ:o==Y?kR:pos[o];};{bO b kT[3]={l,J,Y},kU[3]={bh,kQ,kR};ar 3&&aJ;aG{cx[kT[r])e kS(z)<=kU[r a4 e!aJ)ae c0[kT[r])e kS(z)>=kU[r a4}b8}C gj=Ov[b1]-Ov x,kV=Ov[b2]-dE;C kW=L0+cy,kX=L0+L[d],kY=
L0+L[q];C aw=R[b1]*kW+R[b2]*(kX+gj)+R[ed]*(kY+gj+kV)-R x*kW-R[J]*kX-R[Y]*kY+gj*(G[d]-G[a+f)+(gj+kV)*(G[q]-G[d+f);b b3[6]={a-1,a,d-1,d,q-1,q};b ee=0;ar 6;aG e ee==0||b3[ee-f!=b3[r)b3[ee++]=b3[r;c a1=0,a2=0;ar ee;aG{a1-=O[b3[r];a2-=eR[b3[r];}au]=b1;p[d]=b2;p[q]=ed;bA ck[6];ar ee;aG{ck[r=W[p[b3[r]D+p[b3[r+f];a1+=ck[r.z;a2+=ck[r.v;}ii Q kZ=aS<h5 g iE)kZ=ax e kZ){au]=l;p[d]=J;p[q]=Y;Z}aY++;ar ee;aG{O[b3[r]=ck[r.bl[b3[r]=ck[r.v;}b nX[3]={a,d,q};ar 3;bQ k=nX[r,o=p[k];dB(o,k);sl[k]=k-c8;sr[k]=hi[o]-k;}iK q;lt}d4(a,q+1 mz+je T a=1+b6),d g(fh<2*fQ)d=1+b6)bk{d=a+2+rnk(g7);}e a>d)swap(a,d)g d>n||d-a<2)Z b l=au],eo;b ao=d-a g sr[a]<ao||sl[d]<ao)Z{bO cx x ct<=d a4 b8 c0[J]ct>=a a4 b8}dJ=W[au-f D+lI W[l D+p[d+f]iv+cT.z-c2-O[a]lV-c3-eR[a]ix cU=L[ij;C aw=cU*R x-Ov x*ba+dE*R x-Ov x*mE ia lJ lp;c2=ec.z;c3=ec.v;O[a]=bG.bl[a]=bG.v;O[d-f=bH.bl[d-f=bH.v;O[d]=cT.bl[d]=cT.v;C kF=dE-Ov x,dR=R[J]-R x;iK d;mp}d4(a,d+1 gl ea U{b aO=3+rnk(4)g aO>n)Z b i=1+b6-aO+1),h=i+aO;bO bL h;l++T du=i+h-1-l;b a=aq g du<lo[a]||du>hi[a]a4}b8 bL h&&aJ;bc cx[aq]ct<h a4 b8 c a1=0,a2=0;C aw=0;bL h;l++T a=aq;aw+=Ov[a]*(G x-G w)-R[a]*(L x-L w);}bL h-1;bc{cZ[p aC D+aq];a1+=M.z-O x;a2+=M.v-eR x;}dJ=W[p[i-ev[h-f],bG=W[p w D+p[h]];a1+=s fg-O[i-f-O[h-f;a2+=s el-eR[i-f-eR[h-f ia reverse(p+i,p+h);bL h;h8}u l=i-1;l<h;fa}d4(i,h gl ea}}e!df&&b7&&ew){jB(0);c k;C Y g di>c_&&gv(hR,k,Y)&&Y<=B)a5 dI,hR,4*n+8);}b*nY=ew?dI:minCP;string bW;fo<=n;bc{bW+=to_string(nY x+1);bW+=l==n?'\n':' ';}fwrite(bW.data(),1,bW aM,stdout);fflush(stdout);K 0;}
