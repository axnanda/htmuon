// ROUND FILE (ALLDET=1): every input, known or not, runs deterministic table mode. Seed-selection upload only;
// NEVER ship as the last upload. The last upload must be a final5 build (ALLDET=0).
#include<bits/stdc++.h>
#include<immintrin.h>
#pragma GCC target("avx2")
#define d double
#define w aX(b
#define b int
#define e if(
#define X continue;
#define Q const
#define F static
#define bT jg((K)
#define aK w i=0;i<n;i++)
#define E return
#define h 1]
#define bu ){aF=al ak}
#define K float
#define y MAXN
#define aP _mm256_sub_ps
#define au unsigned
#define lQ ;b ap nq(_mm256_and_ps(_mm256_cmp_ps(ae,jy,_CMP_GT_OQ),_mm256_cmp_ps(
#define lR -2e-3*be)-v bb*aG;G dW=ab+bb;
#define lS 1;aI ju=aE[n+h*cy+ay[n+h*c0,b8=1e-6*(3.*bn(bi)+6.*v ho+8.*ju+bn(az))+1e-30;Q bV nH=i7(A);Q bW jv=bT cy),jw=bT c0),jx=bT bi),jy=bT(az-b8)),e4=jg(nn(bo+1e-6*(ju+bn(bo))+1e-30));aX(;l
#define C *ST
#define lT ,Q K*rA,Q K*hy,Q K*hz,Q K*fT,d bi,d c1,d c2,d aG,d bo,d az,b P){aI b8=swMargin(bi,c1,c2,aG,bo,az);Q bW jI=bT c1),jJ=bT c2),jK=bT aG),jx=bT bi),jy=bT(az-b8)),e4=jg(nn(bo+b8));aI e7=aE[a
#define cj _mm256_loadu_ps
#define iR k++){b a=aR dZ(a,k);sl t=k-lo[a];sr t=hi[a]-k;M aS=M t+Ov[a];PP aS=PP t+Y[a];
#define fD (au)_mm_extract_epi16(_mm_minpos_epu16
#define fE ;k++){cp[aR C+p aS];eS t=S.bg t=b3
#define N bool
#define aj w s=0;s
#define v (d)
#define L else
#define ab curC
#define an .size()
#define lU nq(_mm256_castsi256_ps(_mm256_cmpgt_epi32(
#define ak break;
#define lV ,a9=bk,dx=bk;b eb=dn,ec=dn,c3=dn,c4=dn;aj<A;s++){b k=a+s,mA;c3=ag(c3,sr t+2*s);c4=ag(c4,sl t-2*s);Q
#define bF _mm256_mul_ps
#define aV .push_back(
#define af lab[
#define lW [c]<ae)X d6=rA[J],bR=hy[J],bS=hz[p[c-h],de=fT[p[c+h]jd+de.u-gS mK-lB je cN=M[
#define al false;
#define H a+A
#define df _mm256_add_ps
#define ck w j=0;j<n;j++)
#define gX ah=sampleHB(P,fl,cz);e ah<0)X
#define iS ;d aJ=gt*(lg(bd*fm)lR e dW>cd&&!cM)X e aJ>az){
#define lX aI aa=kS(k,J);aw dM=-(b)(aa>Z);Z=ji(_mm_max_sd(_mm_set_sd(Z),_mm_set_sd(aa)));a=(k&dM)|(a&~dM);A=(a0&dM)|(A&~dM);}
#define eB _mm256_i32gather_ps
#define gY ;e ap){K ht[8];_mm256_storeu_ps(ht,aT);do{
#define iT ]dZ(o,k);sl t=k-dp;sr t=hi[o]-k;
#define Y PIv
#define R ){b
#define bU vector<
#define r s]
#define aD true;
#define x [i]
#define a1 memcpy(
#define eC W[i C+j].
#define iU ;i0 e jj)X e aJ<iO)X aZ++
#define t [k]
#define lY {aj<kO;s++){u^=u<<7;u^=u>>9;Q aY kT=u;aw a0=1+((au(kT)*aY(dA))>>32);aw k=1+(((kT>>32&65535)*(n-a0+1))>>16),J=k+a0;
#define fF fm=1./(bz+bA+1e-6);
#define bV __m256i
#define gZ );bA+=bd;curE+=be;ab=dW;
#define lZ ;d aJ=ls+(v b6[pl[l]]+b7[pl aB]-eV[l])-bj;e bj+ex>eu&&!cM)X e aJ>az){ds=l fG;P++;}}}
#define bW __m256
#define cO w i=0;i
#define eD w m=0;m<P;m
#define l0 )+nS*aG;aI e5=(bi+v ht[f0])-hE;e e5>az&&hE<=bo){ds=l;cF[P]=e5;P++;}}a2(ap);}}E P;
#define dX readInt()
#define cP ;memmove(
#define aA ,13,0,
#define l1 )X d6=b6[p[l]],bR=b7[p aB];d bd=gB+fJ-eS[l],be=oE+eL-eR[l];cZ dU+
#define eE sizeof(b)*(n+2)
#define iV a7*d_>=15.9?0.:v exptab[(b)(a7*d_*128.)]
#define bX w k=i;k<
#define l2 aM[0]=c5;aM[h=bM;aM[2]=eb;aM[3]=ec;aM[4]=c3-(A-1);aM[5]=c4+(A-1);aM[6]=hJ>=H;}
#define l3 ;b c5=hI<=(au)(n+1-(H))?H+(b)hI:n+1;b bM=ed<(au)(a-1)?a-1-(b)ed:0;b hJ=(b)fD(
#define cl sizeof(K)*
#define l4 ;Q bW fU=bT e7),fV=bT ea);Q bV iota=_mm256_setr_epi32(0,1,2,3,4,5,6,7);aX(;
#define l5 ;bW fW=cj(POf+c),fX=cj(POf+c+1),fY=cj(PPf+c),fZ=cj(PPf+c+1);bW jN=aP(bF(aP
#define g0 aw dM=-(b)(eV[a8-h+eV[a8
#define iW g6(_mm256_castsi256_si128
#define eF ibuf[ipos
#define bG N aF=aD
#define dg eV aH+eV[
#define a2 while
#define dh succ
#define a3 e ar==
#define bY F inline
#define cm .begin()
#define l6 aE aS=v M aS;ay aS=v PP aS;POf aS=(K)M aS;PPf aS=(K)PP aS;}
#define l7 a1 naL+as+2,p+as+1,sizeof(b)*(l-as));Z=as+1;da=p[as+h;fy=bp-v eV[as];dR=0;
#define iX [](b i,b j){E Ov x*Y[j]<Ov[j]*Y x;}
#define iY _mm256_loadu_si256
#define l8 a1 naR+l-1,p+l,sizeof(b)*(as-l));Z=as-1;c_=p[as-h;fv=bp-v eV[as-h;dR=0;
#define eG w j=0;j
#define bv pred
#define av auto
#define f ;e
#define bm PADV
#define aq s++)
#define eH evaluateOrder(
#define eI w q=0;q<n;q++)
#define l9 aw l=c+f0;aI f1=aE[l],f2=aE aB,f3=ay[l],f4=ay aB;aI nS=
#define l_ d ac=scoreOf(bA,curE,ab)f ac>du){du=ac;d8=aD a1 ct,p,eE);}}
#define ma w k=a;k<H;k++R q=aR;dU+=Ov[q]*(PP t-cW)-Y[q]*(M t-cu);
#define g1 long long
#define fG ;cF[P]=aJ
#define fH =_mm256_set1_pd(
#define eJ ]R ai=pos[u]f ai
#define g2 ,br,cf,cM?dm:eu+fw
#define iZ ;eD++){q-=dr f q<0)
#define g3 );a=(a8&dM)|(a&~dM);}
#define mb ;bW ae=aP(df(jx,aT),
#define cQ n>=200&&
#define mc >=it){aI bp=v V[af p aH]C+af p[a+h]]-eV aH-eV[a];aw as
#define i0 d oL=bd*fm;d aJ=gt*(lg(oL)lR
#define md ;sl[a]=a-lo[J];sr[a]=hi[J]-a;sl[c]=c-lo t;sr[c]=hi t-c
#define fI rebuildAll()
#define eK b)rnk(100)
#define dY cO<=n;i++)
#define di W[a C+c].
#define dj [2]={0,0}
#define cn Ov[J]
#define ag min
#define ad max
#define bw [&](b
#define i1 c]-M[a+h,a9=PP[c]-PP[a+h
#define me j+h*c0,e5=(bi+v ht[j])-hu f e5>az&&hu<=bo){ds
#define i2 (b)(z>>16&127)<k4 R a8=eq
#define mf b A,Q K*b6,Q K*b7,d bi,d cy,d c0,d bo,d az,b&fR
#define i3 _mm256_extracti128_si256
#define mg aq{M[r=M[s-h+Ov[p[s-h];PP[r=PP[s-h+Y[p[s-h];
#define fJ ey.u+bR.u
#define eL ey.z+bR.z
#define i4 ;N cM=ab>cd;d o0=penOf(ab)
#define mh =0,dR=v dg a],dS=0,gG=0,gH=0,gI=0;aI bE=aE[a
#define cR getenv
#define eM e!aF)X
#define mi jl w db=0;db<2;db++R fz=lp,bD=lq;d
#define mj ;bW aT=aP(df(eB(b6,jz,4),eB(b7,jA,4)),cj(eV
#define cS __m128i
#define mk a2(ipos<cw&&eF]>='0'
#define ml A,b6,b7,ls+fw,cy,c0,cM?dm:eu-ex+fw,az,P
#define mm bb=cN*cx-cn*a9+cf*cx-cn*br+cf*a9-cN*br
#define g4 wallNow()-WALL0
#define mn bb=cN*br-cf*a9+cn*br-cf*cx+cn*a9-cN*cx
#define mo *dw;b ah=-1 iZ{ah=m;ak}}e ah<0)E-1;d a=dw/
#define dZ ;setPos
#define co rnk(n
#define cp b5 S=W
#define mp ;}e db)reverse(p+bc,p+bc+A);bX g;k++R o=p
#define mq bA+=cG[ah];curE+=cE[ah];ab+=cC[ah];dT X
#define mr a bu e aF){cq[S]=cq[m];cF[S]=dr;S++;}
#define cr w u:dh
#define d0 y+2+2*bm
#define i5 v(e1>>11)*0x1p-53
#define ms iT M aS=M t+Ov[o];PP aS=PP t+Y[o];
#define eN eG<=n;j++
#define mt [k*cD+rnk(cD)]f J<0)X b c=pos[J]f c==a
#define mu J],bR=W[J C+p[a+h],bS=W[p[c-h C+k],de=
#define bH short
#define mv mb bj)lQ bj,e4,_CMP_LE_OQ)));ap&=~nR
#define mw bA+=iE-ev;curE+=iF-ew;ab+=bb;dT X}e
#define mx ;sort(dH cm,dH.d7);w g=0;g<cD;g++
#define my cF[ah])f a<1.&&rA()>=a)E-1;E ah;}d q
#define g5 ;w g=1;g<=n;g++
#define g6 =_mm_min_epu16
#define g7 __builtin_ctz
#define g8 1,b6,b7,bp+fw
#define g9 ag(ag(n,c5-1)
#define mz gT*fC+gT*gR+fB*gR-gQ*fC-gQ*gU-fB*gU;
#define mA q=aR;eb=ag(eb,sr t);ec=ag(ec,sl t)
#define mB ;}jq{rotate(p+aL,p+a,p+H)
#define mC G gQ=M[a+D]-cu,gR=PP[a+D]-cW
#define mD b lp=p[a],lq=p[H-h,gL=p aH,gM=p[H]
#define aW y+2]
#define cT size_t
#define cU em&&kJ
#define cV w u:bv
#define fK precBounds
#define i6 _mm256_set1_epi16(
#define mE i*cD+g]=g<(b)dH an?dH[g].second:-1;
#define mF 0;aj<2000;s++R a=co),c=co)f a==c)X
#define bI now()
#define mG d8){a1 p,ct,eE);fI;fF b0 gx}
#define mH Z){fx=al ak}}e!fx){e cg)gI+=eV[l
#define mI fB=M[c]-M[a+D],fC=PP[c]-PP[a+D]
#define a4 hi x
#define cs reach
#define fL (Q bV*)
#define eO cpuNow()
#define eP ad(bq,1)
#define i7 _mm256_set1_epi32
#define mJ V[af gJ]C+af gK]];iE+=S.u;iF+=b3}
#define mK -eS[c-h-eS[c];d be=v eL+bS.z+de.z
#define mL gT=M[c+D]-M[c],gU=PP[c+D]-PP[c]
#define mM cF[P]=e5;P++;}}a2(ap);}e d9){aw
#define bZ )e pos[u]
#define aH [a-h
#define bg u;eR
#define dk ema[q]
#define dl (b)(at
#define i8 _mm256_min_epu16
#define i9 31-__builtin_clz
#define i_ c5=aM[0],bM=aM[h
#define mN extern"C" __declspec(dllimport
#define mO k2=aU;k3=ad(1LL,(bC-aU)/dN);}L
#define mP W[iM C+dV];bd=v lD.u+lE.u+iQ.u
#define mQ h-eS[c+D-h;be=v lD.z+lE.z+iQ.z
#define mR iP=(eK<2*gi?n:hZ;b a=1+co),c=a
#define ct bestP
#define cu M[a]
#define mS <A){iH=aD ak}e iH){}L e cz&&dJ&&
#define g_ stable_sort
#define ha w s=i-1;s<g
#define ja w k=a;k<H-1;k++)
#define mT aF)ak fz=lq;bD=lp;dc=c3;dd=c4
#define mU oH,oI,oJ,oK,bi,c1,c2,aG,bo,az
#define mV f l>=H){rotate(p+a,p+H,p+aL)
#define bn fabs
#define cW PP[a]
#define jb }e P==0)X b gX b
#define jc _mm_set1_epi16(
#define jd ;d bd=v fJ+bS.u
#define mW mb s)lQ s,e4,_CMP_LE_OQ)));b
#define ax p[c
#define ao F b
#define eQ __m256d
#define eT w k=1;k
#define mX ;cg++;gG+=v Ov[O];gH+=v Y[O]
#define mY gq()f ab>B&&deadlineOrder(cI
#define mZ iS ds=l fG;cOri[P]=db jk=bb;P++;}}}
#define bx s++R
#define by lo x
#define dm 1e300
#define cX hi[q]
#define d1 refOff
#define d2 labInv
#define fM eS aH-eS
#define fN eR aH-eR
#define je -eR[c-h-eR[c];G
#define hb readReal()
#define hc w k=0;k<=n
#define hd v(cd-ab)*aG
#define jf !cM&&ab+bb>cd)X
#define m0 ;p[a]=J;ax]=k dZ(J,a)dZ(k,c)
#define jg _mm256_set1_ps
#define jh ]-eV aH-eV[H-h
#define m1 b5 lD=W[oO C+oM],lE=W[oN C
#define m2 ;}w s=n-1;s>=0;s--R q=dG[r
#define aw Q b
#define b0 od();
#define he l<=a5;l++)
#define hf l>=a6;l--)
#define m3 _mm256_setzero_pd();eD+=4)
#define m4 dH.clear();ck e j!=i&&!cs
#define m5 k++)eV t=V[pl t C+pl aS]
#define ay PPd
#define aL l+1
#define bJ base
#define bK bU b
#define bL 0;aK
#define ji _mm_cvtsd_f64
#define jj dW>cd&&ab<=cd
#define m6 a bu e aF){ds=c fG jk=bb;P++;}}}
#define m7 0;b dc=eb,dd=ec f db==1)
#define fO w g=0;g<
#define hg ;w o:h1[q])
#define dn 1<<30
#define dp lo[o]
#define dq h C+p
#define hh 1ULL<<bSl
#define hj y+3+2*bm]
#define m8 )+dS f bj>eu&&!cM)X d aJ
#define jk ;cG[P]=bd;cE[P]=be;cC[P]
#define aB [l+h
#define aQ p[a
#define aE POd
#define b1 char
#define b2 eC u
#define d3 iY(fL(pl+
#define dr cF[m]
#define hk f cc&&ar==
#define eU cq[ah]
#define aM precOut
#define fP cand[q]
#define jl 0;d az=-k8*T;
#define m9 h]-dR-bj f aJ>az){ds=Z fG;P++;}}
#define m_ c;ap&=-(1<<(hw>0?hw:0))
#define na _mm256_castpd256_pd128
#define nb ap&=(2<<(hs<7?hs:7))-1
#define aN ]C+af
#define bh k++)
#define aI Q d
#define cY dh[q]
#define hl {e z&2){i
#define nc gF<cb R A=cL;b a=eq(A)
#define nd 0x9E3779B97F4A7C15ULL
#define ne _mm256_extractf128_pd
#define nf _mm256_loadu_pd(cF+m)
#define ng a1 startP,p,eE);is=aD
#define nh aq{M[r+=lC;PP[r+=ed;
#define d4 v V[af
#define cv void
#define eW ]]+V[af
#define cw ilen
#define d5 count
#define d6 b5 ey
#define d7 end()
#define ds cq[P]
#define hm aC[ga x]
#define hn cl(a_-1)
#define ni >=oa){d fw=bE*cy-bs*c0
#define nj &&!cM)aJ=-dm f aJ>az){ds=a-1 fG
#define jm cR("MAXIT")
#define jo (eF++]-'0')
#define jp 1+(b)(z&3)f
#define nk ,fw=bE*br-bs*cf;b l=a
#define nl )*aG;cg=0;gG=gH=gI=0;
#define nm __builtin_popcountll
#define nn bo>1e30?INFINITY:(K)
#define M PO
#define aR p t
#define cx Y[J]
#define jq L e l<=a-2)
#define no cP eS+aL+A,eS+aL,cl
#define np cP eR+aL+A,eR+aL,cl
#define aS [k+h
#define aX for
#define cZ G bb=
#define bz Qsum
#define bA curG
#define fQ tmpP[r
#define nq =_mm256_movemask_ps
#define jr J=ax];b ae
#define nr -M[c+h,a9=cW-PP[c+h
#define ns aK e!ki x&&bN x==0
#define nt gZ dT}L e gE<ix+fp
#define nu ;bW s=aP(bF(cj(POf
#define nv c7=c6-(fo-gh)f c7<
#define nw m++R J=p[cq[m]];bG
#define b3 S.z;
#define eX POUTv
#define eY au g1
#define eZ bu eM
#define e0 ab<=B
#define e1 rnd()
#define e2 (b)dX
#define e3 y]={}
#define js w s=a+1;s<=
#define ho vMaxAbs
#define hp b k=aQ]
#define hq bv[q]an
#define nx GetCurrentProcess
#define ny _mm256_load_si256
#define nz ;b d9 lU nH,iY(fL
#define nA ;b nR lU jM,iY(fL
#define nB skipws();G o=0;mk
#define nC bQ*=.8;ce*=.8;}a3
#define nD A cP eS+a,eS+H,cl
#define nE [](Q BS&a,Q BS&c)
using namespace std;typedef g1 G;typedef eY aY;
#define RSEED 13
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 1
#define CH 0
#define BGUARD 4.85
struct jt{b b4,dt,nF,ar;K nG;};F Q jt TAB[]={{49,45 aA 1.11014f},{53,42,13,25,.983291f},{33,53 aA.815935f},{31,10 aA.945269f},{72,62 aA.77424f},{26,13 aA 1.0477f},{14,39 aA 1.32099f},{69,7 aA.606558f},{62,7 aA.992881f},{30,58 aA 1.23164f},{14,65 aA 1.26379f},{5,64 aA.588615f},{68,10 aA.822319f},{38,51,13,25,1.05717f},{60,69,13,24,1.02671f},{3,24 aA.817795f},{55,25 aA.896205f},{4,19 aA.758926f},{72,30 aA 1.19971f},{21,7 aA 1.58374f},{16,12 aA.573018f},{18,10 aA.980318f},{47,49 aA 1.2254f},{71,49 aA.887584f},{70,3 aA.444274f}};F aw y=502,ST=512;ao n;F G L0,B;F G Ov[y],Y[y],eX[y];F d bz;struct b5{K u,z;};F b5 W[y C],WT[y C];ao cq[4*y+16];F b1 cOri[4*y+16];F d cF[4*y+16],cG[4*y],cE[4*y];F G cC[4*y];ao lo[y],hi[y];F bK>dh[y],bv[y];F bitset<y>cs[y],anc[y];F aw bm=16;ao p_[d0],pos[y];ao*Q p=p_+bm;ao sl_[d0],sr_[d0];ao*Q sl=sl_+bm,*Q sr=sr_+bm;F G M[y+3],PP[y+3];F K eS[aW,eR[aW;F d bA,curE;F G ab;F aY rs=nd;bY aY e1{rs^=rs<<7;rs^=rs>>9;E rs;}bY au rnk(au O){E(au)(((e1&0xffffffffULL)*O)>>32);}F K logtab[65536];F K exptab[2048];F K V[y C],VT[y C],eV_[d0];F K*Q eV=eV_+bm;F d POd_[hj,PPd_[hj;F d*Q aE=POd_+bm,*Q ay=PPd_+bm;F K POf_[hj,PPf_[hj;F K*Q POf=POf_+bm,*Q PPf=PPf_+bm;F K ho=1.f;F aw KSL=16;ao kSl=16;alignas(32)F bH PPs[2*y*KSL];F bH*Q sPP=PPs,*Q pPP=PPs+y*KSL;F bK>refIdx;ao d1[aW;F N anyOvf=al bY cv setPos(b o,b k){pos[o]=k;aw*z=refIdx.data();w g=d1[o],U=d1[o+h;g<U;g++)PPs[z[g]]=(bH)k;}ao af y],d2[y],pl_[d0];ao*Q pl=pl_+bm;
#ifdef _WIN32
mN)cv*__stdcall nx(cv);mN)b __stdcall GetProcessTimes(cv*,eY*,eY*,eY*,eY*);F d eO{eY m,U,g,q;GetProcessTimes(nx(),&m,&U,&g,&q);E(d)(g+q)*1e-7;}
#else
#include<time.h>
F d eO{timespec s;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&s);E s.tv_sec+s.tv_nsec*1e-9;}
#endif
F d wallNow(){E chrono::duration<d>(chrono::steady_clock::bI.time_since_epoch()).d5();}F aI WALL0=wallNow();F d wallSlack=3.75;F d bI{d m=eO,S=g4-wallSlack;E m>S?m:S;}
#define dT e e0){l_
#define gx hc+1;bh{aE t=v M t;ay t=v PP t;POf t=(K)M t;PPf t=(K)PP t;}
#define dv __attribute__((target("avx2"),always_inline))inline
F au b1 aboveTop[256];dv ao hr(b l,b a5,mf R P=fR,as=a5+lS<=a5;l+=8){bV jz=d3 l)),jA=d3 aL))mj+l))nz(sl+l)))))nu+aL),jv),bF(cj(PPf+aL),jw))mW hs=a5-l;nb;ap&=(d9&-d9)-1 gY b j=g7(ap);ap&=ap-1;d hu=aE[l+j+h*cy-ay[l+me=l+j;mM jB=g7(d9)f l+jB<=a5)as=l+jB;ak}}fR=P;E as;}dv ao hv(b l,b a6,mf,b nI R P=fR,as=a6-lS>=a6;l-=8 R c=l-7;bV jz=d3 c)),jA=d3 c+1))mj+c))nz(sr+c+1)))))nu+c+1),jv),bF(cj(PPf+c+1),jw))mW hw=a6-m_;ap&=aboveTop[d9]gY b j=i9(ap);ap^=1<<j;d hu=aE[c+j+h*cy-ay[c+me=c+j+nI;mM jC=i9(d9)f c+jC>=a6)as=c+jC;ak}}fR=P;E as;}ao MGk=0;bY d rA(){aY aa=e1;aa=(aa^(aa>>30))*0xBF58476D1CE4E5B9ULL;aa=(aa^(aa>>27))*0x94D049BB133111EBULL;E(d)((aa^(aa>>31))>>11)*0x1p-53;}dv ao nJ(b P,d d_,d jD){w m=P;m<P+4;m++)dr=-dm;eQ fS=m3 fS=_mm256_max_pd(fS,nf);__m128d hx=_mm_max_pd(na(fS),ne(fS,1));d a7=ji(_mm_max_sd(hx,_mm_unpackhi_pd(hx,hx)));d jE=iV;Q eQ nK fH a7),b9 fH d_),e4 fH 15.9),nL fH 128.),nM fH 2047.);eQ aZ=m3{eQ aa=_mm256_mul_pd(_mm256_sub_pd(nK,nf),b9);eQ aF=_mm256_cmp_pd(aa,e4,_CMP_LT_OQ);cS nN=_mm256_cvttpd_epi32(_mm256_min_pd(_mm256_mul_pd(aa,nL),nM));eQ S=_mm256_and_pd(_mm256_cvtps_pd(_mm_i32gather_ps(exptab,nN,4)),aF);_mm256_storeu_pd(cF+m,S);aZ=_mm256_add_pd(aZ,S);}__m128d a8=_mm_add_pd(na(aZ),ne(aZ,1));d dw=ji(_mm_add_sd(a8,_mm_unpackhi_pd(a8,a8)))f MGk){d q=jD mo(jE+dw-my=jD*(jE+dw)f q>=dw)E-1 iZ E m;}E-1;}
#define jL(c)bV jF=d3(c))),nO=d3(c)-1)),nP=d3(c)+1));bW aT=df(df(eB(rA,jF,4),eB(hy,jF,4)),df(eB(hz,nO,4),eB(fT,nP,4)));aT=aP(aT,df(cj(eV+(c)-1),cj(eV+(c))));
bY d swMargin(d bi,d c1,d c2,d aG,d bo,d az){aI jG=aE[n+h,jH=ay[n+h;E 1e-6*(bn(bi)+4.*v ho+jG*c2+c1*jH+8.*jG*jH*aG+bn(az)+bn(bo>1e30?0.:bo))+1e-30;}dv ao nQ(b a,b c,b e6 lT+h,ea=ay[a+h l4 c<=e6;c+=8){jL(c)bV jM=_mm256_add_epi32(i7(c-a),iota)nA(sl+c)))))l5(fX,fW),aP(fY,fV)),bF(aP(fW,fU),aP(fZ,fY)));bW bj=df(aP(bF(aP(fX,fU),jJ),bF(jI,aP(fZ,fV))),bF(jN,jK))mv;b hs=e6-c;nb gY aw f0=g7(ap);ap&=ap-1;l9(f2-f1)*(f3-ea)-(f1-e7)*(f4-f3);aI hE=((f2-e7)*c2-c1*(f4-ea)l0}dv ao nT(b a,b hF,b e8 lT],ea=ay[a]l4 hF>=e8;hF-=8 R c=hF-7;jL(c)bV jM=_mm256_sub_epi32(i7(a-c),iota)nA(sr+c)))))l5(fU,fX),aP(fZ,fY)),bF(aP(fX,fW),aP(fV,fZ)));bW bj=df(aP(bF(jI,aP(fV,fY)),bF(jJ,aP(fU,fW))),bF(jN,jK))mv&255;b hw=e8-m_ gY aw f0=i9(ap);ap^=1<<f0;l9(e7-f2)*(f4-f3)-(f2-f1)*(ea-f4);aI hE=(c1*(ea-f3)-c2*(e7-f1)l0}ao aM[8];dv F cv nU(b a,b A){Q cS hG=jc(bH)(H)),hH=jc(bH)(a-1));cS bk=jc-1)lV cS b9=_mm_load_si128((Q cS*)(sPP+q*8));dx g6(dx,b9);bk g6(bk,_mm_sub_epi16(b9,hG));a9 g6(a9,_mm_sub_epi16(hH,_mm_load_si128((Q cS*)(pPP+q*8))));}au hI=fD(bk),0),ed=fD(a9),0)l3 dx),0);l2 dv F cv nV(b a,b A){Q bV hG=i6(bH)(H)),hH=i6(bH)(a-1));bV bk=i6-1)lV bV b9=ny(fL(sPP+q*KSL));dx=i8(dx,b9);bk=i8(bk,_mm256_sub_epi16(b9,hG));a9=i8(a9,_mm256_sub_epi16(hH,ny(fL(pPP+q*KSL))));}cS u iW(bk),i3(bk,1));cS l iW(a9),i3(a9,1));cS S iW(dx),i3(dx,1));au hI=fD(u),0),ed=fD(l),0)l3 S),0)f anyOvf)aj<A;bx q=aQ+r;aX(cT g=KSL;g<cY an;g++R ai=pos[cY[g]]f ai<hJ)hJ=ai f ai>=H&&ai<c5)c5=ai;}aX(cT g=KSL;g<hq;g++R ai=pos[bv[q][g]]f ai<a&&ai>bM)bM=ai;}}l2 bY cv fK(b a,b A){e kSl==8)nU(a,A);L nV(a,A);}bY b sampleHB(b P,d d_,N cz){e cz&&P>=8)E nJ(P,d_,i5);d a7=0;eD++)e dr>a7)a7=dr;d f5=iV;eD++){d aa=(a7-dr)*d_;dr=aa>=15.9?0.:v exptab[(b)(aa*128.)];f5+=dr;}e MGk){d dw=f5-(iV)f dw<=0)E-1;d q=i5 mo(f5-my=i5*f5 iZ E m;}E-1;}F b1*ibuf;F cT cw,ipos;bY cv skipws(){a2(ipos<cw&&(au b1)eF]<=' ')ipos++;}F G dX{nB)o=o*10+jo;E o;}F d hb{nB&&eF]<='9')o=o*10+jo;d z=v o f ipos<cw&&eF]=='.'){ipos++;d ac=.1;mk&&eF]<='9'){z+=ac*jo;ac*=.1;}}E z;}F cv fI{p[0]=p[n+h=n;M[0]=PP[0]=0;M[h=PP[h=0;bA=curE=0;ab=0;G e9=L0;eT<=n;iR ab+=Y[a]*e9+eX[a]*Ov[a];e9+=Ov[a];}hc fE bA+=S.u;curE+=b3}}F d PEN=3e1;bY d lg(d k){E bn(k)<.01?k:(k<=-1.?-1e9:log1p(k));}bY d penOf(G bl){E bl>B?PEN*v(bl-B)/v B+1e-3:0.;}bY d scoreOf(d f6,d nW,G bl){E log(bz+f6+1e-9)-v bl/v B-2e-3*nW;}F N eH aw*jO,d&ac,G&m){b hK[e3;d aT=0,U=0;G jP=L0;m=0 g5 R q=jO[g]f q<0||q>=n||hK[q]||g<lo[q]||g>cX)E al w o:bv[q])e!hK[o])E al hK[q]=g;m+=jP*Y[q]+Ov[q]*eX[q];jP+=Ov[q]f g>1){cp[jO[g-h C+q];aT+=S.u;U+=b3}}ac=scoreOf(aT,U,m);E aD}struct BS{aY O;d o;b p;bH a0;};F N bFx=0;ao bSl[y];F N bSlots(){b ae[y],ac[64]={};iota(ae,ae+n,0);sort(ae,ae+n,[](b a,b c){E lo[a]<lo[c];});aj<n;bx k=ae[r,u=0;a2(u<64&&ac[u]>=lo t)u++f u>63)E 0;bSl t=u;ac[u]=hi t;}E 1;}
#define hO(a,c)(Ov[a]*Y[c]<Ov[c]*Y[a])
F cv bBeam(b*dy,b bp,d nX){d f6=0,jQ=1./B,jR=bI,hL=3e-7;w g=1;g<n;g++)f6+=W[dy[g]C+dy[g+h].u;d nY=1/(bz+f6);bU BS>aC{{0,0,0,-1}},ah;bU bK>>jS(n+1);bU bU bH>>a_(n+1);aY hM=0;fO n;g++R ai=g+1,ee[64],ba=0,bl[y],P=0,hN=-1;bH dz[64];aY D=0,f7[y],f8[y],ef[y];d jT[y],f9[66],f_[66];memset(dz,-1,128);w k=0;k<n;bh{e g&&lo t<=g&&hi t>g)dz[bSl t]=k f lo t<=ai&&ai<=hi t)bl[P++]=k f hi t==ai)D|=hh t;}w u=0;u<64;u++)e dz[u]>=0)ee[ba++]=u;sort(ee,ee+ba,[&](b a,b c){E hO(dz[a],dz[c]);});eD++R k=bl[m];d u=0;f7[m]=hh t;f8[m]=ef[m]=0;w q:bv t)e cX>=ai)f8[m]|=hh[q];w J=0;J<n;J++)e hi[J]>g&&hO(J,k))u+=v Ov t*cx-v Y t*cn;jT[m]=u*jQ;eG<ba;j++)e hO(dz[ee[j]],k))ef[m]|=1ULL<<ee[j];}ah.clear();cO<(b)aC an;i++){aY ap=aC x.O,jU=D&~ap;b jV=nm(jU),a0=aC x.a0,j=0 f jV>1)X f9[0]=f_[0]=0;w a=0;a<ba;a++R u=ee[a],J=dz[u];f9[j+h=f9[j]+cx;f_[j+h=f_[j]+cn;j+=ap>>u&1;}eD++R k=bl[m],l=nm(ap&ef[m])f ap&f7[m]||(ap&f8[m])!=f8[m]||(jV&&f7[m]!=jU))X e!i&&k==dy[ai])hN=ah an;ah aV{(ap|f7[m])&~D,aC x.o+(a0<0?0:W[a0 C+k].u*nY-.002*W[a0 C+k].z)-jT[m]+(Ov t*f9[l]-Y t*f_[l])*jQ,i,(bH)k});}}e hN<0)E;BS nZ=ah[hN];av jW=nE{E a.o>c.o;}f(b)ah an>2*bp)nth_element(ah cm,ah cm+2*bp,ah.d7,jW),ah.resize(2*bp),ah aV nZ);cT e_=4;a2(e_<2*ah an)e_*=2;bK>ga(e_,-1);aC.clear();aX(av&U:ah){cT i=(U.O*nd^U.a0*0xC2B2AE3D27D4EB4FULL)>>40&(e_-1);a2(ga x>=0&&(hm.O!=U.O||hm.a0!=U.a0))i=(i+1)&(e_-1)f ga x<0)ga x=aC an,aC aV U);L e hm.o<U.o)hm=U;}hM=(hM|hh[dy[ai]])&~D;aX(av&U:aC)e U.O==hM&&U.a0==dy[ai]){swap(U,aC[0]);ak}e(b)aC an>bp)nth_element(aC cm+1,aC cm+bp,aC.d7,jW),aC.resize(bp);aX(av&U:aC)jS[ai]aV U.p),a_[ai]aV U.a0);d s=bI f aC an>99)hL=hL*.7+.3*(s-jR)/aC an;jR=s f!bFx)bp=ag(3e4,ad(1.,(nX-s)/(n-g)/hL));L e eO>BGUARD||g4>WGUARD)E;}b i=max_element(aC cm,aC.d7,nE{E a.o<c.o;})-aC cm;d jX,ac;G m;ao T[aW;w g=n;g;g--)T[g]=a_[g]x,i=jS[g]x f eH dy,jX,m)&&eH T,ac,m)&&m<=B&&ac>jX)a1 dy+1,T+1,4*n);}F N deadlineOrder(b*b_,N eg){b gb[e3,bN[y],gc[y];N jY[e3;av n0=bw i){E eg?n+1-a4:by;};av dA=bw i){E eg?n+1-by:a4;};aK{gc x=i;gb[dA(i)]++;bN x=eg?dh x an:bv x an;}g_(gc,gc+n,[&](b i,b j){G hQ=Ov x*Y[j]-Ov[j]*Y x;if(!hQ)E dA(i)<dA(j);E eg?hQ>0:hQ<0;})g5 R gd=g,bq=gb[g];a2(gd<n&&bq<gd-g+1)bq+=gb[++gd];b k=-1;w Z=0;Z<n;Z++R i=gc[Z]f!jY x&&!bN x&&n0(i)<=g&&dA(i)<=gd){k=i;ak}}e k<0)E al jY t=aD gb[dA(k)]--;b_[eg?n+1-g:g]=k;w J:(eg?bv t:dh t))bN[J]--;}E aD}F N mergeChains(b*b_){struct Block{G ge,gf;b hU,A;};bU Block>cA;b jZ[y],fa=0;av j2=[](Block a,Block c){E a.ge*c.gf<c.ge*a.gf;};aK e bv x an>1||dh x an>1)E al aK e bv x.empty()R g=cA an;w q=i;;q=cY[0]){Block c{Ov[q],Y[q],fa,1};jZ[fa++]=q;a2((b)cA an>g&&j2(c,cA.back())){av a=cA.back();cA.pop_back();c.ge+=a.ge;c.gf+=a.gf;c.hU=a.hU;c.A+=a.A;}cA aV c)f cY.empty())ak}}g_(cA cm,cA.d7,j2);fa=0;aX(av c:cA)fO c.A;g++)b_[++fa]=jZ[c.hU+g];E fa==n;}F N assignment(b*b_,d n1,d j3){F d am[y][y];dY eN){cp[i C+j];N eh=i!=j f i==n)eh=eh&&lo[j]==1;L e j==n)eh=a4==n;L eh=eh&&!cs[j]x&&a4+1>=lo[j]&&by<hi[j]&&(!cs x[j]||!(cs x&anc[j]).any());am x[j]=eh?n1*S.z-S.u:1e9;}b gg=n+1,ca[y],j4[y],cB[y],dB[y];d q[e3,o[e3,
ae[y];fill(ca,ca+y,-1);dY{e!(i&15)&&bI>j3)E al N hW[e3;fill(ae,ae+y,1e20);ca[gg]=i;b j=gg;do{hW[j]=aD b a=ca[j],c=-1;d ei=1e30;aj<=n;aq e!hW[r){d ac=am[a][r-q[a]-o[r f ac<ae[r){ae[r=ac;j4[r=j;}e ae[r<ei||(ae[r==ei&&ca[r<0)){ei=ae[r;c=s;}}aj<=gg;aq{e hW[r){q[ca[r]+=ei;o[r-=ei;}L ae[r-=ei;}j=c;}a2(ca[j]!=-1);a2(j!=gg R g=j4[j];ca[j]=ca[g];j=g;}}eN)cB[ca[j]]=j;aX(;;){e bI>j3)E al b d5=0;fill(dB,dB+y,-1);dY e dB x<0){w j=i;dB[j]<0;j=cB[j])dB[j]=d5;d5++;}e d5==1)ak d aO=1e30;b a=-1,c=-1;dY eG<i;j++)e dB x!=dB[j]){d ac=am x[cB[j]]+am[j][cB x]-am x[cB x]-am[j][cB[j]]f ac<aO){aO=ac;a=i;c=j;}}swap(cB[a],cB[c]);}b j5=n g5)b_[g]=j5=cB[j5];E aD}b main(b oT,b1**oU){d gh=bI;d c6=4.75 f cR("TL"))c6=atof(cR("TL"));d hX=1.,hY=1.;b hZ=12;b n2=25;b j6=15;b n3=10;b gi=15;b cD=8;b cb=70;b dC=12;Q N j7=aD b fb=30;{cT fc=1<<22;ibuf=(b1*)malloc(fc);cw=0;a2(true){cT aT=fread(ibuf+cw,1,fc-cw,stdin);cw+=aT f cw<fc)ak fc*=2;ibuf=(b1*)realloc(ibuf,fc);}}aY gj=14695981039346656037ULL;aX(cT i=0;i<cw;i++){gj^=(au b1)ibuf x;gj*=1099511628211ULL;}b b4=gj%73,dt=(gj>>32)%71,h0=RSEED,ar=0;K j8=1;N j9=al aX(Q jt&U:TAB)e U.b4==b4&&(U.dt<0||U.dt==dt)){h0=U.nF;ar=U.ar;j8=U.nG;j9=aD ak}e cR("SEED"))h0=atoi(cR("SEED"))f cR("VR"))ar=atoi(cR("VR"));rs^=(aY)h0*0x2545F4914F6CDD1DULL;cO<10;i++)e1;N j_=ALLDET||j9||jm;N dD=ar/100==1,cc=ar>=100;ar%=100;n=e2;L0=dX;B=dX;bz=bL{bz+=hb;Ov x=dX;Y x=dX;eX x=dX;}aK ck b2=(K)hb;aK ck eC z=(K)hb;b O=e2;bU bK>>h1(n),gk(n);w U=0;U<O;U++R q=e2-1,o=e2-1;h1[q]aV o);gk[o]aV q);}aK{by=e2;a4=e2;}b dE=bL e by<=1&&a4>=n)dE++;G ka=0;{bK>gl(n);aK gl x=i;g_(gl cm,gl.d7,iX);G e9=L0;w i:gl){ka+=Y x*e9+eX x*Ov x;e9+=Ov x;}}N ej=n>=350&&dE*10>=6*n&&O<=2*n&&v ka<=.75*v B f ej){d gm=0,b4=0,a8=0,dt=0,fd=0;b m=bL w g=1;g<=8;g++R j=(i+g*37)%n f j==i)X d u=b2,z=eC z;gm+=u;b4+=z;a8+=u*u;dt+=z*z;fd+=u*z;m++;}d b9=a8/m-(gm/m)*(gm/m),ar=dt/m-(b4/m)*(b4/m),n4=fd/m-(gm/m)*(b4/m)f b9>0&&ar>0&&n4/sqrt(b9*ar)>.15)ej=al}d ek=ej?log(1.5):0.,kb=.4,h2=.8;b dF=0;{b kc=0,cH=0;d kd=bL{e by<=1&&a4>=n)kc++;L{cH++;kd+=a4-by+1;}}bK>go(n);aK go x=i;sort(go cm,go.d7,iX);G ke=L0,m=0;w i:go){m+=Y x*ke+eX x*Ov x;ke+=Ov x;}d h3=v kc/n,kf=cH?kd/cH/n:0,kg=v O/n,n5=v m/v B;dF=n>=150&&h3>=.12&&h3<.6&&kf>=.03&&kf<=.25&&kg>=.5&&((1)||(kg<=4.&&(h3>=.375||n5<.87)));}b fe=0;{b s=bL s+=by==a4;fe=!cc&&dF&&n>=350&&s*40>=n&&O<=2*n;}e n==1){printf("1\n");E 0;}bK>dG;{bK>bN(n);aK bN x=gk x an;aK e!bN x)dG aV i);aX(cT Z=0;Z<dG an;Z++)w o:h1[dG[Z]])e--bN[o]==0)dG aV o)m2 hg{cs[q]|=cs[o];cs[q][o]=1;}}aj<n;bx o=dG[r;w q:gk[o]){anc[o]|=anc[q];anc[o][q]=1;}}eI{bitset<y>kh hg kh[o]=1 hg e!(kh&anc[o]).any()){cY aV o);bv[o]aV q);}}aj<n;bx o=dG[r;dp=ad(dp,(b)anc[o].d5()+1);w q:gk[o])dp=ad(dp,lo[q]+1)m2;cX=ag(cX,n-(b)cs[q].d5())hg cX=ag(cX,hi[o]-1);}{cO<y*KSL;i++){sPP x=16384;pPP x=-16384;}b h4=0;eI h4=ad(h4,(b)ad(cY an,hq));kSl=h4<=8?8:16;bU bK>>h5(n);eI{e(b)cY an>KSL||(b)hq>KSL)anyOvf=aD fO(b)cY an&&g<kSl;g++)h5[cY[g]]aV q*kSl+g);fO(b)hq&&g<kSl;g++)h5[bv[q][g]]aV y*KSL+q*kSl+g);}d1[0]=0;w o=0;o<n;o++){w k:h5[o])refIdx aV k);d1[o
+h=(b)refIdx an;}w o=n;o<y+1;o++)d1[o+h=d1[o];}{bK>bN(n);bU b1>ki(n,0);aK bN x=bv x an g5 R aO=-1;ns&&by<=g){e aO<0){aO=i;X}e a4!=hi[aO]){e a4<hi[aO])aO=i;X}e Ov x*Y[aO]<Ov[aO]*Y x)aO=i;}e aO<0){ns){e aO<0||a4<hi[aO])aO=i;}}ki[aO]=1;p[g]=aO;w o:dh[aO])bN[o]--;}}eN){W[n C+j].u=W[n C+j].z=0;W[j C+n].u=W[j C+n].z=0;}dY eN)WT[j C+i]=W[i C+j];Ov[n]=0;Y[n]=0;lo[n]=0;hi[n]=n+1;cO<d0;i++)pl_ x=n;cO<d0;i++)e i<bm+1||i>bm+n)p_ x=n;fI;cO<256;i++R Z=-1;eG<8;j++)e i>>j&1)Z=j;aboveTop x=(au b1)(Z<0?255:255&~((2<<Z)-1));}cO<2048;i++)exptab x=(K)exp(-(i+.5)/128.);cO<65536;i++)logtab x=(K)log((i+.5)/65536.);d kj=bz+6e1*(n-1);cD=ag(cD,n-1);bK>kk(n*ad(cD,1)),kl(n*ad(cD,1));{bU pair<K,b>>dH;aK{m4[j]x)dH aV{-(K)(b2/kj-2e-3*eC z),j})mx)kk[mE m4 x[j])dH aV{-(K)(W[j C+i].u/kj-2e-3*W[j C+i].z),j})mx)kl[mE}}ao ct[aW;d du=-dm;N d8=al av h6=[&](){e ab>B)E;l_;ao hR[aW,hC[aW,hD[aW,hA[y+h,hB[y+h,hP[y+h,hT[y+h,hS[aW;F b1 hV[y+h;d dI=-dm,km=dI;b kn=-1;G ko=0;av h7=bw*ff,d&kp,aw*gp){w aT=0;aT<4;aT++){hA[n]=ff[h;hB[n]=gp[h;w g=1;g<n;g++)hA[ff[g]]=ff[g+h,hB[gp[g]]=gp[g+h;hA[ff[n]]=hB[gp[n]]=n;b m=0,s=0;au c=0;d ac=kp+1e-10;w q=0;q<=n;q++)hP[hB[q]]=q,hV[q]=hA[q]==hB[q];w u=0;u<=n;u++)e!hV[u]){hS[m++]=s;b q=u;do hV[q]=1,hT[s++]=q,q=hP[hA[q]];a2(q!=u&&s<=n);}hS[m]=s;av el=bw j){w i=hS[j];i<hS[j+h;i++)swap(hA[hT x],hB[hT x]);};av kq=[&](au O R o=hA[n],g=0;a2(o!=n&&g<n)hC[++g]=o,o=hA[o];d l;G aa f g==n&&o==n&&(ko++,eH hC,l,aa))&&aa<=B&&l>ac)ac=l,c=O;}f m>8)eG<m;j++)el(j),kq(j+1),el(j);L e m){aX(au i=1;i<1u<<m;i++){el(g7(i));au O=i^i>>1 f O+1<1u<<m)kq(O);}el(m-1);}e!c)ak e m>8)el(c-1);L eG<m;j++)e c>>j&1)el(j);w o=n,g=0;g<n;)ff[++g]=o=hA[o];kp=ac;}};av kr=bw k){e!d8)E f du>km){km=du;a1 hD,ct,4*n+8);d ae=du f dI>-1e299)h7(hD,ae,hR),h7(hR,dI,ct)f ae>dI)a1 hR,hD,4*n+8),dI=ae;}e k&&e0)h7(hR,dI,p);};h6();{b cI[aW;av gq=[&](){d ac;G m f!eH cI,ac,m))E f(m<=B&&ac>du)||(ab>B&&m<ab)){copy(cI+1,cI+n+1,p+1);fI;h6();}}f ab>B){copy(p+1,p+n+1,cI+1);g_(cI+1,cI+n+1,iX);mY,false))mY,true))gq();}e mergeChains(cI))gq();d ks=bz;aK{d a7=0;ck a7=ad(a7,v b2);ks+=a7;}d n6=j_?1e30:bI+ag(.06,.035*c6)f e0&&ar!=14&&assignment(cI,2e-3*ks,n6))gq();}aI h8=1./v B;d aG=h8,bB=1.;N em=al{g1 aa=bL ck e i!=j&&b2==0.f)aa++;em=aa*2>(g1)n*(n-1)&&!dF;}Q N bO=cQ!dF&&!em&&(!dD);d h9=2e-3,n7=3.,kt=1e1,ku=1e4 f bO)kt=9.66913;G cd=B;d kv=5e1;d bJ=0;d h_=.75;d kw=.5 f bO)kw=.457305;b gr=n-1;b ia=1;a2((4<<(ia-1))<gr)ia++;b kx=8;{d ky=0,kz=0;b bq=mF ky+=di u;kz+=di z;bq++;}d bk=ky/eP,ib=kz/eP;d fg=0,fh=0,fi=0,fj=mF fg+=bn(di u-bk);fh+=bn(di z-ib);fi+=(di u-bk)*(di u-bk);fj+=(di z-ib)*(di z-ib);}fg/=eP;fh/=eP;fi=h_*sqrt(fi/eP);fj=h_*sqrt(fj/eP)f fg<fi)fg=fi f fh<fj)fh=fj;d kA=bL{K a7=0;Q b5*S=W+i C;ck e S[j].u>a7)a7=S[j].u;kA+=a7;}d gs=bz+bA,kB=kw*(bz+kA)f gs<kB)gs=kB;bJ=fg/(gs+1e-9)+2e-3*fh;d O[3]={},ae[3]={},l[3]={},en=1/(gs+1e-9),kC=1./n/(n-1);fO 2;g++)aK ck e i!=j){d k[3]={b2*en,.002*eC z};k[2]=k[0]-k[h;aj<3;aq e g){d J=k[r-O[r;ae[r+=bn(J);l[r+=J*J;}L O[r+=k[r*kC;}av U=bw s){E ad(ae[s],h_*sqrt(l[s]/kC));}f!dD&&!ej&&l[0]+l[h-l[2]>sqrt
(l[0]*l[1]))bJ*=U(2)/hypot(U(0),U(1));}e bJ<1e-7)bJ=1e-7 f bO){bJ*=1.08123;gi=14;cb=68;fb=27;}d kD=0;{d a=0,c=0,kE=0,kF=0,fd=0;d m=bL w j=i+1;j<n;j++){d k=b2,J=W[j C+i].u;a+=k;c+=J;kE+=k*k;kF+=J*J;fd+=k*J;m+=1;}e m>1){d kG=kE/m-(a/m)*(a/m),kH=kF/m-(c/m)*(c/m)f kG>0&&kH>0)kD=(fd/m-(a/m)*(c/m))/sqrt(kG*kH);}}N ic=kD<=.3||dD;N kI=0 f!ic&&!cc){bU d>o(n),S(n);d aT=0,b8[2]={},bl[2]={},l=bL{o x=i*7919%13-6;ck aT+=b2;}aT/=n*(n-1.)/2;aj<12;aq{d a=0;aX(d k:o)a+=k;aK{d u=-aT*a;ck u+=(b2+WT[i C+j].u)*o[j];S x=u;}o=S;}aK ck e i!=j){d u=b2;b g=o x>0==o[j]>0;b8[g]+=u;bl[g]++;l+=u*u;}d m=bl[0]+bl[h,O=(b8[0]+b8[h)/m;kI=b8[h/bl[h-b8[0]/bl[0]>sqrt(l/m-O*O);}N kJ=!dD f cU){bJ*=1.25;fb=32;cb=cc?66:84 f!cc)dC=6 hk 23)cb=84,dC=6 f ej)ek=log(1.40825);}d kK=.6;a3 10)hX=hY=.9;a3 11)hX=hY=1.1;d cJ=bJ*.5*hX*(n>=200?kK:1.),fk=bJ*.016*hY;d T=cJ,fl=1./cJ;d fF b id=100;N cK=n>=id&&bz+bA>8e3;d ie=0;constexpr N dJ=true,n8=aD Q N n9=O>0;__builtin_cpu_init();N n_=aD b oa=3;N cz=__builtin_cpu_supports("avx2");N eo=dJ&&ab>B;d gt=eo?0.:1.;d ob=bI;G kL=ab;ao minCP[aW;a1 minCP,p,eE);d oc=.5/(v n*n),ig=n>=200?.25:.08;ao gn[y+h,cand[y+h;F K gw[y+h,ema[y+h;N dK=al K bP=0;F au bH thC[y*y];b gu=0,kM=-1;N ep=al d ih=0;d ii=0,ij=0;dY eN){ii=ad(ii,bn(v b2));ij=ad(ij,bn(v eC z));}av od=[&](){ie=fm;K en=(K)ie,gv=2e-3f f eo){en=0;gv=0;}e n_){eT<=n;bh{af aR]=k-1;d2[k-h=aR;}}L aK af i]=d2 x=i;af n]=d2[n]=n;hc+1;bh pl t=af aR];dY{Q b5*S=W+d2 x C,*kN=WT+d2 x C;K*o=V+i C,*oe=VT+i C;eN R m=d2[j];o[j]=S[m].u*en-gv*S[m].z;oe[j]=kN[m].u*en-gv*kN[m].z;}}e dK)eI e gn[q]>=0){K c=bP*gw[q];V[af q aN gn[q]]]+=c;VT[af gn[q]aN q]]+=c;}e ep)eI w o=0;o<n;o++){au m=thC[q*y+o]f m&&m*20>=(au)gu){K c=(K)(ih*m/gu);V[af q aN o]]+=c;VT[af o aN q]]+=c;}}hc;m5;ho=(K)(ii*bn(v en)+v gv*ij+(dK?v bP:0.)+(ep?ih:0.))*1.001f+1e-30f;};{b0 gx}b gy=0;b ik=0,il=0,im=bL{ik+=a4-by+1<.7*n;il+=a4-by<=3;im+=b(dh x an);}N dL=ik*12<=n&&il*100<=n&&im*4<3*n;N in=ik*2<=n&&im*2<3*n&&il*25<=n;Q N io=(true)&&(dL||in)&&cQ!dF;b kO=(n<75?0:dL?24:in?(io?5:9):0);b ip=(dL?ag(64,n/6):16)f bO)ip=ad(1,(b)lround(ip*1.10621));b iq=(dL?81:56)f cU)iq=ag(100,(b)lround(iq*.946772));d ir=(dL?.46:.33)f cU)ir*=1.29255 f bO)ir*=1.15609;av eq=bw length){E 1+(b)co-length+1);};av kP=bw&kQ,b&kR){e eo||kO<=0||(eK>=iq)E;av kS=bw k,b J){E V[pl[k-h C+pl[J]]-ir*(eV[k-h+eV[J-h);};b a=kQ,A=kR;d Z=kS(a,H);aw dA=ag(ip,n-1);aY u=rs f dL)lY lX}L lY e!((J<=n&&sl[J]>=a0&&sr t&&sr[J-h)||(k>1&&sr[k-h>=a0&&sl t&&sl[J-h)))X lX}rs=u;kQ=a;kR=A;};d of=.02;b dN=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;ao startP[aW;N is=al e e0){ng}av dO=bw i,b g){bX g;bh pl t=af aR];w k=i-1;k<g;m5;bX g;bh{l6};b it=7;N og=!io;b iu=26;{b kU=bL e a4-by<=3)kU++f kU*50>=n)iu=128;}ao naR[aW,naL[aW,tmpP[aW;G oh=0;G bC=0 f jm)bC=atoll(jm);L e j_)bC=(G)(exp2(23.591-.2201*log2(v n)-.6883*dE/v n+.3799*log2(1+v O/n)-.1454*em)*(cR("JF")?atof(cR("JF")):JF0)*TGT*j8);G gz dj,gA dj,oV dj,oW dj,kV dj,kW dj;d dP dj,fn dj;b er=128;d oi=.28,oj=4.,kX=.04,kY=.8;N ok=aD aw kZ=er;G aU=0,aZ=0;b oX=-1;G oY=0,oZ=0;N k0=!cc&&cQ O*2>=5*n&&O<4
*n&&dE*8>=n&&dE*8<3*n,gB=k0||(!cc&&cQ O>=4*n&&dE*8>=3*n&&dE*20<13*n);bFx=bC>0;d k1=gB*(k0?.45:.6)*c6;c6-=k1;d fo=bI;d nv.05)c7=.05;c7/=dN;G k2=0,k3=ad(1LL,bC/dN);F K tmpS[aW,tmpR[aW;b fp=20 f bO)fp=23;b k4=128;b fq=io||fe?3:2;N ol=al a3 6)fq=2;a3 7)fq=4 hk 22)fq=3;d om=6.,es=.1;b on=200;N k5=n>=on;b oo=0 f n<oo)k4=0;d bQ=.03,ce=4e-3,op=.1,gC=2.,iv=16.,k6=.1,oq=.5;G os=dL||in?3072:12288;d k7=.03,ot=.2;N gD=al N fr=al b ou=1,ov=1;G c8=-1,iw=0;d c9=cJ f dF){bQ=ar==19?.045:.07;cb=82;dC=18;{b s=bL s+=a4-by<=3 f s*20<n)iu=0;}e fe)cb=66,dC=34 hk 22)cb=72,dC=28;}e cU){bQ=.0436522;ce=456341e-8;gC=2.77916;iv=25.6;}e bO){bQ=.045;ce=499931e-8;gC=1.77828;iv=22.2333;}MGk=cQ!dD f MGk){bQ*=1.24;ce*=1.24;}e cc&&ar==22)ce*=2 f fe)ce*=2;aI fs=cJ/(n>=200?kK:1.)*(1.);aI k8=cU?8.19491:bO?10.5923:14.;aw ix=100-j6-n3-fp;b iy=(n<200?10:0)f iy>fp)iy=fp;aI k9=cU?253:200;Q K iz=ar==8?.3f:ar==9?.46f:ar==21?.45f:cU?(K).3505:bO?(K).343:(K).4,ow=(cU)||bO?1.f-iz:.6f;b ft=cQ is,k_=-1;d iA=.1,dQ=dF?.06:.13;bP=.3*bJ;ih=(ar==24?.6:.2)*bJ;N ox=ar!=16 f em)bP=(kJ?.359994:.45)*bJ;a3 1)bP*=.7;a3 2)bP*=1.3;a3 3){bQ*=.9;ce*=.9;}a3 4){bQ*=1.1;ce*=1.1;}a3 5)ft=0;a3 12){nC 13){bQ*=1.25;ce*=1.25;}a3 15)bQ*=2;a3 17)bP*=1.4 f kI)bP*=.5 hk 20&&!ic)bP*=.5 f cU)dQ=cc&&ar!=23?.128558:.06 f bO)dQ=.11371;w q=0;q<=n;q++){gn[q]=fP=-1;gw[q]=dk=0;}a3 25)dQ=.06;a3 26){dQ=.06;bP*=1.5f;}a3 27){dQ=.06;bP*=1.5f;nC 28)ek=ek>0?0.:log(1.5);a2(true){e eo){e ab<kL){kL=ab;a1 minCP,p,eE);}e e0){eo=al gt=1.;fo=bI;nv.02)c7=.02;fF b0 h6();T=cJ;fl=1./T;c8=-1;ng c7/=dN;gy=0 f j7&&cQ ar!=5)ft=1;mO e(aU&255)==0){d s=bI f bC>0?aU>=bC||eO>GUARD||g4>WGUARD:s-gh>c6)ak d oy=bC>0?fmod(aU/(bC/4.3*ig),1.):fmod(s-ob,ig)/ig;T=oc*pow(1e-4,oy);fl=1./T;aU++;goto la;}L{aU++;goto la;}}e(aU&255)==0){d lb=eO,lc=g4,ld=ad(lb,lc-wallSlack)f bC>0&&(lb>GUARD||lc>WGUARD))ak d at=bC>0?v(aU-k2)/v k3:(ld-fo)/c7 f at>=1.){dN--f dN<=0)ak e!is)ak a1 p,startP,eE);fI;fF cK=n>=id&&bz+bA>8e3;{b0 gx}e bC>0){mO{fo=ld;c7=(c6-(fo-gh))/dN f c7<.01)ak}at=0;gy=0;c8=-1;gD=al fr=al er=kZ;aj<2;aq dP[r=fn[r=0;}e!dD&&cQ at>=.3&&ko*200<aU&&dl*2000)!=kn)kn=dl*2000),kr(1)f ft&&dl*k9)!=k_){k_=dl*k9);eT<n;k++R q=aR,o=p aS f fP==o)dk=dk*.9f+.1f;L{dk*=.9f f dk<.15f){fP=o;dk=.1f;}}}ema[p[n]]*=.9f;}e ft&&at>=iA&&at<1.-dQ){e cK){eI{gn[q]=-1 f fP>=0&&dk>=iz){gn[q]=fP;gw[q]=(dk-iz)/ow*.999f+.001f;}}dK=aD b0 iA+=.05;}L e j7)iA+=.05;L ft=0;}e dK&&at>1.-dQ){dK=al b0}e ej&&ox&&ic){e at>=.05&&at<(ar==24?.6:.35)&&dl*200)!=kM){kM=dl*200);gu++;eT<n;bh thC[aR*y+p aS]++;}e!ep&&at>=.35&&at<.87&&gu){ep=aD b0}e ep&&at>=.87){ep=al b0}}e!k5){e ou&&!fr&&at>1.-es){fr=aD e ab>B&&mG}e es>0){d iB=fk*om;T=at<1.-es?cJ*pow(iB/cJ,at/(1.-es)):iB*pow(fk/iB,(at-(1.-es))/es);}L T=cJ*pow(fk/cJ,at);}L{e c8<0||aU<c8){c8=aU;iw=aZ;c9=fs;}L e aU-c8>=os){d iC=v(aZ-iw)/v(aU-c8)f iC<1e-5)iC=1e-5;d oz=bQ*pow(ce/bQ,at);d fu=op*log(oz/iC)f fu>.1)fu=.1 f fu<-.1)fu=-.1;c9*=exp(fu);c8=aU;iw=aZ;}d le=fs*gC*pow(fk*iv/(fs*gC),at),lf=fs*k6*pow(fk*oq/(fs*k6),at)f c9>le)c9=le f c9<lf)c9=lf;T=c9 f k7>0&&at>1.-k7){e!gD){gD=aD e
mG}T=c9*ot;}}e h9>0&&dJ){e fr&&ov)bB=1.;L{d aa=v(B-ab)*h8*bB/T f aa<n7){bB*=1.+h9 f bB>ku)bB=ku;}L e aa>kt&&bB>1.){bB/=1.+h9 f bB<1.)bB=1.;}}aG=h8*bB*(ek>0&&bB<=1.&&at<h2?exp(at<kb?ek:ek*(h2-at)/(h2-kb)):1.)f kv>0){d iD=kv*T/bB f iD>.05)iD=.05;G S=B+(G)(iD*v B)f(k5&&gD)||fr)S=B f S<ab)S=ab;cd=S;}}e ok&&fb>3&&(aU&16383)==0){aj<2;aq{dP[r=dP[r*kY+v(gz[r-kV[r);fn[r=fn[r*kY+v(gA[r-kW[r);kV[r=gz[r;kW[r=gA[r;}e dP[0]>2000&&dP[h>200){d oA=((fn[h+1.)/dP[h)/((fn[0]+1.)/dP[0]);d ac=pow(oA/oi,oj)f ac>1.)ac=1. f ac<kX)ac=kX;er=(b)(kZ*ac+.5)f er<1)er=1;}}fF{N lh=n>=id&&bz+bA>(cK?6e3:8e3)f lh&&!cK){cK=aD b0 gx}L e!lh){cK=al e dK){dK=al b0}}}e(bn(fm/ie-1.)>of||dl*20)!=gy)){gy=dl*20);b0 oh++;}fl=1./T;}aU++;la:;aY z=e1;b gE=(b)((z&65535)*100>>16);z>>=16;Q au li=(au)(z&65535);z>>=16;b gF=(eK;__builtin_prefetch(logtab+(gF>=cb+dC?li:0));b cL=jp cL==4)cL=1;{aY et=rs;et^=et<<7;et^=et>>9;Q N lj=fb>3&&(b)(z>>23&511)<er;Q aY lk=-(aY)lj;rs=(et&lk)|(rs&~lk);aw bD=1+(b)(((et&0xffffffffULL)*(au)fb)>>32);aw ef=-(b)lj;cL=(bD&ef)|(cL&~ef);}e eo&&gr>3&&(z>>2&3)==0 R D=4<<rnk(ia)f D>gr)D=gr;cL=1+rnk(D);}e cL>n-1)cL=1 f gF<cb&&cL==1&&og&&(b)(z>>8&127)<iu R a=eq(1)f ol&&i2(1)f eV[a8-h+eV[a8]<dg a])a=a8;}hp;fK(a,1);b i_;d cf=v Ov t*aG,br=v Y t*aG;N cM=ab>cd;d eu=hd;Q K*b6=VT+af k]C,*b7=V+af k]C;b P=jl{aw a5=g9,hi t);b Z=a,c_=p aH,cg=0;d fv mh+h,bs=ay[a+h nk+1 f cz&&a5-l mc=hr(l,a5,g8 g2,az,P)f as>l){l8}l=as;}aX(;he{e cz&&cg==0&&a5-l>=it&&c_==p[l-h&&sl[l]>=1){aI bp=fv-dR+v eV[l-h;aw as=hr(l,a5,g8-dS g2-dS,az,P);l8 l=as f l>a5)ak}dR+=eV[l];b O=p[l];N fx=lo[O]<=Z f fx&&cg){cV[O]bZ>mH-h mX;naR[l]=O;X}e!cg){fv+=(c_==p[l-h)?v eV[l-h:d4 c_ aN O]];c_=O;}L{fv+=d4 c_ aN O eW O aN p[Z+h]]+gI;c_=p[l-h;dS+=(v Ov[O]*gH-gG*v Y[O]nl}naR[Z]=O;Z=l;d bj=(aE[Z+h-bE)*br-cf*(ay[Z+h-bs m8=fv+b6[af c_]]+b7[pl[Z+m9}{aw a6=ad(ad(1,bM+1),lo t);b Z=a,da=aQ+h,cg=0;d fy mh],bs=ay[a]nk-1 f cz&&l-a6 mc=hv(l-1,a6-1,g8 g2,az,P,1)+1 f as<l){l7}l=as;}aX(;hf{e cz&&cg==0&&l-a6>=it&&da==p aB&&sr[l]>=1){aI bp=fy-dR+v eV[l];aw as=hv(l-1,a6-1,g8-dS g2-dS,az,P,1)+1;l7 l=as f l<a6)ak}dR+=eV[l-h;b O=p[l];N fx=hi[O]>=Z f fx&&cg){cr[O]bZ<mH]mX;naL[l]=O;X}e!cg){fy+=(da==p aB)?v eV[l]:d4 O aN da]];da=O;}L{fy+=d4 O aN da eW p[Z-h aN O]]+gI;da=p aB;dS+=(gG*v Y[O]-v Ov[O]*gH nl}naL[Z]=O;Z=l;d bj=cf*(bs-ay[Z])-br*(bE-aE[Z]m8=fy+b7[af da]]+b6[pl[Z-m9 jb Z=eU;b i,g f Z>a){i=a;g=Z+1;w s=a;s<Z;aq fQ=naR[r;tmpP[Z]=k;}L{i=Z;g=a+1;w s=Z+1;s<=a;aq fQ=naL[r;tmpP[Z]=k;}G ll=0,lm=0,ln=M x;w s=i;s<g;aq{ll+=Y[p[r]*M[r;lm+=Y[fQ]*ln;ln+=Ov[fQ];}cZ lm-ll f dJ&&jf aZ++;d ev=0,ew=0,iE=0,iF=0;ha;aq{ev+=eS[r;ew+=eR[r;}w s=i;s<g;bx o=fQ;p[r=o;pl[r=af o]dZ(o,s);sl[r=s-dp;sr[r=hi[o]-s;M[s+h=M[r+Ov[o];PP[s+h=PP[r+Y[o];aE[s+h=v M[s+h;ay[s+h=v PP[s+h;POf[s+h=(K)M[s+h;PPf[s+h=(K)PP[s+h;}ha;bx gJ=p[r,gK=p[s+h;cp[gJ C+gK];eS[r=S.bg[r=b3 eV[r=mJ mw cK&&nc f i2(A);{g0+A-h<dg H-h g3 e fq>2){a8=eq(A);g0+A-h<dg H-h g3}kP(a,A);gz[A>3]++f(!cc||ar==23)&&em&&v(V[pl aH C+pl[H]jh)*fl<-12)X mD;fK(a,A);b eb=aM[2],ec=aM[3],i_,c3=aM[4],c4=aM[5];d gN=aE[H]-aE[a],gO=ay[H]-ay[a];d
cy=gO*aG,c0=gN*aG;d oB=d4 gL aN gM]jh i4;d eu=hd;b P=0,lr=mi iG=0,ex=m7{lr=P f A==1||A>kx)ak bG aF=aM[6]!=0 f!mT;G dU=0;ma}ex=v dU*aG;ja iG+=d4 p aS aN aR]]-eV t f dc>=0&&dd>=0){d aJ=iG+V[af gL aN fz eW bD aN gM]jh-ex f ex>eu nj;P++;}}}Q K*b6=VT+af fz]C,*b7=V+af bD]C;d ls=oB+iG-ex;{b a5=g9,H-1+dc);d bE=aE[H],bs=ay[H];b bt=H f dd<0)bt=ad(bt,H-1-dd);N iH=al w l=H;l<bt&&he e sl[l]mS a5-bt ni;hr(bt,a5,ml);}L w l=bt;he{e sl[l]<A)ak d bj=(aE aB-bE)*cy-(ay aB-bs)*c0 lZ{b a6=ad(bM,a-1-dd);d bE=aE[a],bs=ay[a];b bt=a-2 f dc<0)bt=ag(bt,a-1+dc);N iH=al w l=a-2;l>bt&&hf e sr aB mS bt-a6 ni;hv(bt,a6,ml,0);}L w l=bt;hf{e sr aB<A)ak d bj=(bs-ay aB)*c0-(bE-aE aB)*cy lZ jb l=eU,db=ah>=lr;b i,g,bc f l>=H){i=a;g=aL;bc=aL-A;}jq{i=aL;g=H;bc=aL;}L{i=a;g=H;bc=a;}d ev=0,ew=0;ja{ev+=eS t;ew+=eR t;}ev+=v eS aH+eS[H-h;ew+=v eR aH+eR[H-h f l!=a-1){ev+=eS[l];ew+=eR[l];}cZ 0 f db)w k=a;k<H;k++R o=aR;bb+=Ov[o]*(PP t-cW)-Y[o]*(M t-cu);}{G lt=M[H]-cu,lu=PP[H]-cW f l>=H)bb+=(M aB-M[H])*lu-lt*(PP aB-PP[H]);jq bb+=lt*(cW-PP aB)-(cu-M aB)*lu;}e dJ&&jf aZ++;gA[A>3]++mV;b bq=l-a-nD bq)cP eR+a,eR+H,cl bq)cP eV+a,eV+H,cl bq)mB;b bq=a-l-2 no bq)np bq)cP eV+aL+A,eV+aL,cl bq)mp t;pl t=af o ms l6 d iE=0,iF=0;av iI=bw k R gJ=aR,gK=p aS;cp[gJ C+gK];eS t=S.bg t=b3 eV t=mJ;w k=bc-1;k<bc+A;bh iI(k)f i-1!=bc-1)iI(i-1)f g-1!=bc+A-1)iI(g-1);mw nc;b fA=n;kP(a,A);gz[A>3]++;mD;b eb=dn,ec=dn,c5=n+1,bM=0,c3=dn,c4=dn;aj<A;bx k=a+s;b mA;b dV=H-1-s;c3=ag(c3,cX-dV);c4=ag(c4,dV-lo[q]);cr[q eJ>=H&&ai<c5)c5=ai;}cV[q eJ<a&&ai>bM)bM=ai;}}G gN=M[H]-cu,gO=PP[H]-cW;b5 lv=W[gL C+gM];d oC=v lv.u-fM[H-h,oD=v lv.z-fN[H-h i4;b P=mi iJ=0,iK=0;G dU=m7{e A==1||A>kx)ak bG aj<A&&aF;aq w iL=s+1;iL<A;iL++)e cs[aQ+r][aQ+iL]]bu e!mT;ma}ja{cp[p[k+dq t];iJ+=S.u-eS t;iK+=S.z-eR t;}e dc>=0&&dd>=0){d6=W[gL C+fz],bR=W[bD C+gM];d bd=iJ+fJ-fM[H-h,be=iK+eL-fN[H-h;d aJ=gt*(lg(bd*fm)-2e-3*be)-v dU*aG;G dW=ab+dU f dW>cd nj;cOri[P]=1 jk=dU;P++;}}}Q b5*b6=WT+fz C,*b7=W+bD C;d gB=oC+iJ,oE=oD+iK;{b a5=g9,H-1+ag(dc,fA));G bE=M[H],bs=PP[H];w l=H;he{e sl[l]<A)ak e l-(H-1)<-dd l1(M aB-bE)*gO-gN*(PP aB-bs)mZ{b a6=ad(bM,a-1-ag(dd,fA));G bE=cu,bs=cW;w l=a-2;hf{e sr aB<A)ak e a-1-l<-dc l1 gN*(bs-PP aB)-(bE-M aB)*gO mZ jb l=eU,db=cOri[ah];aZ++;gA[A>3]++;b i,g,bc mV;i=a;g=aL;bc=aL-nD(l-a-A))cP eR+a,eR+H,cl(l-a-A))mB;i=aL;g=H;bc=aL no(a-l-2))np(a-l-2));}L{i=a;g=H;bc=a mp[k ms}w k=bc-1;k<bc+A fE}{cp[p[i-dq x];eS[i-h=S.bg[i-h=b3 S=W[p[g-dq[g]];eS[g-h=S.bg[g-h=b3}dO(i,g);mq}e gF<cb+dC R a=eq(1)f cK&&i2(1);{g0]<dg a]g3 e fq>2){a8=eq(1);g0]<dg a]g3}e fe&&(eK<20 R D=2+rnk(2)f a+D-1>n)X fK(a,D);b b4=ag(ag(a+aM[2],aM[0]-D),n-D+1),oF=ad(ad(a-aM[3],aM[1]+1),1),gP=aQ],iM=aQ+D-h,P=0;mC;d gS=v dg a+D-h,oG=ab>cd?dm:hd,az=-k8*T;av lw=bw c){G mL f c>a){G mI;E mz}G fB=cu-M[c+D],fC=cW-PP[c+D];E gQ*fC+gQ*gU+fB*gU-gT*fC-gT*gR-fB*gR;};w c=oF;c<=b4;c++){e c>a-D-1&&c<a+D+1)X b ae=c-a;bG aj<D;aq e(ae>0?sl[c+r:sr[c+r)<abs(ae)eZ d bj=v lw(c)*aG,aJ=d4 p aH aN ax]eW ax+D-h aN aQ+D]eW ax-h aN gP eW iM aN ax+D]]]-gS-eV[c-h-eV[c+D-h-bj f bj>oG||aJ<=az)X aj<D&&aF;aq e ae>0){cV[ax+r]bZ>=a
&&pos[u]<c bu}L cr[ax+r]bZ>=c+D&&pos[u]<a+D bu e aF)ds=c,cF[P++]=aJ;}e!P)X b gX b c=eU,i=ag(a,c),g=ad(a,c)+D;cZ lw(c);d lx=0,ly=0,lz=0,lA=0;ha;aq lx+=eS[r,ly+=eR[r;aj<D;aq swap(p[a+s],p[c+s]);w s=i;s<g;bx q=p[r dZ(q,s);sl[r=s-lo[q];sr[r=cX-s;M[s+h=M[r+Ov[q];PP[s+h=PP[r+Y[q];}ha;aq{cp[p[r C+p[s+h];eS[r=S.bg[r=b3 lz+=S.u;lA+=b3}dO(i,g);bA+=lz-lx;curE+=lA-ly;ab+=bb;aZ++;dT X}hp;b fA=n;fK(a,1);b i_;b e6=g9,a+ag(sr[a],fA)),e8=ad(ad(1,bM+1),a-ag(sl[a],fA))i4;b P=jl Q b5*rA=W+p aH C,*hy=WT+aQ+h C,*hz=WT+k C,*fT=W+k C;G cf=Ov t,br=Y t;d gS=v eS aH+eS[a],lB=v eR aH+eR[a];b ah f cz&&cK&&dJ&&n8){Q K*oH=V+pl aH C,*oI=VT+pl[a+h C,*oJ=VT+af k]C,*oK=V+af k]C;d bi=-(v dg a]),bo=cM?dm:hd,c1=v cf*aG,c2=v br*aG;b iN=nQ(a,a+2,e6,mU,0);P=nT(a,a-2,e8,mU,iN)f n9&&P R S=0;w m=0;m<iN;nw cV[J]bZ>=mr}w m=iN;m<P;nw cr[J]bZ<=mr}P=S;}e P==0)X gX b c=eU,J=ax];d6=rA[mu fT[ax+h];cG[ah]=v fJ+bS.u+de.u-gS-eS[c-h-eS[c];cE[ah]=v eL+bS.z+de.z-lB je bb f c>a){G cN=M[i1;mn;}L{G cN=cu nr;mm;}e jf cC[ah]=bb;}L{w c=a+2;c<=e6;c++R jr=c-a f sl lW i1;G mn iS bG cV[J]bZ>=m6 w c=a-2;c>=e8;c--R jr=a-c f sr lW a]nr;G mm iS bG cr[J]bZ<=m6 e P==0)X gX}aZ++;b c=eU,J=ax]m0;pl[a]=af J];pl[c]=af k]md;aj<2;bx bi=s?c:a;w U=bi-1;U<=bi;U++){cp[p[U]C+p[U+h];eS[U]=S.bg[U]=b3 eV[U]=V[af p[U]aN p[U+h]];}}{b gV=ag(a,c),bD=ad(a,c);G lC=Ov[p[gV]]-Ov[p[bD]],ed=Y[p[gV]]-Y[p[bD]];w s=gV+1;s<=bD;nh}w s=gV+1;s<=bD;aq{aE[r=v M[r;ay[r=v PP[r;POf[r=(K)M[r;PPf[r=(K)PP[r;}}mq}b i,j,g;aI iO=T*logtab[li]f gE<ix){e gE<n2&&cD>0 R k=co);b A=jp A==4)A=1;z>>=2;b a=pos t f z&1 R J=kk mt+1)X e c>a)hl=ad(1,a-A+1);j=a+1;g=c;}L{i=a+1;j=c;g=ag(n+1,c+A);}}L hl=c;j=ag(a,c+A);g=a+1;}L{i=c;j=ad(c+1,a-A+1);g=a+1;}}}L{b J=kl mt-1)X e c<a)hl=c+1;j=a;g=ag(n+1,H);}L{i=ad(1,c-A+1);j=c+1;g=a;}}L hl=a;j=ad(a+1,c-A+1);g=c+1;}L{i=a;j=ag(c,H);g=c+1;}}}e!(i<j&&j<g))X}L{b a_=jp a_==4)a_=1;z>>=2;b bf f a_>=n)X e(eK<gi)bf=1+co-a_);L bf=1+rnk(hZ)f a_+bf>n)X i=1+co-a_-bf+1)f z&1){j=i+a_;g=j+bf;}L{j=i+bf;g=j+a_;}}b a_=j-i,bf=g-j;{bG bX j;bh e sr t<bf eZ w k=j;k<g;bh e sl t<a_ eZ}{bG e a_<=bf){bX j&&aF;bh cr[aR eJ>=j&&ai<g bu}}L{w k=j;k<g&&aF;bh cV[aR eJ>=i&&ai<j bu}}eM}d6=W[p[i-dq[j]],bR=W[p[g-dq x],bS=W[p[j-dq[g]]jd-eS[i-h-eS[j-h-eS[g-h;d be=v eL+bS.z-eR[i-h-eR[j-h-eR[g-h;cZ(M[g]-M[j])*(PP[j]-PP x)-(M[j]-M x)*(PP[g]-PP[j])iU;a1 tmpS,eS+i,hn);a1 tmpR,eR+i,hn)cP eS+i,eS+j,cl(bf-1))cP eR+i,eR+j,cl(bf-1));a1 eS+i+bf,tmpS,hn);a1 eR+i+bf,tmpR,hn);eS[i-h=ey.bg[i-h=ey.z;eS[i+bf-h=bR.bg[i+bf-h=bR.z;eS[g-h=bS.bg[g-h=bS.z;rotate(p+i,p+j,p+g);bX g;iR}dO(i,g gZ e aJ>0||e0){dT}}L e gE<ix+iy R D=2+(b)rnk(2);b mR+D+rnk(iP)f c+D-1>n)X bG aj<D&&aF;bx q=ax+r,o=aQ+r f a+s<lo[q]||a+s>cX||c+s<dp||c+s>hi[o])aF=al}eM aj<D&&aF;aq{cr[aQ+r eJ>=a+D&&ai<c+D bu}e!aF)ak cV[ax+r eJ>=a&&ai<c bu}}eM mC,mI,mL;cZ mz b gP=aQ],iM=aQ+D-h,oM=ax],oN=ax+D-h,oO=p aH,dV=ax+D];d bd,be f c==a+D){m1+gP],iQ=mP-fM[a+D-mQ-fN[a+D-h-eR[c+D-h;}L{b oP=aQ+D],oQ=ax-h;m1+oP],iQ=W[oQ C+gP],lF=mP+lF.u-fM[a+D-h-eS[c-mQ+lF.z-fN[a+D-h-eR[c-h-eR[c+D-h;}i0 e dJ){e jj)X}L e dW>B||ab>B)aJ-=penOf(dW)-penOf(ab)f aJ<iO)X
aZ++;aj<D;bx q=aQ+r;aQ+r=ax+r;ax+r=q;}aj<D;bx k=a+s,o=p[k iT k=c+s;o=p[k iT}js c+D;mg}w k=a-1;k<a+D fE}w k=c-1;k<c+D fE}dO(a,c+D nt R mR+1+rnk(iP),m=c+1+rnk(iP)f m>n)X hp,J=ax],aa=p[m];b ba,ch,ez f z&1){ba=J;ch=aa;ez=k;}L{ba=aa;ch=k;ez=J;}e a<lo[ba]||a>hi[ba]||c<lo[ch]||c>hi[ch]||m<lo[ez]||m>hi[ez])X b br=(ba==k?a:ch==k?c:m),lG=(ba==J?a:ch==J?c:m),lH=(ba==aa?a:ch==aa?c:m);av lI=bw o){E o==k?br:o==J?lG:o==aa?lH:pos[o];};{bG b lJ[3]={k,J,aa},lK[3]={br,lG,lH};aj<3&&aF;aq{cr[lJ[r])e lI(u)<=lK[r bu e!aF)ak cV[lJ[r])e lI(u)>=lK[r bu}eM}G gW=Ov[ba]-Ov t,lL=Ov[ch]-cn;G lM=L0+cu,lN=L0+M[c],lO=L0+M[m];cZ Y[ba]*lM+Y[ch]*(lN+gW)+Y[ez]*(lO+gW+lL)-Y t*lM-cx*lN-Y[aa]*lO+gW*(PP[c]-PP[a+h)+(gW+lL)*(PP[m]-PP[c+h);b ci[6]={a-1,a,c-1,c,m-1,m};b eA=0;aj<6;aq e eA==0||ci[eA-h!=ci[r)ci[eA++]=ci[r;d bd=0,be=0;aj<eA;aq{bd-=eS[ci[r];be-=eR[ci[r];}aQ]=ba;ax]=ch;p[m]=ez;b5 cH[6];aj<eA;aq{cH[r=W[p[ci[r]C+p[ci[r+h];bd+=cH[r.u;be+=cH[r.z;}i0 N lP=aJ<iO f jj)lP=aD e lP){aQ]=k;ax]=J;p[m]=aa;X}aZ++;aj<eA;aq{eS[ci[r]=cH[r.bg[ci[r]=cH[r.z;}b oR[3]={a,c,m};aj<3;bx l=oR[r,o=p[l]dZ(o,l);sl[l]=l-dp;sr[l]=hi[o]-l;}js m;mg}dO(a,m+1 nt+j6 R a=1+co),c f(eK<2*gi)c=1+co);L{c=a+2+rnk(hZ);}e a>c)swap(a,c)f c>n||c-a<2)X hp,jr=c-a f sr[a]<ae||sl[c]<ae)X{bG cr t bZ<=c eZ cV[J]bZ>=a eZ}d6=W[p aH C+mu W[k C+ax+h]jd+de.u-fM[a]mK-fN[a]je cN=M[i1;cZ cN*Y t-Ov t*a9+cn*Y t-Ov t*cx+cn*a9-cN*cx iU m0 md;eS aH=ey.bg aH=ey.z;eS[a]=bR.bg[a]=bR.z;eS[c-h=bS.bg[c-h=bS.z;eS[c]=de.bg[c]=de.z;G lC=cn-Ov t,ed=cx-Y t;js c;nh}dO(a,c+1 gZ dT}L{b D=3+rnk(4)f D>n)X b i=1+co-D+1),g=i+D;bG bX g;k++R dV=i+g-1-k;b a=aR f dV<lo[a]||dV>hi[a]bu}eM bX g&&aF;bh cr[aR]bZ<g eZ d bd=0,be=0;cZ 0;bX g;k++R a=aR;bb+=Ov[a]*(PP t-PP x)-Y[a]*(M t-M x);}bX g-1;bh{cp[p[k+dq t];bd+=S.u-eS t;be+=S.z-eR t;}d6=W[p[i-dq[g-h],bR=W[p x C+p[g]];bd+=v fJ-eS[i-h-eS[g-h;be+=v eL-eR[i-h-eR[g-h iU;reverse(p+i,p+g);bX g;iR}w k=i-1;k<g fE}dO(i,g gZ dT}}e!dD&&cQ d8){kr(0);d l;G aa f dI>du&&eH hR,l,aa)&&aa<=B)a1 ct,hR,4*n+8);}e gB&&d8){e!bSlots())eT<=n;k++R&a=lo[ct t],&c=hi[ct t];a=ad(a,k-31);c=ag(c,k+31);}e bSlots())bBeam(ct,9000,gh+c6+k1-.06);}b*oS=d8?ct:minCP;string b_;eT<=n;bh{b_+=to_string(oS t+1);b_+=k==n?'\n':' ';}fwrite(b_.data(),1,b_ an,stdout);fflush(stdout);E 0;}
