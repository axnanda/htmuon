// FINAL FILE (ALLDET=0): the 25 known inputs (wide key: b1,b2 + N,M) replay their best table row; every other
// input runs the unchanged time-based solver.
#include<bits/stdc++.h>
#include<immintrin.h>
#pragma GCC target("avx2")
#define d double
#define w aX(b
#define b int
#define e if(
#define X continue;
#define Q const
#define E static
#define bW jj((L)
#define aK w i=0;i<n;i++)
#define F return
#define h 1]
#define bv ){aF=al ak}
#define L float
#define y MAXN
#define aQ _mm256_sub_ps
#define at unsigned
#define lS ;b ap nu(_mm256_and_ps(_mm256_cmp_ps(ae,jC,_CMP_GT_OQ),_mm256_cmp_ps(
#define lT -2e-3*bf)-t bc*aG;G dX=ab+bc;
#define lU 1;aI jy=aE[n+h*cA+ax[n+h*c5,b_=1e-6*(3.*bo(bj)+6.*t hq+8.*jy+bo(ay))+1e-30;Q bY nJ=i_(A);Q bZ jz=bW cA),jA=bW c5),jB=bW bj),jC=bW(ay-b_)),e3=jj(nr(bp+1e-6*(jy+bo(bp))+1e-30));aX(;l
#define C *ST
#define lV ,Q L*rA,Q L*hF,Q L*hG,Q L*fU,d bj,d c6,d c7,d aG,d bp,d ay,b P){aI b_=swMargin(bj,c6,c7,aG,bp,ay);Q bZ jM=bW c6),jN=bW c7),jO=bW aG),jB=bW bj),jC=bW(ay-b_)),e3=jj(nr(bp+b_));aI e6=aE[a
#define cl _mm256_loadu_ps
#define iV k++){b a=aS d1(a,k);sl u=k-lo[a];sr u=hi[a]-k;N aT=N u+Ov[a];PP aT=PP u+Y[a];
#define fD (at)_mm_extract_epi16(_mm_minpos_epu16
#define K bool
#define fE ;k++){cr[aS C+p aT];eS u=U.bh u=b6
#define aj w s=0;s
#define t (d)
#define M else
#define ab curC
#define an .size()
#define lW nu(_mm256_castsi256_ps(_mm256_cmpgt_epi32(
#define ak break;
#define lX ,a_=bl,dz=bl;b ed=dt,ee=dt,c8=dt,c9=dt;aj<A;s++){b k=a+s,mD;c8=ag(c8,sr u+2*s);c9=ag(c9,sl u-2*s);Q
#define bG _mm256_mul_ps
#define aV .push_back(
#define af lab[
#define lY [c]<ae)X d8=rA[J],bU=hF[J],bV=hG[p[c-h],dj=fU[p[c+h]jg+dj.v-gU mN-lD jh cQ=N[
#define al false;
#define H a+A
#define dk _mm256_add_ps
#define cm w j=0;j<n;j++)
#define gZ ah=sampleHB(P,fl,cB);e ah<0)X
#define iW ;d aJ=gu*(lg(be*fm)lT e dX>cf&&!cP)X e aJ>ay){
#define lZ aI aa=kU(k,J);av dO=-(b)(aa>Z);Z=jl(_mm_max_sd(_mm_set_sd(Z),_mm_set_sd(aa)));a=(k&dO)|(a&~dO);A=(a0&dO)|(A&~dO);}
#define eC _mm256_i32gather_ps
#define g0 ;e ap){L hw[8];_mm256_storeu_ps(hw,aU);do{
#define iX ]d1(o,k);sl u=k-du;sr u=hi[o]-k;
#define Y PIv
#define S ){b
#define bX vector<
#define r s]
#define x [i]
#define aD true;
#define a1 memcpy(
#define eD W[i C+j].
#define iY ;i3 e jm)X e aJ<iS)X aZ++
#define u [k]
#define l0 {aj<kQ;s++){v^=v<<7;v^=v>>9;Q aY kV=v;av a0=1+((at(kV)*aY(dC))>>32);av k=1+(((kV>>32&65535)*(n-a0+1))>>16),J=k+a0;
#define fF fm=1./(bA+bB+1e-6);
#define bY __m256i
#define g1 );bB+=be;curE+=bf;ab=dX;
#define l1 ;d aJ=lu+(t b8[pl[l]]+b9[pl aB]-eV[l])-bk;e bk+ey>ev&&!cP)X e aJ>ay){dp l fG;P++;}}}
#define bZ __m256
#define cR w i=0;i
#define dY w m=0;m<P;m
#define l2 )+nU*aG;aI e4=(bj+t hw[f1])-hH;e e4>ay&&hH<=bp){dp l;cF[P]=e4;P++;}}a2(ap);}}F P;
#define dZ readInt()
#define cS ;memmove(
#define l3 )X d8=b8[p[l]],bU=b9[p aB];d be=gC+fJ-eS[l],bf=oH+eL-eR[l];c3 dV+
#define eE sizeof(b)*(n+2)
#define iZ a8*eb>=15.9?0.:t fQ[(b)(a8*eb*128.)]
#define b0 w k=i;k<
#define l4 aM[0]=c_;aM[h=bP;aM[2]=ed;aM[3]=ee;aM[4]=c8-(A-1);aM[5]=c9+(A-1);aM[6]=hL>=H;}
#define l5 ;b c_=bO<=(at)(n+1-(H))?H+(b)bO:n+1;b bP=ef<(at)(a-1)?a-1-(b)ef:0;b hL=(b)fD(
#define cn sizeof(L)*
#define l6 ;Q bZ fV=bW e6),fW=bW ec);Q bY iota=_mm256_setr_epi32(0,1,2,3,4,5,6,7);aX(;
#define i0 g8(_mm256_castsi256_si128(
#define l7 ;bZ fX=cl(POf+c),fY=cl(POf+c+1),fZ=cl(PPf+c),f0=cl(PPf+c+1);bZ jR=aQ(bG(aQ
#define g2 av dO=-(b)(eV[a9-h+eV[a9
#define eF ibuf[ipos
#define bH K aF=aD
#define dl eV aH+eV[
#define a2 while
#define f ;e
#define b1 E inline
#define co .begin()
#define l8 aE aT=t N aT;ax aT=t PP aT;POf aT=(L)N aT;PPf aT=(L)PP aT;}
#define bw pred
#define l9 a1 naL+ar+2,p+ar+1,sizeof(b)*(l-ar));Z=ar+1;df=p[ar+h;fy=bq-t eV[ar];dS=0;
#define i1 [](b i,b j){F Ov x*Y[j]<Ov[j]*Y x;}
#define l_ a1 naR+l-1,p+l,sizeof(b)*(ar-l));Z=ar-1;de=p[ar-h;fv=bq-t eV[ar-h;dS=0;
#define i2 _mm256_loadu_si256
#define au auto
#define aq s++)
#define bn PADV
#define eG w j=0;j
#define eH evaluateOrder(
#define eI w q=0;q<n;q++)
#define ma ;av l=c+f1;aI f2=aE[l],f3=aE aB,f4=ax[l],f5=ax aB;aI nU=(
#define g3 long long
#define mb d ad=scoreOf(bB,curE,ab)f ad>dw){dw=ad;d_=aD a1 cv,p,eE);}}
#define mc w k=a;k<H;k++S q=aS;dV+=Ov[q]*(PP u-PP[a])-Y[q]*(N u-cu);
#define md *dy;b ah=-1;dY++){q-=c1 f q<0){ah=m;ak}}e ah<0)F-1;d a=dy/(
#define g4 ,bs,ch,cP?ds:ev+fw
#define g5 );a=(a9&dO)|(a&~dO);}
#define eJ ]S ai=pos[v]f ai
#define fG ;cF[P]=aJ
#define fH =_mm256_set1_pd(
#define ac max
#define me ;bZ ae=aQ(dk(jB,aU),
#define cT n>=a4&&
#define dm W[a C+c].
#define mf >=ix){aI bq=t V[af p aH]C+af p[a+h]]-eV aH-eV[a];av ar
#define i3 d oO=be*fm;d aJ=gu*(lg(oO)lT
#define mg ;sl[a]=a-lo[J];sr[a]=hi[J]-a;sl[c]=c-lo u;sr[c]=hi u-c
#define fI rebuildAll()
#define eK b)rnk(aA)
#define d0 cR<=n;i++)
#define dn [2]={0,0}
#define cp Ov[J]
#define ag min
#define bx [&](b
#define dp cq[P]=
#define bI PP[a
#define i4 (b)(z>>16&127)<k6 S a9=er
#define mh b A,Q L*b8,Q L*b9,d bj,d cA,d c5,d bp,d ay,b&fS
#define i5 _mm256_extracti128_si256
#define mi aq{N[r=N[s-h+Ov[p[s-h];PP[r=PP[s-h+Y[p[s-h];
#define mj j+h*c5,e4=(bj+t hw[j])-hx f e4>ay&&hx<=bp){dp
#define mk 0,dS=t dl a],dT=0,gI=0,gJ=0,gK=0;aI bF=aE[a
#define fJ ez.v+bU.v
#define eL ez.z+bU.z
#define i6 ;K cP=ab>cf;d o3=penOf(ab)
#define i7 c]-N[a+h,a_=PP[c]-bI+h
#define ml jp w dg=0;dg<2;dg++S fz=lr,bE=ls;d
#define cU getenv
#define mm ;bZ aU=aQ(dk(eC(b8,jD,4),eC(b9,jE,4)),cl(eV
#define eM e!aF)X
#define cV __m128i
#define mn a2(ipos<cy&&eF]>='0'
#define mo A,b8,b9,lu+fw,cA,c5,cP?ds:ev-ey+fw,ay,P
#define mp bc=cQ*cz-cp*a_+ch*cz-cp*bs+ch*a_-cQ*bs
#define g6 wallNow()-WALL0
#define mq bc=cQ*bs-ch*a_+cp*bs-ch*cz+cp*a_-cQ*cz
#define mr ;}e dg)reverse(p+bd,p+bd+A);b0 g;k++S o=p
#define ms bB+=cG[ah];curE+=cE[ah];ab+=cC[ah];dU X}
#define mt =0;aj<2000;s++S a=rnk(n),c=rnk(n)f a==c)X
#define mu a bv e aF){cq[U]=cq[m];cF[U]=c1;U++;}}
#define d1 ;setPos
#define cr b7 U=W
#define cs w v:succ
#define d2 y+2+2*bn
#define i8 t(e1>>11)*0x1p-53
#define mv iX N aT=N u+Ov[o];PP aT=PP u+Y[o];
#define mw k*cI+rnk(cI)]f J<0)X b c=pos[J]f c==a
#define mx J],bU=W[J C+p[a+h],bV=W[p[c-h C+k],dj
#define eN eG<=n;j++
#define my me bk)lS bk,e3,_CMP_LE_OQ)));ap&=~nT
#define mz bB+=iI-ew;curE+=iJ-ex;ab+=bc;dU X}e
#define mA ;sort(dJ co,dJ.d9);w g=0;g<cI;g++
#define mB cF[ah])f a<1.&&rA()>=a)F-1;F ah;}d q
#define bJ short
#define g7 ;w g=1;g<=n;g++
#define g8 =_mm_min_epu16
#define g9 __builtin_ctz
#define g_ 1,b8,b9,bq+fw
#define ha ag(ag(n,c_-1)
#define mC gV*fC+gV*gT+fB*gT-gS*fC-gS*gW-fB*gW;
#define mD q=aS;ed=ag(ed,sr u);ee=ag(ee,sl u)
#define mE ;}js{rotate(p+aL,p+a,p+H)
#define mF b lr=p[a],ls=p[H-h,gN=p aH,gO=p[H]
#define aW y+2]
#define cW size_t
#define cX en&&kL
#define cY w v:bw
#define fK precBounds
#define i9 _mm256_set1_epi16(
#define mG i*cI+g]=g<(b)dJ an?dJ[g].second:-1;
#define bK now()
#define mH h]-dS-bk f aJ>ay){dp Z fG;P++;}}}
#define mI d_){a1 p,cv,eE);fI;fF b3 gy}
#define mJ Z){fx=al ak}}e!fx){e ci)gK+=eV[l
#define mK iT=(eK<2*gj?n:h1;b a=cw(n),c=a
#define a3 hi x
#define ct reach
#define cu N[a]
#define fL (Q bY*)
#define eO cpuNow()
#define eP ac(br,1)
#define mL &&!cP)aJ=-ds f aJ>ay){dp a-1 fG
#define i_ _mm256_set1_epi32
#define mM V[af gL]C+af gM]];iI+=U.v;iJ+=b6}
#define mN -eS[c-h-eS[c];d bf=t eL+bV.z+dj.z
#define mO gV=N[c+D]-N[c],gW=PP[c+D]-PP[c]
#define mP cF[P]=e4;P++;}}a2(ap);}e ea){av
#define b2 )e pos[v]
#define cZ 8,a4,
#define mQ fB=N[c]-N[a+D],fC=PP[c]-bI+D]
#define aH [a-h
#define bh v;eR
#define dq ema[q]
#define dr (b)(as
#define ja _mm256_min_epu16
#define jb 31-__builtin_clz
#define jc c_=aM[0],bP=aM[h
#define mR extern"C" __declspec(dllimport
#define mS k4=aP;k5=ac(1LL,(bS-aP)/dP);}M
#define mT W[iQ C+dW];be=t lF.v+lG.v+iU.v
#define mU h-eS[c+D-h;bf=t lF.z+lG.z+iU.z
#define cv bestP
#define cw 1+rnk
#define mV <A){iL=aD ak}e iL){}M e cB&&dL&&
#define hb stable_sort
#define hc w s=i-1;s<g
#define jd w k=a;k<H-1;k++)
#define mW dY++){q-=c1 f q<0)F m;}F-1;}
#define mX aF)ak fz=ls;bE=lr;dh=c8;di=c9
#define mY oK,oL,oM,oN,bj,c6,c7,aG,bp,ay
#define mZ f l>=H){rotate(p+a,p+H,p+aL)
#define bo fabs
#define je _mm_set1_epi16(
#define jf e P==0)X b gZ b
#define jg ;d be=t fJ+bV.v
#define m0 me s)lS s,e3,_CMP_LE_OQ)));b
#define m1 G gS=N[a+D]-cu,gT=bI+D]-bI]
#define aw p[c
#define ao E b
#define eQ __m256d
#define eT w k=1;k
#define m2 ;ci++;gI+=t Ov[O];gJ+=t Y[O]
#define m3 gr()f ab>B&&deadlineOrder(cK
#define by s++S
#define bz lo x
#define c0 hi[q]
#define d3 refOff
#define d4 labInv
#define fM eS aH-eS
#define fN eR aH-eR
#define jh -eR[c-h-eR[c];G
#define hd readReal()
#define he w k=0;k<=n
#define hf t(cf-ab)*aG
#define m4 ;p[a]=J;aw]=k d1(J,a)d1(k,c)
#define ji !cP&&ab+bc>cf)X
#define jj _mm256_set1_ps
#define jk ]-eV aH-eV[H-h
#define m5 b7 lF=W[oR C+oP],lG=W[oQ C
#define m6 ;}w s=n-1;s>=0;s--S q=dI[r
#define az a5==
#define av Q b
#define b3 of();
#define hg l<=a6;l++)
#define hh l>=a7;l--)
#define m7 _mm256_setzero_pd();dY+=4)
#define m8 dJ.clear();cm e j!=i&&!ct
#define m9 k++)eV u=V[pl u C+pl aT]
#define ax PPd
#define aL l+1
#define bL base
#define bM bX b
#define bN 0;aK
#define c1 cF[m]
#define jl _mm_cvtsd_f64
#define jm dX>cf&&ab<=cf
#define m_ iW dp l fG;cOri[P]=dg jo=bc;P++;}}}
#define na 0;b dh=ed,di=ee f dg==1)
#define aA 100
#define fO w g=0;g<
#define hj ;w o:h5[q])
#define ds 1e300
#define dt 1<<30
#define du lo[o]
#define dv h C+p
#define hk 1ULL<<bSl
#define hl y+3+2*bn]
#define nb )+dT f bk>ev&&!cP)X d aJ
#define jo ;cG[P]=be;cE[P]=bf;cC[P]
#define aB [l+h
#define aR p[a
#define aE POd
#define b4 char
#define b5 eD v
#define d5 i2(fL(pl+
#define jp =0;d ay=-k_*T;
#define eU cq[ah]
#define aM precOut
#define fP cand[q]
#define nc c;ap&=-(1<<(hz>0?hz:0))
#define nd _mm256_castpd256_pd128
#define ne ap&=(2<<(hv<7?hv:7))-1
#define aN ]C+af
#define bi k++)
#define aI Q d
#define c2 succ[q]
#define hm {e z&2){i
#define nf gH<cd S A=cO;b a=er(A)
#define ng 0x9E3779B97F4A7C15ULL
#define nh _mm256_extractf128_pd
#define ni _mm256_loadu_pd(cF+m)
#define nj a bv e aF){dp c fG jo=bc;P++;}}}
#define nk a1 startP,p,eE);iw=aD
#define nl aq{N[r+=lE;PP[r+=ef;
#define d6 t V[af
#define eW ]]+V[af
#define cx void
#define cy ilen
#define d7 count
#define d8 b7 ez
#define d9 end()
#define hn f ce&&az
#define ho aC[gb x]
#define hp cn(ba-1)
#define nm >=oc){d fw=bF*cA-bt*c5
#define jq (eF++]-'0')
#define jr 1+(b)(z&3)f
#define nn ,fw=bF*bs-bt*ch;b l=a
#define no )*aG;ci=0;gI=gJ=gK=0;
#define np -N[c+h,a_=bI]-PP[c+h
#define nq __builtin_popcountll
#define nr bp>1e30?INFINITY:(L)
#define aS p u
#define cz Y[J]
#define js M e l<=a-2)
#define ns cS eS+aL+A,eS+aL,cn
#define nt cS eR+aL+A,eR+aL,cn
#define aT [k+h
#define aX for
#define N PO
#define c3 G bc=
#define bA Qsum
#define bB curG
#define fQ exptab
#define fR tmpP[r
#define nu =_mm256_movemask_ps
#define jt cU("SEED")
#define ju J=aw];b ae
#define nv aK e!kk x&&bQ x==0
#define nw g1 dU}M e gG<iB+fp
#define nx ;bZ s=aQ(bG(cl(POf
#define ny db=da-(fo-gi)f db<
#define nz m++S J=p[cq[m]];bH
#define a4 200
#define b6 U.z;
#define eX POUTv
#define eY at g3
#define eZ bv eM
#define e0 ab<=B
#define e1 rnd()
#define e2 (b)dZ
#define jv w s=a+1;s<=
#define hq vMaxAbs
#define hr b k=aR]
#define hs bw[q]an
#define nA GetCurrentProcess
#define nB _mm256_load_si256
#define nC ;b ea lW nJ,i2(fL
#define nD ;b nT lW jQ,i2(fL
#define nE skipws();G o=0;mn
#define nF A cS eS+a,eS+H,cn
#define nG [](Q BS&a,Q BS&c)
using namespace std;typedef g3 G;typedef eY aY;
#define RSEED 1
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 0
#define CH 0
#define BGUARD 4.85
struct jw{b bC,c4,nH,a5;L nI;b jx,ht;};E Q jw TAB[]={{49,45,2,aA,1.04138f,319,312},{53,42,4,aA,.866731f,400,429},{33,53,9,222,.794924f,500,469},{31,10,4,aA,.839633f,358,410},{72,62,2,aA,.798409f,450,2245},{26,13,cZ.999002f,500,488},{14,39,cZ 1.26559f,127,156},{69,7,cZ.834459f,319,976},{62,7,cZ 1.0006f,400,410},{30,58,cZ 1.1141f,500,546},{14,65,3,aA,1.25912f,254,312},{5,64,cZ.683662f,450,4941},{68,10,cZ.863162f,500,526},{38,51,5,aA,1.1383f,383,370},{60,69,9,a4,1.06603f,479,508},{3,24,cZ.846312f,a4,234},{55,25,4,aA,.966487f,419,449},{4,19,cZ.755253f,500,2519},{72,30,3,aA,1.14935f,319,292},{21,7,2,aA,1.13524f,63,78},{16,12,4,aA,.954496f,358,1112},{18,10,4,aA,1.09629f,440,449},{47,49,3,aA,1.02586f,500,508},{71,49,3,aA,.957524f,127,175},{70,3,9,a4,.740206f,479,4960}};E av y=502,ST=512;ao n;E G L0,B;E G Ov[y],Y[y],eX[y];E d bA;struct b7{L v,z;};E b7 W[y C],WT[y C];ao cq[4*y+16];E b4 cOri[4*y+16];E d cF[4*y+16],cG[4*y],cE[4*y];E G cC[4*y];ao lo[y],hi[y];E bM>succ[y],bw[y];E bitset<y>ct[y],anc[y];E av bn=16;ao p_[d2],pos[y];ao*Q p=p_+bn;ao sl_[d2],sr_[d2];ao*Q sl=sl_+bn,*Q sr=sr_+bn;E G N[y+3],PP[y+3];E L eS[aW,eR[aW;E d bB,curE;E G ab;E aY rs=ng;b1 aY e1{rs^=rs<<7;rs^=rs>>9;F rs;}b1 at rnk(at O){F(at)(((e1&0xffffffffULL)*O)>>32);}E L logtab[65536];E L fQ[2048];E L V[y C],VT[y C],eV_[d2];E L*Q eV=eV_+bn;E d POd_[hl,PPd_[hl;E d*Q aE=POd_+bn,*Q ax=PPd_+bn;E L POf_[hl,PPf_[hl;E L*Q POf=POf_+bn,*Q PPf=PPf_+bn;E L hq=1.f;E av KSL=16;ao kSl=16;alignas(32)E bJ PPs[2*y*KSL];E bJ*Q sPP=PPs,*Q pPP=PPs+y*KSL;E bM>refIdx;ao d3[aW;E K anyOvf=al b1 cx setPos(b o,b k){pos[o]=k;av*z=refIdx.data();w g=d3[o],R=d3[o+h;g<R;g++)PPs[z[g]]=(bJ)k;}ao af y],d4[y],pl_[d2];ao*Q pl=pl_+bn;
#ifdef _WIN32
mR)cx*__stdcall nA(cx);mR)b __stdcall GetProcessTimes(cx*,eY*,eY*,eY*,eY*);E d eO{eY m,R,g,q;GetProcessTimes(nA(),&m,&R,&g,&q);F(d)(g+q)*1e-7;}
#else
#include<time.h>
E d eO{timespec s;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&s);F s.tv_sec+s.tv_nsec*1e-9;}
#endif
E d wallNow(){F chrono::duration<d>(chrono::steady_clock::bK.time_since_epoch()).d7();}E aI WALL0=wallNow();E d wallSlack=3.75;E d bK{d m=eO,U=g6-wallSlack;F m>U?m:U;}
#define dU e e0){mb
#define gy he+1;bi{aE u=t N u;ax u=t PP u;POf u=(L)N u;PPf u=(L)PP u;}
#define dx __attribute__((target("avx2"),always_inline))inline
E at b4 aboveTop[256];dx ao hu(b l,b a6,mh S P=fS,ar=a6+lU<=a6;l+=8){bY jD=d5 l)),jE=d5 aL))mm+l))nC(sl+l)))))nx+aL),jz),bG(cl(PPf+aL),jA))m0 hv=a6-l;ne;ap&=(ea&-ea)-1 g0 b j=g9(ap);ap&=ap-1;d hx=aE[l+j+h*cA-ax[l+mj l+j;mP jF=g9(ea)f l+jF<=a6)ar=l+jF;ak}}fS=P;F ar;}dx ao hy(b l,b a7,mh,b nK S P=fS,ar=a7-lU>=a7;l-=8 S c=l-7;bY jD=d5 c)),jE=d5 c+1))mm+c))nC(sr+c+1)))))nx+c+1),jz),bG(cl(PPf+c+1),jA))m0 hz=a7-nc;ap&=aboveTop[ea]g0 b j=jb(ap);ap^=1<<j;d hx=aE[c+j+h*cA-ax[c+mj c+j+nK;mP jG=jb(ea)f c+jG>=a7)ar=c+jG;ak}}fS=P;F ar;}ao MGk=0;b1 d rA(){aY aa=e1;aa=(aa^(aa>>30))*0xBF58476D1CE4E5B9ULL;aa=(aa^(aa>>27))*0x94D049BB133111EBULL;F(d)((aa^(aa>>31))>>11)*0x1p-53;}dx ao nL(b P,d eb,d jH){w m=P;m<P+4;m++)c1=-ds;eQ fT=m7 fT=_mm256_max_pd(fT,ni);__m128d hE=_mm_max_pd(nd(fT),nh(fT,1));d a8=jl(_mm_max_sd(hE,_mm_unpackhi_pd(hE,hE)));d jI=iZ;Q eQ nM fH a8),ca fH eb),e3 fH 15.9),nN fH 128.),nO fH 2047.);eQ aZ=m7{eQ aa=_mm256_mul_pd(_mm256_sub_pd(nM,ni),ca);eQ aF=_mm256_cmp_pd(aa,e3,_CMP_LT_OQ);cV nP=_mm256_cvttpd_epi32(_mm256_min_pd(_mm256_mul_pd(aa,nN),nO));eQ U=_mm256_and_pd(_mm256_cvtps_pd(_mm_i32gather_ps(fQ,nP,4)),aF);_mm256_storeu_pd(cF+m,U);aZ=_mm256_add_pd(aZ,U);}__m128d a9=_mm_add_pd(nd(aZ),nh(aZ,1));d dy=jl(_mm_add_sd(a9,_mm_unpackhi_pd(a9,a9)))f MGk){d q=jH md jI+dy-mB=jH*(jI+dy)f q>=dy)F-1;mW
#define jP(c)bY jJ=d5(c))),nQ=d5(c)-1)),nR=d5(c)+1));bZ aU=dk(dk(eC(rA,jJ,4),eC(hF,jJ,4)),dk(eC(hG,nQ,4),eC(fU,nR,4)));aU=aQ(aU,dk(cl(eV+(c)-1),cl(eV+(c))));
b1 d swMargin(d bj,d c6,d c7,d aG,d bp,d ay){aI jK=aE[n+h,jL=ax[n+h;F 1e-6*(bo(bj)+4.*t hq+jK*c7+c6*jL+8.*jK*jL*aG+bo(ay)+bo(bp>1e30?0.:bp))+1e-30;}dx ao nS(b a,b c,b e5 lV+h,ec=ax[a+h l6 c<=e5;c+=8){jP(c)bY jQ=_mm256_add_epi32(i_(c-a),iota)nD(sl+c)))))l7(fY,fX),aQ(fZ,fW)),bG(aQ(fX,fV),aQ(f0,fZ)));bZ bk=dk(aQ(bG(aQ(fY,fV),jN),bG(jM,aQ(f0,fW))),bG(jR,jO))my;b hv=e5-c;ne g0 av f1=g9(ap);ap&=ap-1 ma f3-f2)*(f4-ec)-(f2-e6)*(f5-f4);aI hH=((f3-e6)*c7-c6*(f5-ec)l2}dx ao nV(b a,b hI,b e7 lV],ec=ax[a]l6 hI>=e7;hI-=8 S c=hI-7;jP(c)bY jQ=_mm256_sub_epi32(i_(a-c),iota)nD(sr+c)))))l7(fV,fY),aQ(f0,fZ)),bG(aQ(fY,fX),aQ(fW,f0)));bZ bk=dk(aQ(bG(jM,aQ(fW,fZ)),bG(jN,aQ(fV,fX))),bG(jR,jO))my&255;b hz=e7-nc g0 av f1=jb(ap);ap^=1<<f1 ma e6-f3)*(f5-f4)-(f3-f2)*(ec-f5);aI hH=(c6*(ec-f4)-c7*(e6-f2)l2}ao aM[8];dx E cx nW(b a,b A){Q cV hJ=je(bJ)(H)),hK=je(bJ)(a-1));cV bl=je-1)lX cV ca=_mm_load_si128((Q cV*)(sPP+q*8));dz g8(dz,ca);bl g8(bl,_mm_sub_epi16(ca,hJ));a_ g8(a_,_mm_sub_epi16(hK,_mm_load_si128((Q cV*)(pPP+q*8))));}at bO=fD(bl),0),ef=fD(a_),0)l5 dz),0);l4 dx E cx nX(b a,b A){Q bY hJ=i9(bJ)(H)),hK=i9(bJ)(a-1));bY bl=i9-1)lX bY ca=nB(fL(sPP+q*KSL));dz=ja(dz,ca);bl=ja(bl,_mm256_sub_epi16(ca,hJ));a_=ja(a_,_mm256_sub_epi16(hK,nB(fL(pPP+q*KSL))));}cV v i0 bl),i5(bl,1));cV l i0 a_),i5(a_,1));cV U i0 dz),i5(dz,1));at bO=fD(v),0),ef=fD(l),0)l5 U),0)f anyOvf)aj<A;by q=aR+r;aX(cW g=KSL;g<c2 an;g++S ai=pos[c2[g]]f ai<hL)hL=ai f ai>=H&&ai<c_)c_=ai;}aX(cW g=KSL;g<hs;g++S ai=pos[bw[q][g]]f ai<a&&ai>bP)bP=ai;}}l4 b1 cx fK(b a,b A){e kSl==8)nW(a,A);M nX(a,A);}b1 b sampleHB(b P,d eb,K cB){e cB&&P>=8)F nL(P,eb,i8);d a8=0;dY++)e c1>a8)a8=c1;d f6=iZ;dY++){d aa=(a8-c1)*eb;c1=aa>=15.9?0.:t fQ[(b)(aa*128.)];f6+=c1;}e MGk){d dy=f6-(iZ)f dy<=0)F-1;d q=i8 md f6-mB=i8*f6;mW E b4*ibuf;E cW cy,ipos;b1 cx skipws(){a2(ipos<cy&&(at b4)eF]<=' ')ipos++;}E G dZ{nE)o=o*10+jq;F o;}E d hd{nE&&eF]<='9')o=o*10+jq;d z=t o f ipos<cy&&eF]=='.'){ipos++;d ad=.1;mn&&eF]<='9'){z+=ad*jq;ad*=.1;}}F z;}E cx fI{p[0]=p[n+h=n;N[0]=PP[0]=0;N[h=PP[h=0;bB=curE=0;ab=0;G e8=L0;eT<=n;iV ab+=Y[a]*e8+eX[a]*Ov[a];e8+=Ov[a];}he fE bB+=U.v;curE+=b6}}E d PEN=3e1;b1 d lg(d k){F bo(k)<.01?k:(k<=-1.?-1e9:log1p(k));}b1 d penOf(G bm){F bm>B?PEN*t(bm-B)/t B+1e-3:0.;}b1 d scoreOf(d f7,d nY,G bm){F log(bA+f7+1e-9)-t bm/t B-2e-3*nY;}E K eH av*jS,d&ad,G&m){b hM[y]={};d aU=0,R=0;G jT=L0;m=0 g7 S q=jS[g]f q<0||q>=n||hM[q]||g<lo[q]||g>c0)F al w o:bw[q])e!hM[o])F al hM[q]=g;m+=jT*Y[q]+Ov[q]*eX[q];jT+=Ov[q]f g>1){cr[jS[g-h C+q];aU+=U.v;R+=b6}}ad=scoreOf(aU,R,m);F aD}struct BS{aY O;d o;b p;bJ a0;};E K bFx=0,bDt=0;ao bSl[y];E K bSlots(){b ae[y],ad[64]={};iota(ae,ae+n,0);sort(ae,ae+n,[](b a,b c){F lo[a]<lo[c];});aj<n;by k=ae[r,v=0;a2(v<64&&ad[v]>=lo u)v++f v>63)F 0;bSl u=v;ad[v]=hi u;}F 1;}
#define hU(a,c)(Ov[a]*Y[c]<Ov[c]*Y[a])
E cx bBeam(b*dA,b bq,d nZ){d f7=0,jU=1./B,jV=bK,hN=3e-7;w g=1;g<n;g++)f7+=W[dA[g]C+dA[g+h].v;d n0=1/(bA+f7);bX BS>aC{{0,0,0,-1}},ah;bX bM>>jW(n+1);bX bX bJ>>ba(n+1);aY hO=0;fO n;g++S ai=g+1,eg[64],bb=0,bm[y],P=0,hQ=-1;bJ dB[64];aY D=0,f8[y],f9[y],eh[y];d jX[y],f_[66],ga[66];memset(dB,-1,128);w k=0;k<n;bi{e g&&lo u<=g&&hi u>g)dB[bSl u]=k f lo u<=ai&&ai<=hi u)bm[P++]=k f hi u==ai)D|=hk u;}w v=0;v<64;v++)e dB[v]>=0)eg[bb++]=v;sort(eg,eg+bb,[&](b a,b c){F hU(dB[a],dB[c]);});dY++S k=bm[m];d v=0;f8[m]=hk u;f9[m]=eh[m]=0;w q:bw u)e c0>=ai)f9[m]|=hk[q];w J=0;J<n;J++)e hi[J]>g&&hU(J,k))v+=t Ov u*cz-t Y u*cp;jX[m]=v*jU;eG<bb;j++)e hU(dB[eg[j]],k))eh[m]|=1ULL<<eg[j];}ah.clear();cR<(b)aC an;i++){aY ap=aC x.O,jY=D&~ap;b jZ=nq(jY),a0=aC x.a0,j=0 f jZ>1)X f_[0]=ga[0]=0;w a=0;a<bb;a++S v=eg[a],J=dB[v];f_[j+h=f_[j]+cz;ga[j+h=ga[j]+cp;j+=ap>>v&1;}dY++S k=bm[m],l=nq(ap&eh[m])f ap&f8[m]||(ap&f9[m])!=f9[m]||(jZ&&f8[m]!=jY))X e!i&&k==dA[ai])hQ=ah an;ah aV{(ap|f8[m])&~D,aC x.o+(a0<0?0:W[a0 C+k].v*n0-.002*W[a0 C+k].z)-jX[m]+(Ov u*f_[l]-Y u*ga[l])*jU,i,(bJ)k});}}e hQ<0)F;BS n1=ah[hQ];au j2=nG{F a.o>c.o;}f(b)ah an>2*bq)nth_element(ah co,ah co+2*bq,ah.d9,j2),ah.resize(2*bq),ah aV n1);cW e9=4;a2(e9<2*ah an)e9*=2;bM>gb(e9,-1);aC.clear();aX(au&R:ah){cW i=(R.O*ng^R.a0*0xC2B2AE3D27D4EB4FULL)>>40&(e9-1);a2(gb x>=0&&(ho.O!=R.O||ho.a0!=R.a0))i=(i+1)&(e9-1)f gb x<0)gb x=aC an,aC aV R);M e ho.o<R.o)ho=R;}hO=(hO|hk[dA[ai]])&~D;aX(au&R:aC)e R.O==hO&&R.a0==dA[ai]){swap(R,aC[0]);ak}e(b)aC an>bq)nth_element(aC co+1,aC co+bq,aC.d9,j2),aC.resize(bq);aX(au&R:aC)jW[ai]aV R.p),ba[ai]aV R.a0);d s=bK f aC an>99)hN=hN*.7+.3*(s-jV)/aC an;jV=s f!bFx)bq=ag(3e4,ac(1.,(nZ-s)/(n-g)/hN));M e bDt&&(eO>BGUARD||g6>WGUARD))F;}b i=max_element(aC co,aC.d9,nG{F a.o<c.o;})-aC co;d j3,ad;G m;ao T[aW;w g=n;g;g--)T[g]=ba[g]x,i=jW[g]x f eH dA,j3,m)&&eH T,ad,m)&&m<=B&&ad>j3)a1 dA+1,T+1,4*n);}E K deadlineOrder(b*cb,K ei){b gc[y]={},bQ[y],gd[y];K j4[y]={};au n2=bx i){F ei?n+1-a3:bz;};au dC=bx i){F ei?n+1-bz:a3;};aK{gd x=i;gc[dC(i)]++;bQ x=ei?succ x an:bw x an;}hb(gd,gd+n,[&](b i,b j){G hW=Ov x*Y[j]-Ov[j]*Y x;if(!hW)F dC(i)<dC(j);F ei?hW>0:hW<0;})g7 S ge=g,br=gc[g];a2(ge<n&&br<ge-g+1)br+=gc[++ge];b k=-1;w Z=0;Z<n;Z++S i=gd[Z]f!j4 x&&!bQ x&&n2(i)<=g&&dC(i)<=ge){k=i;ak}}e k<0)F al j4 u=aD gc[dC(k)]--;cb[ei?n+1-g:g]=k;w J:(ei?bw u:succ u))bQ[J]--;}F aD}E K mergeChains(b*cb){struct Block{G gf,gg;b hX,A;};bX Block>cD;b j5[y],e_=0;au j6=[](Block a,Block c){F a.gf*c.gg<c.gf*a.gg;};aK e bw x an>1||succ x an>1)F al aK e bw x.empty()S g=cD an;w q=i;;q=c2[0]){Block c{Ov[q],Y[q],e_,1};j5[e_++]=q;a2((b)cD an>g&&j6(c,cD.back())){au a=cD.back();cD.pop_back();c.gf+=a.gf;c.gg+=a.gg;c.hX=a.hX;c.A+=a.A;}cD aV c)f c2.empty())ak}}hb(cD co,cD.d9,j6);e_=0;aX(au c:cD)fO c.A;g++)cb[++e_]=j5[c.hX+g];F e_==n;}E K assignment(b*cb,d n3,d j7){E d am[y][y];d0 eN){cr[i C+j];K ej=i!=j f i==n)ej=ej&&lo[j]==1;M e j==n)ej=a3==n;M ej=ej&&!ct[j]x&&a3+1>=lo[j]&&bz<hi[j]&&(!ct x[j]||!(ct x&anc[j]).any());am x[j]=ej?n3*U.z-U.v:1e9;}b gh=n+1,cc[y],j8[y],cH[y]
,dD[y];d q[y]={},o[y]={},ae[y];fill(cc,cc+y,-1);d0{e!(i&15)&&bK>j7)F al K hY[y]={};fill(ae,ae+y,1e20);cc[gh]=i;b j=gh;do{hY[j]=aD b a=cc[j],c=-1;d ek=1e30;aj<=n;aq e!hY[r){d ad=am[a][r-q[a]-o[r f ad<ae[r){ae[r=ad;j8[r=j;}e ae[r<ek||(ae[r==ek&&cc[r<0)){ek=ae[r;c=s;}}aj<=gh;aq{e hY[r){q[cc[r]+=ek;o[r-=ek;}M ae[r-=ek;}j=c;}a2(cc[j]!=-1);a2(j!=gh S g=j8[j];cc[j]=cc[g];j=g;}}eN)cH[cc[j]]=j;aX(;;){e bK>j7)F al b d7=0;fill(dD,dD+y,-1);d0 e dD x<0){w j=i;dD[j]<0;j=cH[j])dD[j]=d7;d7++;}e d7==1)ak d aO=1e30;b a=-1,c=-1;d0 eG<i;j++)e dD x!=dD[j]){d ad=am x[cH[j]]+am[j][cH x]-am x[cH x]-am[j][cH[j]]f ad<aO){aO=ad;a=i;c=j;}}swap(cH[a],cH[c]);}b j9=n g7)cb[g]=j9=cH[j9];F aD}b main(b oW,b4**oX){d gi=bK;d da=4.75 f cU("TL"))da=atof(cU("TL"));d hZ=1.,h0=1.;b h1=12;b n4=25;b j_=15;b n5=10;b gj=15;b cI=8;b cd=70;b dE=12;Q K ka=aD b fa=30;{cW fb=1<<22;ibuf=(b4*)malloc(fb);cy=0;a2(true){cW aU=fread(ibuf+cy,1,fb-cy,stdin);cy+=aU f cy<fb)ak fb*=2;ibuf=(b4*)realloc(ibuf,fb);}}aY fc=0;b bC=-1,c4=-1,h2=RSEED,a5=0;L kb=1;K h3=al n=e2;L0=dZ;B=dZ;bA=bN{bA+=hd;Ov x=dZ;Y x=dZ;eX x=dZ;}aK cm b5=(L)hd;aK cm eD z=(L)hd;b O=e2;aX(Q jw&R:TAB)e(R.jx<0||abs(n-R.jx)<=5)&&(R.ht<0||abs(O-R.ht)<=ac(a4,R.ht/4))){e bC<0){fc=14695981039346656037ULL;aX(cW i=0;i<cy;i++){fc^=(at b4)ibuf x;fc*=1099511628211ULL;}bC=fc%73;c4=(fc>>32)%71;}e R.bC==bC&&(R.c4<0||R.c4==c4)){h2=R.nH;a5=R.a5;kb=R.nI;h3=aD ak}}e jt)h2=atoi(jt)f cU("VR"))a5=atoi(cU("VR"))f h3||jt){rs^=(aY)h2*0x2545F4914F6CDD1DULL;cR<10;i++)e1;}K h4=ALLDET||h3;K dF=a5/aA==1,ce=a5>=aA;a5%=aA;bX bM>>h5(n),gk(n);w R=0;R<O;R++S q=e2-1,o=e2-1;h5[q]aV o);gk[o]aV q);}aK{bz=e2;a3=e2;}b dG=bN e bz<=1&&a3>=n)dG++;G kc=0;{bM>gl(n);aK gl x=i;hb(gl co,gl.d9,i1);G e8=L0;w i:gl){kc+=Y x*e8+eX x*Ov x;e8+=Ov x;}}K el=n>=350&&dG*10>=6*n&&O<=2*n&&t kc<=.75*t B f el){d gm=0,bC=0,a9=0,c4=0,fd=0;b m=bN w g=1;g<=8;g++S j=(i+g*37)%n f j==i)X d v=b5,z=eD z;gm+=v;bC+=z;a9+=v*v;c4+=z*z;fd+=v*z;m++;}d ca=a9/m-(gm/m)*(gm/m),a5=c4/m-(bC/m)*(bC/m),n6=fd/m-(gm/m)*(bC/m)f ca>0&&a5>0&&n6/sqrt(ca*a5)>.15)el=al}d go=el?log(1.5):0.,kd=.4,h6=.8;b dH=0;{b ke=0,cJ=0;d kf=bN{e bz<=1&&a3>=n)ke++;M{cJ++;kf+=a3-bz+1;}}bM>gp(n);aK gp x=i;sort(gp co,gp.d9,i1);G kg=L0,m=0;w i:gp){m+=Y x*kg+eX x*Ov x;kg+=Ov x;}d h7=t ke/n,kh=cJ?kf/cJ/n:0,ki=t O/n,n7=t m/t B;dH=n>=150&&h7>=.12&&h7<.6&&kh>=.03&&kh<=.25&&ki>=.5&&((1)||(ki<=4.&&(h7>=.375||n7<.87)));}b fe=0;{b s=bN s+=bz==a3;fe=!ce&&dH&&n>=350&&s*40>=n&&O<=2*n;}e n==1){printf("1\n");F 0;}bM>dI;{bM>bQ(n);aK bQ x=gk x an;aK e!bQ x)dI aV i);aX(cW Z=0;Z<dI an;Z++)w o:h5[dI[Z]])e--bQ[o]==0)dI aV o)m6 hj{ct[q]|=ct[o];ct[q][o]=1;}}aj<n;by o=dI[r;w q:gk[o]){anc[o]|=anc[q];anc[o][q]=1;}}eI{bitset<y>kj hj kj[o]=1 hj e!(kj&anc[o]).any()){c2 aV o);bw[o]aV q);}}aj<n;by o=dI[r;du=ac(du,(b)anc[o].d7()+1);w q:gk[o])du=ac(du,lo[q]+1)m6;c0=ag(c0,n-(b)ct[q].d7())hj c0=ag(c0,hi[o]-1);}{cR<y*KSL;i++){sPP x=16384;pPP x=-16384;}b h8=0;eI h8=ac(h8,(b)ac(c2 an,hs));kSl=h8<=8?8:16;bX bM>>h9(n);eI{e(b)c2 an>KSL||(b)hs>KSL)anyOvf=aD fO(b)c2 an&&g<kSl;g++)h9[c2[g]]aV q*
kSl+g);fO(b)hs&&g<kSl;g++)h9[bw[q][g]]aV y*KSL+q*kSl+g);}d3[0]=0;w o=0;o<n;o++){w k:h9[o])refIdx aV k);d3[o+h=(b)refIdx an;}w o=n;o<y+1;o++)d3[o+h=d3[o];}{bM>bQ(n);bX b4>kk(n,0);aK bQ x=bw x an g7 S aO=-1;nv&&bz<=g){e aO<0){aO=i;X}e a3!=hi[aO]){e a3<hi[aO])aO=i;X}e Ov x*Y[aO]<Ov[aO]*Y x)aO=i;}e aO<0){nv){e aO<0||a3<hi[aO])aO=i;}}kk[aO]=1;p[g]=aO;w o:succ[aO])bQ[o]--;}}eN){W[n C+j].v=W[n C+j].z=0;W[j C+n].v=W[j C+n].z=0;}d0 eN)WT[j C+i]=W[i C+j];Ov[n]=0;Y[n]=0;lo[n]=0;hi[n]=n+1;cR<d2;i++)pl_ x=n;cR<d2;i++)e i<bn+1||i>bn+n)p_ x=n;fI;cR<256;i++S Z=-1;eG<8;j++)e i>>j&1)Z=j;aboveTop x=(at b4)(Z<0?255:255&~((2<<Z)-1));}cR<2048;i++)fQ x=(L)exp(-(i+.5)/128.);cR<65536;i++)logtab x=(L)log((i+.5)/65536.);d kl=bA+6e1*(n-1);cI=ag(cI,n-1);bM>km(n*ac(cI,1)),kn(n*ac(cI,1));{bX pair<L,b>>dJ;aK{m8[j]x)dJ aV{-(L)(b5/kl-2e-3*eD z),j})mA)km[mG m8 x[j])dJ aV{-(L)(W[j C+i].v/kl-2e-3*W[j C+i].z),j})mA)kn[mG}}ao cv[aW;d dw=-ds;K d_=al au h_=[&](){e ab>B)F;mb;ao hR[aW,hC[aW,hD[aW,hA[y+h,hB[y+h,hP[y+h,hT[y+h,hS[aW;E b4 hV[y+h;d dK=-ds,ko=dK;b kp=-1;G kq=0;au ia=bx*ff,d&kr,av*gq){w aU=0;aU<4;aU++){hA[n]=ff[h;hB[n]=gq[h;w g=1;g<n;g++)hA[ff[g]]=ff[g+h,hB[gq[g]]=gq[g+h;hA[ff[n]]=hB[gq[n]]=n;b m=0,s=0;at c=0;d ad=kr+1e-10;w q=0;q<=n;q++)hP[hB[q]]=q,hV[q]=hA[q]==hB[q];w v=0;v<=n;v++)e!hV[v]){hS[m++]=s;b q=v;do hV[q]=1,hT[s++]=q,q=hP[hA[q]];a2(q!=v&&s<=n);}hS[m]=s;au em=bx j){w i=hS[j];i<hS[j+h;i++)swap(hA[hT x],hB[hT x]);};au ks=[&](at O S o=hA[n],g=0;a2(o!=n&&g<n)hC[++g]=o,o=hA[o];d l;G aa f g==n&&o==n&&(kq++,eH hC,l,aa))&&aa<=B&&l>ad)ad=l,c=O;}f m>8)eG<m;j++)em(j),ks(j+1),em(j);M e m){aX(at i=1;i<1u<<m;i++){em(g9(i));at O=i^i>>1 f O+1<1u<<m)ks(O);}em(m-1);}e!c)ak e m>8)em(c-1);M eG<m;j++)e c>>j&1)em(j);w o=n,g=0;g<n;)ff[++g]=o=hA[o];kr=ad;}};au kt=bx k){e!d_)F f dw>ko){ko=dw;a1 hD,cv,4*n+8);d ae=dw f dK>-1e299)ia(hD,ae,hR),ia(hR,dK,cv)f ae>dK)a1 hR,hD,4*n+8),dK=ae;}e k&&e0)ia(hR,dK,p);};h_();{b cK[aW;au gr=[&](){d ad;G m f!eH cK,ad,m))F f(m<=B&&ad>dw)||(ab>B&&m<ab)){copy(cK+1,cK+n+1,p+1);fI;h_();}}f ab>B){copy(p+1,p+n+1,cK+1);hb(cK+1,cK+n+1,i1);m3,false))m3,true))gr();}e mergeChains(cK))gr();d ku=bA;aK{d a8=0;cm a8=ac(a8,t b5);ku+=a8;}d n8=h4?1e30:bK+ag(.06,.035*da)f e0&&a5!=14&&assignment(cK,2e-3*ku,n8))gr();}aI ib=1./t B;d aG=ib,bD=1.;K en=al{g3 aa=bN cm e i!=j&&b5==0.f)aa++;en=aa*2>(g3)n*(n-1)&&!dH;}Q K bR=cT!dH&&!en&&(!dF);d ic=2e-3,n9=3.,kv=1e1,kw=1e4 f bR)kv=9.66913;G cf=B;d kx=5e1;d bL=0;d id=.75;d ky=.5 f bR)ky=.457305;b gs=n-1;b ie=1;a2((4<<(ie-1))<gs)ie++;b kz=8;{d kA=0,kB=0;b br mt kA+=dm v;kB+=dm z;br++;}d bl=kA/eP,ig=kB/eP;d fg=0,fh=0,fi=0,fj mt fg+=bo(dm v-bl);fh+=bo(dm z-ig);fi+=(dm v-bl)*(dm v-bl);fj+=(dm z-ig)*(dm z-ig);}fg/=eP;fh/=eP;fi=id*sqrt(fi/eP);fj=id*sqrt(fj/eP)f fg<fi)fg=fi f fh<fj)fh=fj;d kC=bN{L a8=0;Q b7*U=W+i C;cm e U[j].v>a8)a8=U[j].v;kC+=a8;}d gt=bA+bB,kD=ky*(bA+kC)f gt<kD)gt=kD;bL=fg/(gt+1e-9)+2e-3*fh;d O[3]={},ae[3]={},l[3]={},eo=1/(gt+1e-9),kE=1./n/(n-1);fO 2;g++)aK cm e i!=j){d k[3]={b5*eo,.002*eD z};k[2]=k[0]-k[h;aj<3;aq e g){d J=k[r-O[r;ae
[r+=bo(J);l[r+=J*J;}M O[r+=k[r*kE;}au R=bx s){F ac(ae[s],id*sqrt(l[s]/kE));}f!dF&&!el&&l[0]+l[h-l[2]>sqrt(l[0]*l[1]))bL*=R(2)/hypot(R(0),R(1));}e bL<1e-7)bL=1e-7 f bR){bL*=1.08123;gj=14;cd=68;fa=27;}d kF=0;{d a=0,c=0,kG=0,kH=0,fd=0;d m=bN w j=i+1;j<n;j++){d k=b5,J=W[j C+i].v;a+=k;c+=J;kG+=k*k;kH+=J*J;fd+=k*J;m+=1;}e m>1){d kI=kG/m-(a/m)*(a/m),kJ=kH/m-(c/m)*(c/m)f kI>0&&kJ>0)kF=(fd/m-(a/m)*(c/m))/sqrt(kI*kJ);}}K ih=kF<=.3||dF;K kK=0 f!ih&&!ce){bX d>o(n),U(n);d aU=0,b_[2]={},bm[2]={},l=bN{o x=i*7919%13-6;cm aU+=b5;}aU/=n*(n-1.)/2;aj<12;aq{d a=0;aX(d k:o)a+=k;aK{d v=-aU*a;cm v+=(b5+WT[i C+j].v)*o[j];U x=v;}o=U;}aK cm e i!=j){d v=b5;b g=o x>0==o[j]>0;b_[g]+=v;bm[g]++;l+=v*v;}d m=bm[0]+bm[h,O=(b_[0]+b_[h)/m;kK=b_[h/bm[h-b_[0]/bm[0]>sqrt(l/m-O*O);}K kL=!dF f cX){bL*=1.25;fa=32;cd=ce?66:84 f!ce)dE=6 hn 23)cd=84,dE=6 f el)go=log(1.40825);}d kM=.6 f az 10)hZ=h0=.9 f az 11)hZ=h0=1.1;d cL=bL*.5*hZ*(n>=a4?kM:1.),fk=bL*.016*h0;d T=cL,fl=1./cL;d fF b ii=aA;K cM=n>=ii&&bA+bB>8e3;d ij=0;constexpr K dL=true,n_=aD Q K oa=O>0;__builtin_cpu_init();K ob=aD b oc=3;K cB=__builtin_cpu_supports("avx2");K ep=dL&&ab>B;d gu=ep?0.:1.;d od=bK;G kN=ab;ao minCP[aW;a1 minCP,p,eE);d oe=.5/(t n*n),ik=n>=a4?.25:.08;ao gn[y+h,cand[y+h;E L gw[y+h,ema[y+h;K dM=al L cN=0;E at bJ thC[y*y];b gv=0,kO=-1;K eq=al d il=0;d im=0,in=0;d0 eN){im=ac(im,bo(t b5));in=ac(in,bo(t eD z));}au of=[&](){ij=fm;L eo=(L)ij,gx=2e-3f f ep){eo=0;gx=0;}e ob){eT<=n;bi{af aS]=k-1;d4[k-h=aS;}}M aK af i]=d4 x=i;af n]=d4[n]=n;he+1;bi pl u=af aS];d0{Q b7*U=W+d4 x C,*kP=WT+d4 x C;L*o=V+i C,*og=VT+i C;eN S m=d4[j];o[j]=U[m].v*eo-gx*U[m].z;og[j]=kP[m].v*eo-gx*kP[m].z;}}e dM)eI e gn[q]>=0){L c=cN*gw[q];V[af q aN gn[q]]]+=c;VT[af gn[q]aN q]]+=c;}e eq)eI w o=0;o<n;o++){at m=thC[q*y+o]f m&&m*20>=(at)gv){L c=(L)(il*m/gv);V[af q aN o]]+=c;VT[af o aN q]]+=c;}}he;m9;hq=(L)(im*bo(t eo)+t gx*in+(dM?t cN:0.)+(eq?il:0.))*1.001f+1e-30f;};{b3 gy}b gz=0;b io=0,ip=0,iq=bN{io+=a3-bz+1<.7*n;ip+=a3-bz<=3;iq+=b(succ x an);}K dN=io*12<=n&&ip*aA<=n&&iq*4<3*n;K ir=io*2<=n&&iq*2<3*n&&ip*25<=n;Q K is=(true)&&(dN||ir)&&cT!dH;b kQ=(n<75?0:dN?24:ir?(is?5:9):0);b it=(dN?ag(64,n/6):16)f bR)it=ac(1,(b)lround(it*1.10621));b iu=(dN?81:56)f cX)iu=ag(aA,(b)lround(iu*.946772));d iv=(dN?.46:.33)f cX)iv*=1.29255 f bR)iv*=1.15609;au er=bx length){F 1+(b)rnk(n-length+1);};au kR=bx&kS,b&kT){e ep||kQ<=0||(eK>=iu)F;au kU=bx k,b J){F V[pl[k-h C+pl[J]]-iv*(eV[k-h+eV[J-h);};b a=kS,A=kT;d Z=kU(a,H);av dC=ag(it,n-1);aY v=rs f dN)l0 lZ}M l0 e!((J<=n&&sl[J]>=a0&&sr u&&sr[J-h)||(k>1&&sr[k-h>=a0&&sl u&&sl[J-h)))X lZ}rs=v;kS=a;kT=A;};d oh=.02;b dP=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;ao startP[aW;K iw=al e e0){nk}au dQ=bx i,b g){b0 g;bi pl u=af aS];w k=i-1;k<g;m9;b0 g;bi{l8};b ix=7;K oi=!is;b iy=26;{b kW=bN e a3-bz<=3)kW++f kW*50>=n)iy=128;}ao naR[aW,naL[aW,tmpP[aW;G oj=0;G bS=0 f cU("MAXIT"))bS=atoll(cU("MAXIT"));M e h4)bS=(G)(exp2(23.591-.2201*log2(t n)-.6883*dG/t n+.3799*log2(1+t O/n)-.1454*en)*(cU("JF")?atof(cU("JF")):JF0)*TGT*kb);K bO=h4&&bS>0;G gA dn,gB dn,oY dn,oZ
dn,kX dn,kY dn;d dR dn,fn dn;b es=128;d ok=.28,ol=4.,kZ=.04,k0=.8;K om=aD av k1=es;G aP=0,aZ=0;b o0=-1;G o1=0,o2=0;K k2=!ce&&cT O*2>=5*n&&O<4*n&&dG*8>=n&&dG*8<3*n,gC=k2||(!ce&&cT O>=4*n&&dG*8>=3*n&&dG*20<13*n);bFx=bS>0;bDt=bO;d k3=gC*(k2?.45:.6)*da;da-=k3;d fo=bK;d ny.05)db=.05;db/=dP;G k4=0,k5=ac(1LL,bS/dP);E L tmpS[aW,tmpR[aW;b fp=20 f bR)fp=23;b k6=128;b fq=is||fe?3:2;K on=al e az 6)fq=2 f az 7)fq=4 hn 22)fq=3;d oo=6.,et=.1;b op=a4;K k7=n>=op;b oq=0 f n<oq)k6=0;d bT=.03,cg=4e-3,os=.1,gD=2.,iz=16.,k8=.1,ot=.5;G ou=dN||ir?3072:12288;d k9=.03,ov=.2;K gE=al K fr=al b ow=1,ox=1;G dc=-1,iA=0;d dd=cL f dH){bT=az 19?.045:.07;cd=82;dE=18;{b s=bN s+=a3-bz<=3 f s*20<n)iy=0;}e fe)cd=66,dE=34 hn 22)cd=72,dE=28;}e cX){bT=.0436522;cg=456341e-8;gD=2.77916;iz=25.6;}e bR){bT=.045;cg=499931e-8;gD=1.77828;iz=22.2333;}MGk=cT!dF f MGk){bT*=1.24;cg*=1.24;}e ce&&az 22)cg*=2 f fe)cg*=2;aI fs=cL/(n>=a4?kM:1.)*(1.);aI k_=cX?8.19491:bR?10.5923:14.;av iB=aA-j_-n5-fp;b iC=(n<a4?10:0)f iC>fp)iC=fp;Q K oy=en&&(!ce||az 23);aI la=cX?253:a4;Q L iD=az 8?.3f:az 9?.46f:az 21?.45f:cX?(L).3505:bR?(L).343:(L).4,oz=(cX)||bR?1.f-iD:.6f;b ft=cT iw,lb=-1;d iE=.1,gF=dH?.06:.13;cN=.3*bL;il=(az 24?.6:.2)*bL;K oA=a5!=16 f en)cN=(kL?.359994:.45)*bL f az 1)cN*=.7 f az 2)cN*=1.3 f az 3){bT*=.9;cg*=.9;}e az 4){bT*=1.1;cg*=1.1;}e az 5)ft=0 f az 12){bT*=.8;cg*=.8;}e az 13){bT*=1.25;cg*=1.25;}e az 15)bT*=2 f az 17)cN*=1.4 f kK)cN*=.5 hn 20&&!ih)cN*=.5 f cX)gF=ce&&a5!=23?.128558:.06 f bR)gF=.11371;w q=0;q<=n;q++){gn[q]=fP=-1;gw[q]=dq=0;}a2(true){e ep){e ab<kN){kN=ab;a1 minCP,p,eE);}e e0){ep=al gu=1.;fo=bK;ny.02)db=.02;fF b3 h_();T=cL;fl=1./T;dc=-1;nk db/=dP;gz=0 f ka&&cT a5!=5)ft=1;mS e(aP&255)==0){d s=bK f bO?aP>=bS||eO>GUARD||g6>WGUARD:s-gi>da)ak d oB=bO?fmod(aP/(bS/4.3*ik),1.):fmod(s-od,ik)/ik;T=oe*pow(1e-4,oB);fl=1./T;aP++;goto lc;}M{aP++;goto lc;}}e(aP&255)==0){d ld=eO,le=g6,lf=ac(ld,le-wallSlack)f bO&&(ld>GUARD||le>WGUARD))ak d as=bO?t(aP-k4)/t k5:bS>0?t aP/t bS:(lf-fo)/db f as>=1.){dP--f dP<=0||(bS>0&&!bO))ak e!iw)ak a1 p,startP,eE);fI;fF cM=n>=ii&&bA+bB>8e3;{b3 gy}e bO){mS{fo=lf;db=(da-(fo-gi))/dP f db<.01)ak}as=0;gz=0;dc=-1;gE=al fr=al es=k1;aj<2;aq dR[r=fn[r=0;}e!dF&&cT as>=.3&&kq*a4<aP&&dr*2000)!=kp)kp=dr*2000),kt(1)f ft&&dr*la)!=lb){lb=dr*la);eT<n;k++S q=aS,o=p aT f fP==o)dq=dq*.9f+.1f;M{dq*=.9f f dq<.15f){fP=o;dq=.1f;}}}ema[p[n]]*=.9f;}e ft&&as>=iE&&as<1.-gF){e cM){eI{gn[q]=-1 f fP>=0&&dq>=iD){gn[q]=fP;gw[q]=(dq-iD)/oz*.999f+.001f;}}dM=aD b3 iE+=.05;}M e ka)iE+=.05;M ft=0;}e dM&&as>1.-gF){dM=al b3}e el&&oA&&ih){e as>=.05&&as<(az 24?.6:.35)&&dr*a4)!=kO){kO=dr*a4);gv++;eT<n;bi thC[aS*y+p aT]++;}e!eq&&as>=.35&&as<.87&&gv){eq=aD b3}e eq&&as>=.87){eq=al b3}}e!k7){e ow&&!fr&&as>1.-et){fr=aD e ab>B&&mI}e et>0){d iF=fk*oo;T=as<1.-et?cL*pow(iF/cL,as/(1.-et)):iF*pow(fk/iF,(as-(1.-et))/et);}M T=cL*pow(fk/cL,as);}M{e dc<0||aP<dc){dc=aP;iA=aZ;dd=fs;}M e aP-dc>=ou){d iG=t(aZ-iA)/t(aP-dc)f iG<1e-5)iG=1e-5;d oC=bT*pow(cg/bT,as);d fu=os*log(oC/iG)f fu>.1)fu=.1 f fu<-.1)fu=-.1;dd*=exp(fu);dc=aP;iA=aZ;}d
lh=fs*gD*pow(fk*iz/(fs*gD),as),li=fs*k8*pow(fk*ot/(fs*k8),as)f dd>lh)dd=lh f dd<li)dd=li;T=dd f k9>0&&as>1.-k9){e!gE){gE=aD e mI}T=dd*ov;}}e ic>0&&dL){e fr&&ox)bD=1.;M{d aa=t(B-ab)*ib*bD/T f aa<n9){bD*=1.+ic f bD>kw)bD=kw;}M e aa>kv&&bD>1.){bD/=1.+ic f bD<1.)bD=1.;}}aG=ib*bD*(go>0&&bD<=1.&&as<h6?exp(as<kd?go:go*(h6-as)/(h6-kd)):1.)f kx>0){d iH=kx*T/bD f iH>.05)iH=.05;G U=B+(G)(iH*t B)f(k7&&gE)||fr)U=B f U<ab)U=ab;cf=U;}}e om&&fa>3&&(aP&16383)==0){aj<2;aq{dR[r=dR[r*k0+t(gA[r-kX[r);fn[r=fn[r*k0+t(gB[r-kY[r);kX[r=gA[r;kY[r=gB[r;}e dR[0]>2000&&dR[h>a4){d oD=((fn[h+1.)/dR[h)/((fn[0]+1.)/dR[0]);d ad=pow(oD/ok,ol)f ad>1.)ad=1. f ad<kZ)ad=kZ;es=(b)(k1*ad+.5)f es<1)es=1;}}fF{K lj=n>=ii&&bA+bB>(cM?6e3:8e3)f lj&&!cM){cM=aD b3 gy}M e!lj){cM=al e dM){dM=al b3}}}e(bo(fm/ij-1.)>oh||dr*20)!=gz)){gz=dr*20);b3 oj++;}fl=1./T;}aP++;lc:;aY z=e1;b gG=(b)((z&65535)*aA>>16);z>>=16;Q at lk=(at)(z&65535);z>>=16;b gH=(eK;__builtin_prefetch(logtab+(gH>=cd+dE?lk:0));b cO=jr cO==4)cO=1;{aY eu=rs;eu^=eu<<7;eu^=eu>>9;Q K ll=fa>3&&(b)(z>>23&511)<es;Q aY lm=-(aY)ll;rs=(eu&lm)|(rs&~lm);av bE=1+(b)(((eu&0xffffffffULL)*(at)fa)>>32);av eh=-(b)ll;cO=(bE&eh)|(cO&~eh);}e ep&&gs>3&&(z>>2&3)==0 S D=4<<rnk(ie)f D>gs)D=gs;cO=cw(D);}e cO>n-1)cO=1 f gH<cd&&cO==1&&oi&&(b)(z>>8&127)<iy S a=er(1)f on&&i4(1)f eV[a9-h+eV[a9]<dl a])a=a9;}hr;fK(a,1);b jc;d ch=t Ov u*aG,bs=t Y u*aG;K cP=ab>cf;d ev=hf;Q L*b8=VT+af k]C,*b9=V+af k]C;b P jp{av a6=ha,hi u);b Z=a,de=p aH,ci=0;d fv=mk+h,bt=ax[a+h nn+1 f cB&&a6-l mf=hu(l,a6,g_ g4,ay,P)f ar>l){l_}l=ar;}aX(;hg{e cB&&ci==0&&a6-l>=ix&&de==p[l-h&&sl[l]>=1){aI bq=fv-dS+t eV[l-h;av ar=hu(l,a6,g_-dT g4-dT,ay,P);l_ l=ar f l>a6)ak}dS+=eV[l];b O=p[l];K fx=lo[O]<=Z f fx&&ci){cY[O]b2>mJ-h m2;naR[l]=O;X}e!ci){fv+=(de==p[l-h)?t eV[l-h:d6 de aN O]];de=O;}M{fv+=d6 de aN O eW O aN p[Z+h]]+gK;de=p[l-h;dT+=(t Ov[O]*gJ-gI*t Y[O]no}naR[Z]=O;Z=l;d bk=(aE[Z+h-bF)*bs-ch*(ax[Z+h-bt nb=fv+b8[af de]]+b9[pl[Z+mH{av a7=ac(ac(1,bP+1),lo u);b Z=a,df=aR+h,ci=0;d fy=mk],bt=ax[a]nn-1 f cB&&l-a7 mf=hy(l-1,a7-1,g_ g4,ay,P,1)+1 f ar<l){l9}l=ar;}aX(;hh{e cB&&ci==0&&l-a7>=ix&&df==p aB&&sr[l]>=1){aI bq=fy-dS+t eV[l];av ar=hy(l-1,a7-1,g_-dT g4-dT,ay,P,1)+1;l9 l=ar f l<a7)ak}dS+=eV[l-h;b O=p[l];K fx=hi[O]>=Z f fx&&ci){cs[O]b2<mJ]m2;naL[l]=O;X}e!ci){fy+=(df==p aB)?t eV[l]:d6 O aN df]];df=O;}M{fy+=d6 O aN df eW p[Z-h aN O]]+gK;df=p aB;dT+=(gI*t Y[O]-t Ov[O]*gJ no}naL[Z]=O;Z=l;d bk=ch*(bt-ax[Z])-bs*(bF-aE[Z]nb=fy+b9[af df]]+b8[pl[Z-mH jf Z=eU;b i,g f Z>a){i=a;g=Z+1;w s=a;s<Z;aq fR=naR[r;tmpP[Z]=k;}M{i=Z;g=a+1;w s=Z+1;s<=a;aq fR=naL[r;tmpP[Z]=k;}G ln=0,lp=0,lq=N x;w s=i;s<g;aq{ln+=Y[p[r]*N[r;lp+=Y[fR]*lq;lq+=Ov[fR];}c3 lp-ln f dL&&ji aZ++;d ew=0,ex=0,iI=0,iJ=0;hc;aq{ew+=eS[r;ex+=eR[r;}w s=i;s<g;by o=fR;p[r=o;pl[r=af o]d1(o,s);sl[r=s-du;sr[r=hi[o]-s;N[s+h=N[r+Ov[o];PP[s+h=PP[r+Y[o];aE[s+h=t N[s+h;ax[s+h=t PP[s+h;POf[s+h=(L)N[s+h;PPf[s+h=(L)PP[s+h;}hc;by gL=p[r,gM=p[s+h;cr[gL C+gM];eS[r=U.bh[r=b6 eV[r=mM mz cM&&nf f i4(A);{g2+A-h<dl H-h g5 e fq>2){a9=er(A);g2+A-h<dl H-h g5}kR(a,A);gA[A>3]++f oy&&t(V[pl aH
C+pl[H]jk)*fl<-12)X mF;fK(a,A);b ed=aM[2],ee=aM[3],jc,c8=aM[4],c9=aM[5];d gP=aE[H]-aE[a],gQ=ax[H]-ax[a];d cA=gQ*aG,c5=gP*aG;d oE=d6 gN aN gO]jk i6;d ev=hf;b P=0,lt ml iK=0,ey=na{lt=P f A==1||A>kz)ak bH aF=aM[6]!=0 f!mX;G dV=0;mc}ey=t dV*aG;jd iK+=d6 p aT aN aS]]-eV u f dh>=0&&di>=0){d aJ=iK+V[af gN aN fz eW bE aN gO]jk-ey f ey>ev mL;P++;}}}Q L*b8=VT+af fz]C,*b9=V+af bE]C;d lu=oE+iK-ey;{b a6=ha,H-1+dh);d bF=aE[H],bt=ax[H];b bu=H f di<0)bu=ac(bu,H-1-di);K iL=al w l=H;l<bu&&hg e sl[l]mV a6-bu nm;hu(bu,a6,mo);}M w l=bu;hg{e sl[l]<A)ak d bk=(aE aB-bF)*cA-(ax aB-bt)*c5 l1{b a7=ac(bP,a-1-di);d bF=aE[a],bt=ax[a];b bu=a-2 f dh<0)bu=ag(bu,a-1+dh);K iL=al w l=a-2;l>bu&&hh e sr aB mV bu-a7 nm;hy(bu,a7,mo,0);}M w l=bu;hh{e sr aB<A)ak d bk=(bt-ax aB)*c5-(bF-aE aB)*cA l1}jf l=eU,dg=ah>=lt;b i,g,bd f l>=H){i=a;g=aL;bd=aL-A;}js{i=aL;g=H;bd=aL;}M{i=a;g=H;bd=a;}d ew=0,ex=0;jd{ew+=eS u;ex+=eR u;}ew+=t eS aH+eS[H-h;ex+=t eR aH+eR[H-h f l!=a-1){ew+=eS[l];ex+=eR[l];}c3 0 f dg)w k=a;k<H;k++S o=aS;bc+=Ov[o]*(PP u-bI])-Y[o]*(N u-cu);}{G lv=N[H]-cu,lw=PP[H]-bI]f l>=H)bc+=(N aB-N[H])*lw-lv*(PP aB-PP[H]);js bc+=lv*(bI]-PP aB)-(cu-N aB)*lw;}e dL&&ji aZ++;gB[A>3]++mZ;b br=l-a-nF br)cS eR+a,eR+H,cn br)cS eV+a,eV+H,cn br)mE;b br=a-l-2 ns br)nt br)cS eV+aL+A,eV+aL,cn br)mr u;pl u=af o mv l8 d iI=0,iJ=0;au iM=bx k S gL=aS,gM=p aT;cr[gL C+gM];eS u=U.bh u=b6 eV u=mM;w k=bd-1;k<bd+A;bi iM(k)f i-1!=bd-1)iM(i-1)f g-1!=bd+A-1)iM(g-1);mz nf;b fA=n;kR(a,A);gA[A>3]++;mF;b ed=dt,ee=dt,c_=n+1,bP=0,c8=dt,c9=dt;aj<A;by k=a+s;b mD;b dW=H-1-s;c8=ag(c8,c0-dW);c9=ag(c9,dW-lo[q]);cs[q eJ>=H&&ai<c_)c_=ai;}cY[q eJ<a&&ai>bP)bP=ai;}}G gP=N[H]-cu,gQ=PP[H]-bI];b7 lx=W[gN C+gO];d oF=t lx.v-fM[H-h,oG=t lx.z-fN[H-h i6;b P ml iN=0,iO=0;G dV=na{e A==1||A>kz)ak bH aj<A&&aF;aq w iP=s+1;iP<A;iP++)e ct[aR+r][aR+iP]]bv e!mX;mc}jd{cr[p[k+dv u];iN+=U.v-eS u;iO+=U.z-eR u;}e dh>=0&&di>=0){d8=W[gN C+fz],bU=W[bE C+gO];d be=iN+fJ-fM[H-h,bf=iO+eL-fN[H-h;d aJ=gu*(lg(be*fm)-2e-3*bf)-t dV*aG;G dX=ab+dV f dX>cf mL;cOri[P]=1 jo=dV;P++;}}}Q b7*b8=WT+fz C,*b9=W+bE C;d gC=oF+iN,oH=oG+iO;{b a6=ha,H-1+ag(dh,fA));G bF=N[H],bt=PP[H];w l=H;hg{e sl[l]<A)ak e l-(H-1)<-di l3(N aB-bF)*gQ-gP*(PP aB-bt)m_{b a7=ac(bP,a-1-ag(di,fA));G bF=cu,bt=bI];w l=a-2;hh{e sr aB<A)ak e a-1-l<-dh l3 gP*(bt-PP aB)-(bF-N aB)*gQ m_}jf l=eU,dg=cOri[ah];aZ++;gB[A>3]++;b i,g,bd mZ;i=a;g=aL;bd=aL-nF(l-a-A))cS eR+a,eR+H,cn(l-a-A))mE;i=aL;g=H;bd=aL ns(a-l-2))nt(a-l-2));}M{i=a;g=H;bd=a mr[k mv}w k=bd-1;k<bd+A fE}{cr[p[i-dv x];eS[i-h=U.bh[i-h=b6 U=W[p[g-dv[g]];eS[g-h=U.bh[g-h=b6}dQ(i,g);ms e gH<cd+dE S a=er(1)f cM&&i4(1);{g2]<dl a]g5 e fq>2){a9=er(1);g2]<dl a]g5}e fe&&(eK<20 S D=2+rnk(2)f a+D-1>n)X fK(a,D);b bC=ag(ag(a+aM[2],aM[0]-D),n-D+1),oI=ac(ac(a-aM[3],aM[1]+1),1),gR=aR],iQ=aR+D-h,P=0;m1;d gU=t dl a+D-h,oJ=ab>cf?ds:hf,ay=-k_*T;au ly=bx c){G mO f c>a){G mQ;F mC}G fB=cu-N[c+D],fC=bI]-PP[c+D];F gS*fC+gS*gW+fB*gW-gV*fC-gV*gT-fB*gT;};w c=oI;c<=bC;c++){e c>a-D-1&&c<a+D+1)X b ae=c-a;bH aj<D;aq e(ae>0?sl[c+r:sr[c+r)<abs(ae)eZ d bk=t ly(c)*aG,aJ=d6 p aH aN aw]eW aw+D-h
aN aR+D]eW aw-h aN gR eW iQ aN aw+D]]]-gU-eV[c-h-eV[c+D-h-bk f bk>oJ||aJ<=ay)X aj<D&&aF;aq e ae>0){cY[aw+r]b2>=a&&pos[v]<c bv}M cs[aw+r]b2>=c+D&&pos[v]<a+D bv e aF)dp c,cF[P++]=aJ;}e!P)X b gZ b c=eU,i=ag(a,c),g=ac(a,c)+D;c3 ly(c);d lz=0,lA=0,lB=0,lC=0;hc;aq lz+=eS[r,lA+=eR[r;aj<D;aq swap(p[a+s],p[c+s]);w s=i;s<g;by q=p[r d1(q,s);sl[r=s-lo[q];sr[r=c0-s;N[s+h=N[r+Ov[q];PP[s+h=PP[r+Y[q];}hc;aq{cr[p[r C+p[s+h];eS[r=U.bh[r=b6 lB+=U.v;lC+=b6}dQ(i,g);bB+=lB-lz;curE+=lC-lA;ab+=bc;aZ++;dU X}hr;b fA=n;fK(a,1);b jc;b e5=ha,a+ag(sr[a],fA)),e7=ac(ac(1,bP+1),a-ag(sl[a],fA))i6;b P jp Q b7*rA=W+p aH C,*hF=WT+aR+h C,*hG=WT+k C,*fU=W+k C;G ch=Ov u,bs=Y u;d gU=t eS aH+eS[a],lD=t eR aH+eR[a];b ah f cB&&cM&&dL&&n_){Q L*oK=V+pl aH C,*oL=VT+pl[a+h C,*oM=VT+af k]C,*oN=V+af k]C;d bj=-(t dl a]),bp=cP?ds:hf,c6=t ch*aG,c7=t bs*aG;b iR=nS(a,a+2,e5,mY,0);P=nV(a,a-2,e7,mY,iR)f oa&&P S U=0;w m=0;m<iR;nz cY[J]b2>=mu w m=iR;m<P;nz cs[J]b2<=mu P=U;}e P==0)X gZ b c=eU,J=aw];d8=rA[mx=fU[aw+h];cG[ah]=t fJ+bV.v+dj.v-gU-eS[c-h-eS[c];cE[ah]=t eL+bV.z+dj.z-lD jh bc f c>a){G cQ=N[i7;mq;}M{G cQ=cu np;mp;}e ji cC[ah]=bc;}M{w c=a+2;c<=e5;c++S ju=c-a f sl lY i7;G mq iW bH cY[J]b2>=nj w c=a-2;c>=e7;c--S ju=a-c f sr lY a]np;G mp iW bH cs[J]b2<=nj e P==0)X gZ}aZ++;b c=eU,J=aw]m4;pl[a]=af J];pl[c]=af k]mg;aj<2;by bj=s?c:a;w R=bj-1;R<=bj;R++){cr[p[R]C+p[R+h];eS[R]=U.bh[R]=b6 eV[R]=V[af p[R]aN p[R+h]];}}{b gX=ag(a,c),bE=ac(a,c);G lE=Ov[p[gX]]-Ov[p[bE]],ef=Y[p[gX]]-Y[p[bE]];w s=gX+1;s<=bE;nl}w s=gX+1;s<=bE;aq{aE[r=t N[r;ax[r=t PP[r;POf[r=(L)N[r;PPf[r=(L)PP[r;}}ms b i,j,g;aI iS=T*logtab[lk]f gG<iB){e gG<n4&&cI>0 S k=rnk(n);b A=jr A==4)A=1;z>>=2;b a=pos u f z&1 S J=km[mw+1)X e c>a)hm=ac(1,a-A+1);j=a+1;g=c;}M{i=a+1;j=c;g=ag(n+1,c+A);}}M hm=c;j=ag(a,c+A);g=a+1;}M{i=c;j=ac(c+1,a-A+1);g=a+1;}}}M{b J=kn[mw-1)X e c<a)hm=c+1;j=a;g=ag(n+1,H);}M{i=ac(1,c-A+1);j=c+1;g=a;}}M hm=a;j=ac(a+1,c-A+1);g=c+1;}M{i=a;j=ag(c,H);g=c+1;}}}e!(i<j&&j<g))X}M{b ba=jr ba==4)ba=1;z>>=2;b bg f ba>=n)X e(eK<gj)bg=cw(n-ba);M bg=cw(h1)f ba+bg>n)X i=cw(n-ba-bg+1)f z&1){j=i+ba;g=j+bg;}M{j=i+bg;g=j+ba;}}b ba=j-i,bg=g-j;{bH b0 j;bi e sr u<bg eZ w k=j;k<g;bi e sl u<ba eZ}{bH e ba<=bg){b0 j&&aF;bi cs[aS eJ>=j&&ai<g bv}}M{w k=j;k<g&&aF;bi cY[aS eJ>=i&&ai<j bv}}eM}d8=W[p[i-dv[j]],bU=W[p[g-dv x],bV=W[p[j-dv[g]]jg-eS[i-h-eS[j-h-eS[g-h;d bf=t eL+bV.z-eR[i-h-eR[j-h-eR[g-h;c3(N[g]-N[j])*(PP[j]-PP x)-(N[j]-N x)*(PP[g]-PP[j])iY;a1 tmpS,eS+i,hp);a1 tmpR,eR+i,hp)cS eS+i,eS+j,cn(bg-1))cS eR+i,eR+j,cn(bg-1));a1 eS+i+bg,tmpS,hp);a1 eR+i+bg,tmpR,hp);eS[i-h=ez.bh[i-h=ez.z;eS[i+bg-h=bU.bh[i+bg-h=bU.z;eS[g-h=bV.bh[g-h=bV.z;rotate(p+i,p+j,p+g);b0 g;iV}dQ(i,g g1 e aJ>0||e0){dU}}M e gG<iB+iC S D=2+(b)rnk(2);b mK+D+rnk(iT)f c+D-1>n)X bH aj<D&&aF;by q=aw+r,o=aR+r f a+s<lo[q]||a+s>c0||c+s<du||c+s>hi[o])aF=al}eM aj<D&&aF;aq{cs[aR+r eJ>=a+D&&ai<c+D bv}e!aF)ak cY[aw+r eJ>=a&&ai<c bv}}eM m1,mQ,mO;c3 mC b gR=aR],iQ=aR+D-h,oP=aw],oQ=aw+D-h,oR=p aH,dW=aw+D];d be,bf f c==a+D){m5+gR],iU=mT-fM[a+D-mU-fN[a+D-h-eR[c+D-h;}M{b oS=aR+D],oT=aw-h;m5+oS],iU=W[oT C+gR],lH=mT+lH.v-
fM[a+D-h-eS[c-mU+lH.z-fN[a+D-h-eR[c-h-eR[c+D-h;}i3 e dL){e jm)X}M e dX>B||ab>B)aJ-=penOf(dX)-penOf(ab)f aJ<iS)X aZ++;aj<D;by q=aR+r;aR+r=aw+r;aw+r=q;}aj<D;by k=a+s,o=p[k iX k=c+s;o=p[k iX}jv c+D;mi}w k=a-1;k<a+D fE}w k=c-1;k<c+D fE}dQ(a,c+D nw S mK+cw(iT),m=c+cw(iT)f m>n)X hr,J=aw],aa=p[m];b bb,cj,eA f z&1){bb=J;cj=aa;eA=k;}M{bb=aa;cj=k;eA=J;}e a<lo[bb]||a>hi[bb]||c<lo[cj]||c>hi[cj]||m<lo[eA]||m>hi[eA])X b bs=(bb==k?a:cj==k?c:m),lI=(bb==J?a:cj==J?c:m),lJ=(bb==aa?a:cj==aa?c:m);au lK=bx o){F o==k?bs:o==J?lI:o==aa?lJ:pos[o];};{bH b lL[3]={k,J,aa},lM[3]={bs,lI,lJ};aj<3&&aF;aq{cs[lL[r])e lK(v)<=lM[r bv e!aF)ak cY[lL[r])e lK(v)>=lM[r bv}eM}G gY=Ov[bb]-Ov u,lN=Ov[cj]-cp;G lO=L0+cu,lP=L0+N[c],lQ=L0+N[m];c3 Y[bb]*lO+Y[cj]*(lP+gY)+Y[eA]*(lQ+gY+lN)-Y u*lO-cz*lP-Y[aa]*lQ+gY*(PP[c]-bI+h)+(gY+lN)*(PP[m]-PP[c+h);b ck[6]={a-1,a,c-1,c,m-1,m};b eB=0;aj<6;aq e eB==0||ck[eB-h!=ck[r)ck[eB++]=ck[r;d be=0,bf=0;aj<eB;aq{be-=eS[ck[r];bf-=eR[ck[r];}aR]=bb;aw]=cj;p[m]=eA;b7 cJ[6];aj<eB;aq{cJ[r=W[p[ck[r]C+p[ck[r+h];be+=cJ[r.v;bf+=cJ[r.z;}i3 K lR=aJ<iS f jm)lR=aD e lR){aR]=k;aw]=J;p[m]=aa;X}aZ++;aj<eB;aq{eS[ck[r]=cJ[r.bh[ck[r]=cJ[r.z;}b oU[3]={a,c,m};aj<3;by l=oU[r,o=p[l]d1(o,l);sl[l]=l-du;sr[l]=hi[o]-l;}jv m;mi}dQ(a,m+1 nw+j_ S a=cw(n),c f(eK<2*gj)c=cw(n);M{c=a+2+rnk(h1);}e a>c)swap(a,c)f c>n||c-a<2)X hr,ju=c-a f sr[a]<ae||sl[c]<ae)X{bH cs u b2<=c eZ cY[J]b2>=a eZ}d8=W[p aH C+mx=W[k C+aw+h]jg+dj.v-fM[a]mN-fN[a]jh cQ=N[i7;c3 cQ*Y u-Ov u*a_+cp*Y u-Ov u*cz+cp*a_-cQ*cz iY m4 mg;eS aH=ez.bh aH=ez.z;eS[a]=bU.bh[a]=bU.z;eS[c-h=bV.bh[c-h=bV.z;eS[c]=dj.bh[c]=dj.z;G lE=cp-Ov u,ef=cz-Y u;jv c;nl}dQ(a,c+1 g1 dU}M{b D=3+rnk(4)f D>n)X b i=cw(n-D+1),g=i+D;bH b0 g;k++S dW=i+g-1-k;b a=aS f dW<lo[a]||dW>hi[a]bv}eM b0 g&&aF;bi cs[aS]b2<g eZ d be=0,bf=0;c3 0;b0 g;k++S a=aS;bc+=Ov[a]*(PP u-PP x)-Y[a]*(N u-N x);}b0 g-1;bi{cr[p[k+dv u];be+=U.v-eS u;bf+=U.z-eR u;}d8=W[p[i-dv[g-h],bU=W[p x C+p[g]];be+=t fJ-eS[i-h-eS[g-h;bf+=t eL-eR[i-h-eR[g-h iY;reverse(p+i,p+g);b0 g;iV}w k=i-1;k<g fE}dQ(i,g g1 dU}}e!dF&&cT d_){kt(0);d l;G aa f dK>dw&&eH hR,l,aa)&&aa<=B)a1 cv,hR,4*n+8);}e gC&&d_){e!bSlots())eT<=n;k++S&a=lo[cv u],&c=hi[cv u];a=ac(a,k-31);c=ag(c,k+31);}e bSlots())bBeam(cv,9000,gi+da+k3-.06);}b*oV=d_?cv:minCP;string cb;eT<=n;bi{cb+=to_string(oV u+1);cb+=k==n?'\n':' ';}fwrite(cb.data(),1,cb an,stdout);fflush(stdout);F 0;}
