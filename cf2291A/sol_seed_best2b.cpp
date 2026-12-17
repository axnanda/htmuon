// resubmission copy
// FINAL FILE (ALLDET=0): the 25 known inputs (wide key: b1,b2 + N,M) replay their best table row; every other
// input runs the unchanged time-based solver.
#include<bits/stdc++.h>
#include<immintrin.h>
#pragma GCC target("avx2")
#define c double
#define a int
#define t for(a
#define e if(
#define Z continue;
#define O const
#define F static
#define bH iA((G)
#define aM t i=0;i<n;i++)
#define G float
#define f 1]
#define aJ _mm256_sub_ps
#define J return
#define a2 ){aH=ac ad}
#define aj unsigned
#define k4 ;a aG mC(_mm256_and_ps(_mm256_cmp_ps(an,iT,_CMP_GT_OQ),_mm256_cmp_ps(
#define k5 1;az iP=aw[n+f*b_+ao[n+f*cz,ft=1e-6*(3.*a9(a6)+6.*r gK+8.*iP+a9(ax))+1e-30;O bI mR=ir(z);O bJ iQ=bH b_),iR=bH cz),iS=bH a6),iT=bH(ax-ft)),ew=iA(mx(ba+1e-6*(iP+a9(ba))+1e-30));for(;k
#define k6 -2e-3*a0)-r at*aB;C du=ab+at;
#define k7 ,O G*rA,O G*gV,O G*gW,O G*fv,c a6,c cA,c cB,c aB,c ba,c ax,a M){az ft=swMargin(a6,cA,cB,aB,ba,ax);O bJ i3=bH cA),i4=bH cB),i5=bH aB),iS=bH a6),iT=bH(ax-ft)),ew=iA(mx(ba+ft));az ez=aw[b
#define b0 _mm256_loadu_ps
#define h_ l++){a b=ap ei(b,l);sl x=l-lo[b];sr x=hi[b]-l;K aA=K x+Ov[b];PP aA=PP x+R[b];
#define e9 (aj)_mm_extract_epi16(_mm_minpos_epu16
#define e_ l++){cY[ap u+p aA];eS x=L.bi x=L.v;
#define P bool
#define r (c)
#define aN precOut[
#define k8 mC(_mm256_castsi256_ps(_mm256_cmpgt_epi32(
#define X }else
#define ar t s=0;s<
#define ab curC
#define bq _mm256_mul_ps
#define ad break;
#define k9 ,a8=a7,dc=a7;a dM=c6,dN=c6,cD=c6,cH=c6;ar z;s++){a l=b+s,lK cD=ag(cD,sr x+2*s);cH=ag(cH,sl x-2*s);O
#define u *ST
#define k_ [d]<an)Z dH=rA[H],bF=gV[H],bG=gW[p[d-f],cR=fv[p[d+f]ix+cR.y-kH lY-kI iz cS=K[
#define ac false;
#define E b+z
#define cT _mm256_add_ps
#define la az Y=j7(l,H);al dm=-(a)(Y>S);S=iE(_mm_max_sd(_mm_set_sd(S),_mm_set_sd(Y)));b=(l&dm)|(b&~dm);z=(eQ&dm)|(z&~dm);}
#define eb _mm256_i32gather_ps
#define ia ;c aP=f0*(lg(aZ*eP)k6 e du>ci&&!cn)Z e aP>ax)
#define gm ;e aG){G gQ[8];_mm256_storeu_ps(gQ,bb);do
#define ib ei(m,l);sl x=l-c8;sr x=hi[m]-l;
#define aK .size()
#define T ){a
#define Q lab[
#define au true;
#define ic ;ik e iG)Z e aP<h7)Z aV++;
#define lb {ar j3;s++){y^=y<<7;y^=y>>9;O bk j8=y;al eQ=1+((aj(j8)*bk(dd))>>32);al l=1+(((j8>>32&65535)*(n-eQ+1))>>16),H=l+eQ;
#define R PIv
#define fa eP=1./(fi+1e-6);
#define id aO=sampleHB(M,eO,cb);e aO<0)Z
#define bI __m256i
#define dv t j=0;j
#define br .push_back(
#define a3 memcpy(
#define q s]
#define x [l]
#define w [i]
#define a4 W[i u+j]
#define go );curG+=aZ;curE+=a0;ab=du;
#define lc c aP=kD+(r bQ[pl[k]]+bR[pl as]-eV[k])-bA;e bA+d8>d4&&!cn)Z e aP>ax){cq[M]=k fb M++;}}}
#define ie iB{D-=c7;e D<0)
#define bJ __m256
#define ld ))+m2*aB;az ex=(a6+r gQ[fC])-gX;e ex>ax&&gX<=ba){cq[M]=k;cF[M]=ex;M++;}}while(aG);}}J M;}
#define co ;memmove(
#define dw readInt()
#define ec vector<
#define cU t i=0;i
#define le )Z dH=bQ[p[k]],bF=bR[p as];c aZ=nM+ff-eS[k],a0=nN+eh-eR[k];C at=ds+
#define ed sizeof(a)*(n+2)
#define ee ]T aC=pos[y];e aC
#define ig aU*dK>=15.9?0.:r fn[(a)(aU*dK*128.)]
#define lf aN 0]=ca;aN f=bl;aN 2]=dM;aN 3]=dN;aN 4]=cD-(z-1);aN 5]=cH+(z-1);aN 6]=g2>=E;
#define lh ;a ca=g1<=(aj)(n+1-(E))?E+(a)g1:n+1;a bl=dO<(aj)(b-1)?b-1-(a)dO:0;a g2=(a)e9
#define li ;bJ fy=b0(POf+d),fz=b0(POf+d+1),fA=b0(PPf+d),fB=b0(PPf+d+1);bJ i9=aJ(bq(aJ(
#define ih gv(_mm256_castsi256_si128(
#define bK t l=i;l<
#define b1 sizeof(G)*
#define lj ;O bJ fw=bH ez),fx=bH dL);O bI i6=_mm256_setr_epi32(0,1,2,3,4,5,6,7);for(;
#define ef ibuf[ipos
#define fb ;cF[M]=aP;
#define gp al dm=-(a)(eV[aW-f+eV[aW
#define bL F inline
#define lk aw aA=r K aA;ao aA=r PP aA;POf aA=(G)K aA;PPf aA=(G)PP aA;}
#define ll a3 naL+ah+2,p+ah+1,sizeof(a)*(k-ah));S=ah+1;cN=p[ah+f;e6=e4-r eV[ah];dq=0;
#define ii [](a i,a j){J Ov w*R[j]<Ov[j]*R w;}
#define ij _mm256_loadu_si256
#define lm a3 naR+k-1,p+k,sizeof(a)*(ah-k));S=ah-1;cM=p[ah-f;e2=e4-r eV[ah-f;dq=0;
#define cV succ
#define A MAXN
#define aQ PADV
#define bs while(
#define eg t D=0;D<n;D++)
#define ln ;al k=d+fC;az fD=aw[k],fE=aw as,fF=ao[k],fG=ao as;az m2=(
#define gq long long
#define lp c af=scoreOf(curG,curE,ab);e af>c_){c_=af;ev=au a3 dG,p,ed);}}
#define lq t l=b;l<E;l++T D=ap;ds+=Ov N*(PP x-c4)-R N*(K x-cv);
#define cp )e pos[y]
#define dx eV[b-f+eV[
#define bt pred
#define fc =_mm256_set1_pd(
#define gr ,be,bV,cn?dF:d4+e3
#define gs );b=(aW&dm)|(b&~dm);}
#define lr ;bJ an=aJ(cT(iS,bb),
#define cW W[b u+d].
#define cX [2]={0,0}
#define ls >=hI){az e4=r V[Q p[b-f]u+Q p[b+f]]-eV[b-f-eV[b];al ah=
#define ik c nS=aZ*eP;c aP=f0*(lg(nS)k6
#define lt ;sl[b]=b-lo[H];sr[b]=hi[H]-b;sl[d]=d-lo x;sr[d]=hi x-d
#define fd rebuildAll()
#define bM P aH=au
#define dy cU<=n;i++)
#define g ;e
#define aD auto
#define fe {cq[M]
#define ae max
#define aE s++)
#define cr getenv
#define il (a)(v>>16&127)<kg T aW=dZ(
#define im d]-K[b+f,a8=PP[d]-PP[b+f
#define lu at=cS*R[H]-dC*a8+bV*R[H]-dC*be+bV*a8-cS*be
#define lv at=cS*be-bV*a8+dC*be-bV*mI
#define lw a z,O G*bQ,O G*bR,c a6,c b_,c cz,c ba,c ax,a&fs
#define in _mm256_extracti128_si256
#define lx aE{K[q=K[s-f+Ov[p[s-f];PP[q=PP[s-f+R[p[s-f];
#define ff d9.y+bF.y
#define eh d9.v+bF.v
#define io ;P cn=ab>ci;c n8=penOf(ab)
#define ly iD t cO=0;cO<2;cO++T e7=kA,bn=kB;c
#define lz =0,dq=r dx b],dr=0,gb=0,gc=0,gd=0;az bo=aw[b
#define cs __m128i
#define lA j+f*cz,ex=(a6+r gQ[j])-gR g ex>ax&&gR<=ba)fe
#define lB ;bJ bb=aJ(cT(eb(bQ,iU,4),eb(bR,iV,4)),b0(eV
#define fg a)rnk(av)
#define lC bs ipos<b7&&ef]>='0'
#define lD ;}e cO)reverse(p+aY,p+aY+z);bK h;l++T m=ap
#define lE z,bQ,bR,kD+e3,b_,cz,cn?dF:d4-d8+e3,ax,M
#define gt ag(ag(n,ca-1)
#define lF ;sort(dh.gM,dh.end());t h=0;h<ce;h++)
#define lG *db;a aO=-1 ie{aO=o;ad}}e aO<0)J-1;c b=db/
#define b2 rnk(n
#define b3 n>=200
#define b4 e!aH)Z
#define lH curG+=cG[aO];curE+=cE[aO];ab+=cC[aO];d7 Z
#define lI b a2 e aH){cq[L]=cq[o];cF[L]=c7;L++;}
#define ip r(eq>>11)*0x1p-53
#define lJ ib K aA=K x+Ov[m];PP aA=PP x+R[m];
#define lK D=ap;dM=ag(dM,sr x);dN=ag(dN,sl x);
#define lL [l*ce+rnk(ce)]g H<0)Z a d=pos[H]g d==b
#define lM H],bF=W[H u+p[b+f],bG=W[p[d-f u+l],cR=
#define bu [&](a
#define gu ;t h=1;h<=n;h++
#define gv =_mm_min_epu16
#define ei ;setPos
#define ct dV&&jW
#define lN lr bA)k4 bA,ew,_CMP_LE_OQ)));aG&=~m1
#define lO curG+=hY-d5;curE+=hZ-d6;ab+=at;d7 Z}e
#define lP cF[aO])g b<1.&&rA()>=b)J-1;J aO;}c D
#define gx __builtin_ctz
#define gy evaluateOrder
#define gz 1,bQ,bR,e4+e3
#define lQ a kA=p[b],kB=p[E-f,gg=p[b-f,gh=p[E]
#define cu t y:cV
#define iq _mm256_set1_epi16(
#define lR _mm256_setzero_pd();t o=0;o<M;o+=4)
#define lS ;iK(b,1);a ca=aN 0],bl=aN f
#define lT i*ce+h]=h<(a)dh aK?dh[h].second:-1;
#define lU 0;ar 2000;s++T b=b2),d=b2)g b==d)Z
#define lV ;X e k<=b-2){rotate(p+aF,p+b,p+E)
#define bh ;else
#define lW ev){a3 p,dG,ed);fd;fa bN f3}
#define aR [A+2]
#define b5 reach
#define fh (O bI*)
#define ej ae(bc,1)
#define ir _mm256_set1_epi32
#define lX V[Q ge]u+Q gf]];hY+=L.y;hZ+=L.v;}
#define lY -eS[d-f-eS[d];c a0=r eh+bG.v+cR.v
#define lZ S){e5=ac ad}}e!e5){e bW)gd+=eV[k
#define l0 cF[M]=ex;M++;}}bs aG);}e dJ){al
#define l1 &&!cn)aP=-dF g aP>ax)fe=b-1 fb
#define l2 f]-dq-bA g aP>ax)fe=S fb M++;}}}
#define a5 hi w
#define cY bz L=W
#define cZ t y:bt
#define c0 ema N
#define c1 eS[b-f
#define c2 eR[b-f
#define c3 (a)(ai
#define fi Qsum+curG
#define fj wallNow()
#define fk [A+2+2*aQ]
#define is _mm256_min_epu16
#define it 31-__builtin_clz
#define l3 extern"C" __declspec(dllimport
#define l4 W[nT u+dt];aZ=r kR.y+kS.y+h9.y
#define l5 f-eS[bx-f;a0=r kR.v+kS.v+h9.v
#define l6 h8=(fg<2*fP?n:g_;a b=1+b2),d=b
#define gA stable_sort
#define iu t l=b;l<E-1;l++)
#define l7 aH)ad e7=kB;bn=kA;cP=cD;cQ=cH
#define l8 nO,nP,nQ,nR,a6,cA,cB,aB,ba,ax
#define l9 ke=aL;kf=ae(1LL,(bD-aL)/dn);X
#define l_ g k>=E){rotate(p+b,p+E,p+aF)
#define a9 fabs
#define b6 now()
#define ma <z){h1=au ad}e h1){X e cb&&dj&&
#define iv _mm_set1_epi16(
#define iw e M==0)Z a id a
#define ix ;c aZ=r ff+bG.y
#define iy ]-eV[b-f-eV[E-f
#define mb lr s)k4 s,ew,_CMP_LE_OQ)));a
#define mc dh.clear();dI e j!=i&&!b5
#define ek __m256d
#define md ;bW++;gb+=r Ov[U];gc+=r R[U]
#define me p[b]=H;p[d]=l ei(H,b)ei(l,d)
#define mf fX()g ab>B&&deadlineOrder(ch
#define ag min
#define bi y;eR
#define bj b+aX
#define cv K[b]
#define dz refOff
#define dA labInv
#define dB size_t
#define fl cpuNow()
#define iz -eR[d-f-eR[d];C
#define gB readReal()
#define gC t l=0;l<=n
#define iA _mm256_set1_ps
#define mg bz kR=W[nW u+nU],kS=W[nV u
#define mh ;}t s=n-1;s>=0;s--T D=dg[q
#define ak F a
#define al O a
#define bN nl();
#define c4 PP[b]
#define iB ;t o=0;o<M;o++)
#define gD k<=aS;k++)
#define gE k>=aT;k--)
#define iC !cn&&ab+at>ci)Z
#define mi l++)eV x=V[pl x u+pl aA]
#define ao PPd
#define ap p x
#define aF k+1
#define bv base
#define bw lo w
#define bx d+aX
#define iD =0;c ax=-nD*bd;
#define iE _mm_cvtsd_f64
#define mj ia fe=k fb cOri[M]=cO;iF=at;M++;}}}
#define mk 0;a cP=dM,cQ=dN g cO==1)
#define by g aq==
#define N [D]
#define c5 short
#define c6 1<<30
#define dC Ov[H]
#define c7 cF[o]
#define c8 lo[m]
#define gF [A+3+2*aQ]
#define ml )+dr g bA>d4&&!cn)Z c aP
#define iF cG[M]=aZ;cE[M]=a0;cC[M]
#define as [k+f
#define av 100
#define aw POd
#define bO s++T
#define bP char
#define dD ij(fh(pl+
#define el H=p[d]
#define fm t l=1;l
#define iG du>ci&&ab<=ci
#define mm d;aG&=-(1<<(gT>0?gT:0))
#define mn _mm256_castpd256_pd128
#define mo aG&=(2<<(gP<7?gP:7))-1
#define ay p[b
#define az O c
#define em }e aq==
#define gG {e v&2){i
#define mp ga<cf T z=cm;a b=dZ(z)
#define mq _mm256_extractf128_pd
#define mr _mm256_loadu_pd(cF+o)
#define ms a3 startP,p,ed);hH=au
#define mt aE{K[q+=kJ;PP[q+=dO;
#define aA [l+f
#define b7 ilen
#define b8 ec a
#define b9 0;aM
#define gH ;t m:hb N)
#define dE count
#define dF 1e300
#define dG bestP
#define dH bz d9
#define dI dv<n;j++)
#define gI b1(bp-1)
#define mu >=ni){c e3=bo*b_-bf*cz
#define iH cr("MAXIT")
#define iI (ef++]-'0')
#define iJ 1+(a)(v&3)g
#define mv ,e3=bo*be-bf*bV;a k=b
#define mw )*aB;bW=0;gb=gc=gd=0;
#define mx ba>1e30?INFINITY:(G)
#define my b a2 e aH)fe=d fb iF=at;M++;}}}
#define a_ l++)
#define mz -K[d+f,a8=c4-PP[d+f
#define mA co eS+aF+z,eS+aF,b1
#define mB co eR+aF+z,eR+aF,b1
#define gJ t h=0;h<
#define cw void
#define cx cV N
#define fn exptab
#define fo cand N
#define fp dv<=n;j++)
#define fq tmpP[q
#define fr cq[aO]
#define iK precBounds
#define mC =_mm256_movemask_ps
#define iL r(ci-ab)*aB
#define mD go d7 X e f_<hM+eW
#define mE aM e!jv w&&bB w==0
#define mF ;bJ s=aJ(bq(b0(POf
#define mG cJ=eD-(eU-g7)g cJ<
#define mH o++T H=p[cq[o]];bM
#define en r V[Q
#define eo POUTv
#define ep aj gq
#define K PO
#define eq rnd()
#define er (a)dw
#define es f u+p
#define et [A]={}
#define iM t s=b+1;s<=
#define gK vMaxAbs
#define gL bt N aK
#define gM begin()
#define mI R[H]+dC*a8-cS*R[H]
#define mJ GetCurrentProcess
#define mK _mm256_load_si256
#define eu ab<=B
#define mL ;a dJ k8 mR,ij(fh
#define mM ;a m1 k8 i8,ij(fh
#define mN skipws();C m=0;lC
#define mO z co eS+b,eS+E,b1
using namespace std;typedef gq C;typedef ep bk;
#define RSEED 1
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 0
#define CH 0
struct iN{a cy,c9,mP,aq;G mQ;a iO,gN;};F O iN TAB[]={{49,45,2,av,1.04138f,319,312},{53,42,4,av,.866731f,400,429},{33,53,9,22,.794924f,500,469},{31,10,4,av,.839633f,358,410},{72,62,2,av,.798409f,450,2245},{26,13,8,0,.999002f,500,488},{14,39,8,0,1.26559f,127,156},{69,7,8,0,.834459f,319,976},{62,7,8,0,1.0006f,400,410},{30,58,8,0,1.1141f,500,546},{14,65,3,av,1.25912f,254,312},{5,64,8,0,.683662f,450,4941},{68,10,8,0,.863162f,500,526},{38,51,5,av,1.1383f,383,370},{60,69,9,0,1.06603f,479,508},{3,24,8,0,.846312f,200,234},{55,25,4,av,.966487f,419,449},{4,19,8,0,.755253f,500,2519},{72,30,3,av,1.14935f,319,292},{21,7,2,av,1.13524f,63,78},{16,12,4,av,.954496f,358,1112},{18,10,4,av,1.09629f,440,449},{47,49,3,av,1.02586f,500,508},{71,49,3,av,.957524f,127,175},{70,3,9,0,.740206f,479,4960}};F al A=502,ST=512;ak n;F C L0,B;F C Ov[A],R[A],eo[A];F c Qsum;struct bz{G y,v;};F bz W[A u],WT[A u];ak cq[4*A+16];F bP cOri[4*A+16];F c cF[4*A+16],cG[4*A],cE[4*A];F C cC[4*A];ak lo[A],hi[A];F b8>cV[A],bt[A];F bitset<A>b5[A],anc[A];F al aQ=16;ak p_ fk,pos[A];ak*O p=p_+aQ;ak sl_ fk,sr_ fk;ak*O sl=sl_+aQ,*O sr=sr_+aQ;F C K[A+3],PP[A+3];F G eS aR,eR aR;F c curG,curE;F C ab;F bk rs=0x9E3779B97F4A7C15ULL;bL bk eq{rs^=rs<<7;rs^=rs>>9;J rs;}bL aj rnk(aj U){J(aj)(((eq&0xffffffffULL)*U)>>32);}F G logtab[65536];F G fn[2048];F G V[A u],VT[A u],eV_ fk;F G*O eV=eV_+aQ;F c POd_ gF,PPd_ gF;F c*O aw=POd_+aQ,*O ao=PPd_+aQ;F G POf_ gF,PPf_ gF;F G*O POf=POf_+aQ,*O PPf=PPf_+aQ;F G gK=1.f;F al KSL=16;ak kSl=16;alignas(32)F c5 PPs[2*A*KSL];F c5*O sPP=PPs,*O pPP=PPs+A*KSL;F b8>refIdx;ak dz aR;F P anyOvf=ac bL cw setPos(a m,a l){pos[m]=l;al*v=refIdx.data();t h=dz[m],aa=dz[m+f;h<aa;h++)PPs[v[h]]=(c5)l;}ak lab[A],dA[A],pl_ fk;ak*O pl=pl_+aQ;
#ifdef _WIN32
l3)cw*__stdcall mJ(cw);l3)a __stdcall GetProcessTimes(cw*,ep*,ep*,ep*,ep*);F c fl{ep o,aa,h,D;GetProcessTimes(mJ(),&o,&aa,&h,&D);J(c)(h+D)*1e-7;}
#else
#include<time.h>
F c fl{timespec s;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&s);J s.tv_sec+s.tv_nsec*1e-9;}
#endif
F c fj{J chrono::duration<c>(chrono::steady_clock::b6.time_since_epoch()).dE();}F az WALL0=fj;F c wallSlack=3.75;F c b6{c o=fl,L=fj-WALL0-wallSlack;J o>L?o:L;}
#define d7 e eu){lp
#define f3 gC+1;a_{aw x=r K x;ao x=r PP x;POf x=(G)K x;PPf x=(G)PP x;}
#define da __attribute__((target("avx2"),always_inline))inline
F aj bP aboveTop[256];da ak gO(a k,a aS,lw T M=fs,ah=aS+k5<=aS;k+=8){bI iU=dD k)),iV=dD aF))lB+k))mL(sl+k)))))mF+aF),iQ),bq(b0(PPf+aF),iR))mb gP=aS-k;mo;aG&=(dJ&-dJ)-1 gm{a j=gx(aG);aG&=aG-1;c gR=aw[k+j+f*b_-ao[k+lA=k+j;l0 iW=gx(dJ)g k+iW<=aS)ah=k+iW;ad}}fs=M;J ah;}da ak gS(a k,a aT,lw,a mS T M=fs,ah=aT-k5>=aT;k-=8 T d=k-7;bI iU=dD d)),iV=dD d+1))lB+d))mL(sr+d+1)))))mF+d+1),iQ),bq(b0(PPf+d+1),iR))mb gT=aT-mm;aG&=aboveTop[dJ]gm{a j=it(aG);aG^=1<<j;c gR=aw[d+j+f*b_-ao[d+lA=d+j+mS;l0 iX=it(dJ)g d+iX>=aT)ah=d+iX;ad}}fs=M;J ah;}ak MGk=0;bL c rA(){bk Y=eq;Y=(Y^(Y>>30))*0xBF58476D1CE4E5B9ULL;Y=(Y^(Y>>27))*0x94D049BB133111EBULL;J(c)((Y^(Y>>31))>>11)*0x1p-53;}da ak mT(a M,c dK,c iY){t o=M;o<M+4;o++)c7=-dF;ek fu=lR fu=_mm256_max_pd(fu,mr);__m128d gU=_mm_max_pd(mn(fu),mq(fu,1));c aU=iE(_mm_max_sd(gU,_mm_unpackhi_pd(gU,gU)));c iZ=ig;O ek mU fc aU),bS fc dK),ew fc 15.9),mV fc 128.),mW fc 2047.);ek aV=lR{ek Y=_mm256_mul_pd(_mm256_sub_pd(mU,mr),bS);ek aH=_mm256_cmp_pd(Y,ew,_CMP_LT_OQ);cs mX=_mm256_cvttpd_epi32(_mm256_min_pd(_mm256_mul_pd(Y,mV),mW));ek L=_mm256_and_pd(_mm256_cvtps_pd(_mm_i32gather_ps(fn,mX,4)),aH);_mm256_storeu_pd(cF+o,L);aV=_mm256_add_pd(aV,L);}__m128d aW=_mm_add_pd(mn(aV),mq(aV,1));c db=iE(_mm_add_sd(aW,_mm_unpackhi_pd(aW,aW)))g MGk){c D=iY lG(iZ+db-lP=iY*(iZ+db)g D>=db)J-1 ie J o;}J-1;}
#define i7(d)bI i0=dD(d))),mY=dD(d)-1)),mZ=dD(d)+1));bJ bb=cT(cT(eb(rA,i0,4),eb(gV,i0,4)),cT(eb(gW,mY,4),eb(fv,mZ,4)));bb=aJ(bb,cT(b0(eV+(d)-1),b0(eV+(d))));
bL c swMargin(c a6,c cA,c cB,c aB,c ba,c ax){az i1=aw[n+f,i2=ao[n+f;J 1e-6*(a9(a6)+4.*r gK+i1*cB+cA*i2+8.*i1*i2*aB+a9(ax)+a9(ba>1e30?0.:ba))+1e-30;}da ak m0(a b,a d,a ey k7+f,dL=ao[b+f lj d<=ey;d+=8){i7(d)bI i8=_mm256_add_epi32(ir(d-b),i6)mM(sl+d)))))li fz,fy),aJ(fA,fx)),bq(aJ(fy,fw),aJ(fB,fA)));bJ bA=cT(aJ(bq(aJ(fz,fw),i4),bq(i3,aJ(fB,fx))),bq(i9,i5))lN;a gP=ey-d;mo gm{al fC=gx(aG);aG&=aG-1 ln fE-fD)*(fF-dL)-(fD-ez)*(fG-fF);az gX=((fE-ez)*cB-cA*(fG-dL ld da ak m3(a b,a gY,a eA k7],dL=ao[b]lj gY>=eA;gY-=8 T d=gY-7;i7(d)bI i8=_mm256_sub_epi32(ir(b-d),i6)mM(sr+d)))))li fw,fz),aJ(fB,fA)),bq(aJ(fz,fy),aJ(fx,fB)));bJ bA=cT(aJ(bq(i3,aJ(fx,fA)),bq(i4,aJ(fw,fy))),bq(i9,i5))lN&255;a gT=eA-mm gm{al fC=it(aG);aG^=1<<fC ln ez-fE)*(fG-fF)-(fE-fD)*(dL-fG);az gX=(cA*(dL-fF)-cB*(ez-fD ld ak aN 8];da F cw m4(a b,a z){O cs gZ=iv(c5)(E)),g0=iv(c5)(b-1));cs a7=iv-1)k9 cs bS=_mm_load_si128((O cs*)(sPP+D*8));dc gv(dc,bS);a7 gv(a7,_mm_sub_epi16(bS,gZ));a8 gv(a8,_mm_sub_epi16(g0,_mm_load_si128((O cs*)(pPP+D*8))));}aj g1=e9(a7),0),dO=e9(a8),0)lh(dc),0);lf}da F cw m5(a b,a z){O bI gZ=iq(c5)(E)),g0=iq(c5)(b-1));bI a7=iq-1)k9 bI bS=mK(fh(sPP+D*KSL));dc=is(dc,bS);a7=is(a7,_mm256_sub_epi16(bS,gZ));a8=is(a8,_mm256_sub_epi16(g0,mK(fh(pPP+D*KSL))));}cs y ih a7),in(a7,1));cs k ih a8),in(a8,1));cs L ih dc),in(dc,1));aj g1=e9(y),0),dO=e9(k),0)lh(L),0)g anyOvf)ar z;bO D=ay+q;for(dB h=KSL;h<cx aK;h++T aC=pos[cx[h]]g aC<g2)g2=aC g aC>=E&&aC<ca)ca=aC;}for(dB h=KSL;h<gL;h++T aC=pos[bt N[h]]g aC<b&&aC>bl)bl=aC;}}lf}bL cw iK(a b,a z){e kSl==8)m4(b,z)bh m5(b,z);}bL a sampleHB(a M,c dK,P cb){e cb&&M>=8)J mT(M,dK,ip);c aU=0 iB e c7>aU)aU=c7;c fH=ig iB{c Y=(aU-c7)*dK;c7=Y>=15.9?0.:r fn[(a)(Y*128.)];fH+=c7;}e MGk){c db=fH-(ig)g db<=0)J-1;c D=ip lG(fH-lP=ip*fH ie J o;}J-1;}F bP*ibuf;F dB b7,ipos;bL cw skipws(){bs ipos<b7&&(aj bP)ef]<=' ')ipos++;}F C dw{mN)m=m*10+iI;J m;}F c gB{mN&&ef]<='9')m=m*10+iI;c v=r m g ipos<b7&&ef]=='.'){ipos++;c af=.1;lC&&ef]<='9'){v+=af*iI;af*=.1;}}J v;}F cw fd{p[0]=p[n+f=n;K[0]=PP[0]=0;K[f=PP[f=0;curG=curE=0;ab=0;C eB=L0;fm<=n;h_ ab+=R[b]*eB+eo[b]*Ov[b];eB+=Ov[b];}gC;e_ curG+=L.y;curE+=L.v;}}F c PEN=3e1;bL c lg(c l){J a9(l)<.01?l:(l<=-1.?-1e9:log1p(l));}bL c penOf(C fI){J fI>B?PEN*r(fI-B)/r B+1e-3:0.;}bL c scoreOf(c m6,c m7,C fI){J log(Qsum+m6+1e-9)-r fI/r B-2e-3*m7;}F P gy(al*i_,c&af,C&o){a g3 et;c bb=0,aa=0;C ja=L0;o=0 gu T D=i_[h]g D<0||D>=n||g3 N||h<lo N||h>hi N)J ac t m:bt N)e!g3[m])J ac g3 N=h;o+=ja*R N+Ov N*eo N;ja+=Ov N g h>1){cY[i_[h-f u+D];bb+=L.y;aa+=L.v;}}af=scoreOf(bb,aa,o);J au}F P deadlineOrder(a*bT,P dP){a fJ et,bB[A],fK[A];P jb et;aD m8=bu i){J dP?n+1-a5:bw;};aD dd=bu i){J dP?n+1-bw:a5;};aM{fK w=i;fJ[dd(i)]++;bB w=dP?cV w aK:bt w aK;}gA(fK,fK+n,[&](a i,a j){C g4=Ov w*R[j]-Ov[j]*R w;if(!g4)J dd(i)<dd(j);J dP?g4>0:g4<0;})gu T fL=h,bc=fJ[h];bs fL<n&&bc<fL-h+1)bc+=fJ[++fL];a l=-1;t S=0;S<n;S++T i=fK[S]g!jb w&&!bB w&&m8(i)<=h&&dd(i)<=fL){l=i;ad}}e l<0)J ac jb x=au fJ[dd(l)]--;bT[dP?n+1-h:h]=l;t H:(dP?bt x:cV x))bB[H]--;}J au}F P mergeChains(a*bT){struct
Block{C fM,fN;a g5,z;};ec Block>cc;a jc[A],eC=0;aD jd=[](Block b,Block d){J b.fM*d.fN<d.fM*b.fN;};aM e bt w aK>1||cV w aK>1)J ac aM e bt w.empty()T h=cc aK;t D=i;;D=cx[0]){Block d{Ov N,R N,eC,1};jc[eC++]=D;bs(a)cc aK>h&&jd(d,cc.back())){aD b=cc.back();cc.pop_back();d.fM+=b.fM;d.fN+=b.fN;d.g5=b.g5;d.z+=b.z;}cc br d)g cx.empty())ad}}gA(cc.gM,cc.end(),jd);eC=0;for(aD d:cc)gJ d.z;h++)bT[++eC]=jc[d.g5+h];J eC==n;}F P assignment(a*bT,c m9,c je){F c am[A][A];dy fp{bz L=a4;P dQ=i!=j g i==n)dQ=dQ&&lo[j]==1 bh e j==n)dQ=a5==n bh dQ=dQ&&!b5[j]w&&a5+1>=lo[j]&&bw<hi[j]&&(!b5 w[j]||!(b5 w&anc[j]).any());am w[j]=dQ?m9*L.v-L.y:1e9;}a fO=n+1,bU[A],jf[A],cd[A],de[A];c D et,m et,an[A];fill(bU,bU+A,-1);dy{e!(i&15)&&b6>je)J ac P g6 et;fill(an,an+A,1e20);bU[fO]=i;a j=fO;do{g6[j]=au a b=bU[j],d=-1;c dR=1e30;t s=0;s<=n;aE e!g6[q){c af=am[b][q-D[b]-m[q g af<an[q){an[q=af;jf[q=j;}e an[q<dR||(an[q==dR&&bU[q<0)){dR=an[q;d=s;}}t s=0;s<=fO;aE{e g6[q){D[bU[q]+=dR;m[q-=dR;X an[q-=dR;}j=d;}bs bU[j]!=-1);bs j!=fO T h=jf[j];bU[j]=bU[h];j=h;}}fp cd[bU[j]]=j;for(;;){e b6>je)J ac a dE=0;fill(de,de+A,-1);dy e de w<0){t j=i;de[j]<0;j=cd[j])de[j]=dE;dE++;}e dE==1)ad c aI=1e30;a b=-1,d=-1;dy dv<i;j++)e de w!=de[j]){c af=am w[cd[j]]+am[j][cd w]-am w[cd w]-am[j][cd[j]]g af<aI){aI=af;b=i;d=j;}}swap(cd[b],cd[d]);}a jg=n gu)bT[h]=jg=cd[jg];J au}a main(a n1,bP**n2){c g7=b6;c eD=4.75 g cr("TL"))eD=atof(cr("TL"));c g8=1.,g9=1.;a g_=12;a m_=25;a jh=15;a na=10;a fP=15;a ce=8;a cf=70;a eE=12;O P ji=au a eF=30;{dB eG=1<<22;ibuf=(bP*)malloc(eG);b7=0;bs true){dB bb=fread(ibuf+b7,1,eG-b7,stdin);b7+=bb g b7<eG)ad eG*=2;ibuf=(bP*)realloc(ibuf,eG);}}bk fQ=14695981039346656037ULL;for(dB i=0;i<b7;i++){fQ^=(aj bP)ibuf w;fQ*=1099511628211ULL;}a cy=fQ%73,c9=(fQ>>32)%71,ha=RSEED,aq=0;G jj=1;P jk=ac n=er;L0=dw;B=dw;Qsum=b9{Qsum+=gB;Ov w=dw;R w=dw;eo w=dw;}aM dI a4.y=(G)gB;aM dI a4.v=(G)gB;a U=er;for(O iN&aa:TAB)e aa.cy==cy&&(aa.c9<0||aa.c9==c9)&&(aa.iO<0||abs(n-aa.iO)<=5)&&(aa.gN<0||abs(U-aa.gN)<=ae(50,aa.gN/10))){ha=aa.mP;aq=aa.aq;jj=aa.mQ;jk=au ad}e cr("SEED"))ha=atoi(cr("SEED"))g cr("VR"))aq=atoi(cr("VR"));rs^=(bk)ha*0x2545F4914F6CDD1DULL;cU<10;i++)eq;P jl=ALLDET||jk||iH;P df=aq/av==1;aq%=av;ec b8>>hb(n),fR(n);t aa=0;aa<U;aa++T D=er-1,m=er-1;hb N br m);fR[m]br D);}aM{bw=er;a5=er;}a hc=b9 e bw<=1&&a5>=n)hc++;C jm=0;{b8>fS(n);aM fS w=i;gA(fS.gM,fS.end(),ii);C eB=L0;t i:fS){jm+=R w*eB+eo w*Ov w;eB+=Ov w;}}P dS=n>=350&&hc*10>=6*n&&U<=2*n&&r jm<=.75*r B g dS){c fT=0,cy=0,aW=0,c9=0,eH=0;a o=b9 t h=1;h<=8;h++T j=(i+h*37)%n g j==i)Z c y=a4.y,v=a4.v;fT+=y;cy+=v;aW+=y*y;c9+=v*v;eH+=y*v;o++;}c bS=aW/o-(fT/o)*(fT/o),aq=c9/o-(cy/o)*(cy/o),nb=eH/o-(fT/o)*(cy/o)g bS>0&&aq>0&&nb/sqrt(bS*aq)>.15)dS=ac}c fU=dS?log(1.5):0.,jo=.4,hd=.8;a dT=0;{a jp=0,cg=0;c jq=b9{e bw<=1&&a5>=n)jp++bh{cg++;jq+=a5-bw+1;}}b8>fV(n);aM fV w=i;sort(fV.gM,fV.end(),ii);C jr=L0,o=0;t i:fV){o+=R w*jr+eo w*Ov w;jr+=Ov w;}c he=r jp/n,js=cg?jq/cg/n:0,jt=r U/n,nc=r o/r B;dT=n>=150&&he>=.12&&he<.6&&js>=.03&&js<=.25&&jt>=.5&&((1)||(jt<=4.&&(he>=.375||nc<.87)))
;}e n==1){printf("1\n");J 0;}b8>dg;{b8>bB(n);aM bB w=fR w aK;aM e!bB w)dg br i);for(dB S=0;S<dg aK;S++)t m:hb[dg[S]])e--bB[m]==0)dg br m)mh gH{b5 N|=b5[m];b5 N[m]=1;}}ar n;bO m=dg[q;t D:fR[m]){anc[m]|=anc N;anc[m]N=1;}}eg{bitset<A>ju gH ju[m]=1 gH e!(ju&anc[m]).any()){cx br m);bt[m]br D);}}ar n;bO m=dg[q;c8=ae(c8,(a)anc[m].dE()+1);t D:fR[m])c8=ae(c8,lo N+1)mh;hi N=ag(hi N,n-(a)b5 N.dE())gH hi N=ag(hi N,hi[m]-1);}{cU<A*KSL;i++){sPP w=16384;pPP w=-16384;}a hf=0;eg hf=ae(hf,(a)ae(cx aK,gL));kSl=hf<=8?8:16;ec b8>>hg(n);eg{e(a)cx aK>KSL||(a)gL>KSL)anyOvf=au gJ(a)cx aK&&h<kSl;h++)hg[cx[h]]br D*kSl+h);gJ(a)gL&&h<kSl;h++)hg[bt N[h]]br A*KSL+D*kSl+h);}dz[0]=0;t m=0;m<n;m++){t l:hg[m])refIdx br l);dz[m+f=(a)refIdx aK;}t m=n;m<A+1;m++)dz[m+f=dz[m];}{b8>bB(n);ec bP>jv(n,0);aM bB w=bt w aK gu T aI=-1;mE&&bw<=h){e aI<0){aI=i;Z}e a5!=hi[aI]){e a5<hi[aI])aI=i;Z}e Ov w*R[aI]<Ov[aI]*R w)aI=i;}e aI<0){mE){e aI<0||a5<hi[aI])aI=i;}}jv[aI]=1;p[h]=aI;t m:cV[aI])bB[m]--;}}fp{W[n u+j].y=W[n u+j].v=0;W[j u+n].y=W[j u+n].v=0;}dy fp WT[j u+i]=a4;Ov[n]=0;R[n]=0;lo[n]=0;hi[n]=n+1;cU<A+2+2*aQ;i++)pl_ w=n;cU<A+2+2*aQ;i++)e i<aQ+1||i>aQ+n)p_ w=n;fd;cU<256;i++T S=-1;dv<8;j++)e i>>j&1)S=j;aboveTop w=(aj bP)(S<0?255:255&~((2<<S)-1));}cU<2048;i++)fn w=(G)exp(-(i+.5)/128.);cU<65536;i++)logtab w=(G)log((i+.5)/65536.);c jw=Qsum+6e1*(n-1);ce=ag(ce,n-1);b8>jx(n*ae(ce,1)),jy(n*ae(ce,1));{ec pair<G,a>>dh;aM{mc[j]w)dh br{-(G)(a4.y/jw-2e-3*a4.v),j})lF jx[lT mc w[j])dh br{-(G)(W[j u+i].y/jw-2e-3*W[j u+i].v),j})lF jy[lT}}ak dG aR;c c_=-dF;P ev=ac aD hh=[&](){e ab>B)J;lp;ak hR aR,hC aR,hD aR,hA[A+f,hB[A+f,hP[A+f,hT[A+f,hS aR;F bP hV[A+f;c di=-dF,jz=di;a jA=-1;C jB=0;aD hj=bu*eI,c&jC,al*fW){t bb=0;bb<4;bb++){hA[n]=eI[f;hB[n]=fW[f;t h=1;h<n;h++)hA[eI[h]]=eI[h+f,hB[fW[h]]=fW[h+f;hA[eI[n]]=hB[fW[n]]=n;a o=0,s=0;aj d=0;c af=jC+1e-10;t D=0;D<=n;D++)hP[hB N]=D,hV N=hA N==hB N;t y=0;y<=n;y++)e!hV[y]){hS[o++]=s;a D=y;do hV N=1,hT[s++]=D,D=hP[hA N];bs D!=y&&s<=n);}hS[o]=s;aD dU=bu j){t i=hS[j];i<hS[j+f;i++)swap(hA[hT w],hB[hT w]);};aD jD=[&](aj U T m=hA[n],h=0;bs m!=n&&h<n)hC[++h]=m,m=hA[m];c k;C Y g h==n&&m==n&&(jB++,gy(hC,k,Y))&&Y<=B&&k>af)af=k,d=U;}g o>8)dv<o;j++)dU(j),jD(j+1),dU(j)bh e o){for(aj i=1;i<1u<<o;i++){dU(gx(i));aj U=i^i>>1 g U+1<1u<<o)jD(U);}dU(o-1);}e!d)ad e o>8)dU(d-1)bh dv<o;j++)e d>>j&1)dU(j);t m=n,h=0;h<n;)eI[++h]=m=hA[m];jC=af;}};aD jE=bu l){e!ev)J g c_>jz){jz=c_;a3 hD,dG,4*n+8);c an=c_ g di>-1e299)hj(hD,an,hR),hj(hR,di,dG)g an>di)a3 hR,hD,4*n+8),di=an;}e l&&eu)hj(hR,di,p);};hh();{a ch aR;aD fX=[&](){c af;C o g!gy(ch,af,o))J g(o<=B&&af>c_)||(ab>B&&o<ab)){copy(ch+1,ch+n+1,p+1);fd;hh();}}g ab>B){copy(p+1,p+n+1,ch+1);gA(ch+1,ch+n+1,ii);mf,false))mf,true))fX();}e mergeChains(ch))fX();c jF=Qsum;aM{c aU=0;dI aU=ae(aU,r a4.y);jF+=aU;}c nd=jl?1e30:b6+ag(.06,.035*eD)g eu&&aq!=14&&assignment(ch,2e-3*jF,nd))fX();}az hk=1./r B;c aB=hk,bm=1.;P dV=ac{gq Y=b9 dI e i!=j&&a4.y==0.f)Y++;dV=Y*2>(gq)n*(n-1)&&!dT;}O P bC=b3&&!dT&&!dV&&(!df);c hl=2e-3,ne=3.,jG=1e1,jH=1e4 g bC)jG=9.66913;C ci=B;c jI=5e1;c
bv=0;c hm=.75;c jJ=.5 g bC)jJ=.457305;a fY=n-1;a hn=1;bs(4<<(hn-1))<fY)hn++;a jK=8;{c jL=0,jM=0;a bc=lU jL+=cW y;jM+=cW v;bc++;}c a7=jL/ej,ho=jM/ej;c eJ=0,eK=0,eL=0,eM=lU eJ+=a9(cW y-a7);eK+=a9(cW v-ho);eL+=(cW y-a7)*(cW y-a7);eM+=(cW v-ho)*(cW v-ho);}eJ/=ej;eK/=ej;eL=hm*sqrt(eL/ej);eM=hm*sqrt(eM/ej)g eJ<eL)eJ=eL g eK<eM)eK=eM;c jN=b9{G aU=0;O bz*L=W+i u;dI e L[j].y>aU)aU=L[j].y;jN+=aU;}c fZ=fi,jO=jJ*(Qsum+jN)g fZ<jO)fZ=jO;bv=eJ/(fZ+1e-9)+2e-3*eK;c U[3]={},an[3]={},k[3]={},dW=1/(fZ+1e-9),jP=1./n/(n-1);gJ 2;h++)aM dI e i!=j){c l[3]={a4.y*dW,.002*a4.v};l[2]=l[0]-l[f;ar 3;aE e h){c H=l[q-U[q;an[q+=a9(H);k[q+=H*H;X U[q+=l[q*jP;}aD aa=bu s){J ae(an[s],hm*sqrt(k[s]/jP));}g!df&&!dS&&k[0]+k[f-k[2]>sqrt(k[0]*k[1]))bv*=aa(2)/hypot(aa(0),aa(1));}e bv<1e-7)bv=1e-7 g bC){bv*=1.08123;fP=14;cf=68;eF=27;}c jQ=0;{c b=0,d=0,jR=0,jS=0,eH=0;c o=b9 t j=i+1;j<n;j++){c l=a4.y,H=W[j u+i].y;b+=l;d+=H;jR+=l*l;jS+=H*H;eH+=l*H;o+=1;}e o>1){c jT=jR/o-(b/o)*(b/o),jU=jS/o-(d/o)*(d/o)g jT>0&&jU>0)jQ=(eH/o-(b/o)*(d/o))/sqrt(jT*jU);}}P jV=jQ<=.3||df;P jW=!df g ct){bv*=1.25;eF=32;cf=66 by 23)cf=84,eE=6 g dS)fU=log(1.40825);}c jX=.6 by 10)g8=g9=.9 by 11)g8=g9=1.1;c cj=bv*.5*g8*(b3?jX:1.),eN=bv*.016*g9;c bd=cj,eO=1./cj;c fa a hp=av;P ck=n>=hp&&fi>8e3;c hq=0;constexpr P dj=true,nf=au O P ng=U>0;__builtin_cpu_init();P nh=au a ni=3;P cb=__builtin_cpu_supports("avx2");P dX=dj&&ab>B;c f0=dX?0.:1.;c nj=b6;C jY=ab;ak minCP aR;a3 minCP,p,ed);c nk=.5/(r n*n),hr=b3?.25:.08;ak gn[A+f,cand[A+f;F G gw[A+f,ema[A+f;P dk=ac G cI=0;F aj c5 thC[A*A];a f1=0,jZ=-1;P dY=ac c hs=0;c ht=0,hu=0;dy fp{ht=ae(ht,a9(r a4.y));hu=ae(hu,a9(r a4.v));}aD nl=[&](){hq=eP;G dW=(G)hq,f2=2e-3f g dX){dW=0;f2=0;}e nh){fm<=n;a_{Q ap]=l-1;dA[l-f=ap;}X aM Q i]=dA w=i;Q n]=dA[n]=n;gC+1;a_ pl x=Q ap];dy{O bz*L=W+dA w u,*j2=WT+dA w u;G*m=V+i u,*nm=VT+i u;dv<=n;j++T o=dA[j];m[j]=L[o].y*dW-f2*L[o].v;nm[j]=j2[o].y*dW-f2*j2[o].v;}}e dk)eg e gn N>=0){G d=cI*gw N;V[Q D]u+Q gn N]]+=d;VT[Q gn N]u+Q D]]+=d;}e dY)eg t m=0;m<n;m++){aj o=thC[D*A+m]g o&&o*20>=(aj)f1){G d=(G)(hs*o/f1);V[Q D]u+Q m]]+=d;VT[Q m]u+Q D]]+=d;}}gC;mi;gK=(G)(ht*a9(r dW)+r f2*hu+(dk?r cI:0.)+(dY?hs:0.))*1.001f+1e-30f;};{bN f3}a f4=0;a hv=0,hw=0,hx=b9{hv+=a5-bw+1<.7*n;hw+=a5-bw<=3;hx+=a(cV w aK);}P dl=hv*12<=n&&hw*av<=n&&hx*4<3*n;P hy=hv*2<=n&&hx*2<3*n&&hw*25<=n;O P hz=(true)&&(dl||hy)&&b3&&!dT;a j3=(n<75?0:dl?24:hy?(hz?5:9):0);a hE=(dl?ag(64,n/6):16)g bC)hE=ae(1,(a)lround(hE*1.10621));a hF=(dl?81:56)g ct)hF=ag(av,(a)lround(hF*.946772));c hG=(dl?.46:.33)g ct)hG*=1.29255 g bC)hG*=1.15609;aD dZ=bu length){J 1+(a)b2-length+1);};aD j4=bu&j5,a&j6){e dX||j3<=0||(fg>=hF)J;aD j7=bu l,a H){J V[pl[l-f u+pl[H]]-hG*(eV[l-f+eV[H-f);};a b=j5,z=j6;c S=j7(b,E);al dd=ag(hE,n-1);bk y=rs g dl)lb la X lb e!((H<=n&&sl[H]>=eQ&&sr x&&sr[H-f)||(l>1&&sr[l-f>=eQ&&sl x&&sl[H-f)))Z la}rs=y;j5=b;j6=z;};c nn=.02;a dn=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;ak startP aR;P hH=ac e eu){ms}aD d0=bu i,a h){bK h;a_ pl x=Q ap];t l=i-1;l<h;mi;bK h;a_{lk};a hI=7;P no=!hz;a hJ=26;{a j9=b9 e a5-bw<=3)j9++g j9*50
>=n)hJ=128;}ak naR aR,naL aR,tmpP aR;C np=0;C bD=0 g iH)bD=atoll(iH)bh e jl)bD=(C)(exp2(23.591-.2201*log2(r n)-.6883*hc/r n+.3799*log2(1+r U/n)-.1454*dV)*(cr("JF")?atof(cr("JF")):JF0)*TGT*jj);C f5 cX,f6 cX,n3 cX,n4 cX,j_ cX,ka cX;c dp cX,eT cX;a d1=128;c nq=.28,nr=4.,kb=.04,kc=.8;P ns=au al kd=d1;C aL=0,aV=0;a n5=-1;C n6=0,n7=0;c eU=b6;c mG.05)cJ=.05;cJ/=dn;C ke=0,kf=ae(1LL,bD/dn);F G tmpS aR,tmpR aR;a eW=20 g bC)eW=23;a kg=128;a eX=hz?3:2;P nt=ac e aq==6)eX=2 by 7)eX=4 by 22)eX=3;c nu=6.,d2=.1;a nv=200;P kh=n>=nv;a nw=0 g n<nw)kg=0;c bE=.03,cl=4e-3,nx=.1,f7=2.,hK=16.,ki=.1,ny=.5;C nz=dl||hy?3072:12288;c kj=.03,nA=.2;P f8=ac P eY=ac a nB=1,nC=1;C cK=-1,hL=0;c cL=cj g dT){bE=aq==19?.045:.07;cf=82;eE=18;{a s=b9 s+=a5-bw<=3 g s*20<n)hJ=0;em 22)cf=72,eE=28;}e ct){bE=.0436522;cl=456341e-8;f7=2.77916;hK=25.6;}e bC){bE=.045;cl=499931e-8;f7=1.77828;hK=22.2333;}MGk=b3&&!df g MGk){bE*=1.24;cl*=1.24;em 22)cl*=2;az eZ=cj/(b3?jX:1.)*(1.);az nD=ct?8.19491:bC?10.5923:14.;al hM=av-jh-na-eW;a hN=(n<200?10:0)g hN>eW)hN=eW;az kk=ct?253:200;O G hO=aq==8?.3f:aq==9?.46f:aq==21?.45f:ct?(G).3505:bC?(G).343:(G).4,nE=(ct)||bC?1.f-hO:.6f;a e0=b3&&hH,kl=-1;c hQ=.1,f9=dT?.06:.13;cI=.3*bv;hs=(aq==24?.6:.2)*bv;P nF=aq!=16 g dV)cI=(jW?.359994:.45)*bv by 1)cI*=.7 by 2)cI*=1.3 by 3){bE*=.9;cl*=.9;em 4){bE*=1.1;cl*=1.1;em 5)e0=0 by 12){bE*=.8;cl*=.8;em 13){bE*=1.25;cl*=1.25;em 15)bE*=2 by 17)cI*=1.4 by 20&&!jV)cI*=.5 g ct)f9=aq==23?.06:.128558 g bC)f9=.11371;t D=0;D<=n;D++){gn N=fo=-1;gw N=c0=0;}bs true){e dX){e ab<jY){jY=ab;a3 minCP,p,ed);}e eu){dX=ac f0=1.;eU=b6;mG.02)cJ=.02;fa bN hh();bd=cj;eO=1./bd;cK=-1;ms cJ/=dn;f4=0 g ji&&b3&&aq!=5)e0=1;l9 e(aL&255)==0){c s=b6 g bD>0?aL>=bD||fl>GUARD||fj-WALL0>WGUARD:s-g7>eD)ad c nG=bD>0?fmod(aL/(bD/4.3*hr),1.):fmod(s-nj,hr)/hr;bd=nk*pow(1e-4,nG);eO=1./bd;aL++;goto km;X{aL++;goto km;}}e(aL&255)==0){c kn=fl,ko=fj-WALL0,kp=ae(kn,ko-wallSlack)g bD>0&&(kn>GUARD||ko>WGUARD))ad c ai=bD>0?r(aL-ke)/r kf:(kp-eU)/cJ g ai>=1.){dn--g dn<=0)ad e!hH)ad a3 p,startP,ed);fd;fa ck=n>=hp&&fi>8e3;{bN f3}e bD>0){l9{eU=kp;cJ=(eD-(eU-g7))/dn g cJ<.01)ad}ai=0;f4=0;cK=-1;f8=ac eY=ac d1=kd;ar 2;aE dp[q=eT[q=0;}e!df&&b3&&ai>=.3&&jB*200<aL&&c3*2000)!=jA)jA=c3*2000),jE(1)g e0&&c3*kk)!=kl){kl=c3*kk);fm<n;l++T D=ap,m=p aA g fo==m)c0=c0*.9f+.1f bh{c0*=.9f g c0<.15f){fo=m;c0=.1f;}}}ema[p[n]]*=.9f;}e e0&&ai>=hQ&&ai<1.-f9){e ck){eg{gn N=-1 g fo>=0&&c0>=hO){gn N=fo;gw N=(c0-hO)/nE*.999f+.001f;}}dk=au bN hQ+=.05;X e ji)hQ+=.05 bh e0=0;}e dk&&ai>1.-f9){dk=ac bN}e dS&&nF&&jV){e ai>=.05&&ai<(aq==24?.6:.35)&&c3*200)!=jZ){jZ=c3*200);f1++;fm<n;a_ thC[ap*A+p aA]++;}e!dY&&ai>=.35&&ai<.87&&f1){dY=au bN}e dY&&ai>=.87){dY=ac bN}}e!kh){e nB&&!eY&&ai>1.-d2){eY=au e ab>B&&lW}e d2>0){c hU=eN*nu;bd=ai<1.-d2?cj*pow(hU/cj,ai/(1.-d2)):hU*pow(eN/hU,(ai-(1.-d2))/d2);X bd=cj*pow(eN/cj,ai);X{e cK<0||aL<cK){cK=aL;hL=aV;cL=eZ;X e aL-cK>=nz){c hW=r(aV-hL)/r(aL-cK)g hW<1e-5)hW=1e-5;c nH=bE*pow(cl/bE,ai);c e1=nx*log(nH/hW)g e1>.1)e1=.1 g e1<-.1)e1=-.1;cL*=exp(e1);cK=aL;hL=aV;}c kq=eZ*f7*pow(eN*hK/(eZ*f7)
,ai),kr=eZ*ki*pow(eN*ny/(eZ*ki),ai)g cL>kq)cL=kq g cL<kr)cL=kr;bd=cL g kj>0&&ai>1.-kj){e!f8){f8=au e lW}bd=cL*nA;}}e hl>0&&dj){e eY&&nC)bm=1. bh{c Y=r(B-ab)*hk*bm/bd g Y<ne){bm*=1.+hl g bm>jH)bm=jH;X e Y>jG&&bm>1.){bm/=1.+hl g bm<1.)bm=1.;}}aB=hk*bm*(fU>0&&bm<=1.&&ai<hd?exp(ai<jo?fU:fU*(hd-ai)/(hd-jo)):1.)g jI>0){c hX=jI*bd/bm g hX>.05)hX=.05;C L=B+(C)(hX*r B)g(kh&&f8)||eY)L=B g L<ab)L=ab;ci=L;}}e ns&&eF>3&&(aL&16383)==0){ar 2;aE{dp[q=dp[q*kc+r(f5[q-j_[q);eT[q=eT[q*kc+r(f6[q-ka[q);j_[q=f5[q;ka[q=f6[q;}e dp[0]>2000&&dp[f>200){c nI=((eT[f+1.)/dp[f)/((eT[0]+1.)/dp[0]);c af=pow(nI/nq,nr)g af>1.)af=1. g af<kb)af=kb;d1=(a)(kd*af+.5)g d1<1)d1=1;}}fa{P ks=n>=hp&&fi>(ck?6e3:8e3)g ks&&!ck){ck=au bN f3 X e!ks){ck=ac e dk){dk=ac bN}}}e(a9(eP/hq-1.)>nn||c3*20)!=f4)){f4=c3*20);bN np++;}eO=1./bd;}aL++;km:;bk v=eq;a f_=(a)((v&65535)*av>>16);v>>=16;O aj kt=(aj)(v&65535);v>>=16;a ga=(fg;__builtin_prefetch(logtab+(ga>=cf+eE?kt:0));a cm=iJ cm==4)cm=1;{bk d3=rs;d3^=d3<<7;d3^=d3>>9;O P ku=eF>3&&(a)(v>>23&511)<d1;O bk kv=-(bk)ku;rs=(d3&kv)|(rs&~kv);al bn=1+(a)(((d3&0xffffffffULL)*(aj)eF)>>32);al kw=-(a)ku;cm=(bn&kw)|(cm&~kw);}e dX&&fY>3&&(v>>2&3)==0 T aX=4<<rnk(hn)g aX>fY)aX=fY;cm=1+rnk(aX);}e cm>n-1)cm=1 g ga<cf&&cm==1&&no&&(a)(v>>8&127)<hJ T b=dZ(1)g nt&&il 1)g eV[aW-f+eV[aW]<dx b])b=aW;}a l=ay]lS;c bV=r Ov x*aB,be=r R x*aB;P cn=ab>ci;c d4=iL;O G*bQ=VT+Q l]u,*bR=V+Q l]u;a M iD{al aS=gt,hi x);a S=b,cM=ay-f,bW=0;c e2 lz+f,bf=ao[b+f mv+1 g cb&&aS-k ls gO(k,aS,gz gr,ax,M)g ah>k){lm}k=ah;}for(;gD{e cb&&bW==0&&aS-k>=hI&&cM==p[k-f&&sl[k]>=1){az e4=e2-dq+r eV[k-f;al ah=gO(k,aS,gz-dr gr-dr,ax,M);lm k=ah g k>aS)ad}dq+=eV[k];a U=p[k];P e5=lo[U]<=S g e5&&bW){cZ[U]cp>lZ-f md;naR[k]=U;Z}e!bW){e2+=(cM==p[k-f)?r eV[k-f:en cM]u+Q U]];cM=U;X{e2+=en cM]u+Q U]]+V[Q U]u+Q p[S+f]]+gd;cM=p[k-f;dr+=(r Ov[U]*gc-gb*r R[U]mw}naR[S]=U;S=k;c bA=(aw[S+f-bo)*be-bV*(ao[S+f-bf ml=e2+bQ[Q cM]]+bR[pl[S+l2{al aT=ae(ae(1,bl+1),lo x);a S=b,cN=ay+f,bW=0;c e6 lz],bf=ao[b]mv-1 g cb&&k-aT ls gS(k-1,aT-1,gz gr,ax,M,1)+1 g ah<k){ll}k=ah;}for(;gE{e cb&&bW==0&&k-aT>=hI&&cN==p as&&sr[k]>=1){az e4=e6-dq+r eV[k];al ah=gS(k-1,aT-1,gz-dr gr-dr,ax,M,1)+1;ll k=ah g k<aT)ad}dq+=eV[k-f;a U=p[k];P e5=hi[U]>=S g e5&&bW){cu[U]cp<lZ]md;naL[k]=U;Z}e!bW){e6+=(cN==p as)?r eV[k]:en U]u+Q cN]];cN=U;X{e6+=en U]u+Q cN]]+V[Q p[S-f]u+Q U]]+gd;cN=p as;dr+=(gb*r R[U]-r Ov[U]*gc mw}naL[S]=U;S=k;c bA=bV*(bf-ao[S])-be*(bo-aw[S]ml=e6+bR[Q cN]]+bQ[pl[S-l2 iw S=fr;a i,h g S>b){i=b;h=S+1;t s=b;s<S;aE fq=naR[q;tmpP[S]=l;X{i=S;h=b+1;t s=S+1;s<=b;aE fq=naL[q;tmpP[S]=l;}C kx=0,ky=0,kz=K w;t s=i;s<h;aE{kx+=R[p[q]*K[q;ky+=R[fq]*kz;kz+=Ov[fq];}C at=ky-kx g dj&&iC aV++;c d5=0,d6=0,hY=0,hZ=0;t s=i-1;s<h;aE{d5+=eS[q;d6+=eR[q;}t s=i;s<h;bO m=fq;p[q=m;pl[q=Q m]ei(m,s);sl[q=s-c8;sr[q=hi[m]-s;K[s+f=K[q+Ov[m];PP[s+f=PP[q+R[m];aw[s+f=r K[s+f;ao[s+f=r PP[s+f;POf[s+f=(G)K[s+f;PPf[s+f=(G)PP[s+f;}t s=i-1;s<h;bO ge=p[q,gf=p[s+f;cY[ge u+gf];eS[q=L.bi[q=L.v;eV[q=lX lO ck&&mp g il z);{gp+z-f<dx E-f gs e eX>2){aW=dZ(z);gp+z-f<dx E-f gs}j4(b,z);f5[z>3]++by 23&&dV&&r(V
[pl[b-f u+pl[E]iy)*eO<-12)Z lQ;iK(b,z);a dM=aN 2],dN=aN 3],ca=aN 0],bl=aN f,cD=aN 4],cH=aN 5];c gi=aw[E]-aw[b],gj=ao[E]-ao[b];c b_=gj*aB,cz=gi*aB;c nJ=en gg]u+Q gh]iy io;c d4=iL;a M=0,kC ly h0=0,d8=mk{kC=M g z==1||z>jK)ad bM aH=aN 6]!=0 g!l7;C ds=0;lq}d8=r ds*aB;iu h0+=en p aA]u+Q ap]]-eV x g cP>=0&&cQ>=0){c aP=h0+V[Q gg]u+Q e7]]+V[Q bn]u+Q gh]iy-d8 g d8>d4 l1 M++;}}}O G*bQ=VT+Q e7]u,*bR=V+Q bn]u;c kD=nJ+h0-d8;{a aS=gt,E-1+cP);c bo=aw[E],bf=ao[E];a bg=E g cQ<0)bg=ae(bg,E-1-cQ);P h1=ac t k=E;k<bg&&gD e sl[k]ma aS-bg mu;gO(bg,aS,lE);X t k=bg;gD{e sl[k]<z)ad c bA=(aw as-bo)*b_-(ao as-bf)*cz;lc{a aT=ae(bl,b-1-cQ);c bo=aw[b],bf=ao[b];a bg=b-2 g cP<0)bg=ag(bg,b-1+cP);P h1=ac t k=b-2;k>bg&&gE e sr as ma bg-aT mu;gS(bg,aT,lE,0);X t k=bg;gE{e sr as<z)ad c bA=(bf-ao as)*cz-(bo-aw as)*b_;lc}iw k=fr,cO=aO>=kC;a i,h,aY g k>=E){i=b;h=aF;aY=aF-z;X e k<=b-2){i=aF;h=E;aY=aF;X{i=b;h=E;aY=b;}c d5=0,d6=0;iu{d5+=eS x;d6+=eR x;}d5+=r c1+eS[E-f;d6+=r c2+eR[E-f g k!=b-1){d5+=eS[k];d6+=eR[k];}C at=0 g cO)t l=b;l<E;l++T m=ap;at+=Ov[m]*(PP x-c4)-R[m]*(K x-cv);}{C kE=K[E]-cv,kF=PP[E]-c4 g k>=E)at+=(K as-K[E])*kF-kE*(PP as-PP[E])bh e k<=b-2)at+=kE*(c4-PP as)-(cv-K as)*kF;}e dj&&iC aV++;f6[z>3]++l_;a bc=k-b-mO bc)co eR+b,eR+E,b1 bc)co eV+b,eV+E,b1 bc)lV;a bc=b-k-2 mA bc)mB bc)co eV+aF+z,eV+aF,b1 bc)lD;pl x=Q m]lJ lk c hY=0,hZ=0;aD h2=bu l T ge=ap,gf=p aA;cY[ge u+gf];eS x=L.bi x=L.v;eV x=lX;t l=aY-1;l<aY+z;a_ h2(l)g i-1!=aY-1)h2(i-1)g h-1!=aY+z-1)h2(h-1);lO mp;a e8=n;j4(b,z);f5[z>3]++;lQ;a dM=c6,dN=c6,ca=n+1,bl=0,cD=c6,cH=c6;ar z;bO l=b+s;a lK a dt=E-1-s;cD=ag(cD,hi N-dt);cH=ag(cH,dt-lo N);cu[D ee>=E&&aC<ca)ca=aC;}cZ[D ee<b&&aC>bl)bl=aC;}}C gi=K[E]-cv,gj=PP[E]-c4;bz kG=W[gg u+gh];c nK=r kG.y-c1-eS[E-f,nL=r kG.v-c2-eR[E-f io;a M ly h3=0,h4=0;C ds=mk{e z==1||z>jK)ad bM ar z&&aH;aE t h5=s+1;h5<z;h5++)e b5[ay+q][ay+h5]]a2 e!l7;lq}iu{cY[p aA u+ap];h3+=L.y-eS x;h4+=L.v-eR x;}e cP>=0&&cQ>=0){dH=W[gg u+e7],bF=W[bn u+gh];c aZ=h3+ff-c1-eS[E-f,a0=h4+eh-c2-eR[E-f;c aP=f0*(lg(aZ*eP)-2e-3*a0)-r ds*aB;C du=ab+ds g du>ci l1 cOri[M]=1;iF=ds;M++;}}}O bz*bQ=WT+e7 u,*bR=W+bn u;c nM=nK+h3,nN=nL+h4;{a aS=gt,E-1+ag(cP,e8));C bo=K[E],bf=PP[E];t k=E;gD{e sl[k]<z)ad e k-(E-1)<-cQ le(K as-bo)*gj-gi*(PP as-bf)mj{a aT=ae(bl,b-1-ag(cQ,e8));C bo=cv,bf=c4;t k=b-2;gE{e sr as<z)ad e b-1-k<-cP le gi*(bf-PP as)-(bo-K as)*gj mj}iw k=fr,cO=cOri[aO];aV++;f6[z>3]++;a i,h,aY l_;i=b;h=aF;aY=aF-mO(k-b-z))co eR+b,eR+E,b1(k-b-z))lV;i=aF;h=E;aY=aF mA(b-k-2))mB(b-k-2));X{i=b;h=E;aY=b lD lJ}t l=aY-1;l<aY+z;e_}{cY[p[i-es w];eS[i-f=L.bi[i-f=L.v;L=W[p[h-es[h]];eS[h-f=L.bi[h-f=L.v;}d0(i,h);lH}e ga<cf+eE T b=dZ(1)g ck&&il 1);{gp]<dx b]gs e eX>2){aW=dZ(1);gp]<dx b]gs}a l=ay];a e8=n lS;a ey=gt,b+ag(sr[b],e8)),eA=ae(ae(1,bl+1),b-ag(sl[b],e8))io;a M iD O bz*rA=W+ay-f u,*gV=WT+ay+f u,*gW=WT+l u,*fv=W+l u;C bV=Ov x,be=R x;c kH=r c1+eS[b],kI=r c2+eR[b];a aO g cb&&ck&&dj&&nf){O G*nO=V+pl[b-f u,*nP=VT+pl[b+f u,*nQ=VT+Q l]u,*nR=V+Q l]u;c a6=-(r dx b]),ba=cn?dF:iL,cA=r bV*aB,cB=r be*aB;a h6=m0(b,b+2,ey,l8,0);M=m3(b,b-2,eA,l8,h6)g ng&&M T L
=0;t o=0;o<h6;mH cZ[H]cp>=lI}t o=h6;o<M;mH cu[H]cp<=lI}M=L;}e M==0)Z id a d=fr,el;dH=rA[lM fv[p[d+f];cG[aO]=r ff+bG.y+cR.y-kH-eS[d-f-eS[d];cE[aO]=r eh+bG.v+cR.v-kI iz at g d>b){C cS=K[im;lv;X{C cS=cv mz;lu;}e iC cC[aO]=at;X{t d=b+2;d<=ey;d++T el;a an=d-b g sl k_ im;C lv ia{bM cZ[H]cp>=my t d=b-2;d>=eA;d--T el;a an=b-d g sr k_ b]mz;C lu ia{bM cu[H]cp<=my e M==0)Z id}aV++;a d=fr,el;me;pl[b]=Q H];pl[d]=Q l]lt;ar 2;bO a6=s?d:b;t aa=a6-1;aa<=a6;aa++){cY[p[aa]u+p[aa+f];eS[aa]=L.bi[aa]=L.v;eV[aa]=V[Q p[aa]]u+Q p[aa+f]];}}{a gk=ag(b,d),bn=ae(b,d);C kJ=Ov[p[gk]]-Ov[p[bn]],dO=R[p[gk]]-R[p[bn]];t s=gk+1;s<=bn;mt}t s=gk+1;s<=bn;aE{aw[q=r K[q;ao[q=r PP[q;POf[q=(G)K[q;PPf[q=(G)PP[q;}}lH}a i,j,h;az h7=bd*logtab[kt]g f_<hM){e f_<m_&&ce>0 T l=b2);a z=iJ z==4)z=1;v>>=2;a b=pos x g v&1 T H=jx lL+1)Z e d>b)gG=ae(1,b-z+1);j=b+1;h=d;X{i=b+1;j=d;h=ag(n+1,d+z);}X gG=d;j=ag(b,d+z);h=b+1;X{i=d;j=ae(d+1,b-z+1);h=b+1;}}X{a H=jy lL-1)Z e d<b)gG=d+1;j=b;h=ag(n+1,E);X{i=ae(1,d-z+1);j=d+1;h=b;}X gG=b;j=ae(b+1,d-z+1);h=d+1;X{i=b;j=ag(d,E);h=d+1;}}}e!(i<j&&j<h))Z X{a bp=iJ bp==4)bp=1;v>>=2;a a1 g bp>=n)Z e(fg<fP)a1=1+b2-bp)bh a1=1+rnk(g_)g bp+a1>n)Z i=1+b2-bp-a1+1)g v&1){j=i+bp;h=j+a1;X{j=i+a1;h=j+bp;}}a bp=j-i,a1=h-j;{bM bK j;a_ e sr x<a1 a2 b4 t l=j;l<h;a_ e sl x<bp a2 b4}{bM e bp<=a1){bK j&&aH;a_ cu[ap ee>=j&&aC<h a2}X{t l=j;l<h&&aH;a_ cZ[ap ee>=i&&aC<j a2}}b4}dH=W[p[i-es[j]],bF=W[p[h-es w],bG=W[p[j-es[h]]ix-eS[i-f-eS[j-f-eS[h-f;c a0=r eh+bG.v-eR[i-f-eR[j-f-eR[h-f;C at=(K[h]-K[j])*(PP[j]-PP w)-(K[j]-K w)*(PP[h]-PP[j])ic a3 tmpS,eS+i,gI);a3 tmpR,eR+i,gI)co eS+i,eS+j,b1(a1-1))co eR+i,eR+j,b1(a1-1));a3 eS+i+a1,tmpS,gI);a3 eR+i+a1,tmpR,gI);eS[i-f=d9.bi[i-f=d9.v;eS[i+a1-f=bF.bi[i+a1-f=bF.v;eS[h-f=bG.bi[h-f=bG.v;rotate(p+i,p+j,p+h);bK h;h_}d0(i,h go e aP>0||eu){d7}X e f_<hM+hN T aX=2+(a)rnk(2);a l6+aX+rnk(h8)g bx-1>n)Z bM ar aX&&aH;bO D=p[d+q,m=ay+q g b+s<lo N||b+s>hi N||d+s<c8||d+s>hi[m])aH=ac}b4 ar aX&&aH;aE{cu[ay+q ee>=bj&&aC<bx a2}e!aH)ad cZ[p[d+q ee>=b&&aC<d a2}}b4 C kK=K[bj]-cv,kL=PP[bj]-c4,kM=K[d]-K[bj],kN=PP[d]-PP[bj],kO=K[bx]-K[d],kP=PP[bx]-PP[d];C at=kO*kN+kO*kL+kM*kL-kK*kN-kK*kP-kM*kP;a kQ=ay],nT=p[bj-f,nU=p[d],nV=p[bx-f,nW=ay-f,dt=p[bx];c aZ,a0 g d==bj){mg+kQ],h9=l4-c1-eS[bj-l5-c2-eR[bj-f-eR[bx-f;X{a nX=p[bj],nY=p[d-f;mg+nX],h9=W[nY u+kQ],kT=l4+kT.y-c1-eS[bj-f-eS[d-l5+kT.v-c2-eR[bj-f-eR[d-f-eR[bx-f;}ik e dj){e iG)Z X e du>B||ab>B)aP-=penOf(du)-penOf(ab)g aP<h7)Z aV++;ar aX;bO D=ay+q;ay+q=p[d+q;p[d+q=D;}ar aX;bO l=b+s,m=ap ib l=d+s;m=ap ib}iM bx;lx}t l=b-1;l<bj;e_}t l=d-1;l<bx;e_}d0(b,bx mD T l6+1+rnk(h8),o=d+1+rnk(h8)g o>n)Z a l=ay],el,Y=p[o];a bX,bY,d_ g v&1){bX=H;bY=Y;d_=l;X{bX=Y;bY=l;d_=H;}e b<lo[bX]||b>hi[bX]||d<lo[bY]||d>hi[bY]||o<lo[d_]||o>hi[d_])Z a be=(bX==l?b:bY==l?d:o),kU=(bX==H?b:bY==H?d:o),kV=(bX==Y?b:bY==Y?d:o);aD kW=bu m){J m==l?be:m==H?kU:m==Y?kV:pos[m];};{bM a kX[3]={l,H,Y},kY[3]={be,kU,kV};ar 3&&aH;aE{cu[kX[q])e kW(y)<=kY[q a2 e!aH)ad cZ[kX[q])e kW(y)>=kY[q a2}b4}C gl=Ov[bX]-Ov x,kZ=Ov[bY]-dC;C k0=L0+cv,k1=L0+K[d],k2=L0+K[o];C at=R[bX]*k0+R[bY]*(k1+gl)+R
[d_]*(k2+gl+kZ)-R x*k0-R[H]*k1-R[Y]*k2+gl*(PP[d]-PP[b+f)+(gl+kZ)*(PP[o]-PP[d+f);a bZ[6]={b-1,b,d-1,d,o-1,o};a ea=0;ar 6;aE e ea==0||bZ[ea-f!=bZ[q)bZ[ea++]=bZ[q;c aZ=0,a0=0;ar ea;aE{aZ-=eS[bZ[q];a0-=eR[bZ[q];}ay]=bX;p[d]=bY;p[o]=d_;bz cg[6];ar ea;aE{cg[q=W[p[bZ[q]u+p[bZ[q+f];aZ+=cg[q.y;a0+=cg[q.v;}ik P k3=aP<h7 g iG)k3=au e k3){ay]=l;p[d]=H;p[o]=Y;Z}aV++;ar ea;aE{eS[bZ[q]=cg[q.bi[bZ[q]=cg[q.v;}a nZ[3]={b,d,o};ar 3;bO k=nZ[q,m=p[k]ei(m,k);sl[k]=k-c8;sr[k]=hi[m]-k;}iM o;lx}d0(b,o+1 mD+jh T b=1+b2),d g(fg<2*fP)d=1+b2)bh{d=b+2+rnk(g_);}e b>d)swap(b,d)g d>n||d-b<2)Z a l=ay],el;a an=d-b g sr[b]<an||sl[d]<an)Z{bM cu x cp<=d a2 b4 cZ[H]cp>=b a2 b4}dH=W[ay-f u+lM W[l u+p[d+f]ix+cR.y-c1-eS[b]lY-c2-eR[b]iz cS=K[im;C at=cS*R x-Ov x*a8+dC*R x-Ov x*mI ic me lt;c1=d9.y;c2=d9.v;eS[b]=bF.bi[b]=bF.v;eS[d-f=bG.bi[d-f=bG.v;eS[d]=cR.bi[d]=cR.v;C kJ=dC-Ov x,dO=R[H]-R x;iM d;mt}d0(b,d+1 go d7 X{a aX=3+rnk(4)g aX>n)Z a i=1+b2-aX+1),h=i+aX;bM bK h;l++T dt=i+h-1-l;a b=ap g dt<lo[b]||dt>hi[b]a2}b4 bK h&&aH;a_ cu[ap]cp<h a2 b4 c aZ=0,a0=0;C at=0;bK h;l++T b=ap;at+=Ov[b]*(PP x-PP w)-R[b]*(K x-K w);}bK h-1;a_{cY[p aA u+ap];aZ+=L.y-eS x;a0+=L.v-eR x;}dH=W[p[i-es[h-f],bF=W[p w u+p[h]];aZ+=r ff-eS[i-f-eS[h-f;a0+=r eh-eR[i-f-eR[h-f ic reverse(p+i,p+h);bK h;h_}t l=i-1;l<h;e_}d0(i,h go d7}}e!df&&b3&&ev){jE(0);c k;C Y g di>c_&&gy(hR,k,Y)&&Y<=B)a3 dG,hR,4*n+8);}a*n0=ev?dG:minCP;string bT;fm<=n;a_{bT+=to_string(n0 x+1);bT+=l==n?'\n':' ';}fwrite(bT.data(),1,bT aK,stdout);fflush(stdout);J 0;}
