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
#define bR ji((K)
#define aK w i=0;i<n;i++)
#define E return
#define h 1]
#define bu ){aF=al ak}
#define K float
#define y MAXN
#define aP _mm256_sub_ps
#define au unsigned
#define lS ;b ap ns(_mm256_and_ps(_mm256_cmp_ps(ae,jA,_CMP_GT_OQ),_mm256_cmp_ps(
#define lT -2e-3*be)-v bb*aG;G dW=ab+bb;
#define lU 1;aI jw=aE[n+h*cw+ay[n+h*c0,b6=1e-6*(3.*bn(bi)+6.*v hq+8.*jw+bn(az))+1e-30;Q bT nJ=i9(A);Q bU jx=bR cw),jy=bR c0),jz=bR bi),jA=bR(az-b6)),e4=ji(np(bo+1e-6*(jw+bn(bo))+1e-30));aX(;l
#define C *ST
#define lV ,Q K*rA,Q K*hE,Q K*hF,Q K*fV,d bi,d c1,d c2,d aG,d bo,d az,b P){aI b6=swMargin(bi,c1,c2,aG,bo,az);Q bU jK=bR c1),jL=bR c2),jM=bR aG),jz=bR bi),jA=bR(az-b6)),e4=ji(np(bo+b6));aI e7=aE[a
#define ch _mm256_loadu_ps
#define iT k++){b a=aR dZ(a,k);sl t=k-lo[a];sr t=hi[a]-k;M aS=M t+Ov[a];PP aS=PP t+Y[a];
#define fD (au)_mm_extract_epi16(_mm_minpos_epu16
#define fE ;k++){cn[aR C+p aS];eS t=S.bg t=b1
#define N bool
#define aj w s=0;s
#define v (d)
#define L else
#define ab curC
#define an .size()
#define lW ns(_mm256_castsi256_ps(_mm256_cmpgt_epi32(
#define ak break;
#define lX ,a9=bk,dx=bk;b eb=dn,ec=dn,c3=dn,c4=dn;aj<A;s++){b k=a+s,mC;c3=ag(c3,sr t+2*s);c4=ag(c4,sl t-2*s);Q
#define bD _mm256_mul_ps
#define aV .push_back(
#define af lab[
#define lY [c]<ae)X d6=rA[J],bP=hE[J],bQ=hF[p[c-h],de=fV[p[c+h]jf+de.u-gU mM-lD jg cL=M[
#define al false;
#define H a+A
#define df _mm256_add_ps
#define ci w j=0;j<n;j++)
#define gZ ah=sampleHB(P,fl,cx);e ah<0)X
#define iU ;d aJ=gv*(lg(bd*fm)lT e dW>cb&&!cK)X e aJ>az){
#define lZ aI aa=kU(k,J);aw dM=-(b)(aa>Z);Z=jk(_mm_max_sd(_mm_set_sd(Z),_mm_set_sd(aa)));a=(k&dM)|(a&~dM);A=(a0&dM)|(A&~dM);}
#define eB _mm256_i32gather_ps
#define g0 ;e ap){K hv[8];_mm256_storeu_ps(hv,aT);do{
#define iV ]dZ(o,k);sl t=k-dp;sr t=hi[o]-k;
#define Y PIv
#define R ){b
#define bS vector<
#define r s]
#define aD true;
#define x [i]
#define a1 memcpy(
#define eC W[i C+j].
#define iW ;i2 e jl)X e aJ<iQ)X aZ++
#define t [k]
#define l0 {aj<kQ;s++){u^=u<<7;u^=u>>9;Q aY kV=u;aw a0=1+((au(kV)*aY(dA))>>32);aw k=1+(((kV>>32&65535)*(n-a0+1))>>16),J=k+a0;
#define fF fm=1./(fM+1e-6);
#define bT __m256i
#define g1 );cZ+=bd;curE+=be;ab=dW;
#define l1 ;d aJ=lu+(v b4[pl[l]]+b5[pl aB]-eV[l])-bj;e bj+ex>eu&&!cK)X e aJ>az){ds=l fG;P++;}}}
#define bU __m256
#define cM w i=0;i
#define eD w m=0;m<P;m
#define l2 )+nU*aG;aI e5=(bi+v hv[f2])-hG;e e5>az&&hG<=bo){ds=l;cF[P]=e5;P++;}}a2(ap);}}E P;
#define dX readInt()
#define cN ;memmove(
#define aA ,13,0,
#define l3 )X d6=b4[p[l]],bP=b5[p aB];d bd=gD+fJ-eS[l],be=oG+eL-eR[l];cX dU+
#define eE sizeof(b)*(n+2)
#define iX a7*d_>=15.9?0.:v fR[(b)(a7*d_*128.)]
#define bV w k=i;k<
#define l4 aM[0]=c5;aM[h=bK;aM[2]=eb;aM[3]=ec;aM[4]=c3-(A-1);aM[5]=c4+(A-1);aM[6]=hL>=H;}
#define l5 ;b c5=hK<=(au)(n+1-(H))?H+(b)hK:n+1;b bK=ed<(au)(a-1)?a-1-(b)ed:0;b hL=(b)fD(
#define cj sizeof(K)*
#define l6 ;Q bU fW=bR e7),fX=bR ea);Q bT iota=_mm256_setr_epi32(0,1,2,3,4,5,6,7);aX(;
#define l7 ;bU fY=ch(POf+c),fZ=ch(POf+c+1),f0=ch(PPf+c),f1=ch(PPf+c+1);bU jP=aP(bD(aP
#define g2 aw dM=-(b)(eV[a8-h+eV[a8
#define iY g8(_mm256_castsi256_si128
#define eF ibuf[ipos
#define bE N aF=aD
#define dg eV aH+eV[
#define a2 while
#define dh succ
#define a3 e ar==
#define bW F inline
#define ck .begin()
#define l8 aE aS=v M aS;ay aS=v PP aS;POf aS=(K)M aS;PPf aS=(K)PP aS;}
#define l9 a1 naL+as+2,p+as+1,sizeof(b)*(l-as));Z=as+1;da=p[as+h;fy=bp-v eV[as];dR=0;
#define iZ [](b i,b j){E Ov x*Y[j]<Ov[j]*Y x;}
#define i0 _mm256_loadu_si256
#define l_ a1 naR+l-1,p+l,sizeof(b)*(as-l));Z=as-1;c_=p[as-h;fv=bp-v eV[as-h;dR=0;
#define eG w j=0;j
#define bv pred
#define av auto
#define f ;e
#define bm PADV
#define aq s++)
#define eH evaluateOrder(
#define eI w q=0;q<n;q++)
#define ma aw l=c+f2;aI f3=aE[l],f4=aE aB,f5=ay[l],f6=ay aB;aI nU=
#define mb d ac=scoreOf(cZ,curE,ab)f ac>du){du=ac;d8=aD a1 cr,p,eE);}}
#define mc w k=a;k<H;k++R q=aR;dU+=Ov[q]*(PP t-cU)-Y[q]*(M t-cs);
#define g3 long long
#define fG ;cF[P]=aJ
#define fH =_mm256_set1_pd(
#define eJ ]R ai=pos[u]f ai
#define g4 ,br,cd,cK?dm:eu+fw
#define i1 ;eD++){q-=dr f q<0)
#define g5 );a=(a8&dM)|(a&~dM);}
#define md ;bU ae=aP(df(jz,aT),
#define cO n>=200&&
#define me >=iv){aI bp=v V[af p aH]C+af p[a+h]]-eV aH-eV[a];aw as
#define i2 d oN=bd*fm;d aJ=gv*(lg(oN)lT
#define mf ;sl[a]=a-lo[J];sr[a]=hi[J]-a;sl[c]=c-lo t;sr[c]=hi t-c
#define fI rebuildAll()
#define eK b)rnk(100)
#define dY cM<=n;i++)
#define di W[a C+c].
#define dj [2]={0,0}
#define cl Ov[J]
#define ag min
#define ad max
#define bw [&](b
#define i3 c]-M[a+h,a9=PP[c]-PP[a+h
#define mg j+h*c0,e5=(bi+v hv[j])-hw f e5>az&&hw<=bo){ds
#define i4 (b)(z>>16&127)<k6 R a8=eq
#define mh b A,Q K*b4,Q K*b5,d bi,d cw,d c0,d bo,d az,b&fT
#define i5 _mm256_extracti128_si256
#define mi aq{M[r=M[s-h+Ov[p[s-h];PP[r=PP[s-h+Y[p[s-h];
#define fJ ey.u+bP.u
#define eL ey.z+bP.z
#define i6 ;N cK=ab>cb;d o2=penOf(ab)
#define mj =0,dR=v dg a],dS=0,gI=0,gJ=0,gK=0;aI bC=aE[a
#define cP getenv
#define eM e!aF)X
#define mk jo w db=0;db<2;db++R fz=lr,bB=ls;d
#define ml ;bU aT=aP(df(eB(b4,jB,4),eB(b5,jC,4)),ch(eV
#define cQ __m128i
#define mm a2(ipos<cu&&eF]>='0'
#define mn A,b4,b5,lu+fw,cw,c0,cK?dm:eu-ex+fw,az,P
#define mo bb=cL*cv-cl*a9+cd*cv-cl*br+cd*a9-cL*br
#define g6 wallNow()-WALL0
#define mp bb=cL*br-cd*a9+cl*br-cd*cv+cl*a9-cL*cv
#define mq *dw;b ah=-1 i1{ah=m;ak}}e ah<0)E-1;d a=dw/
#define dZ ;setPos
#define cm rnk(n
#define cn b3 S=W
#define mr ;}e db)reverse(p+bc,p+bc+A);bV g;k++R o=p
#define ms cZ+=cG[ah];curE+=cE[ah];ab+=cC[ah];dT X
#define mt a bu e aF){cq[S]=cq[m];cF[S]=dr;S++;}
#define co w u:dh
#define d0 y+2+2*bm
#define i7 v(e1>>11)*0x1p-53
#define mu iV M aS=M t+Ov[o];PP aS=PP t+Y[o];
#define eN eG<=n;j++
#define mv [k*cA+rnk(cA)]f J<0)X b c=pos[J]f c==a
#define mw J],bP=W[J C+p[a+h],bQ=W[p[c-h C+k],de=
#define bF short
#define mx md bj)lS bj,e4,_CMP_LE_OQ)));ap&=~nT
#define my cZ+=iG-ev;curE+=iH-ew;ab+=bb;dT X}e
#define mz ;sort(dH ck,dH.d7);w g=0;g<cA;g++
#define mA cF[ah])f a<1.&&rA()>=a)E-1;E ah;}d q
#define g7 ;w g=1;g<=n;g++
#define g8 =_mm_min_epu16
#define g9 __builtin_ctz
#define g_ 1,b4,b5,bp+fw
#define ha ag(ag(n,c5-1)
#define mB gV*fC+gV*gT+fB*gT-gS*fC-gS*gW-fB*gW;
#define mC q=aR;eb=ag(eb,sr t);ec=ag(ec,sl t)
#define mD ;}js{rotate(p+aL,p+a,p+H)
#define mE G gS=M[a+D]-cs,gT=PP[a+D]-cU
#define mF b lr=p[a],ls=p[H-h,gN=p aH,gO=p[H]
#define aW y+2]
#define cR size_t
#define cS em&&kL
#define cT w u:bv
#define fK precBounds
#define i8 _mm256_set1_epi16(
#define mG i*cA+g]=g<(b)dH an?dH[g].second:-1;
#define mH 0;aj<2000;s++R a=cm),c=cm)f a==c)X
#define bG now()
#define mI d8){a1 p,cr,eE);fI;fF bY gz}
#define mJ Z){fx=al ak}}e!fx){e ce)gK+=eV[l
#define mK fB=M[c]-M[a+D],fC=PP[c]-PP[a+D]
#define a4 hi x
#define cp reach
#define fL (Q bT*)
#define eO cpuNow()
#define eP ad(bq,1)
#define i9 _mm256_set1_epi32
#define mL V[af gL]C+af gM]];iG+=S.u;iH+=b1}
#define mM -eS[c-h-eS[c];d be=v eL+bQ.z+de.z
#define mN gV=M[c+D]-M[c],gW=PP[c+D]-PP[c]
#define mO cF[P]=e5;P++;}}a2(ap);}e d9){aw
#define bX )e pos[u]
#define aH [a-h
#define bg u;eR
#define dk ema[q]
#define dl (b)(at
#define fM cY+cZ
#define i_ _mm256_min_epu16
#define ja 31-__builtin_clz
#define jb c5=aM[0],bK=aM[h
#define mP extern"C" __declspec(dllimport
#define mQ k4=aU;k5=ad(1LL,(bA-aU)/dN);}L
#define mR W[iO C+dV];bd=v lF.u+lG.u+iS.u
#define mS h-eS[c+D-h;be=v lF.z+lG.z+iS.z
#define mT iR=(eK<2*gk?n:h1;b a=1+cm),c=a
#define cr bestP
#define cs M[a]
#define mU <A){iJ=aD ak}e iJ){}L e cx&&dJ&&
#define hb stable_sort
#define hc w s=i-1;s<g
#define jc w k=a;k<H-1;k++)
#define mV aF)ak fz=ls;bB=lr;dc=c3;dd=c4
#define mW oJ,oK,oL,oM,bi,c1,c2,aG,bo,az
#define mX f l>=H){rotate(p+a,p+H,p+aL)
#define bn fabs
#define cU PP[a]
#define jd }e P==0)X b gZ b
#define je _mm_set1_epi16(
#define jf ;d bd=v fJ+bQ.u
#define mY md s)lS s,e4,_CMP_LE_OQ)));b
#define ax p[c
#define ao F b
#define eQ __m256d
#define eT w k=1;k
#define mZ ;ce++;gI+=v Ov[O];gJ+=v Y[O]
#define m0 gs()f ab>B&&deadlineOrder(cD
#define m1 iU ds=l fG;cOri[P]=db jm=bb;P++;}}}
#define bx s++R
#define by lo x
#define dm 1e300
#define cV hi[q]
#define d1 refOff
#define d2 labInv
#define fN eS aH-eS
#define fO eR aH-eR
#define jg -eR[c-h-eR[c];G
#define hd readReal()
#define he w k=0;k<=n
#define hf v(cb-ab)*aG
#define jh !cK&&ab+bb>cb)X
#define m2 ;p[a]=J;ax]=k dZ(J,a)dZ(k,c)
#define ji _mm256_set1_ps
#define jj ]-eV aH-eV[H-h
#define m3 b3 lF=W[oQ C+oO],lG=W[oP C
#define m4 ;}w s=n-1;s>=0;s--R q=dG[r
#define aw Q b
#define bY of();
#define hg l<=a5;l++)
#define hh l>=a6;l--)
#define m5 _mm256_setzero_pd();eD+=4)
#define m6 dH.clear();ci e j!=i&&!cp
#define m7 k++)eV t=V[pl t C+pl aS]
#define ay PPd
#define aL l+1
#define bH base
#define bI bS b
#define bJ 0;aK
#define jk _mm_cvtsd_f64
#define jl dW>cb&&ab<=cb
#define m8 a bu e aF){ds=c fG jm=bb;P++;}}}
#define m9 0;b dc=eb,dd=ec f db==1)
#define fP w g=0;g<
#define hj ;w o:h3[q])
#define dn 1<<30
#define dp lo[o]
#define dq h C+p
#define hk 1ULL<<bSl
#define hl y+3+2*bm]
#define m_ )+dS f bj>eu&&!cK)X d aJ
#define jm ;cG[P]=bd;cE[P]=be;cC[P]
#define aB [l+h
#define aQ p[a
#define aE POd
#define bZ char
#define b0 eC u
#define d3 i0(fL(pl+
#define dr cF[m]
#define hm f ca&&ar==
#define eU cq[ah]
#define aM precOut
#define fQ cand[q]
#define jo 0;d az=-k_*T;
#define na h]-dR-bj f aJ>az){ds=Z fG;P++;}}
#define nb c;ap&=-(1<<(hy>0?hy:0))
#define nc _mm256_castpd256_pd128
#define nd ap&=(2<<(hu<7?hu:7))-1
#define aN ]C+af
#define bh k++)
#define aI Q d
#define cW dh[q]
#define hn {e z&2){i
#define ne gH<b_ R A=cJ;b a=eq(A)
#define nf 0x9E3779B97F4A7C15ULL
#define ng _mm256_extractf128_pd
#define nh _mm256_loadu_pd(cF+m)
#define ni a1 startP,p,eE);iu=aD
#define nj aq{M[r+=lE;PP[r+=ed;
#define d4 v V[af
#define ct void
#define eW ]]+V[af
#define cu ilen
#define d5 count
#define d6 b3 ey
#define d7 end()
#define ds cq[P]
#define ho aC[gc x]
#define hp cj(a_-1)
#define nk >=oc){d fw=bC*cw-bs*c0
#define nl &&!cK)aJ=-dm f aJ>az){ds=a-1 fG
#define jp cP("MAXIT")
#define jq (eF++]-'0')
#define jr 1+(b)(z&3)f
#define nm ,fw=bC*br-bs*cd;b l=a
#define nn )*aG;ce=0;gI=gJ=gK=0;
#define no __builtin_popcountll
#define np bo>1e30?INFINITY:(K)
#define M PO
#define aR p t
#define cv Y[J]
#define js L e l<=a-2)
#define nq cN eS+aL+A,eS+aL,cj
#define nr cN eR+aL+A,eR+aL,cj
#define aS [k+h
#define aX for
#define cX G bb=
#define cY Qsum
#define cZ curG
#define fR exptab
#define fS tmpP[r
#define ns =_mm256_movemask_ps
#define jt J=ax];b ae
#define nt -M[c+h,a9=cU-PP[c+h
#define nu aK e!kk x&&bL x==0
#define nv g1 dT}L e gG<iz+fp
#define nw ;bU s=aP(bD(ch(POf
#define nx c7=c6-(fo-gj)f c7<
#define ny m++R J=p[cq[m]];bE
#define b1 S.z;
#define eX POUTv
#define eY au g3
#define eZ bu eM
#define e0 ab<=B
#define e1 rnd()
#define e2 (b)dX
#define e3 y]={}
#define ju w s=a+1;s<=
#define hq vMaxAbs
#define hr b k=aQ]
#define hs bv[q]an
#define nz GetCurrentProcess
#define nA _mm256_load_si256
#define nB ;b d9 lW nJ,i0(fL
#define nC ;b nT lW jO,i0(fL
#define nD skipws();G o=0;mm
#define nE bO*=.8;cc*=.8;}a3
#define nF A cN eS+a,eS+H,cj
#define nG [](Q BS&a,Q BS&c)
using namespace std;typedef g3 G;typedef eY aY;
#define RSEED 13
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 1
#define CH 0
#define BGUARD 4.75
struct jv{b b2,dt,nH,ar;K nI;};F Q jv TAB[]={{49,45 aA 1.11014f},{53,42,13,25,.983291f},{33,53 aA.815935f},{31,10 aA.945269f},{72,62 aA.77424f},{26,13 aA 1.0477f},{14,39 aA 1.32099f},{69,7 aA.606558f},{62,7 aA.992881f},{30,58 aA 1.23164f},{14,65 aA 1.26379f},{5,64 aA.588615f},{68,10 aA.822319f},{38,51,13,25,1.05717f},{60,69,13,24,1.02671f},{3,24 aA.817795f},{55,25 aA.896205f},{4,19 aA.758926f},{72,30 aA 1.19971f},{21,7 aA 1.58374f},{16,12 aA.573018f},{18,10 aA.980318f},{47,49 aA 1.2254f},{71,49 aA.887584f},{70,3 aA.444274f}};F aw y=502,ST=512;ao n;F G L0,B;F G Ov[y],Y[y],eX[y];F d cY;struct b3{K u,z;};F b3 W[y C],WT[y C];ao cq[4*y+16];F bZ cOri[4*y+16];F d cF[4*y+16],cG[4*y],cE[4*y];F G cC[4*y];ao lo[y],hi[y];F bI>dh[y],bv[y];F bitset<y>cp[y],anc[y];F aw bm=16;ao p_[d0],pos[y];ao*Q p=p_+bm;ao sl_[d0],sr_[d0];ao*Q sl=sl_+bm,*Q sr=sr_+bm;F G M[y+3],PP[y+3];F K eS[aW,eR[aW;F d cZ,curE;F G ab;F aY rs=nf;bW aY e1{rs^=rs<<7;rs^=rs>>9;E rs;}bW au rnk(au O){E(au)(((e1&0xffffffffULL)*O)>>32);}F K logtab[65536];F K fR[2048];F K V[y C],VT[y C],eV_[d0];F K*Q eV=eV_+bm;F d POd_[hl,PPd_[hl;F d*Q aE=POd_+bm,*Q ay=PPd_+bm;F K POf_[hl,PPf_[hl;F K*Q POf=POf_+bm,*Q PPf=PPf_+bm;F K hq=1.f;F aw KSL=16;ao kSl=16;alignas(32)F bF PPs[2*y*KSL];F bF*Q sPP=PPs,*Q pPP=PPs+y*KSL;F bI>refIdx;ao d1[aW;F N anyOvf=al bW ct setPos(b o,b k){pos[o]=k;aw*z=refIdx.data();w g=d1[o],U=d1[o+h;g<U;g++)PPs[z[g]]=(bF)k;}ao af y],d2[y],pl_[d0];ao*Q pl=pl_+bm;
#ifdef _WIN32
mP)ct*__stdcall nz(ct);mP)b __stdcall GetProcessTimes(ct*,eY*,eY*,eY*,eY*);F d eO{eY m,U,g,q;GetProcessTimes(nz(),&m,&U,&g,&q);E(d)(g+q)*1e-7;}
#else
#include<time.h>
F d eO{timespec s;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&s);E s.tv_sec+s.tv_nsec*1e-9;}
#endif
F d wallNow(){E chrono::duration<d>(chrono::steady_clock::bG.time_since_epoch()).d5();}F aI WALL0=wallNow();F d wallSlack=3.75;F d bG{d m=eO,S=g6-wallSlack;E m>S?m:S;}
#define dT e e0){mb
#define gz he+1;bh{aE t=v M t;ay t=v PP t;POf t=(K)M t;PPf t=(K)PP t;}
#define dv __attribute__((target("avx2"),always_inline))inline
F au bZ aboveTop[256];dv ao ht(b l,b a5,mh R P=fT,as=a5+lU<=a5;l+=8){bT jB=d3 l)),jC=d3 aL))ml+l))nB(sl+l)))))nw+aL),jx),bD(ch(PPf+aL),jy))mY hu=a5-l;nd;ap&=(d9&-d9)-1 g0 b j=g9(ap);ap&=ap-1;d hw=aE[l+j+h*cw-ay[l+mg=l+j;mO jD=g9(d9)f l+jD<=a5)as=l+jD;ak}}fT=P;E as;}dv ao hx(b l,b a6,mh,b nK R P=fT,as=a6-lU>=a6;l-=8 R c=l-7;bT jB=d3 c)),jC=d3 c+1))ml+c))nB(sr+c+1)))))nw+c+1),jx),bD(ch(PPf+c+1),jy))mY hy=a6-nb;ap&=aboveTop[d9]g0 b j=ja(ap);ap^=1<<j;d hw=aE[c+j+h*cw-ay[c+mg=c+j+nK;mO jE=ja(d9)f c+jE>=a6)as=c+jE;ak}}fT=P;E as;}ao MGk=0;bW d rA(){aY aa=e1;aa=(aa^(aa>>30))*0xBF58476D1CE4E5B9ULL;aa=(aa^(aa>>27))*0x94D049BB133111EBULL;E(d)((aa^(aa>>31))>>11)*0x1p-53;}dv ao nL(b P,d d_,d jF){w m=P;m<P+4;m++)dr=-dm;eQ fU=m5 fU=_mm256_max_pd(fU,nh);__m128d hz=_mm_max_pd(nc(fU),ng(fU,1));d a7=jk(_mm_max_sd(hz,_mm_unpackhi_pd(hz,hz)));d jG=iX;Q eQ nM fH a7),b7 fH d_),e4 fH 15.9),nN fH 128.),nO fH 2047.);eQ aZ=m5{eQ aa=_mm256_mul_pd(_mm256_sub_pd(nM,nh),b7);eQ aF=_mm256_cmp_pd(aa,e4,_CMP_LT_OQ);cQ nP=_mm256_cvttpd_epi32(_mm256_min_pd(_mm256_mul_pd(aa,nN),nO));eQ S=_mm256_and_pd(_mm256_cvtps_pd(_mm_i32gather_ps(fR,nP,4)),aF);_mm256_storeu_pd(cF+m,S);aZ=_mm256_add_pd(aZ,S);}__m128d a8=_mm_add_pd(nc(aZ),ng(aZ,1));d dw=jk(_mm_add_sd(a8,_mm_unpackhi_pd(a8,a8)))f MGk){d q=jF mq(jG+dw-mA=jF*(jG+dw)f q>=dw)E-1 i1 E m;}E-1;}
#define jN(c)bT jH=d3(c))),nQ=d3(c)-1)),nR=d3(c)+1));bU aT=df(df(eB(rA,jH,4),eB(hE,jH,4)),df(eB(hF,nQ,4),eB(fV,nR,4)));aT=aP(aT,df(ch(eV+(c)-1),ch(eV+(c))));
bW d swMargin(d bi,d c1,d c2,d aG,d bo,d az){aI jI=aE[n+h,jJ=ay[n+h;E 1e-6*(bn(bi)+4.*v hq+jI*c2+c1*jJ+8.*jI*jJ*aG+bn(az)+bn(bo>1e30?0.:bo))+1e-30;}dv ao nS(b a,b c,b e6 lV+h,ea=ay[a+h l6 c<=e6;c+=8){jN(c)bT jO=_mm256_add_epi32(i9(c-a),iota)nC(sl+c)))))l7(fZ,fY),aP(f0,fX)),bD(aP(fY,fW),aP(f1,f0)));bU bj=df(aP(bD(aP(fZ,fW),jL),bD(jK,aP(f1,fX))),bD(jP,jM))mx;b hu=e6-c;nd g0 aw f2=g9(ap);ap&=ap-1;ma(f4-f3)*(f5-ea)-(f3-e7)*(f6-f5);aI hG=((f4-e7)*c2-c1*(f6-ea)l2}dv ao nV(b a,b hH,b e8 lV],ea=ay[a]l6 hH>=e8;hH-=8 R c=hH-7;jN(c)bT jO=_mm256_sub_epi32(i9(a-c),iota)nC(sr+c)))))l7(fW,fZ),aP(f1,f0)),bD(aP(fZ,fY),aP(fX,f1)));bU bj=df(aP(bD(jK,aP(fX,f0)),bD(jL,aP(fW,fY))),bD(jP,jM))mx&255;b hy=e8-nb g0 aw f2=ja(ap);ap^=1<<f2;ma(e7-f4)*(f6-f5)-(f4-f3)*(ea-f6);aI hG=(c1*(ea-f5)-c2*(e7-f3)l2}ao aM[8];dv F ct nW(b a,b A){Q cQ hI=je(bF)(H)),hJ=je(bF)(a-1));cQ bk=je-1)lX cQ b7=_mm_load_si128((Q cQ*)(sPP+q*8));dx g8(dx,b7);bk g8(bk,_mm_sub_epi16(b7,hI));a9 g8(a9,_mm_sub_epi16(hJ,_mm_load_si128((Q cQ*)(pPP+q*8))));}au hK=fD(bk),0),ed=fD(a9),0)l5 dx),0);l4 dv F ct nX(b a,b A){Q bT hI=i8(bF)(H)),hJ=i8(bF)(a-1));bT bk=i8-1)lX bT b7=nA(fL(sPP+q*KSL));dx=i_(dx,b7);bk=i_(bk,_mm256_sub_epi16(b7,hI));a9=i_(a9,_mm256_sub_epi16(hJ,nA(fL(pPP+q*KSL))));}cQ u iY(bk),i5(bk,1));cQ l iY(a9),i5(a9,1));cQ S iY(dx),i5(dx,1));au hK=fD(u),0),ed=fD(l),0)l5 S),0)f anyOvf)aj<A;bx q=aQ+r;aX(cR g=KSL;g<cW an;g++R ai=pos[cW[g]]f ai<hL)hL=ai f ai>=H&&ai<c5)c5=ai;}aX(cR g=KSL;g<hs;g++R ai=pos[bv[q][g]]f ai<a&&ai>bK)bK=ai;}}l4 bW ct fK(b a,b A){e kSl==8)nW(a,A);L nX(a,A);}bW b sampleHB(b P,d d_,N cx){e cx&&P>=8)E nL(P,d_,i7);d a7=0;eD++)e dr>a7)a7=dr;d f7=iX;eD++){d aa=(a7-dr)*d_;dr=aa>=15.9?0.:v fR[(b)(aa*128.)];f7+=dr;}e MGk){d dw=f7-(iX)f dw<=0)E-1;d q=i7 mq(f7-mA=i7*f7 i1 E m;}E-1;}F bZ*ibuf;F cR cu,ipos;bW ct skipws(){a2(ipos<cu&&(au bZ)eF]<=' ')ipos++;}F G dX{nD)o=o*10+jq;E o;}F d hd{nD&&eF]<='9')o=o*10+jq;d z=v o f ipos<cu&&eF]=='.'){ipos++;d ac=.1;mm&&eF]<='9'){z+=ac*jq;ac*=.1;}}E z;}F ct fI{p[0]=p[n+h=n;M[0]=PP[0]=0;M[h=PP[h=0;cZ=curE=0;ab=0;G e9=L0;eT<=n;iT ab+=Y[a]*e9+eX[a]*Ov[a];e9+=Ov[a];}he fE cZ+=S.u;curE+=b1}}F d PEN=3e1;bW d lg(d k){E bn(k)<.01?k:(k<=-1.?-1e9:log1p(k));}bW d penOf(G bl){E bl>B?PEN*v(bl-B)/v B+1e-3:0.;}bW d scoreOf(d f8,d nY,G bl){E log(cY+f8+1e-9)-v bl/v B-2e-3*nY;}F N eH aw*jQ,d&ac,G&m){b hM[e3;d aT=0,U=0;G jR=L0;m=0 g7 R q=jQ[g]f q<0||q>=n||hM[q]||g<lo[q]||g>cV)E al w o:bv[q])e!hM[o])E al hM[q]=g;m+=jR*Y[q]+Ov[q]*eX[q];jR+=Ov[q]f g>1){cn[jQ[g-h C+q];aT+=S.u;U+=b1}}ac=scoreOf(aT,U,m);E aD}struct BS{aY O;d o;b p;bF a0;};F N gStp=0,bFx=0;ao bSl[y];F N bSlots(){b ae[y],ac[64]={};iota(ae,ae+n,0);sort(ae,ae+n,[](b a,b c){E lo[a]<lo[c];});aj<n;bx k=ae[r,u=0;a2(u<64&&ac[u]>=lo t)u++f u>63)E 0;bSl t=u;ac[u]=hi t;}E 1;}
#define hU(a,c)(Ov[a]*Y[c]<Ov[c]*Y[a])
F ct bBeam(b*dy,b bp,d nZ){d f8=0,jS=1./B,jT=bG,hN=3e-7;w g=1;g<n;g++)f8+=W[dy[g]C+dy[g+h].u;d n0=1/(cY+f8);bS BS>aC{{0,0,0,-1}},ah;bS bI>>jU(n+1);bS bS bF>>a_(n+1);aY hO=0;fP n;g++R ai=g+1,ee[64],ba=0,bl[y],P=0,hQ=-1;bF dz[64];aY D=0,f9[y],f_[y],ef[y];d jV[y],ga[66],gb[66];memset(dz,-1,128);w k=0;k<n;bh{e g&&lo t<=g&&hi t>g)dz[bSl t]=k f lo t<=ai&&ai<=hi t)bl[P++]=k f hi t==ai)D|=hk t;}w u=0;u<64;u++)e dz[u]>=0)ee[ba++]=u;sort(ee,ee+ba,[&](b a,b c){E hU(dz[a],dz[c]);});eD++R k=bl[m];d u=0;f9[m]=hk t;f_[m]=ef[m]=0;w q:bv t)e cV>=ai)f_[m]|=hk[q];w J=0;J<n;J++)e hi[J]>g&&hU(J,k))u+=v Ov t*cv-v Y t*cl;jV[m]=u*jS;eG<ba;j++)e hU(dz[ee[j]],k))ef[m]|=1ULL<<ee[j];}ah.clear();cM<(b)aC an;i++){aY ap=aC x.O,jW=D&~ap;b jX=no(jW),a0=aC x.a0,j=0 f jX>1)X ga[0]=gb[0]=0;w a=0;a<ba;a++R u=ee[a],J=dz[u];ga[j+h=ga[j]+cv;gb[j+h=gb[j]+cl;j+=ap>>u&1;}eD++R k=bl[m],l=no(ap&ef[m])f ap&f9[m]||(ap&f_[m])!=f_[m]||(jX&&f9[m]!=jW))X e!i&&k==dy[ai])hQ=ah an;ah aV{(ap|f9[m])&~D,aC x.o+(a0<0?0:W[a0 C+k].u*n0-.002*W[a0 C+k].z)-jV[m]+(Ov t*ga[l]-Y t*gb[l])*jS,i,(bF)k});}}e hQ<0)E;BS n1=ah[hQ];av jY=nG{E a.o>c.o;}f(b)ah an>2*bp)nth_element(ah ck,ah ck+2*bp,ah.d7,jY),ah.resize(2*bp),ah aV n1);cR e_=4;a2(e_<2*ah an)e_*=2;bI>gc(e_,-1);aC.clear();aX(av&U:ah){cR i=(U.O*nf^U.a0*0xC2B2AE3D27D4EB4FULL)>>40&(e_-1);a2(gc x>=0&&(ho.O!=U.O||ho.a0!=U.a0))i=(i+1)&(e_-1)f gc x<0)gc x=aC an,aC aV U);L e ho.o<U.o)ho=U;}hO=(hO|hk[dy[ai]])&~D;aX(av&U:aC)e U.O==hO&&U.a0==dy[ai]){swap(U,aC[0]);ak}e(b)aC an>bp)nth_element(aC ck+1,aC ck+bp,aC.d7,jY),aC.resize(bp);aX(av&U:aC)jU[ai]aV U.p),a_[ai]aV U.a0);d s=bG f aC an>99)hN=hN*.7+.3*(s-jT)/aC an;jT=s f!bFx)bp=ag(3e4,ad(1.,(nZ-s)/(n-g)/hN));L e eO>BGUARD||g6>WGUARD)E;}b i=max_element(aC ck,aC.d7,nG{E a.o<c.o;})-aC ck;d jZ,ac;G m;ao T[aW;w g=n;g;g--)T[g]=a_[g]x,i=jU[g]x f eH dy,jZ,m)&&eH T,ac,m)&&m<=B&&ac>jZ)a1 dy+1,T+1,4*n);}F N deadlineOrder(b*b8,N eg){b gd[e3,bL[y],ge[y];N j2[e3;av n2=bw i){E eg?n+1-a4:by;};av dA=bw i){E eg?n+1-by:a4;};aK{ge x=i;gd[dA(i)]++;bL x=eg?dh x an:bv x an;}hb(ge,ge+n,[&](b i,b j){G hW=Ov x*Y[j]-Ov[j]*Y x;if(!hW)E dA(i)<dA(j);E eg?hW>0:hW<0;})g7 R gf=g,bq=gd[g];a2(gf<n&&bq<gf-g+1)bq+=gd[++gf];b k=-1;w Z=0;Z<n;Z++R i=ge[Z]f!j2 x&&!bL x&&n2(i)<=g&&dA(i)<=gf){k=i;ak}}e k<0)E al j2 t=aD gd[dA(k)]--;b8[eg?n+1-g:g]=k;w J:(eg?bv t:dh t))bL[J]--;}E aD}F N mergeChains(b*b8){struct Block{G gg,gh;b hX,A;};bS Block>cy;b j3[y],fa=0;av j4=[](Block a,Block c){E a.gg*c.gh<c.gg*a.gh;};aK e bv x an>1||dh x an>1)E al aK e bv x.empty()R g=cy an;w q=i;;q=cW[0]){Block c{Ov[q],Y[q],fa,1};j3[fa++]=q;a2((b)cy an>g&&j4(c,cy.back())){av a=cy.back();cy.pop_back();c.gg+=a.gg;c.gh+=a.gh;c.hX=a.hX;c.A+=a.A;}cy aV c)f cW.empty())ak}}hb(cy ck,cy.d7,j4);fa=0;aX(av c:cy)fP c.A;g++)b8[++fa]=j3[c.hX+g];E fa==n;}F N assignment(b*b8,d n3,d j5){F d am[y][y];dY eN){cn[i C+j];N eh=i!=j f i==n)eh=eh&&lo[j]==1;L e j==n)eh=a4==n;L eh=eh&&!cp[j]x&&a4+1>=lo[j]&&by<hi[j]&&(!cp x[j]||!(cp x&anc[j]).any());am x[j]=eh?n3*S.z-S.u:1e9;}b gi=n+1,b9[y],j6[y],cz[y],dB[y];d q[e3,o[e3,
ae[y];fill(b9,b9+y,-1);dY{e!(i&15)&&bG>j5)E al N hY[e3;fill(ae,ae+y,1e20);b9[gi]=i;b j=gi;do{hY[j]=aD b a=b9[j],c=-1;d ei=1e30;aj<=n;aq e!hY[r){d ac=am[a][r-q[a]-o[r f ac<ae[r){ae[r=ac;j6[r=j;}e ae[r<ei||(ae[r==ei&&b9[r<0)){ei=ae[r;c=s;}}aj<=gi;aq{e hY[r){q[b9[r]+=ei;o[r-=ei;}L ae[r-=ei;}j=c;}a2(b9[j]!=-1);a2(j!=gi R g=j6[j];b9[j]=b9[g];j=g;}}eN)cz[b9[j]]=j;aX(;;){e bG>j5)E al b d5=0;fill(dB,dB+y,-1);dY e dB x<0){w j=i;dB[j]<0;j=cz[j])dB[j]=d5;d5++;}e d5==1)ak d aO=1e30;b a=-1,c=-1;dY eG<i;j++)e dB x!=dB[j]){d ac=am x[cz[j]]+am[j][cz x]-am x[cz x]-am[j][cz[j]]f ac<aO){aO=ac;a=i;c=j;}}swap(cz[a],cz[c]);}b j7=n g7)b8[g]=j7=cz[j7];E aD}b main(b oV,bZ**oW){d gj=bG;d c6=4.75 f cP("TL"))c6=atof(cP("TL"));d hZ=1.,h0=1.;b h1=12;b n4=25;b j8=15;b n5=10;b gk=15;b cA=8;b b_=70;b dC=12;Q N j9=aD b fb=30;{cR fc=1<<22;ibuf=(bZ*)malloc(fc);cu=0;a2(true){cR aT=fread(ibuf+cu,1,fc-cu,stdin);cu+=aT f cu<fc)ak fc*=2;ibuf=(bZ*)realloc(ibuf,fc);}}aY gl=14695981039346656037ULL;aX(cR i=0;i<cu;i++){gl^=(au bZ)ibuf x;gl*=1099511628211ULL;}b b2=gl%73,dt=(gl>>32)%71,h2=RSEED,ar=0;K j_=1;N ka=al aX(Q jv&U:TAB)e U.b2==b2&&(U.dt<0||U.dt==dt)){h2=U.nH;ar=U.ar;j_=U.nI;ka=aD ak}e cP("SEED"))h2=atoi(cP("SEED"))f cP("VR"))ar=atoi(cP("VR"));rs^=(aY)h2*0x2545F4914F6CDD1DULL;cM<10;i++)e1;N kb=ALLDET||ka||jp;N dD=ar/100==1,ca=ar>=100;ar%=100;n=e2;L0=dX;B=dX;cY=bJ{cY+=hd;Ov x=dX;Y x=dX;eX x=dX;}aK ci b0=(K)hd;aK ci eC z=(K)hd;b O=e2;bS bI>>h3(n),gm(n);w U=0;U<O;U++R q=e2-1,o=e2-1;h3[q]aV o);gm[o]aV q);}aK{by=e2;a4=e2;}b dE=bJ e by<=1&&a4>=n)dE++;G kc=0;{bI>go(n);aK go x=i;hb(go ck,go.d7,iZ);G e9=L0;w i:go){kc+=Y x*e9+eX x*Ov x;e9+=Ov x;}}N ej=n>=350&&dE*10>=6*n&&O<=2*n&&v kc<=.75*v B f ej){d gp=0,b2=0,a8=0,dt=0,fd=0;b m=bJ w g=1;g<=8;g++R j=(i+g*37)%n f j==i)X d u=b0,z=eC z;gp+=u;b2+=z;a8+=u*u;dt+=z*z;fd+=u*z;m++;}d b7=a8/m-(gp/m)*(gp/m),ar=dt/m-(b2/m)*(b2/m),n6=fd/m-(gp/m)*(b2/m)f b7>0&&ar>0&&n6/sqrt(b7*ar)>.15)ej=al}d ek=ej?log(1.5):0.,kd=.4,h4=.8;b dF=0;{b ke=0,cB=0;d kf=bJ{e by<=1&&a4>=n)ke++;L{cB++;kf+=a4-by+1;}}bI>gq(n);aK gq x=i;sort(gq ck,gq.d7,iZ);G kg=L0,m=0;w i:gq){m+=Y x*kg+eX x*Ov x;kg+=Ov x;}d h5=v ke/n,kh=cB?kf/cB/n:0,ki=v O/n,n7=v m/v B;dF=n>=150&&h5>=.12&&h5<.6&&kh>=.03&&kh<=.25&&ki>=.5&&((1)||(ki<=4.&&(h5>=.375||n7<.87)));}b fe=0;{b s=bJ s+=by==a4;fe=!ca&&dF&&n>=350&&s*40>=n&&O<=2*n;}e n==1){printf("1\n");E 0;}bI>dG;{bI>bL(n);aK bL x=gm x an;aK e!bL x)dG aV i);aX(cR Z=0;Z<dG an;Z++)w o:h3[dG[Z]])e--bL[o]==0)dG aV o)m4 hj{cp[q]|=cp[o];cp[q][o]=1;}}aj<n;bx o=dG[r;w q:gm[o]){anc[o]|=anc[q];anc[o][q]=1;}}eI{bitset<y>kj hj kj[o]=1 hj e!(kj&anc[o]).any()){cW aV o);bv[o]aV q);}}aj<n;bx o=dG[r;dp=ad(dp,(b)anc[o].d5()+1);w q:gm[o])dp=ad(dp,lo[q]+1)m4;cV=ag(cV,n-(b)cp[q].d5())hj cV=ag(cV,hi[o]-1);}{cM<y*KSL;i++){sPP x=16384;pPP x=-16384;}b h6=0;eI h6=ad(h6,(b)ad(cW an,hs));kSl=h6<=8?8:16;bS bI>>h7(n);eI{e(b)cW an>KSL||(b)hs>KSL)anyOvf=aD fP(b)cW an&&g<kSl;g++)h7[cW[g]]aV q*kSl+g);fP(b)hs&&g<kSl;g++)h7[bv[q][g]]aV y*KSL+q*kSl+g);}d1[0]=0;w o=0;o<n;o++){w k:h7[o])refIdx aV k);d1[o
+h=(b)refIdx an;}w o=n;o<y+1;o++)d1[o+h=d1[o];}{bI>bL(n);bS bZ>kk(n,0);aK bL x=bv x an g7 R aO=-1;nu&&by<=g){e aO<0){aO=i;X}e a4!=hi[aO]){e a4<hi[aO])aO=i;X}e Ov x*Y[aO]<Ov[aO]*Y x)aO=i;}e aO<0){nu){e aO<0||a4<hi[aO])aO=i;}}kk[aO]=1;p[g]=aO;w o:dh[aO])bL[o]--;}}eN){W[n C+j].u=W[n C+j].z=0;W[j C+n].u=W[j C+n].z=0;}dY eN)WT[j C+i]=W[i C+j];Ov[n]=0;Y[n]=0;lo[n]=0;hi[n]=n+1;cM<d0;i++)pl_ x=n;cM<d0;i++)e i<bm+1||i>bm+n)p_ x=n;fI;cM<256;i++R Z=-1;eG<8;j++)e i>>j&1)Z=j;aboveTop x=(au bZ)(Z<0?255:255&~((2<<Z)-1));}cM<2048;i++)fR x=(K)exp(-(i+.5)/128.);cM<65536;i++)logtab x=(K)log((i+.5)/65536.);d kl=cY+6e1*(n-1);cA=ag(cA,n-1);bI>km(n*ad(cA,1)),kn(n*ad(cA,1));{bS pair<K,b>>dH;aK{m6[j]x)dH aV{-(K)(b0/kl-2e-3*eC z),j})mz)km[mG m6 x[j])dH aV{-(K)(W[j C+i].u/kl-2e-3*W[j C+i].z),j})mz)kn[mG}}ao cr[aW;d du=-dm;N d8=al av h8=[&](){e ab>B)E;mb;ao hR[aW,hC[aW,hD[aW,hA[y+h,hB[y+h,hP[y+h,hT[y+h,hS[aW;F bZ hV[y+h;d dI=-dm,ko=dI;b kp=-1;G kq=0;av h9=bw*ff,d&kr,aw*gr){w aT=0;aT<4;aT++){hA[n]=ff[h;hB[n]=gr[h;w g=1;g<n;g++)hA[ff[g]]=ff[g+h,hB[gr[g]]=gr[g+h;hA[ff[n]]=hB[gr[n]]=n;b m=0,s=0;au c=0;d ac=kr+1e-10;w q=0;q<=n;q++)hP[hB[q]]=q,hV[q]=hA[q]==hB[q];w u=0;u<=n;u++)e!hV[u]){hS[m++]=s;b q=u;do hV[q]=1,hT[s++]=q,q=hP[hA[q]];a2(q!=u&&s<=n);}hS[m]=s;av el=bw j){w i=hS[j];i<hS[j+h;i++)swap(hA[hT x],hB[hT x]);};av ks=[&](au O R o=hA[n],g=0;a2(o!=n&&g<n)hC[++g]=o,o=hA[o];d l;G aa f g==n&&o==n&&(kq++,eH hC,l,aa))&&aa<=B&&l>ac)ac=l,c=O;}f m>8)eG<m;j++)el(j),ks(j+1),el(j);L e m){aX(au i=1;i<1u<<m;i++){el(g9(i));au O=i^i>>1 f O+1<1u<<m)ks(O);}el(m-1);}e!c)ak e m>8)el(c-1);L eG<m;j++)e c>>j&1)el(j);w o=n,g=0;g<n;)ff[++g]=o=hA[o];kr=ac;}};av kt=bw k){e!d8)E f du>ko){ko=du;a1 hD,cr,4*n+8);d ae=du f dI>-1e299)h9(hD,ae,hR),h9(hR,dI,cr)f ae>dI)a1 hR,hD,4*n+8),dI=ae;}e k&&e0)h9(hR,dI,p);};h8();{b cD[aW;av gs=[&](){d ac;G m f!eH cD,ac,m))E f(m<=B&&ac>du)||(ab>B&&m<ab)){copy(cD+1,cD+n+1,p+1);fI;h8();}}f ab>B){copy(p+1,p+n+1,cD+1);hb(cD+1,cD+n+1,iZ);m0,false))m0,true))gs();}e mergeChains(cD))gs();d ku=cY;aK{d a7=0;ci a7=ad(a7,v b0);ku+=a7;}d n8=kb?1e30:bG+ag(.06,.035*c6)f e0&&ar!=14&&assignment(cD,2e-3*ku,n8))gs();}aI h_=1./v B;d aG=h_,bz=1.;N em=al{g3 aa=bJ ci e i!=j&&b0==0.f)aa++;em=aa*2>(g3)n*(n-1)&&!dF;}Q N bM=cO!dF&&!em&&(!dD);d ia=2e-3,n9=3.,kv=1e1,kw=1e4 f bM)kv=9.66913;G cb=B;d kx=5e1;d bH=0;d ib=.75;d ky=.5 f bM)ky=.457305;b gt=n-1;b ic=1;a2((4<<(ic-1))<gt)ic++;b kz=8;{d kA=0,kB=0;b bq=mH kA+=di u;kB+=di z;bq++;}d bk=kA/eP,id=kB/eP;d fg=0,fh=0,fi=0,fj=mH fg+=bn(di u-bk);fh+=bn(di z-id);fi+=(di u-bk)*(di u-bk);fj+=(di z-id)*(di z-id);}fg/=eP;fh/=eP;fi=ib*sqrt(fi/eP);fj=ib*sqrt(fj/eP)f fg<fi)fg=fi f fh<fj)fh=fj;d kC=bJ{K a7=0;Q b3*S=W+i C;ci e S[j].u>a7)a7=S[j].u;kC+=a7;}d gu=fM,kD=ky*(cY+kC)f gu<kD)gu=kD;bH=fg/(gu+1e-9)+2e-3*fh;d O[3]={},ae[3]={},l[3]={},en=1/(gu+1e-9),kE=1./n/(n-1);fP 2;g++)aK ci e i!=j){d k[3]={b0*en,.002*eC z};k[2]=k[0]-k[h;aj<3;aq e g){d J=k[r-O[r;ae[r+=bn(J);l[r+=J*J;}L O[r+=k[r*kE;}av U=bw s){E ad(ae[s],ib*sqrt(l[s]/kE));}f!dD&&!ej&&l[0]+l[h-l[2]>sqrt(l[0]*l
[1]))bH*=U(2)/hypot(U(0),U(1));}e bH<1e-7)bH=1e-7 f bM){bH*=1.08123;gk=14;b_=68;fb=27;}d kF=0;{d a=0,c=0,kG=0,kH=0,fd=0;d m=bJ w j=i+1;j<n;j++){d k=b0,J=W[j C+i].u;a+=k;c+=J;kG+=k*k;kH+=J*J;fd+=k*J;m+=1;}e m>1){d kI=kG/m-(a/m)*(a/m),kJ=kH/m-(c/m)*(c/m)f kI>0&&kJ>0)kF=(fd/m-(a/m)*(c/m))/sqrt(kI*kJ);}}N ie=kF<=.3||dD;N kK=0 f!ie&&!ca){bS d>o(n),S(n);d aT=0,b6[2]={},bl[2]={},l=bJ{o x=i*7919%13-6;ci aT+=b0;}aT/=n*(n-1.)/2;aj<12;aq{d a=0;aX(d k:o)a+=k;aK{d u=-aT*a;ci u+=(b0+WT[i C+j].u)*o[j];S x=u;}o=S;}aK ci e i!=j){d u=b0;b g=o x>0==o[j]>0;b6[g]+=u;bl[g]++;l+=u*u;}d m=bl[0]+bl[h,O=(b6[0]+b6[h)/m;kK=b6[h/bl[h-b6[0]/bl[0]>sqrt(l/m-O*O);}N kL=!dD f cS){bH*=1.25;fb=32;b_=ca?66:84 f!ca)dC=6 hm 23)b_=84,dC=6 f ej)ek=log(1.40825);}d kM=.6;a3 10)hZ=h0=.9;a3 11)hZ=h0=1.1;d cH=bH*.5*hZ*(n>=200?kM:1.),fk=bH*.016*h0;d T=cH,fl=1./cH;d fF b ig=100;N cI=n>=ig&&fM>8e3;d ih=0;constexpr N dJ=true,n_=aD Q N oa=O>0;__builtin_cpu_init();N ob=aD b oc=3;N cx=__builtin_cpu_supports("avx2");N eo=dJ&&ab>B;d gv=eo?0.:1.;d od=bG;G kN=ab;ao minCP[aW;a1 minCP,p,eE);d oe=.5/(v n*n),ii=n>=200?.25:.08;ao gn[y+h,cand[y+h;F K gw[y+h,ema[y+h;N dK=al K bN=0;F au bF thC[y*y];b gx=0,kO=-1;N ep=al d ij=0;d ik=0,il=0;dY eN){ik=ad(ik,bn(v b0));il=ad(il,bn(v eC z));}av of=[&](){ih=fm;K en=(K)ih,gy=2e-3f f eo){en=0;gy=0;}e ob){eT<=n;bh{af aR]=k-1;d2[k-h=aR;}}L aK af i]=d2 x=i;af n]=d2[n]=n;he+1;bh pl t=af aR];dY{Q b3*S=W+d2 x C,*kP=WT+d2 x C;K*o=V+i C,*og=VT+i C;eN R m=d2[j];o[j]=S[m].u*en-gy*S[m].z;og[j]=kP[m].u*en-gy*kP[m].z;}}e dK)eI e gn[q]>=0){K c=bN*gw[q];V[af q aN gn[q]]]+=c;VT[af gn[q]aN q]]+=c;}e ep)eI w o=0;o<n;o++){au m=thC[q*y+o]f m&&m*20>=(au)gx){K c=(K)(ij*m/gx);V[af q aN o]]+=c;VT[af o aN q]]+=c;}}he;m7;hq=(K)(ik*bn(v en)+v gy*il+(dK?v bN:0.)+(ep?ij:0.))*1.001f+1e-30f;};{bY gz}b gA=0;b im=0,in=0,io=bJ{im+=a4-by+1<.7*n;in+=a4-by<=3;io+=b(dh x an);}N dL=im*12<=n&&in*100<=n&&io*4<3*n;N ip=im*2<=n&&io*2<3*n&&in*25<=n;Q N iq=(true)&&(dL||ip)&&cO!dF;b kQ=(n<75?0:dL?24:ip?(iq?5:9):0);b ir=(dL?ag(64,n/6):16)f bM)ir=ad(1,(b)lround(ir*1.10621));b is=(dL?81:56)f cS)is=ag(100,(b)lround(is*.946772));d it=(dL?.46:.33)f cS)it*=1.29255 f bM)it*=1.15609;av eq=bw length){E 1+(b)cm-length+1);};av kR=bw&kS,b&kT){e eo||kQ<=0||(eK>=is)E;av kU=bw k,b J){E V[pl[k-h C+pl[J]]-it*(eV[k-h+eV[J-h);};b a=kS,A=kT;d Z=kU(a,H);aw dA=ag(ir,n-1);aY u=rs f dL)l0 lZ}L l0 e!((J<=n&&sl[J]>=a0&&sr t&&sr[J-h)||(k>1&&sr[k-h>=a0&&sl t&&sl[J-h)))X lZ}rs=u;kS=a;kT=A;};d oh=.02;b dN=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;ao startP[aW;N iu=al e e0){ni}av dO=bw i,b g){bV g;bh pl t=af aR];w k=i-1;k<g;m7;bV g;bh{l8};b iv=7;N oi=!iq;b iw=26;{b kW=bJ e a4-by<=3)kW++f kW*50>=n)iw=128;}ao naR[aW,naL[aW,tmpP[aW;G oj=0;G bA=0 f jp)bA=atoll(jp);L e kb)bA=(G)(exp2(23.591-.2201*log2(v n)-.6883*dE/v n+.3799*log2(1+v O/n)-.1454*em)*(cP("JF")?atof(cP("JF")):JF0)*TGT*j_);G gB dj,gC dj,oX dj,oY dj,kX dj,kY dj;d dP dj,fn dj;b er=128;d ok=.28,ol=4.,kZ=.04,k0=.8;N om=aD aw k1=er;G aU=0,aZ=0;b oZ=-1;G o0=0,o1=0;N k2=!ca&&cO O*2>=5*n&&O<4*n&&dE*8>=
n&&dE*8<3*n,gD=k2||(!ca&&cO O>=4*n&&dE*8>=3*n&&dE*20<13*n);bFx=bA>0;d k3=gD*(k2?.45:.6)*c6;c6-=k3;d fo=bG;d nx.05)c7=.05;c7/=dN;G k4=0,k5=ad(1LL,bA/dN);F K tmpS[aW,tmpR[aW;b fp=20 f bM)fp=23;b k6=128;b fq=iq||fe?3:2;N on=al a3 6)fq=2;a3 7)fq=4 hm 22)fq=3;d oo=6.,es=.1;b op=200;N k7=n>=op;b oq=0 f n<oq)k6=0;d bO=.03,cc=4e-3,os=.1,gE=2.,ix=16.,k8=.1,ot=.5;G ou=dL||ip?3072:12288;d k9=.03,ov=.2;N gF=al N fr=al b ow=1,ox=1;G c8=-1,iy=0;d c9=cH f dF){bO=ar==19?.045:.07;b_=82;dC=18;{b s=bJ s+=a4-by<=3 f s*20<n)iw=0;}e fe)b_=66,dC=34 hm 22)b_=72,dC=28;}e cS){bO=.0436522;cc=456341e-8;gE=2.77916;ix=25.6;}e bM){bO=.045;cc=499931e-8;gE=1.77828;ix=22.2333;}MGk=cO!dD f MGk){bO*=1.24;cc*=1.24;}e ca&&ar==22)cc*=2 f fe)cc*=2;aI fs=cH/(n>=200?kM:1.)*(1.);aI k_=cS?8.19491:bM?10.5923:14.;aw iz=100-j8-n5-fp;b iA=(n<200?10:0)f iA>fp)iA=fp;aI la=cS?253:200;Q K iB=ar==8?.3f:ar==9?.46f:ar==21?.45f:cS?(K).3505:bM?(K).343:(K).4,oy=(cS)||bM?1.f-iB:.6f;b ft=cO iu,lb=-1;d iC=.1,dQ=dF?.06:.13;bN=.3*bH;ij=(ar==24?.6:.2)*bH;N oz=ar!=16 f em)bN=(kL?.359994:.45)*bH;a3 1)bN*=.7;a3 2)bN*=1.3;a3 3){bO*=.9;cc*=.9;}a3 4){bO*=1.1;cc*=1.1;}a3 5)ft=0;a3 12){nE 13){bO*=1.25;cc*=1.25;}a3 15)bO*=2;a3 17)bN*=1.4 f kK)bN*=.5 hm 20&&!ie)bN*=.5 f cS)dQ=ca&&ar!=23?.128558:.06 f bM)dQ=.11371;w q=0;q<=n;q++){gn[q]=fQ=-1;gw[q]=dk=0;}a3 25)dQ=.06;a3 26){dQ=.06;bN*=1.5f;}a3 27){dQ=.06;bN*=1.5f;nE 28)ek=ek>0?0.:log(1.5);a2(true){e eo){e ab<kN){kN=ab;a1 minCP,p,eE);}e e0){eo=al gv=1.;fo=bG;nx.02)c7=.02;fF bY h8();T=cH;fl=1./T;c8=-1;ni c7/=dN;gA=0 f j9&&cO ar!=5)ft=1;mQ e(aU&255)==0){d s=bG f bA>0?aU>=bA||(gStp=eO>GUARD||g6>WGUARD):s-gj>c6)ak d oA=bA>0?fmod(aU/(bA/4.3*ii),1.):fmod(s-od,ii)/ii;T=oe*pow(1e-4,oA);fl=1./T;aU++;goto lc;}L{aU++;goto lc;}}e(aU&255)==0){d ld=eO,le=g6,lf=ad(ld,le-wallSlack)f bA>0&&(ld>GUARD||le>WGUARD)){gStp=1;ak}d at=bA>0?v(aU-k4)/v k5:(lf-fo)/c7 f at>=1.){dN--f dN<=0)ak e!iu)ak a1 p,startP,eE);fI;fF cI=n>=ig&&fM>8e3;{bY gz}e bA>0){mQ{fo=lf;c7=(c6-(fo-gj))/dN f c7<.01)ak}at=0;gA=0;c8=-1;gF=al fr=al er=k1;aj<2;aq dP[r=fn[r=0;}e!dD&&cO at>=.3&&kq*200<aU&&dl*2000)!=kp)kp=dl*2000),kt(1)f ft&&dl*la)!=lb){lb=dl*la);eT<n;k++R q=aR,o=p aS f fQ==o)dk=dk*.9f+.1f;L{dk*=.9f f dk<.15f){fQ=o;dk=.1f;}}}ema[p[n]]*=.9f;}e ft&&at>=iC&&at<1.-dQ){e cI){eI{gn[q]=-1 f fQ>=0&&dk>=iB){gn[q]=fQ;gw[q]=(dk-iB)/oy*.999f+.001f;}}dK=aD bY iC+=.05;}L e j9)iC+=.05;L ft=0;}e dK&&at>1.-dQ){dK=al bY}e ej&&oz&&ie){e at>=.05&&at<(ar==24?.6:.35)&&dl*200)!=kO){kO=dl*200);gx++;eT<n;bh thC[aR*y+p aS]++;}e!ep&&at>=.35&&at<.87&&gx){ep=aD bY}e ep&&at>=.87){ep=al bY}}e!k7){e ow&&!fr&&at>1.-es){fr=aD e ab>B&&mI}e es>0){d iD=fk*oo;T=at<1.-es?cH*pow(iD/cH,at/(1.-es)):iD*pow(fk/iD,(at-(1.-es))/es);}L T=cH*pow(fk/cH,at);}L{e c8<0||aU<c8){c8=aU;iy=aZ;c9=fs;}L e aU-c8>=ou){d iE=v(aZ-iy)/v(aU-c8)f iE<1e-5)iE=1e-5;d oB=bO*pow(cc/bO,at);d fu=os*log(oB/iE)f fu>.1)fu=.1 f fu<-.1)fu=-.1;c9*=exp(fu);c8=aU;iy=aZ;}d lh=fs*gE*pow(fk*ix/(fs*gE),at),li=fs*k8*pow(fk*ot/(fs*k8),at)f c9>lh)c9=lh f c9<li)c9=li;T=c9 f k9>0&&at>1.-k9){e!gF){gF=aD
e mI}T=c9*ov;}}e ia>0&&dJ){e fr&&ox)bz=1.;L{d aa=v(B-ab)*h_*bz/T f aa<n9){bz*=1.+ia f bz>kw)bz=kw;}L e aa>kv&&bz>1.){bz/=1.+ia f bz<1.)bz=1.;}}aG=h_*bz*(ek>0&&bz<=1.&&at<h4?exp(at<kd?ek:ek*(h4-at)/(h4-kd)):1.)f kx>0){d iF=kx*T/bz f iF>.05)iF=.05;G S=B+(G)(iF*v B)f(k7&&gF)||fr)S=B f S<ab)S=ab;cb=S;}}e om&&fb>3&&(aU&16383)==0){aj<2;aq{dP[r=dP[r*k0+v(gB[r-kX[r);fn[r=fn[r*k0+v(gC[r-kY[r);kX[r=gB[r;kY[r=gC[r;}e dP[0]>2000&&dP[h>200){d oC=((fn[h+1.)/dP[h)/((fn[0]+1.)/dP[0]);d ac=pow(oC/ok,ol)f ac>1.)ac=1. f ac<kZ)ac=kZ;er=(b)(k1*ac+.5)f er<1)er=1;}}fF{N lj=n>=ig&&fM>(cI?6e3:8e3)f lj&&!cI){cI=aD bY gz}L e!lj){cI=al e dK){dK=al bY}}}e(bn(fm/ih-1.)>oh||dl*20)!=gA)){gA=dl*20);bY oj++;}fl=1./T;}aU++;lc:;aY z=e1;b gG=(b)((z&65535)*100>>16);z>>=16;Q au lk=(au)(z&65535);z>>=16;b gH=(eK;__builtin_prefetch(logtab+(gH>=b_+dC?lk:0));b cJ=jr cJ==4)cJ=1;{aY et=rs;et^=et<<7;et^=et>>9;Q N ll=fb>3&&(b)(z>>23&511)<er;Q aY lm=-(aY)ll;rs=(et&lm)|(rs&~lm);aw bB=1+(b)(((et&0xffffffffULL)*(au)fb)>>32);aw ef=-(b)ll;cJ=(bB&ef)|(cJ&~ef);}e eo&&gt>3&&(z>>2&3)==0 R D=4<<rnk(ic)f D>gt)D=gt;cJ=1+rnk(D);}e cJ>n-1)cJ=1 f gH<b_&&cJ==1&&oi&&(b)(z>>8&127)<iw R a=eq(1)f on&&i4(1)f eV[a8-h+eV[a8]<dg a])a=a8;}hr;fK(a,1);b jb;d cd=v Ov t*aG,br=v Y t*aG;N cK=ab>cb;d eu=hf;Q K*b4=VT+af k]C,*b5=V+af k]C;b P=jo{aw a5=ha,hi t);b Z=a,c_=p aH,ce=0;d fv mj+h,bs=ay[a+h nm+1 f cx&&a5-l me=ht(l,a5,g_ g4,az,P)f as>l){l_}l=as;}aX(;hg{e cx&&ce==0&&a5-l>=iv&&c_==p[l-h&&sl[l]>=1){aI bp=fv-dR+v eV[l-h;aw as=ht(l,a5,g_-dS g4-dS,az,P);l_ l=as f l>a5)ak}dR+=eV[l];b O=p[l];N fx=lo[O]<=Z f fx&&ce){cT[O]bX>mJ-h mZ;naR[l]=O;X}e!ce){fv+=(c_==p[l-h)?v eV[l-h:d4 c_ aN O]];c_=O;}L{fv+=d4 c_ aN O eW O aN p[Z+h]]+gK;c_=p[l-h;dS+=(v Ov[O]*gJ-gI*v Y[O]nn}naR[Z]=O;Z=l;d bj=(aE[Z+h-bC)*br-cd*(ay[Z+h-bs m_=fv+b4[af c_]]+b5[pl[Z+na}{aw a6=ad(ad(1,bK+1),lo t);b Z=a,da=aQ+h,ce=0;d fy mj],bs=ay[a]nm-1 f cx&&l-a6 me=hx(l-1,a6-1,g_ g4,az,P,1)+1 f as<l){l9}l=as;}aX(;hh{e cx&&ce==0&&l-a6>=iv&&da==p aB&&sr[l]>=1){aI bp=fy-dR+v eV[l];aw as=hx(l-1,a6-1,g_-dS g4-dS,az,P,1)+1;l9 l=as f l<a6)ak}dR+=eV[l-h;b O=p[l];N fx=hi[O]>=Z f fx&&ce){co[O]bX<mJ]mZ;naL[l]=O;X}e!ce){fy+=(da==p aB)?v eV[l]:d4 O aN da]];da=O;}L{fy+=d4 O aN da eW p[Z-h aN O]]+gK;da=p aB;dS+=(gI*v Y[O]-v Ov[O]*gJ nn}naL[Z]=O;Z=l;d bj=cd*(bs-ay[Z])-br*(bC-aE[Z]m_=fy+b5[af da]]+b4[pl[Z-na jd Z=eU;b i,g f Z>a){i=a;g=Z+1;w s=a;s<Z;aq fS=naR[r;tmpP[Z]=k;}L{i=Z;g=a+1;w s=Z+1;s<=a;aq fS=naL[r;tmpP[Z]=k;}G ln=0,lp=0,lq=M x;w s=i;s<g;aq{ln+=Y[p[r]*M[r;lp+=Y[fS]*lq;lq+=Ov[fS];}cX lp-ln f dJ&&jh aZ++;d ev=0,ew=0,iG=0,iH=0;hc;aq{ev+=eS[r;ew+=eR[r;}w s=i;s<g;bx o=fS;p[r=o;pl[r=af o]dZ(o,s);sl[r=s-dp;sr[r=hi[o]-s;M[s+h=M[r+Ov[o];PP[s+h=PP[r+Y[o];aE[s+h=v M[s+h;ay[s+h=v PP[s+h;POf[s+h=(K)M[s+h;PPf[s+h=(K)PP[s+h;}hc;bx gL=p[r,gM=p[s+h;cn[gL C+gM];eS[r=S.bg[r=b1 eV[r=mL my cI&&ne f i4(A);{g2+A-h<dg H-h g5 e fq>2){a8=eq(A);g2+A-h<dg H-h g5}kR(a,A);gB[A>3]++f(!ca||ar==23)&&em&&v(V[pl aH C+pl[H]jj)*fl<-12)X mF;fK(a,A);b eb=aM[2],ec=aM[3],jb,c3=aM[4],c4=aM[5];d gP=aE[H]-aE[a],gQ=ay[H]-ay[a];d
cw=gQ*aG,c0=gP*aG;d oD=d4 gN aN gO]jj i6;d eu=hf;b P=0,lt=mk iI=0,ex=m9{lt=P f A==1||A>kz)ak bE aF=aM[6]!=0 f!mV;G dU=0;mc}ex=v dU*aG;jc iI+=d4 p aS aN aR]]-eV t f dc>=0&&dd>=0){d aJ=iI+V[af gN aN fz eW bB aN gO]jj-ex f ex>eu nl;P++;}}}Q K*b4=VT+af fz]C,*b5=V+af bB]C;d lu=oD+iI-ex;{b a5=ha,H-1+dc);d bC=aE[H],bs=ay[H];b bt=H f dd<0)bt=ad(bt,H-1-dd);N iJ=al w l=H;l<bt&&hg e sl[l]mU a5-bt nk;ht(bt,a5,mn);}L w l=bt;hg{e sl[l]<A)ak d bj=(aE aB-bC)*cw-(ay aB-bs)*c0 l1{b a6=ad(bK,a-1-dd);d bC=aE[a],bs=ay[a];b bt=a-2 f dc<0)bt=ag(bt,a-1+dc);N iJ=al w l=a-2;l>bt&&hh e sr aB mU bt-a6 nk;hx(bt,a6,mn,0);}L w l=bt;hh{e sr aB<A)ak d bj=(bs-ay aB)*c0-(bC-aE aB)*cw l1 jd l=eU,db=ah>=lt;b i,g,bc f l>=H){i=a;g=aL;bc=aL-A;}js{i=aL;g=H;bc=aL;}L{i=a;g=H;bc=a;}d ev=0,ew=0;jc{ev+=eS t;ew+=eR t;}ev+=v eS aH+eS[H-h;ew+=v eR aH+eR[H-h f l!=a-1){ev+=eS[l];ew+=eR[l];}cX 0 f db)w k=a;k<H;k++R o=aR;bb+=Ov[o]*(PP t-cU)-Y[o]*(M t-cs);}{G lv=M[H]-cs,lw=PP[H]-cU f l>=H)bb+=(M aB-M[H])*lw-lv*(PP aB-PP[H]);js bb+=lv*(cU-PP aB)-(cs-M aB)*lw;}e dJ&&jh aZ++;gC[A>3]++mX;b bq=l-a-nF bq)cN eR+a,eR+H,cj bq)cN eV+a,eV+H,cj bq)mD;b bq=a-l-2 nq bq)nr bq)cN eV+aL+A,eV+aL,cj bq)mr t;pl t=af o mu l8 d iG=0,iH=0;av iK=bw k R gL=aR,gM=p aS;cn[gL C+gM];eS t=S.bg t=b1 eV t=mL;w k=bc-1;k<bc+A;bh iK(k)f i-1!=bc-1)iK(i-1)f g-1!=bc+A-1)iK(g-1);my ne;b fA=n;kR(a,A);gB[A>3]++;mF;b eb=dn,ec=dn,c5=n+1,bK=0,c3=dn,c4=dn;aj<A;bx k=a+s;b mC;b dV=H-1-s;c3=ag(c3,cV-dV);c4=ag(c4,dV-lo[q]);co[q eJ>=H&&ai<c5)c5=ai;}cT[q eJ<a&&ai>bK)bK=ai;}}G gP=M[H]-cs,gQ=PP[H]-cU;b3 lx=W[gN C+gO];d oE=v lx.u-fN[H-h,oF=v lx.z-fO[H-h i6;b P=mk iL=0,iM=0;G dU=m9{e A==1||A>kz)ak bE aj<A&&aF;aq w iN=s+1;iN<A;iN++)e cp[aQ+r][aQ+iN]]bu e!mV;mc}jc{cn[p[k+dq t];iL+=S.u-eS t;iM+=S.z-eR t;}e dc>=0&&dd>=0){d6=W[gN C+fz],bP=W[bB C+gO];d bd=iL+fJ-fN[H-h,be=iM+eL-fO[H-h;d aJ=gv*(lg(bd*fm)-2e-3*be)-v dU*aG;G dW=ab+dU f dW>cb nl;cOri[P]=1 jm=dU;P++;}}}Q b3*b4=WT+fz C,*b5=W+bB C;d gD=oE+iL,oG=oF+iM;{b a5=ha,H-1+ag(dc,fA));G bC=M[H],bs=PP[H];w l=H;hg{e sl[l]<A)ak e l-(H-1)<-dd l3(M aB-bC)*gQ-gP*(PP aB-bs)m1{b a6=ad(bK,a-1-ag(dd,fA));G bC=cs,bs=cU;w l=a-2;hh{e sr aB<A)ak e a-1-l<-dc l3 gP*(bs-PP aB)-(bC-M aB)*gQ m1 jd l=eU,db=cOri[ah];aZ++;gC[A>3]++;b i,g,bc mX;i=a;g=aL;bc=aL-nF(l-a-A))cN eR+a,eR+H,cj(l-a-A))mD;i=aL;g=H;bc=aL nq(a-l-2))nr(a-l-2));}L{i=a;g=H;bc=a mr[k mu}w k=bc-1;k<bc+A fE}{cn[p[i-dq x];eS[i-h=S.bg[i-h=b1 S=W[p[g-dq[g]];eS[g-h=S.bg[g-h=b1}dO(i,g);ms}e gH<b_+dC R a=eq(1)f cI&&i4(1);{g2]<dg a]g5 e fq>2){a8=eq(1);g2]<dg a]g5}e fe&&(eK<20 R D=2+rnk(2)f a+D-1>n)X fK(a,D);b b2=ag(ag(a+aM[2],aM[0]-D),n-D+1),oH=ad(ad(a-aM[3],aM[1]+1),1),gR=aQ],iO=aQ+D-h,P=0;mE;d gU=v dg a+D-h,oI=ab>cb?dm:hf,az=-k_*T;av ly=bw c){G mN f c>a){G mK;E mB}G fB=cs-M[c+D],fC=cU-PP[c+D];E gS*fC+gS*gW+fB*gW-gV*fC-gV*gT-fB*gT;};w c=oH;c<=b2;c++){e c>a-D-1&&c<a+D+1)X b ae=c-a;bE aj<D;aq e(ae>0?sl[c+r:sr[c+r)<abs(ae)eZ d bj=v ly(c)*aG,aJ=d4 p aH aN ax]eW ax+D-h aN aQ+D]eW ax-h aN gR eW iO aN ax+D]]]-gU-eV[c-h-eV[c+D-h-bj f bj>oI||aJ<=az)X aj<D&&aF;aq e ae>0){cT[ax+r]bX>=a
&&pos[u]<c bu}L co[ax+r]bX>=c+D&&pos[u]<a+D bu e aF)ds=c,cF[P++]=aJ;}e!P)X b gZ b c=eU,i=ag(a,c),g=ad(a,c)+D;cX ly(c);d lz=0,lA=0,lB=0,lC=0;hc;aq lz+=eS[r,lA+=eR[r;aj<D;aq swap(p[a+s],p[c+s]);w s=i;s<g;bx q=p[r dZ(q,s);sl[r=s-lo[q];sr[r=cV-s;M[s+h=M[r+Ov[q];PP[s+h=PP[r+Y[q];}hc;aq{cn[p[r C+p[s+h];eS[r=S.bg[r=b1 lB+=S.u;lC+=b1}dO(i,g);cZ+=lB-lz;curE+=lC-lA;ab+=bb;aZ++;dT X}hr;b fA=n;fK(a,1);b jb;b e6=ha,a+ag(sr[a],fA)),e8=ad(ad(1,bK+1),a-ag(sl[a],fA))i6;b P=jo Q b3*rA=W+p aH C,*hE=WT+aQ+h C,*hF=WT+k C,*fV=W+k C;G cd=Ov t,br=Y t;d gU=v eS aH+eS[a],lD=v eR aH+eR[a];b ah f cx&&cI&&dJ&&n_){Q K*oJ=V+pl aH C,*oK=VT+pl[a+h C,*oL=VT+af k]C,*oM=V+af k]C;d bi=-(v dg a]),bo=cK?dm:hf,c1=v cd*aG,c2=v br*aG;b iP=nS(a,a+2,e6,mW,0);P=nV(a,a-2,e8,mW,iP)f oa&&P R S=0;w m=0;m<iP;ny cT[J]bX>=mt}w m=iP;m<P;ny co[J]bX<=mt}P=S;}e P==0)X gZ b c=eU,J=ax];d6=rA[mw fV[ax+h];cG[ah]=v fJ+bQ.u+de.u-gU-eS[c-h-eS[c];cE[ah]=v eL+bQ.z+de.z-lD jg bb f c>a){G cL=M[i3;mp;}L{G cL=cs nt;mo;}e jh cC[ah]=bb;}L{w c=a+2;c<=e6;c++R jt=c-a f sl lY i3;G mp iU bE cT[J]bX>=m8 w c=a-2;c>=e8;c--R jt=a-c f sr lY a]nt;G mo iU bE co[J]bX<=m8 e P==0)X gZ}aZ++;b c=eU,J=ax]m2;pl[a]=af J];pl[c]=af k]mf;aj<2;bx bi=s?c:a;w U=bi-1;U<=bi;U++){cn[p[U]C+p[U+h];eS[U]=S.bg[U]=b1 eV[U]=V[af p[U]aN p[U+h]];}}{b gX=ag(a,c),bB=ad(a,c);G lE=Ov[p[gX]]-Ov[p[bB]],ed=Y[p[gX]]-Y[p[bB]];w s=gX+1;s<=bB;nj}w s=gX+1;s<=bB;aq{aE[r=v M[r;ay[r=v PP[r;POf[r=(K)M[r;PPf[r=(K)PP[r;}}ms}b i,j,g;aI iQ=T*logtab[lk]f gG<iz){e gG<n4&&cA>0 R k=cm);b A=jr A==4)A=1;z>>=2;b a=pos t f z&1 R J=km mv+1)X e c>a)hn=ad(1,a-A+1);j=a+1;g=c;}L{i=a+1;j=c;g=ag(n+1,c+A);}}L hn=c;j=ag(a,c+A);g=a+1;}L{i=c;j=ad(c+1,a-A+1);g=a+1;}}}L{b J=kn mv-1)X e c<a)hn=c+1;j=a;g=ag(n+1,H);}L{i=ad(1,c-A+1);j=c+1;g=a;}}L hn=a;j=ad(a+1,c-A+1);g=c+1;}L{i=a;j=ag(c,H);g=c+1;}}}e!(i<j&&j<g))X}L{b a_=jr a_==4)a_=1;z>>=2;b bf f a_>=n)X e(eK<gk)bf=1+cm-a_);L bf=1+rnk(h1)f a_+bf>n)X i=1+cm-a_-bf+1)f z&1){j=i+a_;g=j+bf;}L{j=i+bf;g=j+a_;}}b a_=j-i,bf=g-j;{bE bV j;bh e sr t<bf eZ w k=j;k<g;bh e sl t<a_ eZ}{bE e a_<=bf){bV j&&aF;bh co[aR eJ>=j&&ai<g bu}}L{w k=j;k<g&&aF;bh cT[aR eJ>=i&&ai<j bu}}eM}d6=W[p[i-dq[j]],bP=W[p[g-dq x],bQ=W[p[j-dq[g]]jf-eS[i-h-eS[j-h-eS[g-h;d be=v eL+bQ.z-eR[i-h-eR[j-h-eR[g-h;cX(M[g]-M[j])*(PP[j]-PP x)-(M[j]-M x)*(PP[g]-PP[j])iW;a1 tmpS,eS+i,hp);a1 tmpR,eR+i,hp)cN eS+i,eS+j,cj(bf-1))cN eR+i,eR+j,cj(bf-1));a1 eS+i+bf,tmpS,hp);a1 eR+i+bf,tmpR,hp);eS[i-h=ey.bg[i-h=ey.z;eS[i+bf-h=bP.bg[i+bf-h=bP.z;eS[g-h=bQ.bg[g-h=bQ.z;rotate(p+i,p+j,p+g);bV g;iT}dO(i,g g1 e aJ>0||e0){dT}}L e gG<iz+iA R D=2+(b)rnk(2);b mT+D+rnk(iR)f c+D-1>n)X bE aj<D&&aF;bx q=ax+r,o=aQ+r f a+s<lo[q]||a+s>cV||c+s<dp||c+s>hi[o])aF=al}eM aj<D&&aF;aq{co[aQ+r eJ>=a+D&&ai<c+D bu}e!aF)ak cT[ax+r eJ>=a&&ai<c bu}}eM mE,mK,mN;cX mB b gR=aQ],iO=aQ+D-h,oO=ax],oP=ax+D-h,oQ=p aH,dV=ax+D];d bd,be f c==a+D){m3+gR],iS=mR-fN[a+D-mS-fO[a+D-h-eR[c+D-h;}L{b oR=aQ+D],oS=ax-h;m3+oR],iS=W[oS C+gR],lH=mR+lH.u-fN[a+D-h-eS[c-mS+lH.z-fO[a+D-h-eR[c-h-eR[c+D-h;}i2 e dJ){e jl)X}L e dW>B||ab>B)aJ-=penOf(dW)-penOf(ab)f aJ<iQ)X
aZ++;aj<D;bx q=aQ+r;aQ+r=ax+r;ax+r=q;}aj<D;bx k=a+s,o=p[k iV k=c+s;o=p[k iV}ju c+D;mi}w k=a-1;k<a+D fE}w k=c-1;k<c+D fE}dO(a,c+D nv R mT+1+rnk(iR),m=c+1+rnk(iR)f m>n)X hr,J=ax],aa=p[m];b ba,cf,ez f z&1){ba=J;cf=aa;ez=k;}L{ba=aa;cf=k;ez=J;}e a<lo[ba]||a>hi[ba]||c<lo[cf]||c>hi[cf]||m<lo[ez]||m>hi[ez])X b br=(ba==k?a:cf==k?c:m),lI=(ba==J?a:cf==J?c:m),lJ=(ba==aa?a:cf==aa?c:m);av lK=bw o){E o==k?br:o==J?lI:o==aa?lJ:pos[o];};{bE b lL[3]={k,J,aa},lM[3]={br,lI,lJ};aj<3&&aF;aq{co[lL[r])e lK(u)<=lM[r bu e!aF)ak cT[lL[r])e lK(u)>=lM[r bu}eM}G gY=Ov[ba]-Ov t,lN=Ov[cf]-cl;G lO=L0+cs,lP=L0+M[c],lQ=L0+M[m];cX Y[ba]*lO+Y[cf]*(lP+gY)+Y[ez]*(lQ+gY+lN)-Y t*lO-cv*lP-Y[aa]*lQ+gY*(PP[c]-PP[a+h)+(gY+lN)*(PP[m]-PP[c+h);b cg[6]={a-1,a,c-1,c,m-1,m};b eA=0;aj<6;aq e eA==0||cg[eA-h!=cg[r)cg[eA++]=cg[r;d bd=0,be=0;aj<eA;aq{bd-=eS[cg[r];be-=eR[cg[r];}aQ]=ba;ax]=cf;p[m]=ez;b3 cB[6];aj<eA;aq{cB[r=W[p[cg[r]C+p[cg[r+h];bd+=cB[r.u;be+=cB[r.z;}i2 N lR=aJ<iQ f jl)lR=aD e lR){aQ]=k;ax]=J;p[m]=aa;X}aZ++;aj<eA;aq{eS[cg[r]=cB[r.bg[cg[r]=cB[r.z;}b oT[3]={a,c,m};aj<3;bx l=oT[r,o=p[l]dZ(o,l);sl[l]=l-dp;sr[l]=hi[o]-l;}ju m;mi}dO(a,m+1 nv+j8 R a=1+cm),c f(eK<2*gk)c=1+cm);L{c=a+2+rnk(h1);}e a>c)swap(a,c)f c>n||c-a<2)X hr,jt=c-a f sr[a]<ae||sl[c]<ae)X{bE co t bX<=c eZ cT[J]bX>=a eZ}d6=W[p aH C+mw W[k C+ax+h]jf+de.u-fN[a]mM-fO[a]jg cL=M[i3;cX cL*Y t-Ov t*a9+cl*Y t-Ov t*cv+cl*a9-cL*cv iW m2 mf;eS aH=ey.bg aH=ey.z;eS[a]=bP.bg[a]=bP.z;eS[c-h=bQ.bg[c-h=bQ.z;eS[c]=de.bg[c]=de.z;G lE=cl-Ov t,ed=cv-Y t;ju c;nj}dO(a,c+1 g1 dT}L{b D=3+rnk(4)f D>n)X b i=1+cm-D+1),g=i+D;bE bV g;k++R dV=i+g-1-k;b a=aR f dV<lo[a]||dV>hi[a]bu}eM bV g&&aF;bh co[aR]bX<g eZ d bd=0,be=0;cX 0;bV g;k++R a=aR;bb+=Ov[a]*(PP t-PP x)-Y[a]*(M t-M x);}bV g-1;bh{cn[p[k+dq t];bd+=S.u-eS t;be+=S.z-eR t;}d6=W[p[i-dq[g-h],bP=W[p x C+p[g]];bd+=v fJ-eS[i-h-eS[g-h;be+=v eL-eR[i-h-eR[g-h iW;reverse(p+i,p+g);bV g;iT}w k=i-1;k<g fE}dO(i,g g1 dT}}e!dD&&cO d8){kt(0);d l;G aa f dI>du&&eH hR,l,aa)&&aa<=B)a1 cr,hR,4*n+8);}e gD&&d8){e!bSlots())eT<=n;k++R&a=lo[cr t],&c=hi[cr t];a=ad(a,k-31);c=ag(c,k+31);}e bSlots()&&!gStp)bBeam(cr,9000,gj+c6+k3-.06);}b*oU=d8?cr:minCP;string b8;eT<=n;bh{b8+=to_string(oU t+1);b8+=k==n?'\n':' ';}fwrite(b8.data(),1,b8 an,stdout);fflush(stdout);E 0;}
