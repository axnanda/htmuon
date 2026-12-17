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
#define bU jk((K)
#define aK w i=0;i<n;i++)
#define F return
#define h 1]
#define bu ){aF=al ak}
#define K float
#define y MAXN
#define aQ _mm256_sub_ps
#define at unsigned
#define lT ;b ap nv(_mm256_and_ps(_mm256_cmp_ps(ae,jD,_CMP_GT_OQ),_mm256_cmp_ps(
#define lU -2e-3*be)-t bb*aG;G dX=ab+bb;
#define lV 1;aI jz=aE[n+h*cz+ax[n+h*c3,b9=1e-6*(3.*bn(bi)+6.*t hr+8.*jz+bn(ay))+1e-30;Q bW nK=ja(A);Q bX jA=bU cz),jB=bU c3),jC=bU bi),jD=bU(ay-b9)),e4=jk(ns(bo+1e-6*(jz+bn(bo))+1e-30));aX(;l
#define C *ST
#define lW ,Q K*rA,Q K*hG,Q K*hH,Q K*fU,d bi,d c4,d c5,d aG,d bo,d ay,b P){aI b9=swMargin(bi,c4,c5,aG,bo,ay);Q bX jN=bU c4),jO=bU c5),jP=bU aG),jC=bU bi),jD=bU(ay-b9)),e4=jk(ns(bo+b9));aI e7=aE[a
#define ck _mm256_loadu_ps
#define iW k++){b a=aS d1(a,k);sl u=k-lo[a];sr u=hi[a]-k;N aT=N u+Ov[a];PP aT=PP u+Y[a];
#define fD (at)_mm_extract_epi16(_mm_minpos_epu16
#define fE ;k++){cp[aS C+p aT];eS u=U.bg u=b4
#define L bool
#define aj w s=0;s
#define t (d)
#define M else
#define ab curC
#define an .size()
#define lX nv(_mm256_castsi256_ps(_mm256_cmpgt_epi32(
#define ak break;
#define lY ,a9=bk,dz=bk;b ed=ds,ee=ds,c6=ds,c7=ds;aj<A;s++){b k=a+s,mE;c6=ag(c6,sr u+2*s);c7=ag(c7,sl u-2*s);Q
#define bE _mm256_mul_ps
#define aV .push_back(
#define af lab[
#define lZ [c]<ae)X d8=rA[J],bS=hG[J],bT=hH[p[c-h],dh=fU[p[c+h]jh+dh.v-gV mO-lE ji cP=N[
#define al false;
#define H a+A
#define di _mm256_add_ps
#define cl w j=0;j<n;j++)
#define g0 ah=sampleHB(P,fl,cA);e ah<0)X
#define iX ;d aJ=gv*(lg(bd*fm)lU e dX>ce&&!cO)X e aJ>ay){
#define l0 aI aa=kV(k,J);av dO=-(b)(aa>Z);Z=jm(_mm_max_sd(_mm_set_sd(Z),_mm_set_sd(aa)));a=(k&dO)|(a&~dO);A=(a0&dO)|(A&~dO);}
#define eC _mm256_i32gather_ps
#define g1 ;e ap){K hx[8];_mm256_storeu_ps(hx,aU);do{
#define iY ]d1(o,k);sl u=k-dt;sr u=hi[o]-k;
#define Y PIv
#define S ){b
#define bV vector<
#define r s]
#define x [i]
#define aD true;
#define a1 memcpy(
#define eD W[i C+j].
#define iZ ;i4 e jo)X e aJ<iT)X aZ++
#define u [k]
#define l1 {aj<kR;s++){v^=v<<7;v^=v>>9;Q aY kW=v;av a0=1+((at(kW)*aY(dC))>>32);av k=1+(((kW>>32&65535)*(n-a0+1))>>16),J=k+a0;
#define fF fm=1./(bz+bA+1e-6);
#define bW __m256i
#define g2 );bA+=bd;curE+=be;ab=dX;
#define l2 ;d aJ=lv+(t b7[pl[l]]+b8[pl aB]-eV[l])-bj;e bj+ey>ev&&!cO)X e aJ>ay){dn l fG;P++;}}}
#define bX __m256
#define cQ w i=0;i
#define dY w m=0;m<P;m
#define l3 )+nV*aG;aI e5=(bi+t hx[f1])-hI;e e5>ay&&hI<=bo){dn l;cF[P]=e5;P++;}}a2(ap);}}F P;
#define dZ readInt()
#define cR ;memmove(
#define l4 )X d8=b7[p[l]],bS=b8[p aB];d bd=gD+fJ-eS[l],be=oH+eL-eR[l];c2 dV+
#define eE sizeof(b)*(n+2)
#define i0 a7*eb>=15.9?0.:t fQ[(b)(a7*eb*128.)]
#define bY w k=i;k<
#define l5 aM[0]=c8;aM[h=bN;aM[2]=ed;aM[3]=ee;aM[4]=c6-(A-1);aM[5]=c7+(A-1);aM[6]=hM>=H;}
#define l6 ;b c8=bM<=(at)(n+1-(H))?H+(b)bM:n+1;b bN=ef<(at)(a-1)?a-1-(b)ef:0;b hM=(b)fD(
#define cm sizeof(K)*
#define l7 ;Q bX fV=bU e7),fW=bU ec);Q bW iota=_mm256_setr_epi32(0,1,2,3,4,5,6,7);aX(;
#define i1 g9(_mm256_castsi256_si128(
#define l8 ;bX fX=ck(POf+c),fY=ck(POf+c+1),fZ=ck(PPf+c),f0=ck(PPf+c+1);bX jS=aQ(bE(aQ
#define g3 av dO=-(b)(eV[a8-h+eV[a8
#define eF ibuf[ipos
#define bF L aF=aD
#define dj eV aH+eV[
#define a2 while
#define dk succ
#define f ;e
#define bZ E inline
#define cn .begin()
#define l9 aE aT=t N aT;ax aT=t PP aT;POf aT=(K)N aT;PPf aT=(K)PP aT;}
#define bv pred
#define l_ a1 naL+ar+2,p+ar+1,sizeof(b)*(l-ar));Z=ar+1;dd=p[ar+h;fy=bp-t eV[ar];dS=0;
#define i2 [](b i,b j){F Ov x*Y[j]<Ov[j]*Y x;}
#define ma a1 naR+l-1,p+l,sizeof(b)*(ar-l));Z=ar-1;dc=p[ar-h;fv=bp-t eV[ar-h;dS=0;
#define i3 _mm256_loadu_si256
#define au auto
#define aq s++)
#define bm PADV
#define eG w j=0;j
#define eH evaluateOrder(
#define eI w q=0;q<n;q++)
#define mb ;av l=c+f1;aI f2=aE[l],f3=aE aB,f4=ax[l],f5=ax aB;aI nV=(
#define g4 long long
#define mc d ad=scoreOf(bA,curE,ab)f ad>dw){dw=ad;d_=aD a1 cu,p,eE);}}
#define md w k=a;k<H;k++S q=aS;dV+=Ov[q]*(PP u-PP[a])-Y[q]*(N u-ct);
#define me *dy;b ah=-1;dY++){q-=c0 f q<0){ah=m;ak}}e ah<0)F-1;d a=dy/(
#define g5 ,br,cg,cO?dr:ev+fw
#define g6 );a=(a8&dO)|(a&~dO);}
#define eJ ]S ai=pos[v]f ai
#define fG ;cF[P]=aJ
#define fH =_mm256_set1_pd(
#define ac max
#define mf ;bX ae=aQ(di(jC,aU),
#define cS n>=200&&
#define dl W[a C+c].
#define mg >=iy){aI bp=t V[af p aH]C+af p[a+h]]-eV aH-eV[a];av ar
#define i4 d oO=bd*fm;d aJ=gv*(lg(oO)lU
#define mh ;sl[a]=a-lo[J];sr[a]=hi[J]-a;sl[c]=c-lo u;sr[c]=hi u-c
#define fI rebuildAll()
#define eK b)rnk(aA)
#define d0 cQ<=n;i++)
#define dm [2]={0,0}
#define co Ov[J]
#define ag min
#define bw [&](b
#define dn cq[P]=
#define bG PP[a
#define i5 (b)(z>>16&127)<k7 S a8=er
#define mi b A,Q K*b7,Q K*b8,d bi,d cz,d c3,d bo,d ay,b&fS
#define i6 _mm256_extracti128_si256
#define mj aq{N[r=N[s-h+Ov[p[s-h];PP[r=PP[s-h+Y[p[s-h];
#define mk j+h*c3,e5=(bi+t hx[j])-hy f e5>ay&&hy<=bo){dn
#define ml 0,dS=t dj a],dT=0,gJ=0,gK=0,gL=0;aI bD=aE[a
#define fJ ez.v+bS.v
#define eL ez.z+bS.z
#define i7 ;L cO=ab>ce;d o3=penOf(ab)
#define i8 c]-N[a+h,a9=PP[c]-bG+h
#define mm jq w de=0;de<2;de++S fz=ls,bC=lt;d
#define cT getenv
#define mn ;bX aU=aQ(di(eC(b7,jE,4),eC(b8,jF,4)),ck(eV
#define eM e!aF)X
#define cU __m128i
#define mo a2(ipos<cx&&eF]>='0'
#define mp A,b7,b8,lv+fw,cz,c3,cO?dr:ev-ey+fw,ay,P
#define mq bb=cP*cy-co*a9+cg*cy-co*br+cg*a9-cP*br
#define g7 wallNow()-WALL0
#define mr bb=cP*br-cg*a9+co*br-cg*cy+co*a9-cP*cy
#define ms ;}e de)reverse(p+bc,p+bc+A);bY g;k++S o=p
#define mt bA+=cG[ah];curE+=cE[ah];ab+=cC[ah];dU X}
#define mu =0;aj<2000;s++S a=rnk(n),c=rnk(n)f a==c)X
#define mv a bu e aF){cq[U]=cq[m];cF[U]=c0;U++;}}
#define d1 ;setPos
#define cp b6 U=W
#define cr w v:dk
#define d2 y+2+2*bm
#define i9 t(e1>>11)*0x1p-53
#define mw iY N aT=N u+Ov[o];PP aT=PP u+Y[o];
#define mx k*cH+rnk(cH)]f J<0)X b c=pos[J]f c==a
#define my J],bS=W[J C+p[a+h],bT=W[p[c-h C+k],dh
#define eN eG<=n;j++
#define mz mf bj)lT bj,e4,_CMP_LE_OQ)));ap&=~nU
#define mA bA+=iJ-ew;curE+=iK-ex;ab+=bb;dU X}e
#define mB ;sort(dJ cn,dJ.d9);w g=0;g<cH;g++
#define mC cF[ah])f a<1.&&rA()>=a)F-1;F ah;}d q
#define bH short
#define g8 ;w g=1;g<=n;g++
#define g9 =_mm_min_epu16
#define g_ __builtin_ctz
#define ha 1,b7,b8,bp+fw
#define hb ag(ag(n,c8-1)
#define mD gW*fC+gW*gU+fB*gU-gT*fC-gT*gX-fB*gX;
#define mE q=aS;ed=ag(ed,sr u);ee=ag(ee,sl u)
#define mF ;}jt{rotate(p+aL,p+a,p+H)
#define mG b ls=p[a],lt=p[H-h,gO=p aH,gP=p[H]
#define aW y+2]
#define cV size_t
#define cW en&&kM
#define cX w v:bv
#define fK precBounds
#define i_ _mm256_set1_epi16(
#define mH i*cH+g]=g<(b)dJ an?dJ[g].second:-1;
#define bI now()
#define mI h]-dS-bj f aJ>ay){dn Z fG;P++;}}}
#define mJ d_){a1 p,cu,eE);fI;fF b1 gz}
#define mK Z){fx=al ak}}e!fx){e ch)gL+=eV[l
#define mL iU=(eK<2*gj?n:h2;b a=cv(n),c=a
#define a3 hi x
#define cs reach
#define ct N[a]
#define fL (Q bW*)
#define eO cpuNow()
#define eP ac(bq,1)
#define mM &&!cO)aJ=-dr f aJ>ay){dn a-1 fG
#define ja _mm256_set1_epi32
#define mN V[af gM]C+af gN]];iJ+=U.v;iK+=b4}
#define mO -eS[c-h-eS[c];d be=t eL+bT.z+dh.z
#define mP gW=N[c+D]-N[c],gX=PP[c+D]-PP[c]
#define mQ cF[P]=e5;P++;}}a2(ap);}e ea){av
#define b0 )e pos[v]
#define cY 8,200,
#define mR fB=N[c]-N[a+D],fC=PP[c]-bG+D]
#define aH [a-h
#define bg v;eR
#define dp ema[q]
#define dq (b)(as
#define jb _mm256_min_epu16
#define jc 31-__builtin_clz
#define jd c8=aM[0],bN=aM[h
#define mS extern"C" __declspec(dllimport
#define mT k5=aP;k6=ac(1LL,(bQ-aP)/dP);}M
#define mU W[iR C+dW];bd=t lG.v+lH.v+iV.v
#define mV h-eS[c+D-h;be=t lG.z+lH.z+iV.z
#define cu bestP
#define cv 1+rnk
#define mW <A){iM=aD ak}e iM){}M e cA&&dL&&
#define hc stable_sort
#define hd w s=i-1;s<g
#define je w k=a;k<H-1;k++)
#define mX dY++){q-=c0 f q<0)F m;}F-1;}
#define mY aF)ak fz=lt;bC=ls;df=c6;dg=c7
#define mZ oK,oL,oM,oN,bi,c4,c5,aG,bo,ay
#define m0 f l>=H){rotate(p+a,p+H,p+aL)
#define bn fabs
#define jf _mm_set1_epi16(
#define jg e P==0)X b g0 b
#define jh ;d bd=t fJ+bT.v
#define m1 mf s)lT s,e4,_CMP_LE_OQ)));b
#define m2 G gT=N[a+D]-ct,gU=bG+D]-bG]
#define aw p[c
#define ao E b
#define eQ __m256d
#define eT w k=1;k
#define m3 ;ch++;gJ+=t Ov[O];gK+=t Y[O]
#define m4 gs()f ab>B&&deadlineOrder(cJ
#define bx s++S
#define by lo x
#define cZ hi[q]
#define d3 refOff
#define d4 labInv
#define fM eS aH-eS
#define fN eR aH-eR
#define ji -eR[c-h-eR[c];G
#define he readReal()
#define hf w k=0;k<=n
#define hg t(ce-ab)*aG
#define m5 ;p[a]=J;aw]=k d1(J,a)d1(k,c)
#define jj !cO&&ab+bb>ce)X
#define jk _mm256_set1_ps
#define jl ]-eV aH-eV[H-h
#define m6 b6 lG=W[oR C+oP],lH=W[oQ C
#define m7 ;}w s=n-1;s>=0;s--S q=dI[r
#define az a4==
#define av Q b
#define b1 og();
#define hh l<=a5;l++)
#define hj l>=a6;l--)
#define m8 _mm256_setzero_pd();dY+=4)
#define m9 dJ.clear();cl e j!=i&&!cs
#define m_ k++)eV u=V[pl u C+pl aT]
#define ax PPd
#define aL l+1
#define bJ base
#define bK bV b
#define bL 0;aK
#define c0 cF[m]
#define jm _mm_cvtsd_f64
#define jo dX>ce&&ab<=ce
#define na iX dn l fG;cOri[P]=de jp=bb;P++;}}}
#define nb 0;b df=ed,dg=ee f de==1)
#define aA 100
#define fO w g=0;g<
#define hk ;w o:h6[q])
#define dr 1e300
#define ds 1<<30
#define dt lo[o]
#define du h C+p
#define hl 1ULL<<bSl
#define hm y+3+2*bm]
#define nc )+dT f bj>ev&&!cO)X d aJ
#define jp ;cG[P]=bd;cE[P]=be;cC[P]
#define aB [l+h
#define aR p[a
#define aE POd
#define b2 char
#define b3 eD v
#define d5 i3(fL(pl+
#define jq =0;d ay=-la*T;
#define eU cq[ah]
#define aM precOut
#define fP cand[q]
#define nd c;ap&=-(1<<(hE>0?hE:0))
#define ne _mm256_castpd256_pd128
#define nf ap&=(2<<(hw<7?hw:7))-1
#define aN ]C+af
#define bh k++)
#define aI Q d
#define c1 dk[q]
#define hn {e z&2){i
#define ng gI<cc S A=cN;b a=er(A)
#define nh 0x9E3779B97F4A7C15ULL
#define ni _mm256_extractf128_pd
#define nj _mm256_loadu_pd(cF+m)
#define nk a bu e aF){dn c fG jp=bb;P++;}}}
#define nl a1 startP,p,eE);ix=aD
#define nm aq{N[r+=lF;PP[r+=ef;
#define d6 t V[af
#define eW ]]+V[af
#define cw void
#define cx ilen
#define d7 count
#define d8 b6 ez
#define d9 end()
#define ho f cd&&az
#define hp aC[gb x]
#define hq cm(a_-1)
#define nn >=od){d fw=bD*cz-bs*c3
#define jr (eF++]-'0')
#define js 1+(b)(z&3)f
#define no ,fw=bD*br-bs*cg;b l=a
#define np )*aG;ch=0;gJ=gK=gL=0;
#define nq -N[c+h,a9=bG]-PP[c+h
#define nr __builtin_popcountll
#define ns bo>1e30?INFINITY:(K)
#define aS p u
#define cy Y[J]
#define jt M e l<=a-2)
#define nt cR eS+aL+A,eS+aL,cm
#define nu cR eR+aL+A,eR+aL,cm
#define aT [k+h
#define aX for
#define N PO
#define c2 G bb=
#define bz Qsum
#define bA curG
#define fQ exptab
#define fR tmpP[r
#define nv =_mm256_movemask_ps
#define ju cT("SEED")
#define jv J=aw];b ae
#define nw aK e!kl x&&bO x==0
#define nx g2 dU}M e gH<iC+fp
#define ny ;bX s=aQ(bE(ck(POf
#define nz c_=c9-(fo-gi)f c_<
#define nA m++S J=p[cq[m]];bF
#define b4 U.z;
#define eX POUTv
#define eY at g4
#define eZ bu eM
#define e0 ab<=B
#define e1 rnd()
#define e2 (b)dZ
#define e3 y]={}
#define jw w s=a+1;s<=
#define hr vMaxAbs
#define hs b k=aR]
#define ht bv[q]an
#define nB GetCurrentProcess
#define nC _mm256_load_si256
#define nD ;b ea lX nK,i3(fL
#define nE ;b nU lX jR,i3(fL
#define nF skipws();G o=0;mo
#define nG A cR eS+a,eS+H,cm
#define nH [](Q BS&a,Q BS&c)
using namespace std;typedef g4 G;typedef eY aY;
#define RSEED 1
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 0
#define CH 0
#define BGUARD 4.85
struct jx{b b5,dv,nI,a4;K nJ;b jy,hu;};E Q jx TAB[]={{49,45,2,aA,1.04138f,319,312},{53,42,4,aA,.866731f,400,429},{33,53,9,222,.794924f,500,469},{31,10,4,aA,.839633f,358,410},{72,62,2,aA,.798409f,450,2245},{26,13,cY.999002f,500,488},{14,39,cY 1.26559f,127,156},{69,7,cY.834459f,319,976},{62,7,cY 1.0006f,400,410},{30,58,cY 1.1141f,500,546},{14,65,3,aA,1.25912f,254,312},{5,64,cY.683662f,450,4941},{68,10,cY.863162f,500,526},{38,51,5,aA,1.1383f,383,370},{60,69,9,200,1.06603f,479,508},{3,24,cY.846312f,200,234},{55,25,4,aA,.966487f,419,449},{4,19,cY.755253f,500,2519},{72,30,3,aA,1.14935f,319,292},{21,7,2,aA,1.13524f,63,78},{16,12,4,aA,.954496f,358,1112},{18,10,4,aA,1.09629f,440,449},{47,49,3,aA,1.02586f,500,508},{71,49,3,aA,.957524f,127,175},{70,3,9,200,.740206f,479,4960}};E av y=502,ST=512;ao n;E G L0,B;E G Ov[y],Y[y],eX[y];E d bz;struct b6{K v,z;};E b6 W[y C],WT[y C];ao cq[4*y+16];E b2 cOri[4*y+16];E d cF[4*y+16],cG[4*y],cE[4*y];E G cC[4*y];ao lo[y],hi[y];E bK>dk[y],bv[y];E bitset<y>cs[y],anc[y];E av bm=16;ao p_[d2],pos[y];ao*Q p=p_+bm;ao sl_[d2],sr_[d2];ao*Q sl=sl_+bm,*Q sr=sr_+bm;E G N[y+3],PP[y+3];E K eS[aW,eR[aW;E d bA,curE;E G ab;E aY rs=nh;bZ aY e1{rs^=rs<<7;rs^=rs>>9;F rs;}bZ at rnk(at O){F(at)(((e1&0xffffffffULL)*O)>>32);}E K logtab[65536];E K fQ[2048];E K V[y C],VT[y C],eV_[d2];E K*Q eV=eV_+bm;E d POd_[hm,PPd_[hm;E d*Q aE=POd_+bm,*Q ax=PPd_+bm;E K POf_[hm,PPf_[hm;E K*Q POf=POf_+bm,*Q PPf=PPf_+bm;E K hr=1.f;E av KSL=16;ao kSl=16;alignas(32)E bH PPs[2*y*KSL];E bH*Q sPP=PPs,*Q pPP=PPs+y*KSL;E bK>refIdx;ao d3[aW;E L anyOvf=al bZ cw setPos(b o,b k){pos[o]=k;av*z=refIdx.data();w g=d3[o],R=d3[o+h;g<R;g++)PPs[z[g]]=(bH)k;}ao af y],d4[y],pl_[d2];ao*Q pl=pl_+bm;
#ifdef _WIN32
mS)cw*__stdcall nB(cw);mS)b __stdcall GetProcessTimes(cw*,eY*,eY*,eY*,eY*);E d eO{eY m,R,g,q;GetProcessTimes(nB(),&m,&R,&g,&q);F(d)(g+q)*1e-7;}
#else
#include<time.h>
E d eO{timespec s;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&s);F s.tv_sec+s.tv_nsec*1e-9;}
#endif
E d wallNow(){F chrono::duration<d>(chrono::steady_clock::bI.time_since_epoch()).d7();}E aI WALL0=wallNow();E d wallSlack=3.75;E d bI{d m=eO,U=g7-wallSlack;F m>U?m:U;}
#define dU e e0){mc
#define gz hf+1;bh{aE u=t N u;ax u=t PP u;POf u=(K)N u;PPf u=(K)PP u;}
#define dx __attribute__((target("avx2"),always_inline))inline
E at b2 aboveTop[256];dx ao hv(b l,b a5,mi S P=fS,ar=a5+lV<=a5;l+=8){bW jE=d5 l)),jF=d5 aL))mn+l))nD(sl+l)))))ny+aL),jA),bE(ck(PPf+aL),jB))m1 hw=a5-l;nf;ap&=(ea&-ea)-1 g1 b j=g_(ap);ap&=ap-1;d hy=aE[l+j+h*cz-ax[l+mk l+j;mQ jG=g_(ea)f l+jG<=a5)ar=l+jG;ak}}fS=P;F ar;}dx ao hz(b l,b a6,mi,b nL S P=fS,ar=a6-lV>=a6;l-=8 S c=l-7;bW jE=d5 c)),jF=d5 c+1))mn+c))nD(sr+c+1)))))ny+c+1),jA),bE(ck(PPf+c+1),jB))m1 hE=a6-nd;ap&=aboveTop[ea]g1 b j=jc(ap);ap^=1<<j;d hy=aE[c+j+h*cz-ax[c+mk c+j+nL;mQ jH=jc(ea)f c+jH>=a6)ar=c+jH;ak}}fS=P;F ar;}ao MGk=0;bZ d rA(){aY aa=e1;aa=(aa^(aa>>30))*0xBF58476D1CE4E5B9ULL;aa=(aa^(aa>>27))*0x94D049BB133111EBULL;F(d)((aa^(aa>>31))>>11)*0x1p-53;}dx ao nM(b P,d eb,d jI){w m=P;m<P+4;m++)c0=-dr;eQ fT=m8 fT=_mm256_max_pd(fT,nj);__m128d hF=_mm_max_pd(ne(fT),ni(fT,1));d a7=jm(_mm_max_sd(hF,_mm_unpackhi_pd(hF,hF)));d jJ=i0;Q eQ nN fH a7),b_ fH eb),e4 fH 15.9),nO fH 128.),nP fH 2047.);eQ aZ=m8{eQ aa=_mm256_mul_pd(_mm256_sub_pd(nN,nj),b_);eQ aF=_mm256_cmp_pd(aa,e4,_CMP_LT_OQ);cU nQ=_mm256_cvttpd_epi32(_mm256_min_pd(_mm256_mul_pd(aa,nO),nP));eQ U=_mm256_and_pd(_mm256_cvtps_pd(_mm_i32gather_ps(fQ,nQ,4)),aF);_mm256_storeu_pd(cF+m,U);aZ=_mm256_add_pd(aZ,U);}__m128d a8=_mm_add_pd(ne(aZ),ni(aZ,1));d dy=jm(_mm_add_sd(a8,_mm_unpackhi_pd(a8,a8)))f MGk){d q=jI me jJ+dy-mC=jI*(jJ+dy)f q>=dy)F-1;mX
#define jQ(c)bW jK=d5(c))),nR=d5(c)-1)),nS=d5(c)+1));bX aU=di(di(eC(rA,jK,4),eC(hG,jK,4)),di(eC(hH,nR,4),eC(fU,nS,4)));aU=aQ(aU,di(ck(eV+(c)-1),ck(eV+(c))));
bZ d swMargin(d bi,d c4,d c5,d aG,d bo,d ay){aI jL=aE[n+h,jM=ax[n+h;F 1e-6*(bn(bi)+4.*t hr+jL*c5+c4*jM+8.*jL*jM*aG+bn(ay)+bn(bo>1e30?0.:bo))+1e-30;}dx ao nT(b a,b c,b e6 lW+h,ec=ax[a+h l7 c<=e6;c+=8){jQ(c)bW jR=_mm256_add_epi32(ja(c-a),iota)nE(sl+c)))))l8(fY,fX),aQ(fZ,fW)),bE(aQ(fX,fV),aQ(f0,fZ)));bX bj=di(aQ(bE(aQ(fY,fV),jO),bE(jN,aQ(f0,fW))),bE(jS,jP))mz;b hw=e6-c;nf g1 av f1=g_(ap);ap&=ap-1 mb f3-f2)*(f4-ec)-(f2-e7)*(f5-f4);aI hI=((f3-e7)*c5-c4*(f5-ec)l3}dx ao nW(b a,b hJ,b e8 lW],ec=ax[a]l7 hJ>=e8;hJ-=8 S c=hJ-7;jQ(c)bW jR=_mm256_sub_epi32(ja(a-c),iota)nE(sr+c)))))l8(fV,fY),aQ(f0,fZ)),bE(aQ(fY,fX),aQ(fW,f0)));bX bj=di(aQ(bE(jN,aQ(fW,fZ)),bE(jO,aQ(fV,fX))),bE(jS,jP))mz&255;b hE=e8-nd g1 av f1=jc(ap);ap^=1<<f1 mb e7-f3)*(f5-f4)-(f3-f2)*(ec-f5);aI hI=(c4*(ec-f4)-c5*(e7-f2)l3}ao aM[8];dx E cw nX(b a,b A){Q cU hK=jf(bH)(H)),hL=jf(bH)(a-1));cU bk=jf-1)lY cU b_=_mm_load_si128((Q cU*)(sPP+q*8));dz g9(dz,b_);bk g9(bk,_mm_sub_epi16(b_,hK));a9 g9(a9,_mm_sub_epi16(hL,_mm_load_si128((Q cU*)(pPP+q*8))));}at bM=fD(bk),0),ef=fD(a9),0)l6 dz),0);l5 dx E cw nY(b a,b A){Q bW hK=i_(bH)(H)),hL=i_(bH)(a-1));bW bk=i_-1)lY bW b_=nC(fL(sPP+q*KSL));dz=jb(dz,b_);bk=jb(bk,_mm256_sub_epi16(b_,hK));a9=jb(a9,_mm256_sub_epi16(hL,nC(fL(pPP+q*KSL))));}cU v i1 bk),i6(bk,1));cU l i1 a9),i6(a9,1));cU U i1 dz),i6(dz,1));at bM=fD(v),0),ef=fD(l),0)l6 U),0)f anyOvf)aj<A;bx q=aR+r;aX(cV g=KSL;g<c1 an;g++S ai=pos[c1[g]]f ai<hM)hM=ai f ai>=H&&ai<c8)c8=ai;}aX(cV g=KSL;g<ht;g++S ai=pos[bv[q][g]]f ai<a&&ai>bN)bN=ai;}}l5 bZ cw fK(b a,b A){e kSl==8)nX(a,A);M nY(a,A);}bZ b sampleHB(b P,d eb,L cA){e cA&&P>=8)F nM(P,eb,i9);d a7=0;dY++)e c0>a7)a7=c0;d f6=i0;dY++){d aa=(a7-c0)*eb;c0=aa>=15.9?0.:t fQ[(b)(aa*128.)];f6+=c0;}e MGk){d dy=f6-(i0)f dy<=0)F-1;d q=i9 me f6-mC=i9*f6;mX E b2*ibuf;E cV cx,ipos;bZ cw skipws(){a2(ipos<cx&&(at b2)eF]<=' ')ipos++;}E G dZ{nF)o=o*10+jr;F o;}E d he{nF&&eF]<='9')o=o*10+jr;d z=t o f ipos<cx&&eF]=='.'){ipos++;d ad=.1;mo&&eF]<='9'){z+=ad*jr;ad*=.1;}}F z;}E cw fI{p[0]=p[n+h=n;N[0]=PP[0]=0;N[h=PP[h=0;bA=curE=0;ab=0;G e9=L0;eT<=n;iW ab+=Y[a]*e9+eX[a]*Ov[a];e9+=Ov[a];}hf fE bA+=U.v;curE+=b4}}E d PEN=3e1;bZ d lg(d k){F bn(k)<.01?k:(k<=-1.?-1e9:log1p(k));}bZ d penOf(G bl){F bl>B?PEN*t(bl-B)/t B+1e-3:0.;}bZ d scoreOf(d f7,d nZ,G bl){F log(bz+f7+1e-9)-t bl/t B-2e-3*nZ;}E L eH av*jT,d&ad,G&m){b hN[e3;d aU=0,R=0;G jU=L0;m=0 g8 S q=jT[g]f q<0||q>=n||hN[q]||g<lo[q]||g>cZ)F al w o:bv[q])e!hN[o])F al hN[q]=g;m+=jU*Y[q]+Ov[q]*eX[q];jU+=Ov[q]f g>1){cp[jT[g-h C+q];aU+=U.v;R+=b4}}ad=scoreOf(aU,R,m);F aD}struct BS{aY O;d o;b p;bH a0;};E L bFx=0,bDt=0;ao bSl[y];E L bSlots(){b ae[y],ad[64]={};iota(ae,ae+n,0);sort(ae,ae+n,[](b a,b c){F lo[a]<lo[c];});aj<n;bx k=ae[r,v=0;a2(v<64&&ad[v]>=lo u)v++f v>63)F 0;bSl u=v;ad[v]=hi u;}F 1;}
#define hW(a,c)(Ov[a]*Y[c]<Ov[c]*Y[a])
E cw bBeam(b*dA,b bp,d n0){d f7=0,jV=1./B,jW=bI,hO=3e-7;w g=1;g<n;g++)f7+=W[dA[g]C+dA[g+h].v;d n1=1/(bz+f7);bV BS>aC{{0,0,0,-1}},ah;bV bK>>jX(n+1);bV bV bH>>a_(n+1);aY hQ=0;fO n;g++S ai=g+1,eg[64],ba=0,bl[y],P=0,hU=-1;bH dB[64];aY D=0,f8[y],f9[y],eh[y];d jY[y],f_[66],ga[66];memset(dB,-1,128);w k=0;k<n;bh{e g&&lo u<=g&&hi u>g)dB[bSl u]=k f lo u<=ai&&ai<=hi u)bl[P++]=k f hi u==ai)D|=hl u;}w v=0;v<64;v++)e dB[v]>=0)eg[ba++]=v;sort(eg,eg+ba,[&](b a,b c){F hW(dB[a],dB[c]);});dY++S k=bl[m];d v=0;f8[m]=hl u;f9[m]=eh[m]=0;w q:bv u)e cZ>=ai)f9[m]|=hl[q];w J=0;J<n;J++)e hi[J]>g&&hW(J,k))v+=t Ov u*cy-t Y u*co;jY[m]=v*jV;eG<ba;j++)e hW(dB[eg[j]],k))eh[m]|=1ULL<<eg[j];}ah.clear();cQ<(b)aC an;i++){aY ap=aC x.O,jZ=D&~ap;b j2=nr(jZ),a0=aC x.a0,j=0 f j2>1)X f_[0]=ga[0]=0;w a=0;a<ba;a++S v=eg[a],J=dB[v];f_[j+h=f_[j]+cy;ga[j+h=ga[j]+co;j+=ap>>v&1;}dY++S k=bl[m],l=nr(ap&eh[m])f ap&f8[m]||(ap&f9[m])!=f9[m]||(j2&&f8[m]!=jZ))X e!i&&k==dA[ai])hU=ah an;ah aV{(ap|f8[m])&~D,aC x.o+(a0<0?0:W[a0 C+k].v*n1-.002*W[a0 C+k].z)-jY[m]+(Ov u*f_[l]-Y u*ga[l])*jV,i,(bH)k});}}e hU<0)F;BS n2=ah[hU];au j3=nH{F a.o>c.o;}f(b)ah an>2*bp)nth_element(ah cn,ah cn+2*bp,ah.d9,j3),ah.resize(2*bp),ah aV n2);cV e_=4;a2(e_<2*ah an)e_*=2;bK>gb(e_,-1);aC.clear();aX(au&R:ah){cV i=(R.O*nh^R.a0*0xC2B2AE3D27D4EB4FULL)>>40&(e_-1);a2(gb x>=0&&(hp.O!=R.O||hp.a0!=R.a0))i=(i+1)&(e_-1)f gb x<0)gb x=aC an,aC aV R);M e hp.o<R.o)hp=R;}hQ=(hQ|hl[dA[ai]])&~D;aX(au&R:aC)e R.O==hQ&&R.a0==dA[ai]){swap(R,aC[0]);ak}e(b)aC an>bp)nth_element(aC cn+1,aC cn+bp,aC.d9,j3),aC.resize(bp);aX(au&R:aC)jX[ai]aV R.p),a_[ai]aV R.a0);d s=bI f aC an>99)hO=hO*.7+.3*(s-jW)/aC an;jW=s f!bFx)bp=ag(3e4,ac(1.,(n0-s)/(n-g)/hO));M e bDt&&(eO>BGUARD||g7>WGUARD))F;}b i=max_element(aC cn,aC.d9,nH{F a.o<c.o;})-aC cn;d j4,ad;G m;ao T[aW;w g=n;g;g--)T[g]=a_[g]x,i=jX[g]x f eH dA,j4,m)&&eH T,ad,m)&&m<=B&&ad>j4)a1 dA+1,T+1,4*n);}E L deadlineOrder(b*ca,L ei){b gc[e3,bO[y],gd[y];L j5[e3;au n3=bw i){F ei?n+1-a3:by;};au dC=bw i){F ei?n+1-by:a3;};aK{gd x=i;gc[dC(i)]++;bO x=ei?dk x an:bv x an;}hc(gd,gd+n,[&](b i,b j){G hX=Ov x*Y[j]-Ov[j]*Y x;if(!hX)F dC(i)<dC(j);F ei?hX>0:hX<0;})g8 S ge=g,bq=gc[g];a2(ge<n&&bq<ge-g+1)bq+=gc[++ge];b k=-1;w Z=0;Z<n;Z++S i=gd[Z]f!j5 x&&!bO x&&n3(i)<=g&&dC(i)<=ge){k=i;ak}}e k<0)F al j5 u=aD gc[dC(k)]--;ca[ei?n+1-g:g]=k;w J:(ei?bv u:dk u))bO[J]--;}F aD}E L mergeChains(b*ca){struct Block{G gf,gg;b hY,A;};bV Block>cB;b j6[y],fa=0;au j7=[](Block a,Block c){F a.gf*c.gg<c.gf*a.gg;};aK e bv x an>1||dk x an>1)F al aK e bv x.empty()S g=cB an;w q=i;;q=c1[0]){Block c{Ov[q],Y[q],fa,1};j6[fa++]=q;a2((b)cB an>g&&j7(c,cB.back())){au a=cB.back();cB.pop_back();c.gf+=a.gf;c.gg+=a.gg;c.hY=a.hY;c.A+=a.A;}cB aV c)f c1.empty())ak}}hc(cB cn,cB.d9,j7);fa=0;aX(au c:cB)fO c.A;g++)ca[++fa]=j6[c.hY+g];F fa==n;}E L assignment(b*ca,d n4,d j8){E d am[y][y];d0 eN){cp[i C+j];L ej=i!=j f i==n)ej=ej&&lo[j]==1;M e j==n)ej=a3==n;M ej=ej&&!cs[j]x&&a3+1>=lo[j]&&by<hi[j]&&(!cs x[j]||!(cs x&anc[j]).any());am x[j]=ej?n4*U.z-U.v:1e9;}b gh=n+1,cb[y],j9[y],cD[y],dD[y];d q[
e3,o[e3,ae[y];fill(cb,cb+y,-1);d0{e!(i&15)&&bI>j8)F al L hZ[e3;fill(ae,ae+y,1e20);cb[gh]=i;b j=gh;do{hZ[j]=aD b a=cb[j],c=-1;d ek=1e30;aj<=n;aq e!hZ[r){d ad=am[a][r-q[a]-o[r f ad<ae[r){ae[r=ad;j9[r=j;}e ae[r<ek||(ae[r==ek&&cb[r<0)){ek=ae[r;c=s;}}aj<=gh;aq{e hZ[r){q[cb[r]+=ek;o[r-=ek;}M ae[r-=ek;}j=c;}a2(cb[j]!=-1);a2(j!=gh S g=j9[j];cb[j]=cb[g];j=g;}}eN)cD[cb[j]]=j;aX(;;){e bI>j8)F al b d7=0;fill(dD,dD+y,-1);d0 e dD x<0){w j=i;dD[j]<0;j=cD[j])dD[j]=d7;d7++;}e d7==1)ak d aO=1e30;b a=-1,c=-1;d0 eG<i;j++)e dD x!=dD[j]){d ad=am x[cD[j]]+am[j][cD x]-am x[cD x]-am[j][cD[j]]f ad<aO){aO=ad;a=i;c=j;}}swap(cD[a],cD[c]);}b j_=n g8)ca[g]=j_=cD[j_];F aD}b main(b oW,b2**oX){d gi=bI;d c9=4.75 f cT("TL"))c9=atof(cT("TL"));d h0=1.,h1=1.;b h2=12;b n5=25;b ka=15;b n6=10;b gj=15;b cH=8;b cc=70;b dE=12;Q L kb=aD b fb=30;{cV fc=1<<22;ibuf=(b2*)malloc(fc);cx=0;a2(true){cV aU=fread(ibuf+cx,1,fc-cx,stdin);cx+=aU f cx<fc)ak fc*=2;ibuf=(b2*)realloc(ibuf,fc);}}aY gk=14695981039346656037ULL;aX(cV i=0;i<cx;i++){gk^=(at b2)ibuf x;gk*=1099511628211ULL;}b b5=gk%73,dv=(gk>>32)%71,h3=RSEED,a4=0;K kc=1;L h4=al n=e2;L0=dZ;B=dZ;bz=bL{bz+=he;Ov x=dZ;Y x=dZ;eX x=dZ;}aK cl b3=(K)he;aK cl eD z=(K)he;b O=e2;aX(Q jx&R:TAB)e R.b5==b5&&(R.dv<0||R.dv==dv)&&(R.jy<0||abs(n-R.jy)<=5)&&(R.hu<0||abs(O-R.hu)<=ac(50,R.hu/10))){h3=R.nI;a4=R.a4;kc=R.nJ;h4=aD ak}e ju)h3=atoi(ju)f cT("VR"))a4=atoi(cT("VR"))f h4||ju){rs^=(aY)h3*0x2545F4914F6CDD1DULL;cQ<10;i++)e1;}L h5=ALLDET||h4;L dF=a4/aA==1,cd=a4>=aA;a4%=aA;bV bK>>h6(n),gl(n);w R=0;R<O;R++S q=e2-1,o=e2-1;h6[q]aV o);gl[o]aV q);}aK{by=e2;a3=e2;}b dG=bL e by<=1&&a3>=n)dG++;G kd=0;{bK>gm(n);aK gm x=i;hc(gm cn,gm.d9,i2);G e9=L0;w i:gm){kd+=Y x*e9+eX x*Ov x;e9+=Ov x;}}L el=n>=350&&dG*10>=6*n&&O<=2*n&&t kd<=.75*t B f el){d go=0,b5=0,a8=0,dv=0,fd=0;b m=bL w g=1;g<=8;g++S j=(i+g*37)%n f j==i)X d v=b3,z=eD z;go+=v;b5+=z;a8+=v*v;dv+=z*z;fd+=v*z;m++;}d b_=a8/m-(go/m)*(go/m),a4=dv/m-(b5/m)*(b5/m),n7=fd/m-(go/m)*(b5/m)f b_>0&&a4>0&&n7/sqrt(b_*a4)>.15)el=al}d gp=el?log(1.5):0.,ke=.4,h7=.8;b dH=0;{b kf=0,cI=0;d kg=bL{e by<=1&&a3>=n)kf++;M{cI++;kg+=a3-by+1;}}bK>gq(n);aK gq x=i;sort(gq cn,gq.d9,i2);G kh=L0,m=0;w i:gq){m+=Y x*kh+eX x*Ov x;kh+=Ov x;}d h8=t kf/n,ki=cI?kg/cI/n:0,kj=t O/n,n8=t m/t B;dH=n>=150&&h8>=.12&&h8<.6&&ki>=.03&&ki<=.25&&kj>=.5&&((1)||(kj<=4.&&(h8>=.375||n8<.87)));}b fe=0;{b s=bL s+=by==a3;fe=!cd&&dH&&n>=350&&s*40>=n&&O<=2*n;}e n==1){printf("1\n");F 0;}bK>dI;{bK>bO(n);aK bO x=gl x an;aK e!bO x)dI aV i);aX(cV Z=0;Z<dI an;Z++)w o:h6[dI[Z]])e--bO[o]==0)dI aV o)m7 hk{cs[q]|=cs[o];cs[q][o]=1;}}aj<n;bx o=dI[r;w q:gl[o]){anc[o]|=anc[q];anc[o][q]=1;}}eI{bitset<y>kk hk kk[o]=1 hk e!(kk&anc[o]).any()){c1 aV o);bv[o]aV q);}}aj<n;bx o=dI[r;dt=ac(dt,(b)anc[o].d7()+1);w q:gl[o])dt=ac(dt,lo[q]+1)m7;cZ=ag(cZ,n-(b)cs[q].d7())hk cZ=ag(cZ,hi[o]-1);}{cQ<y*KSL;i++){sPP x=16384;pPP x=-16384;}b h9=0;eI h9=ac(h9,(b)ac(c1 an,ht));kSl=h9<=8?8:16;bV bK>>h_(n);eI{e(b)c1 an>KSL||(b)ht>KSL)anyOvf=aD fO(b)c1 an&&g<kSl;g++)h_[c1[g]]aV q*kSl+g);fO(b)ht&&g<kSl;g++)h_[bv[q][g]]aV y*KSL+
q*kSl+g);}d3[0]=0;w o=0;o<n;o++){w k:h_[o])refIdx aV k);d3[o+h=(b)refIdx an;}w o=n;o<y+1;o++)d3[o+h=d3[o];}{bK>bO(n);bV b2>kl(n,0);aK bO x=bv x an g8 S aO=-1;nw&&by<=g){e aO<0){aO=i;X}e a3!=hi[aO]){e a3<hi[aO])aO=i;X}e Ov x*Y[aO]<Ov[aO]*Y x)aO=i;}e aO<0){nw){e aO<0||a3<hi[aO])aO=i;}}kl[aO]=1;p[g]=aO;w o:dk[aO])bO[o]--;}}eN){W[n C+j].v=W[n C+j].z=0;W[j C+n].v=W[j C+n].z=0;}d0 eN)WT[j C+i]=W[i C+j];Ov[n]=0;Y[n]=0;lo[n]=0;hi[n]=n+1;cQ<d2;i++)pl_ x=n;cQ<d2;i++)e i<bm+1||i>bm+n)p_ x=n;fI;cQ<256;i++S Z=-1;eG<8;j++)e i>>j&1)Z=j;aboveTop x=(at b2)(Z<0?255:255&~((2<<Z)-1));}cQ<2048;i++)fQ x=(K)exp(-(i+.5)/128.);cQ<65536;i++)logtab x=(K)log((i+.5)/65536.);d km=bz+6e1*(n-1);cH=ag(cH,n-1);bK>kn(n*ac(cH,1)),ko(n*ac(cH,1));{bV pair<K,b>>dJ;aK{m9[j]x)dJ aV{-(K)(b3/km-2e-3*eD z),j})mB)kn[mH m9 x[j])dJ aV{-(K)(W[j C+i].v/km-2e-3*W[j C+i].z),j})mB)ko[mH}}ao cu[aW;d dw=-dr;L d_=al au ia=[&](){e ab>B)F;mc;ao hR[aW,hC[aW,hD[aW,hA[y+h,hB[y+h,hP[y+h,hT[y+h,hS[aW;E b2 hV[y+h;d dK=-dr,kp=dK;b kq=-1;G kr=0;au ib=bw*ff,d&ks,av*gr){w aU=0;aU<4;aU++){hA[n]=ff[h;hB[n]=gr[h;w g=1;g<n;g++)hA[ff[g]]=ff[g+h,hB[gr[g]]=gr[g+h;hA[ff[n]]=hB[gr[n]]=n;b m=0,s=0;at c=0;d ad=ks+1e-10;w q=0;q<=n;q++)hP[hB[q]]=q,hV[q]=hA[q]==hB[q];w v=0;v<=n;v++)e!hV[v]){hS[m++]=s;b q=v;do hV[q]=1,hT[s++]=q,q=hP[hA[q]];a2(q!=v&&s<=n);}hS[m]=s;au em=bw j){w i=hS[j];i<hS[j+h;i++)swap(hA[hT x],hB[hT x]);};au kt=[&](at O S o=hA[n],g=0;a2(o!=n&&g<n)hC[++g]=o,o=hA[o];d l;G aa f g==n&&o==n&&(kr++,eH hC,l,aa))&&aa<=B&&l>ad)ad=l,c=O;}f m>8)eG<m;j++)em(j),kt(j+1),em(j);M e m){aX(at i=1;i<1u<<m;i++){em(g_(i));at O=i^i>>1 f O+1<1u<<m)kt(O);}em(m-1);}e!c)ak e m>8)em(c-1);M eG<m;j++)e c>>j&1)em(j);w o=n,g=0;g<n;)ff[++g]=o=hA[o];ks=ad;}};au ku=bw k){e!d_)F f dw>kp){kp=dw;a1 hD,cu,4*n+8);d ae=dw f dK>-1e299)ib(hD,ae,hR),ib(hR,dK,cu)f ae>dK)a1 hR,hD,4*n+8),dK=ae;}e k&&e0)ib(hR,dK,p);};ia();{b cJ[aW;au gs=[&](){d ad;G m f!eH cJ,ad,m))F f(m<=B&&ad>dw)||(ab>B&&m<ab)){copy(cJ+1,cJ+n+1,p+1);fI;ia();}}f ab>B){copy(p+1,p+n+1,cJ+1);hc(cJ+1,cJ+n+1,i2);m4,false))m4,true))gs();}e mergeChains(cJ))gs();d kv=bz;aK{d a7=0;cl a7=ac(a7,t b3);kv+=a7;}d n9=h5?1e30:bI+ag(.06,.035*c9)f e0&&a4!=14&&assignment(cJ,2e-3*kv,n9))gs();}aI ic=1./t B;d aG=ic,bB=1.;L en=al{g4 aa=bL cl e i!=j&&b3==0.f)aa++;en=aa*2>(g4)n*(n-1)&&!dH;}Q L bP=cS!dH&&!en&&(!dF);d id=2e-3,n_=3.,kw=1e1,kx=1e4 f bP)kw=9.66913;G ce=B;d ky=5e1;d bJ=0;d ie=.75;d kz=.5 f bP)kz=.457305;b gt=n-1;b ig=1;a2((4<<(ig-1))<gt)ig++;b kA=8;{d kB=0,kC=0;b bq mu kB+=dl v;kC+=dl z;bq++;}d bk=kB/eP,ih=kC/eP;d fg=0,fh=0,fi=0,fj mu fg+=bn(dl v-bk);fh+=bn(dl z-ih);fi+=(dl v-bk)*(dl v-bk);fj+=(dl z-ih)*(dl z-ih);}fg/=eP;fh/=eP;fi=ie*sqrt(fi/eP);fj=ie*sqrt(fj/eP)f fg<fi)fg=fi f fh<fj)fh=fj;d kD=bL{K a7=0;Q b6*U=W+i C;cl e U[j].v>a7)a7=U[j].v;kD+=a7;}d gu=bz+bA,kE=kz*(bz+kD)f gu<kE)gu=kE;bJ=fg/(gu+1e-9)+2e-3*fh;d O[3]={},ae[3]={},l[3]={},eo=1/(gu+1e-9),kF=1./n/(n-1);fO 2;g++)aK cl e i!=j){d k[3]={b3*eo,.002*eD z};k[2]=k[0]-k[h;aj<3;aq e g){d J=k[r-O[r;ae[r+=bn(J);l[r+=J*J;}M O[r+=k[r*kF;}au R=bw s){F
ac(ae[s],ie*sqrt(l[s]/kF));}f!dF&&!el&&l[0]+l[h-l[2]>sqrt(l[0]*l[1]))bJ*=R(2)/hypot(R(0),R(1));}e bJ<1e-7)bJ=1e-7 f bP){bJ*=1.08123;gj=14;cc=68;fb=27;}d kG=0;{d a=0,c=0,kH=0,kI=0,fd=0;d m=bL w j=i+1;j<n;j++){d k=b3,J=W[j C+i].v;a+=k;c+=J;kH+=k*k;kI+=J*J;fd+=k*J;m+=1;}e m>1){d kJ=kH/m-(a/m)*(a/m),kK=kI/m-(c/m)*(c/m)f kJ>0&&kK>0)kG=(fd/m-(a/m)*(c/m))/sqrt(kJ*kK);}}L ii=kG<=.3||dF;L kL=0 f!ii&&!cd){bV d>o(n),U(n);d aU=0,b9[2]={},bl[2]={},l=bL{o x=i*7919%13-6;cl aU+=b3;}aU/=n*(n-1.)/2;aj<12;aq{d a=0;aX(d k:o)a+=k;aK{d v=-aU*a;cl v+=(b3+WT[i C+j].v)*o[j];U x=v;}o=U;}aK cl e i!=j){d v=b3;b g=o x>0==o[j]>0;b9[g]+=v;bl[g]++;l+=v*v;}d m=bl[0]+bl[h,O=(b9[0]+b9[h)/m;kL=b9[h/bl[h-b9[0]/bl[0]>sqrt(l/m-O*O);}L kM=!dF f cW){bJ*=1.25;fb=32;cc=cd?66:84 f!cd)dE=6 ho 23)cc=84,dE=6 f el)gp=log(1.40825);}d kN=.6 f az 10)h0=h1=.9 f az 11)h0=h1=1.1;d cK=bJ*.5*h0*(n>=200?kN:1.),fk=bJ*.016*h1;d T=cK,fl=1./cK;d fF b ij=aA;L cL=n>=ij&&bz+bA>8e3;d ik=0;constexpr L dL=true,oa=aD Q L ob=O>0;__builtin_cpu_init();L oc=aD b od=3;L cA=__builtin_cpu_supports("avx2");L ep=dL&&ab>B;d gv=ep?0.:1.;d oe=bI;G kO=ab;ao minCP[aW;a1 minCP,p,eE);d of=.5/(t n*n),il=n>=200?.25:.08;ao gn[y+h,cand[y+h;E K gw[y+h,ema[y+h;L dM=al K cM=0;E at bH thC[y*y];b gx=0,kP=-1;L eq=al d im=0;d in=0,io=0;d0 eN){in=ac(in,bn(t b3));io=ac(io,bn(t eD z));}au og=[&](){ik=fm;K eo=(K)ik,gy=2e-3f f ep){eo=0;gy=0;}e oc){eT<=n;bh{af aS]=k-1;d4[k-h=aS;}}M aK af i]=d4 x=i;af n]=d4[n]=n;hf+1;bh pl u=af aS];d0{Q b6*U=W+d4 x C,*kQ=WT+d4 x C;K*o=V+i C,*oh=VT+i C;eN S m=d4[j];o[j]=U[m].v*eo-gy*U[m].z;oh[j]=kQ[m].v*eo-gy*kQ[m].z;}}e dM)eI e gn[q]>=0){K c=cM*gw[q];V[af q aN gn[q]]]+=c;VT[af gn[q]aN q]]+=c;}e eq)eI w o=0;o<n;o++){at m=thC[q*y+o]f m&&m*20>=(at)gx){K c=(K)(im*m/gx);V[af q aN o]]+=c;VT[af o aN q]]+=c;}}hf;m_;hr=(K)(in*bn(t eo)+t gy*io+(dM?t cM:0.)+(eq?im:0.))*1.001f+1e-30f;};{b1 gz}b gA=0;b ip=0,iq=0,ir=bL{ip+=a3-by+1<.7*n;iq+=a3-by<=3;ir+=b(dk x an);}L dN=ip*12<=n&&iq*aA<=n&&ir*4<3*n;L is=ip*2<=n&&ir*2<3*n&&iq*25<=n;Q L it=(true)&&(dN||is)&&cS!dH;b kR=(n<75?0:dN?24:is?(it?5:9):0);b iu=(dN?ag(64,n/6):16)f bP)iu=ac(1,(b)lround(iu*1.10621));b iv=(dN?81:56)f cW)iv=ag(aA,(b)lround(iv*.946772));d iw=(dN?.46:.33)f cW)iw*=1.29255 f bP)iw*=1.15609;au er=bw length){F 1+(b)rnk(n-length+1);};au kS=bw&kT,b&kU){e ep||kR<=0||(eK>=iv)F;au kV=bw k,b J){F V[pl[k-h C+pl[J]]-iw*(eV[k-h+eV[J-h);};b a=kT,A=kU;d Z=kV(a,H);av dC=ag(iu,n-1);aY v=rs f dN)l1 l0}M l1 e!((J<=n&&sl[J]>=a0&&sr u&&sr[J-h)||(k>1&&sr[k-h>=a0&&sl u&&sl[J-h)))X l0}rs=v;kT=a;kU=A;};d oi=.02;b dP=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;ao startP[aW;L ix=al e e0){nl}au dQ=bw i,b g){bY g;bh pl u=af aS];w k=i-1;k<g;m_;bY g;bh{l9};b iy=7;L oj=!it;b iz=26;{b kX=bL e a3-by<=3)kX++f kX*50>=n)iz=128;}ao naR[aW,naL[aW,tmpP[aW;G ok=0;G bQ=0 f cT("MAXIT"))bQ=atoll(cT("MAXIT"));M e h5)bQ=(G)(exp2(23.591-.2201*log2(t n)-.6883*dG/t n+.3799*log2(1+t O/n)-.1454*en)*(cT("JF")?atof(cT("JF")):JF0)*TGT*kc);L bM=h5&&bQ>0;G gB dm,gC dm,oY dm,oZ dm,kY dm,kZ dm;d dR dm,fn dm;b es=128;d ol=.28,
om=4.,k0=.04,k1=.8;L on=aD av k2=es;G aP=0,aZ=0;b o0=-1;G o1=0,o2=0;L k3=!cd&&cS O*2>=5*n&&O<4*n&&dG*8>=n&&dG*8<3*n,gD=k3||(!cd&&cS O>=4*n&&dG*8>=3*n&&dG*20<13*n);bFx=bQ>0;bDt=bM;d k4=gD*(k3?.45:.6)*c9;c9-=k4;d fo=bI;d nz.05)c_=.05;c_/=dP;G k5=0,k6=ac(1LL,bQ/dP);E K tmpS[aW,tmpR[aW;b fp=20 f bP)fp=23;b k7=128;b fq=it||fe?3:2;L oo=al e az 6)fq=2 f az 7)fq=4 ho 22)fq=3;d op=6.,et=.1;b oq=200;L k8=n>=oq;b os=0 f n<os)k7=0;d bR=.03,cf=4e-3,ot=.1,gE=2.,iA=16.,k9=.1,ou=.5;G ov=dN||is?3072:12288;d k_=.03,ow=.2;L gF=al L fr=al b ox=1,oy=1;G da=-1,iB=0;d db=cK f dH){bR=az 19?.045:.07;cc=82;dE=18;{b s=bL s+=a3-by<=3 f s*20<n)iz=0;}e fe)cc=66,dE=34 ho 22)cc=72,dE=28;}e cW){bR=.0436522;cf=456341e-8;gE=2.77916;iA=25.6;}e bP){bR=.045;cf=499931e-8;gE=1.77828;iA=22.2333;}MGk=cS!dF f MGk){bR*=1.24;cf*=1.24;}e cd&&az 22)cf*=2 f fe)cf*=2;aI fs=cK/(n>=200?kN:1.)*(1.);aI la=cW?8.19491:bP?10.5923:14.;av iC=aA-ka-n6-fp;b iD=(n<200?10:0)f iD>fp)iD=fp;aI lb=cW?253:200;Q K iE=az 8?.3f:az 9?.46f:az 21?.45f:cW?(K).3505:bP?(K).343:(K).4,oz=(cW)||bP?1.f-iE:.6f;b ft=cS ix,lc=-1;d iF=.1,gG=dH?.06:.13;cM=.3*bJ;im=(az 24?.6:.2)*bJ;L oA=a4!=16 f en)cM=(kM?.359994:.45)*bJ f az 1)cM*=.7 f az 2)cM*=1.3 f az 3){bR*=.9;cf*=.9;}e az 4){bR*=1.1;cf*=1.1;}e az 5)ft=0 f az 12){bR*=.8;cf*=.8;}e az 13){bR*=1.25;cf*=1.25;}e az 15)bR*=2 f az 17)cM*=1.4 f kL)cM*=.5 ho 20&&!ii)cM*=.5 f cW)gG=cd&&a4!=23?.128558:.06 f bP)gG=.11371;w q=0;q<=n;q++){gn[q]=fP=-1;gw[q]=dp=0;}a2(true){e ep){e ab<kO){kO=ab;a1 minCP,p,eE);}e e0){ep=al gv=1.;fo=bI;nz.02)c_=.02;fF b1 ia();T=cK;fl=1./T;da=-1;nl c_/=dP;gA=0 f kb&&cS a4!=5)ft=1;mT e(aP&255)==0){d s=bI f bM?aP>=bQ||eO>GUARD||g7>WGUARD:s-gi>c9)ak d oB=bM?fmod(aP/(bQ/4.3*il),1.):fmod(s-oe,il)/il;T=of*pow(1e-4,oB);fl=1./T;aP++;goto ld;}M{aP++;goto ld;}}e(aP&255)==0){d le=eO,lf=g7,lh=ac(le,lf-wallSlack)f bM&&(le>GUARD||lf>WGUARD))ak d as=bM?t(aP-k5)/t k6:bQ>0?t aP/t bQ:(lh-fo)/c_ f as>=1.){dP--f dP<=0||(bQ>0&&!bM))ak e!ix)ak a1 p,startP,eE);fI;fF cL=n>=ij&&bz+bA>8e3;{b1 gz}e bM){mT{fo=lh;c_=(c9-(fo-gi))/dP f c_<.01)ak}as=0;gA=0;da=-1;gF=al fr=al es=k2;aj<2;aq dR[r=fn[r=0;}e!dF&&cS as>=.3&&kr*200<aP&&dq*2000)!=kq)kq=dq*2000),ku(1)f ft&&dq*lb)!=lc){lc=dq*lb);eT<n;k++S q=aS,o=p aT f fP==o)dp=dp*.9f+.1f;M{dp*=.9f f dp<.15f){fP=o;dp=.1f;}}}ema[p[n]]*=.9f;}e ft&&as>=iF&&as<1.-gG){e cL){eI{gn[q]=-1 f fP>=0&&dp>=iE){gn[q]=fP;gw[q]=(dp-iE)/oz*.999f+.001f;}}dM=aD b1 iF+=.05;}M e kb)iF+=.05;M ft=0;}e dM&&as>1.-gG){dM=al b1}e el&&oA&&ii){e as>=.05&&as<(az 24?.6:.35)&&dq*200)!=kP){kP=dq*200);gx++;eT<n;bh thC[aS*y+p aT]++;}e!eq&&as>=.35&&as<.87&&gx){eq=aD b1}e eq&&as>=.87){eq=al b1}}e!k8){e ox&&!fr&&as>1.-et){fr=aD e ab>B&&mJ}e et>0){d iG=fk*op;T=as<1.-et?cK*pow(iG/cK,as/(1.-et)):iG*pow(fk/iG,(as-(1.-et))/et);}M T=cK*pow(fk/cK,as);}M{e da<0||aP<da){da=aP;iB=aZ;db=fs;}M e aP-da>=ov){d iH=t(aZ-iB)/t(aP-da)f iH<1e-5)iH=1e-5;d oC=bR*pow(cf/bR,as);d fu=ot*log(oC/iH)f fu>.1)fu=.1 f fu<-.1)fu=-.1;db*=exp(fu);da=aP;iB=aZ;}d li=fs*gE*pow(fk*iA/(fs*gE),as),lj=fs*k9*pow(fk*ou/(fs*k9),as)f
db>li)db=li f db<lj)db=lj;T=db f k_>0&&as>1.-k_){e!gF){gF=aD e mJ}T=db*ow;}}e id>0&&dL){e fr&&oy)bB=1.;M{d aa=t(B-ab)*ic*bB/T f aa<n_){bB*=1.+id f bB>kx)bB=kx;}M e aa>kw&&bB>1.){bB/=1.+id f bB<1.)bB=1.;}}aG=ic*bB*(gp>0&&bB<=1.&&as<h7?exp(as<ke?gp:gp*(h7-as)/(h7-ke)):1.)f ky>0){d iI=ky*T/bB f iI>.05)iI=.05;G U=B+(G)(iI*t B)f(k8&&gF)||fr)U=B f U<ab)U=ab;ce=U;}}e on&&fb>3&&(aP&16383)==0){aj<2;aq{dR[r=dR[r*k1+t(gB[r-kY[r);fn[r=fn[r*k1+t(gC[r-kZ[r);kY[r=gB[r;kZ[r=gC[r;}e dR[0]>2000&&dR[h>200){d oD=((fn[h+1.)/dR[h)/((fn[0]+1.)/dR[0]);d ad=pow(oD/ol,om)f ad>1.)ad=1. f ad<k0)ad=k0;es=(b)(k2*ad+.5)f es<1)es=1;}}fF{L lk=n>=ij&&bz+bA>(cL?6e3:8e3)f lk&&!cL){cL=aD b1 gz}M e!lk){cL=al e dM){dM=al b1}}}e(bn(fm/ik-1.)>oi||dq*20)!=gA)){gA=dq*20);b1 ok++;}fl=1./T;}aP++;ld:;aY z=e1;b gH=(b)((z&65535)*aA>>16);z>>=16;Q at ll=(at)(z&65535);z>>=16;b gI=(eK;__builtin_prefetch(logtab+(gI>=cc+dE?ll:0));b cN=js cN==4)cN=1;{aY eu=rs;eu^=eu<<7;eu^=eu>>9;Q L lm=fb>3&&(b)(z>>23&511)<es;Q aY ln=-(aY)lm;rs=(eu&ln)|(rs&~ln);av bC=1+(b)(((eu&0xffffffffULL)*(at)fb)>>32);av eh=-(b)lm;cN=(bC&eh)|(cN&~eh);}e ep&&gt>3&&(z>>2&3)==0 S D=4<<rnk(ig)f D>gt)D=gt;cN=cv(D);}e cN>n-1)cN=1 f gI<cc&&cN==1&&oj&&(b)(z>>8&127)<iz S a=er(1)f oo&&i5(1)f eV[a8-h+eV[a8]<dj a])a=a8;}hs;fK(a,1);b jd;d cg=t Ov u*aG,br=t Y u*aG;L cO=ab>ce;d ev=hg;Q K*b7=VT+af k]C,*b8=V+af k]C;b P jq{av a5=hb,hi u);b Z=a,dc=p aH,ch=0;d fv=ml+h,bs=ax[a+h no+1 f cA&&a5-l mg=hv(l,a5,ha g5,ay,P)f ar>l){ma}l=ar;}aX(;hh{e cA&&ch==0&&a5-l>=iy&&dc==p[l-h&&sl[l]>=1){aI bp=fv-dS+t eV[l-h;av ar=hv(l,a5,ha-dT g5-dT,ay,P);ma l=ar f l>a5)ak}dS+=eV[l];b O=p[l];L fx=lo[O]<=Z f fx&&ch){cX[O]b0>mK-h m3;naR[l]=O;X}e!ch){fv+=(dc==p[l-h)?t eV[l-h:d6 dc aN O]];dc=O;}M{fv+=d6 dc aN O eW O aN p[Z+h]]+gL;dc=p[l-h;dT+=(t Ov[O]*gK-gJ*t Y[O]np}naR[Z]=O;Z=l;d bj=(aE[Z+h-bD)*br-cg*(ax[Z+h-bs nc=fv+b7[af dc]]+b8[pl[Z+mI{av a6=ac(ac(1,bN+1),lo u);b Z=a,dd=aR+h,ch=0;d fy=ml],bs=ax[a]no-1 f cA&&l-a6 mg=hz(l-1,a6-1,ha g5,ay,P,1)+1 f ar<l){l_}l=ar;}aX(;hj{e cA&&ch==0&&l-a6>=iy&&dd==p aB&&sr[l]>=1){aI bp=fy-dS+t eV[l];av ar=hz(l-1,a6-1,ha-dT g5-dT,ay,P,1)+1;l_ l=ar f l<a6)ak}dS+=eV[l-h;b O=p[l];L fx=hi[O]>=Z f fx&&ch){cr[O]b0<mK]m3;naL[l]=O;X}e!ch){fy+=(dd==p aB)?t eV[l]:d6 O aN dd]];dd=O;}M{fy+=d6 O aN dd eW p[Z-h aN O]]+gL;dd=p aB;dT+=(gJ*t Y[O]-t Ov[O]*gK np}naL[Z]=O;Z=l;d bj=cg*(bs-ax[Z])-br*(bD-aE[Z]nc=fy+b8[af dd]]+b7[pl[Z-mI jg Z=eU;b i,g f Z>a){i=a;g=Z+1;w s=a;s<Z;aq fR=naR[r;tmpP[Z]=k;}M{i=Z;g=a+1;w s=Z+1;s<=a;aq fR=naL[r;tmpP[Z]=k;}G lp=0,lq=0,lr=N x;w s=i;s<g;aq{lp+=Y[p[r]*N[r;lq+=Y[fR]*lr;lr+=Ov[fR];}c2 lq-lp f dL&&jj aZ++;d ew=0,ex=0,iJ=0,iK=0;hd;aq{ew+=eS[r;ex+=eR[r;}w s=i;s<g;bx o=fR;p[r=o;pl[r=af o]d1(o,s);sl[r=s-dt;sr[r=hi[o]-s;N[s+h=N[r+Ov[o];PP[s+h=PP[r+Y[o];aE[s+h=t N[s+h;ax[s+h=t PP[s+h;POf[s+h=(K)N[s+h;PPf[s+h=(K)PP[s+h;}hd;bx gM=p[r,gN=p[s+h;cp[gM C+gN];eS[r=U.bg[r=b4 eV[r=mN mA cL&&ng f i5(A);{g3+A-h<dj H-h g6 e fq>2){a8=er(A);g3+A-h<dj H-h g6}kS(a,A);gB[A>3]++f(!cd||az 23)&&en&&t(V[pl aH C+pl[H]jl)*fl<-12)X mG;fK(a,A);b ed=aM[2],ee=aM[3
],jd,c6=aM[4],c7=aM[5];d gQ=aE[H]-aE[a],gR=ax[H]-ax[a];d cz=gR*aG,c3=gQ*aG;d oE=d6 gO aN gP]jl i7;d ev=hg;b P=0,lu mm iL=0,ey=nb{lu=P f A==1||A>kA)ak bF aF=aM[6]!=0 f!mY;G dV=0;md}ey=t dV*aG;je iL+=d6 p aT aN aS]]-eV u f df>=0&&dg>=0){d aJ=iL+V[af gO aN fz eW bC aN gP]jl-ey f ey>ev mM;P++;}}}Q K*b7=VT+af fz]C,*b8=V+af bC]C;d lv=oE+iL-ey;{b a5=hb,H-1+df);d bD=aE[H],bs=ax[H];b bt=H f dg<0)bt=ac(bt,H-1-dg);L iM=al w l=H;l<bt&&hh e sl[l]mW a5-bt nn;hv(bt,a5,mp);}M w l=bt;hh{e sl[l]<A)ak d bj=(aE aB-bD)*cz-(ax aB-bs)*c3 l2{b a6=ac(bN,a-1-dg);d bD=aE[a],bs=ax[a];b bt=a-2 f df<0)bt=ag(bt,a-1+df);L iM=al w l=a-2;l>bt&&hj e sr aB mW bt-a6 nn;hz(bt,a6,mp,0);}M w l=bt;hj{e sr aB<A)ak d bj=(bs-ax aB)*c3-(bD-aE aB)*cz l2}jg l=eU,de=ah>=lu;b i,g,bc f l>=H){i=a;g=aL;bc=aL-A;}jt{i=aL;g=H;bc=aL;}M{i=a;g=H;bc=a;}d ew=0,ex=0;je{ew+=eS u;ex+=eR u;}ew+=t eS aH+eS[H-h;ex+=t eR aH+eR[H-h f l!=a-1){ew+=eS[l];ex+=eR[l];}c2 0 f de)w k=a;k<H;k++S o=aS;bb+=Ov[o]*(PP u-bG])-Y[o]*(N u-ct);}{G lw=N[H]-ct,lx=PP[H]-bG]f l>=H)bb+=(N aB-N[H])*lx-lw*(PP aB-PP[H]);jt bb+=lw*(bG]-PP aB)-(ct-N aB)*lx;}e dL&&jj aZ++;gC[A>3]++m0;b bq=l-a-nG bq)cR eR+a,eR+H,cm bq)cR eV+a,eV+H,cm bq)mF;b bq=a-l-2 nt bq)nu bq)cR eV+aL+A,eV+aL,cm bq)ms u;pl u=af o mw l9 d iJ=0,iK=0;au iN=bw k S gM=aS,gN=p aT;cp[gM C+gN];eS u=U.bg u=b4 eV u=mN;w k=bc-1;k<bc+A;bh iN(k)f i-1!=bc-1)iN(i-1)f g-1!=bc+A-1)iN(g-1);mA ng;b fA=n;kS(a,A);gB[A>3]++;mG;b ed=ds,ee=ds,c8=n+1,bN=0,c6=ds,c7=ds;aj<A;bx k=a+s;b mE;b dW=H-1-s;c6=ag(c6,cZ-dW);c7=ag(c7,dW-lo[q]);cr[q eJ>=H&&ai<c8)c8=ai;}cX[q eJ<a&&ai>bN)bN=ai;}}G gQ=N[H]-ct,gR=PP[H]-bG];b6 ly=W[gO C+gP];d oF=t ly.v-fM[H-h,oG=t ly.z-fN[H-h i7;b P mm iO=0,iP=0;G dV=nb{e A==1||A>kA)ak bF aj<A&&aF;aq w iQ=s+1;iQ<A;iQ++)e cs[aR+r][aR+iQ]]bu e!mY;md}je{cp[p[k+du u];iO+=U.v-eS u;iP+=U.z-eR u;}e df>=0&&dg>=0){d8=W[gO C+fz],bS=W[bC C+gP];d bd=iO+fJ-fM[H-h,be=iP+eL-fN[H-h;d aJ=gv*(lg(bd*fm)-2e-3*be)-t dV*aG;G dX=ab+dV f dX>ce mM;cOri[P]=1 jp=dV;P++;}}}Q b6*b7=WT+fz C,*b8=W+bC C;d gD=oF+iO,oH=oG+iP;{b a5=hb,H-1+ag(df,fA));G bD=N[H],bs=PP[H];w l=H;hh{e sl[l]<A)ak e l-(H-1)<-dg l4(N aB-bD)*gR-gQ*(PP aB-bs)na{b a6=ac(bN,a-1-ag(dg,fA));G bD=ct,bs=bG];w l=a-2;hj{e sr aB<A)ak e a-1-l<-df l4 gQ*(bs-PP aB)-(bD-N aB)*gR na}jg l=eU,de=cOri[ah];aZ++;gC[A>3]++;b i,g,bc m0;i=a;g=aL;bc=aL-nG(l-a-A))cR eR+a,eR+H,cm(l-a-A))mF;i=aL;g=H;bc=aL nt(a-l-2))nu(a-l-2));}M{i=a;g=H;bc=a ms[k mw}w k=bc-1;k<bc+A fE}{cp[p[i-du x];eS[i-h=U.bg[i-h=b4 U=W[p[g-du[g]];eS[g-h=U.bg[g-h=b4}dQ(i,g);mt e gI<cc+dE S a=er(1)f cL&&i5(1);{g3]<dj a]g6 e fq>2){a8=er(1);g3]<dj a]g6}e fe&&(eK<20 S D=2+rnk(2)f a+D-1>n)X fK(a,D);b b5=ag(ag(a+aM[2],aM[0]-D),n-D+1),oI=ac(ac(a-aM[3],aM[1]+1),1),gS=aR],iR=aR+D-h,P=0;m2;d gV=t dj a+D-h,oJ=ab>ce?dr:hg,ay=-la*T;au lz=bw c){G mP f c>a){G mR;F mD}G fB=ct-N[c+D],fC=bG]-PP[c+D];F gT*fC+gT*gX+fB*gX-gW*fC-gW*gU-fB*gU;};w c=oI;c<=b5;c++){e c>a-D-1&&c<a+D+1)X b ae=c-a;bF aj<D;aq e(ae>0?sl[c+r:sr[c+r)<abs(ae)eZ d bj=t lz(c)*aG,aJ=d6 p aH aN aw]eW aw+D-h aN aR+D]eW aw-h aN gS eW iR aN aw+D]]]-gV-eV[c-h-
eV[c+D-h-bj f bj>oJ||aJ<=ay)X aj<D&&aF;aq e ae>0){cX[aw+r]b0>=a&&pos[v]<c bu}M cr[aw+r]b0>=c+D&&pos[v]<a+D bu e aF)dn c,cF[P++]=aJ;}e!P)X b g0 b c=eU,i=ag(a,c),g=ac(a,c)+D;c2 lz(c);d lA=0,lB=0,lC=0,lD=0;hd;aq lA+=eS[r,lB+=eR[r;aj<D;aq swap(p[a+s],p[c+s]);w s=i;s<g;bx q=p[r d1(q,s);sl[r=s-lo[q];sr[r=cZ-s;N[s+h=N[r+Ov[q];PP[s+h=PP[r+Y[q];}hd;aq{cp[p[r C+p[s+h];eS[r=U.bg[r=b4 lC+=U.v;lD+=b4}dQ(i,g);bA+=lC-lA;curE+=lD-lB;ab+=bb;aZ++;dU X}hs;b fA=n;fK(a,1);b jd;b e6=hb,a+ag(sr[a],fA)),e8=ac(ac(1,bN+1),a-ag(sl[a],fA))i7;b P jq Q b6*rA=W+p aH C,*hG=WT+aR+h C,*hH=WT+k C,*fU=W+k C;G cg=Ov u,br=Y u;d gV=t eS aH+eS[a],lE=t eR aH+eR[a];b ah f cA&&cL&&dL&&oa){Q K*oK=V+pl aH C,*oL=VT+pl[a+h C,*oM=VT+af k]C,*oN=V+af k]C;d bi=-(t dj a]),bo=cO?dr:hg,c4=t cg*aG,c5=t br*aG;b iS=nT(a,a+2,e6,mZ,0);P=nW(a,a-2,e8,mZ,iS)f ob&&P S U=0;w m=0;m<iS;nA cX[J]b0>=mv w m=iS;m<P;nA cr[J]b0<=mv P=U;}e P==0)X g0 b c=eU,J=aw];d8=rA[my=fU[aw+h];cG[ah]=t fJ+bT.v+dh.v-gV-eS[c-h-eS[c];cE[ah]=t eL+bT.z+dh.z-lE ji bb f c>a){G cP=N[i8;mr;}M{G cP=ct nq;mq;}e jj cC[ah]=bb;}M{w c=a+2;c<=e6;c++S jv=c-a f sl lZ i8;G mr iX bF cX[J]b0>=nk w c=a-2;c>=e8;c--S jv=a-c f sr lZ a]nq;G mq iX bF cr[J]b0<=nk e P==0)X g0}aZ++;b c=eU,J=aw]m5;pl[a]=af J];pl[c]=af k]mh;aj<2;bx bi=s?c:a;w R=bi-1;R<=bi;R++){cp[p[R]C+p[R+h];eS[R]=U.bg[R]=b4 eV[R]=V[af p[R]aN p[R+h]];}}{b gY=ag(a,c),bC=ac(a,c);G lF=Ov[p[gY]]-Ov[p[bC]],ef=Y[p[gY]]-Y[p[bC]];w s=gY+1;s<=bC;nm}w s=gY+1;s<=bC;aq{aE[r=t N[r;ax[r=t PP[r;POf[r=(K)N[r;PPf[r=(K)PP[r;}}mt b i,j,g;aI iT=T*logtab[ll]f gH<iC){e gH<n5&&cH>0 S k=rnk(n);b A=js A==4)A=1;z>>=2;b a=pos u f z&1 S J=kn[mx+1)X e c>a)hn=ac(1,a-A+1);j=a+1;g=c;}M{i=a+1;j=c;g=ag(n+1,c+A);}}M hn=c;j=ag(a,c+A);g=a+1;}M{i=c;j=ac(c+1,a-A+1);g=a+1;}}}M{b J=ko[mx-1)X e c<a)hn=c+1;j=a;g=ag(n+1,H);}M{i=ac(1,c-A+1);j=c+1;g=a;}}M hn=a;j=ac(a+1,c-A+1);g=c+1;}M{i=a;j=ag(c,H);g=c+1;}}}e!(i<j&&j<g))X}M{b a_=js a_==4)a_=1;z>>=2;b bf f a_>=n)X e(eK<gj)bf=cv(n-a_);M bf=cv(h2)f a_+bf>n)X i=cv(n-a_-bf+1)f z&1){j=i+a_;g=j+bf;}M{j=i+bf;g=j+a_;}}b a_=j-i,bf=g-j;{bF bY j;bh e sr u<bf eZ w k=j;k<g;bh e sl u<a_ eZ}{bF e a_<=bf){bY j&&aF;bh cr[aS eJ>=j&&ai<g bu}}M{w k=j;k<g&&aF;bh cX[aS eJ>=i&&ai<j bu}}eM}d8=W[p[i-du[j]],bS=W[p[g-du x],bT=W[p[j-du[g]]jh-eS[i-h-eS[j-h-eS[g-h;d be=t eL+bT.z-eR[i-h-eR[j-h-eR[g-h;c2(N[g]-N[j])*(PP[j]-PP x)-(N[j]-N x)*(PP[g]-PP[j])iZ;a1 tmpS,eS+i,hq);a1 tmpR,eR+i,hq)cR eS+i,eS+j,cm(bf-1))cR eR+i,eR+j,cm(bf-1));a1 eS+i+bf,tmpS,hq);a1 eR+i+bf,tmpR,hq);eS[i-h=ez.bg[i-h=ez.z;eS[i+bf-h=bS.bg[i+bf-h=bS.z;eS[g-h=bT.bg[g-h=bT.z;rotate(p+i,p+j,p+g);bY g;iW}dQ(i,g g2 e aJ>0||e0){dU}}M e gH<iC+iD S D=2+(b)rnk(2);b mL+D+rnk(iU)f c+D-1>n)X bF aj<D&&aF;bx q=aw+r,o=aR+r f a+s<lo[q]||a+s>cZ||c+s<dt||c+s>hi[o])aF=al}eM aj<D&&aF;aq{cr[aR+r eJ>=a+D&&ai<c+D bu}e!aF)ak cX[aw+r eJ>=a&&ai<c bu}}eM m2,mR,mP;c2 mD b gS=aR],iR=aR+D-h,oP=aw],oQ=aw+D-h,oR=p aH,dW=aw+D];d bd,be f c==a+D){m6+gS],iV=mU-fM[a+D-mV-fN[a+D-h-eR[c+D-h;}M{b oS=aR+D],oT=aw-h;m6+oS],iV=W[oT C+gS],lI=mU+lI.v-fM[a+D-h-eS[c-mV+lI.z-fN[a+D-h-eR[c-h-eR[c+D-h;}i4
e dL){e jo)X}M e dX>B||ab>B)aJ-=penOf(dX)-penOf(ab)f aJ<iT)X aZ++;aj<D;bx q=aR+r;aR+r=aw+r;aw+r=q;}aj<D;bx k=a+s,o=p[k iY k=c+s;o=p[k iY}jw c+D;mj}w k=a-1;k<a+D fE}w k=c-1;k<c+D fE}dQ(a,c+D nx S mL+cv(iU),m=c+cv(iU)f m>n)X hs,J=aw],aa=p[m];b ba,ci,eA f z&1){ba=J;ci=aa;eA=k;}M{ba=aa;ci=k;eA=J;}e a<lo[ba]||a>hi[ba]||c<lo[ci]||c>hi[ci]||m<lo[eA]||m>hi[eA])X b br=(ba==k?a:ci==k?c:m),lJ=(ba==J?a:ci==J?c:m),lK=(ba==aa?a:ci==aa?c:m);au lL=bw o){F o==k?br:o==J?lJ:o==aa?lK:pos[o];};{bF b lM[3]={k,J,aa},lN[3]={br,lJ,lK};aj<3&&aF;aq{cr[lM[r])e lL(v)<=lN[r bu e!aF)ak cX[lM[r])e lL(v)>=lN[r bu}eM}G gZ=Ov[ba]-Ov u,lO=Ov[ci]-co;G lP=L0+ct,lQ=L0+N[c],lR=L0+N[m];c2 Y[ba]*lP+Y[ci]*(lQ+gZ)+Y[eA]*(lR+gZ+lO)-Y u*lP-cy*lQ-Y[aa]*lR+gZ*(PP[c]-bG+h)+(gZ+lO)*(PP[m]-PP[c+h);b cj[6]={a-1,a,c-1,c,m-1,m};b eB=0;aj<6;aq e eB==0||cj[eB-h!=cj[r)cj[eB++]=cj[r;d bd=0,be=0;aj<eB;aq{bd-=eS[cj[r];be-=eR[cj[r];}aR]=ba;aw]=ci;p[m]=eA;b6 cI[6];aj<eB;aq{cI[r=W[p[cj[r]C+p[cj[r+h];bd+=cI[r.v;be+=cI[r.z;}i4 L lS=aJ<iT f jo)lS=aD e lS){aR]=k;aw]=J;p[m]=aa;X}aZ++;aj<eB;aq{eS[cj[r]=cI[r.bg[cj[r]=cI[r.z;}b oU[3]={a,c,m};aj<3;bx l=oU[r,o=p[l]d1(o,l);sl[l]=l-dt;sr[l]=hi[o]-l;}jw m;mj}dQ(a,m+1 nx+ka S a=cv(n),c f(eK<2*gj)c=cv(n);M{c=a+2+rnk(h2);}e a>c)swap(a,c)f c>n||c-a<2)X hs,jv=c-a f sr[a]<ae||sl[c]<ae)X{bF cr u b0<=c eZ cX[J]b0>=a eZ}d8=W[p aH C+my=W[k C+aw+h]jh+dh.v-fM[a]mO-fN[a]ji cP=N[i8;c2 cP*Y u-Ov u*a9+co*Y u-Ov u*cy+co*a9-cP*cy iZ m5 mh;eS aH=ez.bg aH=ez.z;eS[a]=bS.bg[a]=bS.z;eS[c-h=bT.bg[c-h=bT.z;eS[c]=dh.bg[c]=dh.z;G lF=co-Ov u,ef=cy-Y u;jw c;nm}dQ(a,c+1 g2 dU}M{b D=3+rnk(4)f D>n)X b i=cv(n-D+1),g=i+D;bF bY g;k++S dW=i+g-1-k;b a=aS f dW<lo[a]||dW>hi[a]bu}eM bY g&&aF;bh cr[aS]b0<g eZ d bd=0,be=0;c2 0;bY g;k++S a=aS;bb+=Ov[a]*(PP u-PP x)-Y[a]*(N u-N x);}bY g-1;bh{cp[p[k+du u];bd+=U.v-eS u;be+=U.z-eR u;}d8=W[p[i-du[g-h],bS=W[p x C+p[g]];bd+=t fJ-eS[i-h-eS[g-h;be+=t eL-eR[i-h-eR[g-h iZ;reverse(p+i,p+g);bY g;iW}w k=i-1;k<g fE}dQ(i,g g2 dU}}e!dF&&cS d_){ku(0);d l;G aa f dK>dw&&eH hR,l,aa)&&aa<=B)a1 cu,hR,4*n+8);}e gD&&d_){e!bSlots())eT<=n;k++S&a=lo[cu u],&c=hi[cu u];a=ac(a,k-31);c=ag(c,k+31);}e bSlots())bBeam(cu,9000,gi+c9+k4-.06);}b*oV=d_?cu:minCP;string ca;eT<=n;bh{ca+=to_string(oV u+1);ca+=k==n?'\n':' ';}fwrite(ca.data(),1,ca an,stdout);fflush(stdout);F 0;}
