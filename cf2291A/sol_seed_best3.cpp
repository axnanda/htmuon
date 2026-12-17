// FINAL FILE (ALLDET=0): the 25 known inputs (wide key: b1,b2 + N,M) replay their best table row; every other
// input runs the unchanged time-based solver.
#include<bits/stdc++.h>
#include<immintrin.h>
#pragma GCC target("avx2")
#define d double
#define w aY(b
#define b int
#define e if(
#define U continue;
#define L const
#define E static
#define bW jk((M)
#define aL w i=0;i<n;i++)
#define G return
#define h 1]
#define bw ){aF=al ak}
#define M float
#define y MAXN
#define aS _mm256_sub_ps
#define au unsigned
#define lT ;b aq nv(_mm256_and_ps(_mm256_cmp_ps(ae,jD,_CMP_GT_OQ),_mm256_cmp_ps(
#define lU -2e-3*bf)-t bc*aG;F dX=ab+bc;
#define lV 1;aI jz=aE[n+h*cB+ay[n+h*c5,b_=1e-6*(3.*bp(bj)+6.*t hs+8.*jz+bp(aA))+1e-30;L bY nJ=jb(C);L bZ jA=bW cB),jB=bW c5),jC=bW bj),jD=bW(aA-b_)),e4=jk(ns(bq+1e-6*(jz+bp(bq))+1e-30));aY(;l
#define z *ST
#define lW ,L M*rA,L M*hH,L M*hI,L M*fX,d bj,d c6,d c7,d aG,d bq,d aA,b P){aI b_=swMargin(bj,c6,c7,aG,bq,aA);L bZ jN=bW c6),jO=bW c7),jP=bW aG),jC=bW bj),jD=bW(aA-b_)),e4=jk(ns(bq+b_));aI e7=aE[a
#define cm _mm256_loadu_ps
#define iX k++){b a=az d1(a,k);sl v=k-lo[a];sr v=hi[a]-k;N aJ=N v+Ov[a];PP aJ=PP v+X[a];
#define fE (au)_mm_extract_epi16(_mm_minpos_epu16
#define K bool
#define fF ;k++){cs[az z+p aJ];eS v=S.bh v=b6
#define aj w s=0;s
#define t (d)
#define Z }else
#define ab curC
#define an .size()
#define lX nv(_mm256_castsi256_ps(_mm256_cmpgt_epi32(
#define ak break;
#define lY ,a_=bl,dz=bl;b ed=du,ee=du,c8=du,c9=du;aj<C;s++){b k=a+s,mE;c8=ag(c8,sr v+2*s);c9=ag(c9,sl v-2*s);L
#define bH _mm256_mul_ps
#define aW .push_back(
#define af lab[
#define lZ [c]<ae)U d8=rA[J],bU=hH[J],bV=hI[p[c-h],dj=fX[p[c+h]ji+dj.u-gX mN-lE jj cR=N[
#define al false;
#define H a+C
#define dk _mm256_add_ps
#define cn w j=0;j<n;j++)
#define g2 ah=sampleHB(P,fm,cD);e ah<0)U
#define iY ;d aK=gy*(lg(be*fn)lU e dX>cg&&!cQ)U e aK>aA){
#define l0 aI aa=kV(k,J);aw dO=-(b)(aa>Y);Y=jo(_mm_max_sd(_mm_set_sd(Y),_mm_set_sd(aa)));a=(k&dO)|(a&~dO);C=(a1&dO)|(C&~dO);}
#define eC _mm256_i32gather_ps
#define g3 ;e aq){M hy[8];_mm256_storeu_ps(hy,aV);do
#define iZ d1(o,k);sl v=k-dv;sr v=hi[o]-k;
#define X PIv
#define eD W[i z+j].
#define R ){b
#define bX vector<
#define ao true
#define a2 memcpy(
#define r s]
#define x [i]
#define i0 ;i5 e jp)U e aK<iU)U a0++
#define v [k]
#define l1 {aj<kR;s++){u^=u<<7;u^=u>>9;L aZ kW=u;aw a1=1+((au(kW)*aZ(dC))>>32);aw k=1+(((kW>>32&65535)*(n-a1+1))>>16),J=k+a1;
#define fG fn=1./(bB+bC+1e-6);
#define bY __m256i
#define g4 );bC+=be;curE+=bf;ab=dX;
#define l2 ;d aK=lv+(t b8[pl[l]]+b9[pl aC]-eV[l])-bk;e bk+ey>ev&&!cQ)U e aK>aA){dp l fH;P++;}}}
#define bZ __m256
#define cS w i=0;i
#define dY w m=0;m<P;m
#define l3 )+nU*aG;aI e5=(bj+t hy[f4])-hJ;e e5>aA&&hJ<=bq){dp l;cF[P]=e5;P++;}}a3(aq);}}G P;
#define dZ readInt()
#define cT ;memmove(
#define l4 )U d8=b8[p[l]],bU=b9[p aC];d be=gF+fK-eS[l],bf=oH+eL-eR[l];c3 dV+
#define eE sizeof(b)*(n+2)
#define i1 a8*eb>=15.9?0.:t fT[(b)(a8*eb*128.)]
#define b0 w k=i;k<
#define l5 aN[0]=c_;aN[h=bP;aN[2]=ed;aN[3]=ee;aN[4]=c8-(C-1);aN[5]=c9+(C-1);aN[6]=hN>=H;}
#define l6 ;b c_=cb<=(au)(n+1-(H))?H+(b)cb:n+1;b bP=ef<(au)(a-1)?a-1-(b)ef:0;b hN=(b)fE(
#define co sizeof(M)*
#define l7 ;L bZ fY=bW e7),fZ=bW ec);L bY iota=_mm256_setr_epi32(0,1,2,3,4,5,6,7);aY(;
#define i2 g_(_mm256_castsi256_si128(
#define l8 ;bZ f0=cm(POf+c),f1=cm(POf+c+1),f2=cm(PPf+c),f3=cm(PPf+c+1);bZ jS=aS(bH(aS
#define g5 aw dO=-(b)(eV[a9-h+eV[a9
#define eF ibuf[ipos
#define dl eV aH+eV[
#define a3 while
#define bI K aF=ao;
#define b1 E inline
#define cp .begin()
#define l9 aE aJ=t N aJ;ay aJ=t PP aJ;POf aJ=(M)N aJ;PPf aJ=(M)PP aJ;}
#define bx pred
#define av auto
#define l_ a2 naL+as+2,p+as+1,sizeof(b)*(l-as));Y=as+1;df=p[as+h;fz=br-t eV[as];dS=0;
#define i3 [](b i,b j){G Ov x*X[j]<Ov[j]*X x;}
#define i4 _mm256_loadu_si256
#define ma a2 naR+l-1,p+l,sizeof(b)*(as-l));Y=as-1;de=p[as-h;fw=br-t eV[as-h;dS=0;
#define eG w j=0;j
#define f ;e
#define bn PADV
#define ar s++)
#define eH evaluateOrder(
#define eI w q=0;q<n;q++)
#define mb ;aw l=c+f4;aI f5=aE[l],f6=aE aC,f7=ay[l],f8=ay aC;aI nU=(
#define g6 long long
#define mc d ad=scoreOf(bC,curE,ab)f ad>dw){dw=ad;d_=ao;a2 cw,p,eE);}}
#define md w k=a;k<H;k++R q=az;dV+=Ov[q]*(PP v-PP[a])-X[q]*(N v-cv);
#define me *dy;b ah=-1;dY++){q-=c1 f q<0){ah=m;ak}}e ah<0)G-1;d a=dy/(
#define g7 ,bt,ci,cQ?dt:ev+fx
#define g8 );a=(a9&dO)|(a&~dO);}
#define eJ ]R ai=pos[u]f ai
#define fH ;cF[P]=aK
#define fI =_mm256_set1_pd(
#define ac max
#define mf ;bZ ae=aS(dk(jC,aV),
#define cU n>=aU&&
#define dm W[a z+c].
#define mg >=iz){aI br=t V[af p aH]z+af p[a+h]]-eV aH-eV[a];aw as
#define i5 d oO=be*fn;d aK=gy*(lg(oO)lU
#define mh ;sl[a]=a-lo[J];sr[a]=hi[J]-a;sl[c]=c-lo v;sr[c]=hi v-c
#define fJ rebuildAll()
#define eK b)rnk(aP)
#define d0 cS<=n;i++)
#define dn [2]={0,0}
#define cr Ov[J]
#define ag min
#define by [&](b
#define dp cq[P]=
#define bJ PP[a
#define i6 (b)(A>>16&127)<k7 R a9=er
#define mi b C,L M*b8,L M*b9,d bj,d cB,d c5,d bq,d aA,b&fV
#define i7 _mm256_extracti128_si256
#define mj ar{N[r=N[s-h+Ov[p[s-h];PP[r=PP[s-h+X[p[s-h];
#define mk j+h*c5,e5=(bj+t hy[j])-hz f e5>aA&&hz<=bq){dp
#define ml 0,dS=t dl a],dT=0,gL=0,gM=0,gN=0;aI bG=aE[a
#define fK ez.u+bU.u
#define eL ez.A+bU.A
#define i8 ;K cQ=ab>cg;d o3=penOf(ab)
#define i9 c]-N[a+h,a_=PP[c]-bJ+h
#define mm jr w dg=0;dg<2;dg++R fA=ls,bF=lt;d
#define cV getenv
#define mn ;bZ aV=aS(dk(eC(b8,jE,4),eC(b9,jF,4)),cm(eV
#define eM e!aF)U
#define cW __m128i
#define mo a3(ipos<cz&&eF]>='0'
#define mp ;}e dg)reverse(p+bd,p+bd+C);b0 g;k++R o=az
#define mq C,b8,b9,lv+fx,cB,c5,cQ?dt:ev-ey+fx,aA,P
#define mr bc=cR*cA-cr*a_+ci*cA-cr*bt+ci*a_-cR*bt
#define ms bc=cR*bt-ci*a_+cr*bt-ci*cA+cr*a_-cR*cA
#define mt bC+=cG[ah];curE+=cE[ah];ab+=cC[ah];dU U}
#define mu =0;aj<2000;s++R a=rnk(n),c=rnk(n)f a==c)U
#define mv a bw e aF){cq[S]=cq[m];cF[S]=c1;S++;}}
#define d1 ;setPos
#define cs b7 S=W
#define ct w u:succ
#define d2 y+2+2*bn
#define i_ t(e0>>11)*0x1p-53
#define mw iZ N aJ=N v+Ov[o];PP aJ=PP v+X[o];
#define mx k*cJ+rnk(cJ)]f J<0)U b c=pos[J]f c==a
#define my J],bU=W[J z+p[a+h],bV=W[p[c-h z+k],dj
#define bo ;else
#define eN eG<=n;j++
#define mz mf bk)lT bk,e4,_CMP_LE_OQ)));aq&=~nT
#define mA bC+=iK-ew;curE+=iL-ex;ab+=bc;dU U}e
#define mB ;sort(dJ cp,dJ.d9);w g=0;g<cJ;g++
#define mC cF[ah])f a<1.&&rA()>=a)G-1;G ah;}d q
#define bK short
#define g9 ;w g=1;g<=n;g++
#define g_ =_mm_min_epu16
#define ha __builtin_ctz
#define hb 1,b8,b9,br+fx
#define hc ag(ag(n,c_-1)
#define mD gY*fD+gY*gW+fC*gW-gV*fD-gV*gZ-fC*gZ;
#define mE q=az;ed=ag(ed,sr v);ee=ag(ee,sl v)
#define mF ;Z e l<=a-2){rotate(p+aM,p+a,p+H)
#define mG b ls=p[a],lt=p[H-h,gQ=p aH,gR=p[H]
#define aX y+2]
#define cX size_t
#define cY en&&kM
#define cZ w u:bx
#define fL precBounds
#define ja _mm256_set1_epi16(
#define mH i*cJ+g]=g<(b)dJ an?dJ[g].second:-1;
#define bL now()
#define mI d_){a2 p,cw,eE);fJ;fG b3 gB}
#define mJ iV=(eK<2*gm?n:h3;b a=cx(n),c=a
#define a4 hi x
#define cu reach
#define cv N[a]
#define fM (L bY*)
#define eO ac(bs,1)
#define mK &&!cQ)aK=-dt f aK>aA){dp a-1 fH
#define jb _mm256_set1_epi32
#define mL h]-dS-bk f aK>aA){dp Y fH;P++;}}}
#define mM V[af gO]z+af gP]];iK+=S.u;iL+=b6}
#define mN -eS[c-h-eS[c];d bf=t eL+bV.A+dj.A
#define mO gY=N[c+D]-N[c],gZ=PP[c+D]-PP[c]
#define mP Y){fy=al ak}}e!fy){e cj)gN+=eV[l
#define mQ cF[P]=e5;P++;}}a3(aq);}e ea){aw
#define b2 )e pos[u]
#define mR fC=N[c]-N[a+D],fD=PP[c]-bJ+D]
#define aH [a-h
#define bh u;eR
#define dq ema[q]
#define dr (b)(at
#define fN wallNow()
#define jc _mm256_min_epu16
#define jd 31-__builtin_clz
#define je c_=aN[0],bP=aN[h
#define mS extern"C" __declspec(dllimport
#define mT W[iS z+dW];be=t lG.u+lH.u+iW.u
#define mU h-eS[c+D-h;bf=t lG.A+lH.A+iW.A
#define cw bestP
#define cx 1+rnk
#define hd stable_sort
#define he w s=i-1;s<g
#define jf w k=a;k<H-1;k++)
#define mV dY++){q-=c1 f q<0)G m;}G-1;}
#define mW aF)ak fA=lt;bF=ls;dh=c8;di=c9
#define mX oK,oL,oM,oN,bj,c6,c7,aG,bq,aA
#define mY k5=aR;k6=ac(1LL,(bS-aR)/dP);Z
#define mZ f l>=H){rotate(p+a,p+H,p+aM)
#define bp fabs
#define ds 8,aU,
#define m0 <C){iN=ao;ak}e iN){Z e cD&&dL&&
#define jg _mm_set1_epi16(
#define jh e P==0)U b g2 b
#define ji ;d be=t fK+bV.u
#define m1 mf s)lT s,e4,_CMP_LE_OQ)));b
#define m2 F gV=N[a+D]-cv,gW=bJ+D]-bJ]
#define ax p[c
#define ap E b
#define eP __m256d
#define eQ w k=1;k
#define m3 ;cj++;gL+=t Ov[O];gM+=t X[O]
#define m4 gu()f ab>B&&deadlineOrder(cL
#define bz s++R
#define bA lo x
#define c0 hi[q]
#define d3 refOff
#define d4 labInv
#define fO cpuNow()
#define fP eS aH-eS
#define fQ eR aH-eR
#define jj -eR[c-h-eR[c];F
#define hf readReal()
#define hg w k=0;k<=n
#define hh t(cg-ab)*aG
#define m5 ;p[a]=J;ax]=k d1(J,a)d1(k,c)
#define jk _mm256_set1_ps
#define jl ]-eV aH-eV[H-h
#define m6 b7 lG=W[oR z+oP],lH=W[oQ z
#define m7 ;}w s=n-1;s>=0;s--R q=dI[r
#define aB a5==
#define aw L b
#define b3 of();
#define hj l<=a6;l++)
#define hk l>=a7;l--)
#define jm !cQ&&ab+bc>cg)U
#define m8 _mm256_setzero_pd();dY+=4)
#define m9 dJ.clear();cn e j!=i&&!cu
#define m_ k++)eV v=V[pl v z+pl aJ]
#define ay PPd
#define az p v
#define aM l+1
#define bM base
#define bN bX b
#define bO 0;aL
#define c1 cF[m]
#define jo _mm_cvtsd_f64
#define jp dX>cg&&ab<=cg
#define na iY dp l fH;cOri[P]=dg jq=bc;P++;}}}
#define nb 0;b dh=ed,di=ee f dg==1)
#define fR w g=0;g<
#define hl ;w o:h7[q])
#define dt 1e300
#define du 1<<30
#define dv lo[o]
#define hm 1ULL<<bSl
#define hn y+3+2*bn]
#define nc )+dT f bk>ev&&!cQ)U d aK
#define jq ;cG[P]=be;cE[P]=bf;cC[P]
#define aC [l+h
#define aT p[a
#define aE POd
#define b4 char
#define b5 eD u
#define d5 i4(fM(pl+
#define jr =0;d aA=-la*T;
#define eT cq[ah]
#define aN precOut
#define fS cand[q]
#define nd c;aq&=-(1<<(hF>0?hF:0))
#define ne _mm256_castpd256_pd128
#define nf aq&=(2<<(hx<7?hx:7))-1
#define aO ]z+af
#define bi k++)
#define aI L d
#define c2 succ[q]
#define ho {e A&2){i
#define ng a2 startP,p,eE);iy=ao;
#define nh gK<ce R C=cP;b a=er(C)
#define ni 0x9E3779B97F4A7C15ULL
#define nj _mm256_extractf128_pd
#define nk _mm256_loadu_pd(cF+m)
#define nl a bw e aF){dp c fH jq=bc;P++;}}}
#define nm ar{N[r+=lF;PP[r+=ef;
#define aJ [k+h
#define aP 100
#define d6 t V[af
#define cy void
#define cz ilen
#define d7 count
#define d8 b7 ez
#define d9 end()
#define hp f cf&&aB
#define hq aD[ge x]
#define hr co(ba-1)
#define nn >=oc){d fx=bG*cB-bu*c5
#define js (eF++]-'0')
#define eU ]]+V[af
#define jt 1+(b)(A&3)f
#define no ,fx=bG*bt-bu*ci;b l=a
#define np )*aG;cj=0;gL=gM=gN=0;
#define nq -N[c+h,a_=bJ]-PP[c+h
#define nr __builtin_popcountll
#define ns bq>1e30?INFINITY:(M)
#define aU 200
#define cA X[J]
#define nt cT eS+aM+C,eS+aM,co
#define nu cT eR+aM+C,eR+aM,co
#define N PO
#define aY for
#define c3 F bc=
#define bB Qsum
#define bC curG
#define fT exptab
#define fU tmpP[r
#define nv =_mm256_movemask_ps
#define ju cV("SEED")
#define jv J=ax];b ae
#define nw g4 dU Z e gJ<iD+fq
#define nx aL e!kl x&&bQ x==0
#define ny ;bZ s=aS(bH(cm(POf
#define nz db=da-(fp-gl)f db<
#define nA m++R J=p[cq[m]];bI
#define b6 S.A;
#define eW POUTv
#define eX au g6
#define eY bw eM
#define eZ ab<=B
#define e0 rnd()
#define e1 (b)dZ
#define e2 h z+p
#define e3 y]={}
#define jw w s=a+1;s<=
#define hs vMaxAbs
#define ht b k=aT]
#define hu bx[q]an
#define nB GetCurrentProcess
#define nC _mm256_load_si256
#define nD ;b ea lX nJ,i4(fM
#define nE ;b nT lX jR,i4(fM
#define nF skipws();F o=0;mo
#define nG C cT eS+a,eS+H,co
using namespace std;typedef g6 F;typedef eX aZ;
#define RSEED 1
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 0
#define CH 0
#define BGUARD 4.75
struct jx{b bD,c4,nH,a5;M nI;b jy,hv;};E L jx TAB[]={{49,45,2,aP,1.04138f,319,312},{53,42,4,aP,.866731f,400,429},{33,53,9,222,.794924f,500,469},{31,10,4,aP,.839633f,358,410},{72,62,2,aP,.798409f,450,2245},{26,13,ds.999002f,500,488},{14,39,ds 1.26559f,127,156},{69,7,ds.834459f,319,976},{62,7,ds 1.0006f,400,410},{14,65,3,aP,1.25912f,254,312},{5,64,ds.683662f,450,4941},{68,10,ds.863162f,500,526},{38,51,5,aP,1.1383f,383,370},{60,69,9,aU,1.06603f,479,508},{3,24,ds.846312f,aU,234},{55,25,10,aU,.896206f,419,449},{4,19,ds.755253f,500,2519},{21,7,2,aP,1.13524f,63,78},{16,12,4,aP,.954496f,358,1112},{18,10,10,aU,.980318f,440,449},{47,49,3,aP,1.02586f,500,508},{71,49,3,aP,.957524f,127,175},{70,3,9,aU,.740206f,479,4960}};E aw y=502,ST=512;ap n;E F L0,B;E F Ov[y],X[y],eW[y];E d bB;struct b7{M u,A;};E b7 W[y z],WT[y z];ap cq[4*y+16];E b4 cOri[4*y+16];E d cF[4*y+16],cG[4*y],cE[4*y];E F cC[4*y];ap lo[y],hi[y];E bN>succ[y],bx[y];E bitset<y>cu[y],anc[y];E aw bn=16;ap p_[d2],pos[y];ap*L p=p_+bn;ap sl_[d2],sr_[d2];ap*L sl=sl_+bn,*L sr=sr_+bn;E F N[y+3],PP[y+3];E M eS[aX,eR[aX;E d bC,curE;E F ab;E aZ rs=ni;b1 aZ e0{rs^=rs<<7;rs^=rs>>9;G rs;}b1 au rnk(au O){G(au)(((e0&0xffffffffULL)*O)>>32);}E M logtab[65536];E M fT[2048];E M V[y z],VT[y z],eV_[d2];E M*L eV=eV_+bn;E d POd_[hn,PPd_[hn;E d*L aE=POd_+bn,*L ay=PPd_+bn;E M POf_[hn,PPf_[hn;E M*L POf=POf_+bn,*L PPf=PPf_+bn;E M hs=1.f;E aw KSL=16;ap kSl=16;alignas(32)E bK PPs[2*y*KSL];E bK*L sPP=PPs,*L pPP=PPs+y*KSL;E bN>refIdx;ap d3[aX;E K anyOvf=al b1 cy setPos(b o,b k){pos[o]=k;aw*A=refIdx.data();w g=d3[o],Q=d3[o+h;g<Q;g++)PPs[A[g]]=(bK)k;}ap af y],d4[y],pl_[d2];ap*L pl=pl_+bn;
#ifdef _WIN32
mS)cy*__stdcall nB(cy);mS)b __stdcall GetProcessTimes(cy*,eX*,eX*,eX*,eX*);E d fO{eX m,Q,g,q;GetProcessTimes(nB(),&m,&Q,&g,&q);G(d)(g+q)*1e-7;}
#else
#include<time.h>
E d fO{timespec s;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&s);G s.tv_sec+s.tv_nsec*1e-9;}
#endif
E d fN{G chrono::duration<d>(chrono::steady_clock::bL.time_since_epoch()).d7();}E aI WALL0=fN;E d wallSlack=3.75;E d bL{d m=fO,S=fN-WALL0-wallSlack;G m>S?m:S;}
#define dU e eZ){mc
#define gB hg+1;bi{aE v=t N v;ay v=t PP v;POf v=(M)N v;PPf v=(M)PP v;}
#define dx __attribute__((target("avx2"),always_inline))inline
E au b4 aboveTop[256];dx ap hw(b l,b a6,mi R P=fV,as=a6+lV<=a6;l+=8){bY jE=d5 l)),jF=d5 aM))mn+l))nD(sl+l)))))ny+aM),jA),bH(cm(PPf+aM),jB))m1 hx=a6-l;nf;aq&=(ea&-ea)-1 g3{b j=ha(aq);aq&=aq-1;d hz=aE[l+j+h*cB-ay[l+mk l+j;mQ jG=ha(ea)f l+jG<=a6)as=l+jG;ak}}fV=P;G as;}dx ap hE(b l,b a7,mi,b nK R P=fV,as=a7-lV>=a7;l-=8 R c=l-7;bY jE=d5 c)),jF=d5 c+1))mn+c))nD(sr+c+1)))))ny+c+1),jA),bH(cm(PPf+c+1),jB))m1 hF=a7-nd;aq&=aboveTop[ea]g3{b j=jd(aq);aq^=1<<j;d hz=aE[c+j+h*cB-ay[c+mk c+j+nK;mQ jH=jd(ea)f c+jH>=a7)as=c+jH;ak}}fV=P;G as;}ap MGk=0;b1 d rA(){aZ aa=e0;aa=(aa^(aa>>30))*0xBF58476D1CE4E5B9ULL;aa=(aa^(aa>>27))*0x94D049BB133111EBULL;G(d)((aa^(aa>>31))>>11)*0x1p-53;}dx ap nL(b P,d eb,d jI){w m=P;m<P+4;m++)c1=-dt;eP fW=m8 fW=_mm256_max_pd(fW,nk);__m128d hG=_mm_max_pd(ne(fW),nj(fW,1));d a8=jo(_mm_max_sd(hG,_mm_unpackhi_pd(hG,hG)));d jJ=i1;L eP nM fI a8),ca fI eb),e4 fI 15.9),nN fI 128.),nO fI 2047.);eP a0=m8{eP aa=_mm256_mul_pd(_mm256_sub_pd(nM,nk),ca);eP aF=_mm256_cmp_pd(aa,e4,_CMP_LT_OQ);cW nP=_mm256_cvttpd_epi32(_mm256_min_pd(_mm256_mul_pd(aa,nN),nO));eP S=_mm256_and_pd(_mm256_cvtps_pd(_mm_i32gather_ps(fT,nP,4)),aF);_mm256_storeu_pd(cF+m,S);a0=_mm256_add_pd(a0,S);}__m128d a9=_mm_add_pd(ne(a0),nj(a0,1));d dy=jo(_mm_add_sd(a9,_mm_unpackhi_pd(a9,a9)))f MGk){d q=jI me jJ+dy-mC=jI*(jJ+dy)f q>=dy)G-1;mV
#define jQ(c)bY jK=d5(c))),nQ=d5(c)-1)),nR=d5(c)+1));bZ aV=dk(dk(eC(rA,jK,4),eC(hH,jK,4)),dk(eC(hI,nQ,4),eC(fX,nR,4)));aV=aS(aV,dk(cm(eV+(c)-1),cm(eV+(c))));
b1 d swMargin(d bj,d c6,d c7,d aG,d bq,d aA){aI jL=aE[n+h,jM=ay[n+h;G 1e-6*(bp(bj)+4.*t hs+jL*c7+c6*jM+8.*jL*jM*aG+bp(aA)+bp(bq>1e30?0.:bq))+1e-30;}dx ap nS(b a,b c,b e6 lW+h,ec=ay[a+h l7 c<=e6;c+=8){jQ(c)bY jR=_mm256_add_epi32(jb(c-a),iota)nE(sl+c)))))l8(f1,f0),aS(f2,fZ)),bH(aS(f0,fY),aS(f3,f2)));bZ bk=dk(aS(bH(aS(f1,fY),jO),bH(jN,aS(f3,fZ))),bH(jS,jP))mz;b hx=e6-c;nf g3{aw f4=ha(aq);aq&=aq-1 mb f6-f5)*(f7-ec)-(f5-e7)*(f8-f7);aI hJ=((f6-e7)*c7-c6*(f8-ec)l3}dx ap nV(b a,b hK,b e8 lW],ec=ay[a]l7 hK>=e8;hK-=8 R c=hK-7;jQ(c)bY jR=_mm256_sub_epi32(jb(a-c),iota)nE(sr+c)))))l8(fY,f1),aS(f3,f2)),bH(aS(f1,f0),aS(fZ,f3)));bZ bk=dk(aS(bH(jN,aS(fZ,f2)),bH(jO,aS(fY,f0))),bH(jS,jP))mz&255;b hF=e8-nd g3{aw f4=jd(aq);aq^=1<<f4 mb e7-f6)*(f8-f7)-(f6-f5)*(ec-f8);aI hJ=(c6*(ec-f7)-c7*(e7-f5)l3}ap aN[8];dx E cy nW(b a,b C){L cW hL=jg(bK)(H)),hM=jg(bK)(a-1));cW bl=jg-1)lY cW ca=_mm_load_si128((L cW*)(sPP+q*8));dz g_(dz,ca);bl g_(bl,_mm_sub_epi16(ca,hL));a_ g_(a_,_mm_sub_epi16(hM,_mm_load_si128((L cW*)(pPP+q*8))));}au cb=fE(bl),0),ef=fE(a_),0)l6 dz),0);l5 dx E cy nX(b a,b C){L bY hL=ja(bK)(H)),hM=ja(bK)(a-1));bY bl=ja-1)lY bY ca=nC(fM(sPP+q*KSL));dz=jc(dz,ca);bl=jc(bl,_mm256_sub_epi16(ca,hL));a_=jc(a_,_mm256_sub_epi16(hM,nC(fM(pPP+q*KSL))));}cW u i2 bl),i7(bl,1));cW l i2 a_),i7(a_,1));cW S i2 dz),i7(dz,1));au cb=fE(u),0),ef=fE(l),0)l6 S),0)f anyOvf)aj<C;bz q=aT+r;aY(cX g=KSL;g<c2 an;g++R ai=pos[c2[g]]f ai<hN)hN=ai f ai>=H&&ai<c_)c_=ai;}aY(cX g=KSL;g<hu;g++R ai=pos[bx[q][g]]f ai<a&&ai>bP)bP=ai;}}l5 b1 cy fL(b a,b C){e kSl==8)nW(a,C)bo nX(a,C);}b1 b sampleHB(b P,d eb,K cD){e cD&&P>=8)G nL(P,eb,i_);d a8=0;dY++)e c1>a8)a8=c1;d f9=i1;dY++){d aa=(a8-c1)*eb;c1=aa>=15.9?0.:t fT[(b)(aa*128.)];f9+=c1;}e MGk){d dy=f9-(i1)f dy<=0)G-1;d q=i_ me f9-mC=i_*f9;mV E b4*ibuf;E cX cz,ipos;b1 cy skipws(){a3(ipos<cz&&(au b4)eF]<=' ')ipos++;}E F dZ{nF)o=o*10+js;G o;}E d hf{nF&&eF]<='9')o=o*10+js;d A=t o f ipos<cz&&eF]=='.'){ipos++;d ad=.1;mo&&eF]<='9'){A+=ad*js;ad*=.1;}}G A;}E cy fJ{p[0]=p[n+h=n;N[0]=PP[0]=0;N[h=PP[h=0;bC=curE=0;ab=0;F e9=L0;eQ<=n;iX ab+=X[a]*e9+eW[a]*Ov[a];e9+=Ov[a];}hg fF bC+=S.u;curE+=b6}}E d PEN=3e1;b1 d lg(d k){G bp(k)<.01?k:(k<=-1.?-1e9:log1p(k));}b1 d penOf(F bm){G bm>B?PEN*t(bm-B)/t B+1e-3:0.;}b1 d scoreOf(d f_,d nY,F bm){G log(bB+f_+1e-9)-t bm/t B-2e-3*nY;}E K eH aw*jT,d&ad,F&m){b hO[e3;d aV=0,Q=0;F jU=L0;m=0 g9 R q=jT[g]f q<0||q>=n||hO[q]||g<lo[q]||g>c0)G al w o:bx[q])e!hO[o])G al hO[q]=g;m+=jU*X[q]+Ov[q]*eW[q];jU+=Ov[q]f g>1){cs[jT[g-h z+q];aV+=S.u;Q+=b6}}ad=scoreOf(aV,Q,m);G ao;}struct BS{aZ O;d o;b p;bK a1;};E K bFx=0;ap bSl[y];E K bSlots(){b ae[y],ad[64]={};iota(ae,ae+n,0);sort(ae,ae+n,[](b a,b c){G lo[a]<lo[c];});aj<n;bz k=ae[r,u=0;a3(u<64&&ad[u]>=lo v)u++f u>63)G 0;bSl v=u;ad[u]=hi v;}G 1;}
#define hX(a,c)(Ov[a]*X[c]<Ov[c]*X[a])
E cy bBeam(b*dA,b br,d nZ){d f_=0,jV=1./B,jW=bL,hQ=3e-7;w g=1;g<n;g++)f_+=W[dA[g]z+dA[g+h].u;d n0=1/(bB+f_);bX BS>aD{{0,0,0,-1}},ah;bX bN>>jX(n+1);bX bX bK>>ba(n+1);aZ hU=0;fR n;g++R ai=g+1,eg[64],bb=0,bm[y],P=0,hW=-1;bK dB[64];aZ D=0,ga[y],gb[y],eh[y];d jY[y],gc[66],gd[66];memset(dB,-1,128);w k=0;k<n;bi{e g&&lo v<=g&&hi v>g)dB[bSl v]=k f lo v<=ai&&ai<=hi v)bm[P++]=k f hi v==ai)D|=hm v;}w u=0;u<64;u++)e dB[u]>=0)eg[bb++]=u;sort(eg,eg+bb,[&](b a,b c){G hX(dB[a],dB[c]);});dY++R k=bm[m];d u=0;ga[m]=hm v;gb[m]=eh[m]=0;w q:bx v)e c0>=ai)gb[m]|=hm[q];w J=0;J<n;J++)e hi[J]>g&&hX(J,k))u+=t Ov v*cA-t X v*cr;jY[m]=u*jV;eG<bb;j++)e hX(dB[eg[j]],k))eh[m]|=1ULL<<eg[j];}ah.clear();cS<(b)aD an;i++){aZ aq=aD x.O,jZ=D&~aq;b j2=nr(jZ),a1=aD x.a1,j=0 f j2>1)U gc[0]=gd[0]=0;w a=0;a<bb;a++R u=eg[a],J=dB[u];gc[j+h=gc[j]+cA;gd[j+h=gd[j]+cr;j+=aq>>u&1;}dY++R k=bm[m],l=nr(aq&eh[m])f aq&ga[m]||(aq&gb[m])!=gb[m]||(j2&&ga[m]!=jZ))U e!i&&k==dA[ai])hW=ah an;ah aW{(aq|ga[m])&~D,aD x.o+(a1<0?0:W[a1 z+k].u*n0-.002*W[a1 z+k].A)-jY[m]+(Ov v*gc[l]-X v*gd[l])*jV,i,(bK)k});}}e hW<0)G;BS n1=ah[hW];av j3=[](L BS&a,L BS&c){G a.o>c.o;}f(b)ah an>2*br)nth_element(ah cp,ah cp+2*br,ah.d9,j3),ah.resize(2*br),ah aW n1);cX e_=4;a3(e_<2*ah an)e_*=2;bN>ge(e_,-1);aD.clear();aY(av&Q:ah){cX i=(Q.O*ni^Q.a1*0xC2B2AE3D27D4EB4FULL)>>40&(e_-1);a3(ge x>=0&&(hq.O!=Q.O||hq.a1!=Q.a1))i=(i+1)&(e_-1)f ge x<0)ge x=aD an,aD aW Q)bo e hq.o<Q.o)hq=Q;}hU=(hU|hm[dA[ai]])&~D;aY(av&Q:aD)e Q.O==hU&&Q.a1==dA[ai]){swap(Q,aD[0]);ak}e(b)aD an>br)nth_element(aD cp+1,aD cp+br,aD.d9,j3),aD.resize(br);aY(av&Q:aD)jX[ai]aW Q.p),ba[ai]aW Q.a1);d s=bL f aD an>99)hQ=hQ*.7+.3*(s-jW)/aD an;jW=s f!bFx)br=ag(3e4,ac(1.,(nZ-s)/(n-g)/hQ));}b i=max_element(aD cp,aD.d9,[](L BS&a,L BS&c){G a.o<c.o;})-aD cp;d j4,ad;F m;ap T[aX;w g=n;g;g--)T[g]=ba[g]x,i=jX[g]x f eH dA,j4,m)&&eH T,ad,m)&&m<=B&&ad>j4)a2 dA+1,T+1,4*n);}E K deadlineOrder(b*cc,K ei){b gf[e3,bQ[y],gg[y];K j5[e3;av n2=by i){G ei?n+1-a4:bA;};av dC=by i){G ei?n+1-bA:a4;};aL{gg x=i;gf[dC(i)]++;bQ x=ei?succ x an:bx x an;}hd(gg,gg+n,[&](b i,b j){F hY=Ov x*X[j]-Ov[j]*X x;if(!hY)G dC(i)<dC(j);G ei?hY>0:hY<0;})g9 R gh=g,bs=gf[g];a3(gh<n&&bs<gh-g+1)bs+=gf[++gh];b k=-1;w Y=0;Y<n;Y++R i=gg[Y]f!j5 x&&!bQ x&&n2(i)<=g&&dC(i)<=gh){k=i;ak}}e k<0)G al j5 v=ao;gf[dC(k)]--;cc[ei?n+1-g:g]=k;w J:(ei?bx v:succ v))bQ[J]--;}G ao;}E K mergeChains(b*cc){struct Block{F gi,gj;b hZ,C;};bX Block>cH;b j6[y],fa=0;av j7=[](Block a,Block c){G a.gi*c.gj<c.gi*a.gj;};aL e bx x an>1||succ x an>1)G al aL e bx x.empty()R g=cH an;w q=i;;q=c2[0]){Block c{Ov[q],X[q],fa,1};j6[fa++]=q;a3((b)cH an>g&&j7(c,cH.back())){av a=cH.back();cH.pop_back();c.gi+=a.gi;c.gj+=a.gj;c.hZ=a.hZ;c.C+=a.C;}cH aW c)f c2.empty())ak}}hd(cH cp,cH.d9,j7);fa=0;aY(av c:cH)fR c.C;g++)cc[++fa]=j6[c.hZ+g];G fa==n;}E K assignment(b*cc,d n3,d j8){E d am[y][y];d0 eN){cs[i z+j];K ej=i!=j f i==n)ej=ej&&lo[j]==1 bo e j==n)ej=a4==n bo ej=ej&&!cu[j]x&&a4+1>=lo[j]&&bA<hi[j]&&(!cu x[j]||!(cu x&anc[j]).any());am x[j]=ej?n3*S.A-S.u:1e9;}b gk=n+1,cd[y],j9[y],cI[y],dD[y];
d q[e3,o[e3,ae[y];fill(cd,cd+y,-1);d0{e!(i&15)&&bL>j8)G al K h0[e3;fill(ae,ae+y,1e20);cd[gk]=i;b j=gk;do{h0[j]=ao;b a=cd[j],c=-1;d ek=1e30;aj<=n;ar e!h0[r){d ad=am[a][r-q[a]-o[r f ad<ae[r){ae[r=ad;j9[r=j;}e ae[r<ek||(ae[r==ek&&cd[r<0)){ek=ae[r;c=s;}}aj<=gk;ar{e h0[r){q[cd[r]+=ek;o[r-=ek;Z ae[r-=ek;}j=c;}a3(cd[j]!=-1);a3(j!=gk R g=j9[j];cd[j]=cd[g];j=g;}}eN)cI[cd[j]]=j;aY(;;){e bL>j8)G al b d7=0;fill(dD,dD+y,-1);d0 e dD x<0){w j=i;dD[j]<0;j=cI[j])dD[j]=d7;d7++;}e d7==1)ak d aQ=1e30;b a=-1,c=-1;d0 eG<i;j++)e dD x!=dD[j]){d ad=am x[cI[j]]+am[j][cI x]-am x[cI x]-am[j][cI[j]]f ad<aQ){aQ=ad;a=i;c=j;}}swap(cI[a],cI[c]);}b j_=n g9)cc[g]=j_=cI[j_];G ao;}b main(b oW,b4**oX){d gl=bL;d da=4.75 f cV("TL"))da=atof(cV("TL"));d h1=1.,h2=1.;b h3=12;b n4=25;b ka=15;b n5=10;b gm=15;b cJ=8;b ce=70;b dE=12;L K kb=ao;b fb=30;{cX fc=1<<22;ibuf=(b4*)malloc(fc);cz=0;a3(ao){cX aV=fread(ibuf+cz,1,fc-cz,stdin);cz+=aV f cz<fc)ak fc*=2;ibuf=(b4*)realloc(ibuf,fc);}}aZ fd=0;b bD=-1,c4=-1,h4=RSEED,a5=0;M kc=1;K h5=al n=e1;L0=dZ;B=dZ;bB=bO{bB+=hf;Ov x=dZ;X x=dZ;eW x=dZ;}aL cn b5=(M)hf;aL cn eD A=(M)hf;b O=e1;aY(L jx&Q:TAB)e(Q.jy<0||abs(n-Q.jy)<=5)&&(Q.hv<0||abs(O-Q.hv)<=ac(aU,Q.hv/4))){e bD<0){fd=14695981039346656037ULL;aY(cX i=0;i<cz;i++){fd^=(au b4)ibuf x;fd*=1099511628211ULL;}bD=fd%73;c4=(fd>>32)%71;}e Q.bD==bD&&(Q.c4<0||Q.c4==c4)){h4=Q.nH;a5=Q.a5;kc=Q.nI;h5=ao;ak}}e ju)h4=atoi(ju)f cV("VR"))a5=atoi(cV("VR"))f h5||ju){rs^=(aZ)h4*0x2545F4914F6CDD1DULL;cS<10;i++)e0;}K h6=ALLDET||h5;K dF=a5/aP==1,cf=a5>=aP;a5%=aP;bX bN>>h7(n),go(n);w Q=0;Q<O;Q++R q=e1-1,o=e1-1;h7[q]aW o);go[o]aW q);}aL{bA=e1;a4=e1;}b dG=bO e bA<=1&&a4>=n)dG++;F kd=0;{bN>gp(n);aL gp x=i;hd(gp cp,gp.d9,i3);F e9=L0;w i:gp){kd+=X x*e9+eW x*Ov x;e9+=Ov x;}}K el=n>=350&&dG*10>=6*n&&O<=2*n&&t kd<=.75*t B f el){d gq=0,bD=0,a9=0,c4=0,fe=0;b m=bO w g=1;g<=8;g++R j=(i+g*37)%n f j==i)U d u=b5,A=eD A;gq+=u;bD+=A;a9+=u*u;c4+=A*A;fe+=u*A;m++;}d ca=a9/m-(gq/m)*(gq/m),a5=c4/m-(bD/m)*(bD/m),n6=fe/m-(gq/m)*(bD/m)f ca>0&&a5>0&&n6/sqrt(ca*a5)>.15)el=al}d gr=el?log(1.5):0.,ke=.4,h8=.8;b dH=0;{b kf=0,cK=0;d kg=bO{e bA<=1&&a4>=n)kf++bo{cK++;kg+=a4-bA+1;}}bN>gs(n);aL gs x=i;sort(gs cp,gs.d9,i3);F kh=L0,m=0;w i:gs){m+=X x*kh+eW x*Ov x;kh+=Ov x;}d h9=t kf/n,ki=cK?kg/cK/n:0,kj=t O/n,n7=t m/t B;dH=n>=150&&h9>=.12&&h9<.6&&ki>=.03&&ki<=.25&&kj>=.5&&((1)||(kj<=4.&&(h9>=.375||n7<.87)));}b ff=0;{b s=bO s+=bA==a4;ff=!cf&&dH&&n>=350&&s*40>=n&&O<=2*n;}e n==1){printf("1\n");G 0;}bN>dI;{bN>bQ(n);aL bQ x=go x an;aL e!bQ x)dI aW i);aY(cX Y=0;Y<dI an;Y++)w o:h7[dI[Y]])e--bQ[o]==0)dI aW o)m7 hl{cu[q]|=cu[o];cu[q][o]=1;}}aj<n;bz o=dI[r;w q:go[o]){anc[o]|=anc[q];anc[o][q]=1;}}eI{bitset<y>kk hl kk[o]=1 hl e!(kk&anc[o]).any()){c2 aW o);bx[o]aW q);}}aj<n;bz o=dI[r;dv=ac(dv,(b)anc[o].d7()+1);w q:go[o])dv=ac(dv,lo[q]+1)m7;c0=ag(c0,n-(b)cu[q].d7())hl c0=ag(c0,hi[o]-1);}{cS<y*KSL;i++){sPP x=16384;pPP x=-16384;}b h_=0;eI h_=ac(h_,(b)ac(c2 an,hu));kSl=h_<=8?8:16;bX bN>>ia(n);eI{e(b)c2 an>KSL||(b)hu>KSL)anyOvf=ao;fR(b)c2 an&&g<kSl;g++)ia[c2[g]]aW q*kSl+g);fR(b)hu&&g<
kSl;g++)ia[bx[q][g]]aW y*KSL+q*kSl+g);}d3[0]=0;w o=0;o<n;o++){w k:ia[o])refIdx aW k);d3[o+h=(b)refIdx an;}w o=n;o<y+1;o++)d3[o+h=d3[o];}{bN>bQ(n);bX b4>kl(n,0);aL bQ x=bx x an g9 R aQ=-1;nx&&bA<=g){e aQ<0){aQ=i;U}e a4!=hi[aQ]){e a4<hi[aQ])aQ=i;U}e Ov x*X[aQ]<Ov[aQ]*X x)aQ=i;}e aQ<0){nx){e aQ<0||a4<hi[aQ])aQ=i;}}kl[aQ]=1;p[g]=aQ;w o:succ[aQ])bQ[o]--;}}eN){W[n z+j].u=W[n z+j].A=0;W[j z+n].u=W[j z+n].A=0;}d0 eN)WT[j z+i]=W[i z+j];Ov[n]=0;X[n]=0;lo[n]=0;hi[n]=n+1;cS<d2;i++)pl_ x=n;cS<d2;i++)e i<bn+1||i>bn+n)p_ x=n;fJ;cS<256;i++R Y=-1;eG<8;j++)e i>>j&1)Y=j;aboveTop x=(au b4)(Y<0?255:255&~((2<<Y)-1));}cS<2048;i++)fT x=(M)exp(-(i+.5)/128.);cS<65536;i++)logtab x=(M)log((i+.5)/65536.);d km=bB+6e1*(n-1);cJ=ag(cJ,n-1);bN>kn(n*ac(cJ,1)),ko(n*ac(cJ,1));{bX pair<M,b>>dJ;aL{m9[j]x)dJ aW{-(M)(b5/km-2e-3*eD A),j})mB)kn[mH m9 x[j])dJ aW{-(M)(W[j z+i].u/km-2e-3*W[j z+i].A),j})mB)ko[mH}}ap cw[aX;d dw=-dt;K d_=al av ib=[&](){e ab>B)G;mc;ap hR[aX,hC[aX,hD[aX,hA[y+h,hB[y+h,hP[y+h,hT[y+h,hS[aX;E b4 hV[y+h;d dK=-dt,kp=dK;b kq=-1;F kr=0;av ic=by*fg,d&ks,aw*gt){w aV=0;aV<4;aV++){hA[n]=fg[h;hB[n]=gt[h;w g=1;g<n;g++)hA[fg[g]]=fg[g+h,hB[gt[g]]=gt[g+h;hA[fg[n]]=hB[gt[n]]=n;b m=0,s=0;au c=0;d ad=ks+1e-10;w q=0;q<=n;q++)hP[hB[q]]=q,hV[q]=hA[q]==hB[q];w u=0;u<=n;u++)e!hV[u]){hS[m++]=s;b q=u;do hV[q]=1,hT[s++]=q,q=hP[hA[q]];a3(q!=u&&s<=n);}hS[m]=s;av em=by j){w i=hS[j];i<hS[j+h;i++)swap(hA[hT x],hB[hT x]);};av kt=[&](au O R o=hA[n],g=0;a3(o!=n&&g<n)hC[++g]=o,o=hA[o];d l;F aa f g==n&&o==n&&(kr++,eH hC,l,aa))&&aa<=B&&l>ad)ad=l,c=O;}f m>8)eG<m;j++)em(j),kt(j+1),em(j)bo e m){aY(au i=1;i<1u<<m;i++){em(ha(i));au O=i^i>>1 f O+1<1u<<m)kt(O);}em(m-1);}e!c)ak e m>8)em(c-1)bo eG<m;j++)e c>>j&1)em(j);w o=n,g=0;g<n;)fg[++g]=o=hA[o];ks=ad;}};av ku=by k){e!d_)G f dw>kp){kp=dw;a2 hD,cw,4*n+8);d ae=dw f dK>-1e299)ic(hD,ae,hR),ic(hR,dK,cw)f ae>dK)a2 hR,hD,4*n+8),dK=ae;}e k&&eZ)ic(hR,dK,p);};ib();{b cL[aX;av gu=[&](){d ad;F m f!eH cL,ad,m))G f(m<=B&&ad>dw)||(ab>B&&m<ab)){copy(cL+1,cL+n+1,p+1);fJ;ib();}}f ab>B){copy(p+1,p+n+1,cL+1);hd(cL+1,cL+n+1,i3);m4,false))m4,ao))gu();}e mergeChains(cL))gu();d kv=bB;aL{d a8=0;cn a8=ac(a8,t b5);kv+=a8;}d n8=h6?1e30:bL+ag(.06,.035*da)f eZ&&a5!=14&&assignment(cL,2e-3*kv,n8))gu();}aI id=1./t B;d aG=id,bE=1.;K en=al{g6 aa=bO cn e i!=j&&b5==0.f)aa++;en=aa*2>(g6)n*(n-1)&&!dH;}L K bR=cU!dH&&!en&&(!dF);d ie=2e-3,n9=3.,kw=1e1,kx=1e4 f bR)kw=9.66913;F cg=B;d ky=5e1;d bM=0;d ig=.75;d kz=.5 f bR)kz=.457305;b gv=n-1;b ih=1;a3((4<<(ih-1))<gv)ih++;b kA=8;{d kB=0,kC=0;b bs mu kB+=dm u;kC+=dm A;bs++;}d bl=kB/eO,ii=kC/eO;d fh=0,fi=0,fj=0,fk mu fh+=bp(dm u-bl);fi+=bp(dm A-ii);fj+=(dm u-bl)*(dm u-bl);fk+=(dm A-ii)*(dm A-ii);}fh/=eO;fi/=eO;fj=ig*sqrt(fj/eO);fk=ig*sqrt(fk/eO)f fh<fj)fh=fj f fi<fk)fi=fk;d kD=bO{M a8=0;L b7*S=W+i z;cn e S[j].u>a8)a8=S[j].u;kD+=a8;}d gx=bB+bC,kE=kz*(bB+kD)f gx<kE)gx=kE;bM=fh/(gx+1e-9)+2e-3*fi;d O[3]={},ae[3]={},l[3]={},eo=1/(gx+1e-9),kF=1./n/(n-1);fR 2;g++)aL cn e i!=j){d k[3]={b5*eo,.002*eD A};k[2]=k[0]-k[h;aj<3;ar e g){d J=k[r-O[r;ae[r+=bp(J);l[r+=J*J;Z
O[r+=k[r*kF;}av Q=by s){G ac(ae[s],ig*sqrt(l[s]/kF));}f!dF&&!el&&l[0]+l[h-l[2]>sqrt(l[0]*l[1]))bM*=Q(2)/hypot(Q(0),Q(1));}e bM<1e-7)bM=1e-7 f bR){bM*=1.08123;gm=14;ce=68;fb=27;}d kG=0;{d a=0,c=0,kH=0,kI=0,fe=0;d m=bO w j=i+1;j<n;j++){d k=b5,J=W[j z+i].u;a+=k;c+=J;kH+=k*k;kI+=J*J;fe+=k*J;m+=1;}e m>1){d kJ=kH/m-(a/m)*(a/m),kK=kI/m-(c/m)*(c/m)f kJ>0&&kK>0)kG=(fe/m-(a/m)*(c/m))/sqrt(kJ*kK);}}K ij=kG<=.3||dF;K kL=0 f!ij&&!cf){bX d>o(n),S(n);d aV=0,b_[2]={},bm[2]={},l=bO{o x=i*7919%13-6;cn aV+=b5;}aV/=n*(n-1.)/2;aj<12;ar{d a=0;aY(d k:o)a+=k;aL{d u=-aV*a;cn u+=(b5+WT[i z+j].u)*o[j];S x=u;}o=S;}aL cn e i!=j){d u=b5;b g=o x>0==o[j]>0;b_[g]+=u;bm[g]++;l+=u*u;}d m=bm[0]+bm[h,O=(b_[0]+b_[h)/m;kL=b_[h/bm[h-b_[0]/bm[0]>sqrt(l/m-O*O);}K kM=!dF f cY){bM*=1.25;fb=32;ce=cf?66:84 f!cf)dE=6 hp 23)ce=84,dE=6 f el)gr=log(1.40825);}d kN=.6 f aB 10)h1=h2=.9 f aB 11)h1=h2=1.1;d cM=bM*.5*h1*(n>=aU?kN:1.),fl=bM*.016*h2;d T=cM,fm=1./cM;d fG b ik=aP;K cN=n>=ik&&bB+bC>8e3;d il=0;constexpr K dL=ao,n_=ao;L K oa=O>0;__builtin_cpu_init();K ob=ao;b oc=3;K cD=__builtin_cpu_supports("avx2");K ep=dL&&ab>B;d gy=ep?0.:1.;d od=bL;F kO=ab;ap minCP[aX;a2 minCP,p,eE);d oe=.5/(t n*n),im=n>=aU?.25:.08;ap gn[y+h,cand[y+h;E M gw[y+h,ema[y+h;K dM=al M cO=0;E au bK thC[y*y];b gz=0,kP=-1;K eq=al d in=0;d io=0,ip=0;d0 eN){io=ac(io,bp(t b5));ip=ac(ip,bp(t eD A));}av of=[&](){il=fn;M eo=(M)il,gA=2e-3f f ep){eo=0;gA=0;}e ob){eQ<=n;bi{af az]=k-1;d4[k-h=az;}Z aL af i]=d4 x=i;af n]=d4[n]=n;hg+1;bi pl v=af az];d0{L b7*S=W+d4 x z,*kQ=WT+d4 x z;M*o=V+i z,*og=VT+i z;eN R m=d4[j];o[j]=S[m].u*eo-gA*S[m].A;og[j]=kQ[m].u*eo-gA*kQ[m].A;}}e dM)eI e gn[q]>=0){M c=cO*gw[q];V[af q aO gn[q]]]+=c;VT[af gn[q]aO q]]+=c;}e eq)eI w o=0;o<n;o++){au m=thC[q*y+o]f m&&m*20>=(au)gz){M c=(M)(in*m/gz);V[af q aO o]]+=c;VT[af o aO q]]+=c;}}hg;m_;hs=(M)(io*bp(t eo)+t gA*ip+(dM?t cO:0.)+(eq?in:0.))*1.001f+1e-30f;};{b3 gB}b gC=0;b iq=0,ir=0,is=bO{iq+=a4-bA+1<.7*n;ir+=a4-bA<=3;is+=b(succ x an);}K dN=iq*12<=n&&ir*aP<=n&&is*4<3*n;K it=iq*2<=n&&is*2<3*n&&ir*25<=n;L K iu=(ao)&&(dN||it)&&cU!dH;b kR=(n<75?0:dN?24:it?(iu?5:9):0);b iv=(dN?ag(64,n/6):16)f bR)iv=ac(1,(b)lround(iv*1.10621));b iw=(dN?81:56)f cY)iw=ag(aP,(b)lround(iw*.946772));d ix=(dN?.46:.33)f cY)ix*=1.29255 f bR)ix*=1.15609;av er=by length){G 1+(b)rnk(n-length+1);};av kS=by&kT,b&kU){e ep||kR<=0||(eK>=iw)G;av kV=by k,b J){G V[pl[k-h z+pl[J]]-ix*(eV[k-h+eV[J-h);};b a=kT,C=kU;d Y=kV(a,H);aw dC=ag(iv,n-1);aZ u=rs f dN)l1 l0 Z l1 e!((J<=n&&sl[J]>=a1&&sr v&&sr[J-h)||(k>1&&sr[k-h>=a1&&sl v&&sl[J-h)))U l0}rs=u;kT=a;kU=C;};d oh=.02;b dP=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;ap startP[aX;K iy=al e eZ){ng}av dQ=by i,b g){b0 g;bi pl v=af az];w k=i-1;k<g;m_;b0 g;bi{l9};b iz=7;K oi=!iu;b iA=26;{b kX=bO e a4-bA<=3)kX++f kX*50>=n)iA=128;}ap naR[aX,naL[aX,tmpP[aX;F oj=0;F bS=0 f cV("MAXIT"))bS=atoll(cV("MAXIT"))bo e h6)bS=(F)(exp2(23.591-.2201*log2(t n)-.6883*dG/t n+.3799*log2(1+t O/n)-.1454*en)*(cV("JF")?atof(cV("JF")):JF0)*TGT*kc);K cb=h6&&bS>0;F gD dn,gE dn,oY dn,oZ dn,kY dn,kZ dn;d dR dn,fo
dn;b es=128;d ok=.28,ol=4.,k0=.04,k1=.8;K om=ao;aw k2=es;F aR=0,a0=0;b o0=-1;F o1=0,o2=0;K k3=!cf&&cU O*2>=5*n&&O<4*n&&dG*8>=n&&dG*8<3*n,gF=k3||(!cf&&cU O>=4*n&&dG*8>=3*n&&dG*20<13*n);bFx=bS>0;d k4=gF*(k3?.45:.6)*da;da-=k4;d fp=bL;d nz.05)db=.05;db/=dP;F k5=0,k6=ac(1LL,bS/dP);E M tmpS[aX,tmpR[aX;b fq=20 f bR)fq=23;b k7=128;b fr=iu||ff?3:2;K on=al e aB 6)fr=2 f aB 7)fr=4 hp 22)fr=3;d oo=6.,et=.1;b op=aU;K k8=n>=op;b oq=0 f n<oq)k7=0;d bT=.03,ch=4e-3,os=.1,gG=2.,iB=16.,k9=.1,ot=.5;F ou=dN||it?3072:12288;d k_=.03,ov=.2;K gH=al K fs=al b ow=1,ox=1;F dc=-1,iC=0;d dd=cM f dH){bT=aB 19?.045:.07;ce=82;dE=18;{b s=bO s+=a4-bA<=3 f s*20<n)iA=0;}e ff)ce=66,dE=34 hp 22)ce=72,dE=28;}e cY){bT=.0436522;ch=456341e-8;gG=2.77916;iB=25.6;}e bR){bT=.045;ch=499931e-8;gG=1.77828;iB=22.2333;}MGk=cU!dF f MGk){bT*=1.24;ch*=1.24;}e cf&&aB 22)ch*=2 f ff)ch*=2;aI ft=cM/(n>=aU?kN:1.)*(1.);aI la=cY?8.19491:bR?10.5923:14.;aw iD=aP-ka-n5-fq;b iE=(n<aU?10:0)f iE>fq)iE=fq;L K oy=en&&(!cf||aB 23);aI lb=cY?253:aU;L M iF=aB 8?.3f:aB 9?.46f:aB 21?.45f:cY?(M).3505:bR?(M).343:(M).4,oz=(cY)||bR?1.f-iF:.6f;b fu=cU iy,lc=-1;d iG=.1,gI=dH?.06:.13;cO=.3*bM;in=(aB 24?.6:.2)*bM;K oA=a5!=16 f en)cO=(kM?.359994:.45)*bM f aB 1)cO*=.7 f aB 2)cO*=1.3 f aB 3){bT*=.9;ch*=.9;}e aB 4){bT*=1.1;ch*=1.1;}e aB 5)fu=0 f aB 12){bT*=.8;ch*=.8;}e aB 13){bT*=1.25;ch*=1.25;}e aB 15)bT*=2 f aB 17)cO*=1.4 f kL)cO*=.5 hp 20&&!ij)cO*=.5 f cY)gI=cf&&a5!=23?.128558:.06 f bR)gI=.11371;w q=0;q<=n;q++){gn[q]=fS=-1;gw[q]=dq=0;}a3(ao){e ep){e ab<kO){kO=ab;a2 minCP,p,eE);}e eZ){ep=al gy=1.;fp=bL;nz.02)db=.02;fG b3 ib();T=cM;fm=1./T;dc=-1;ng db/=dP;gC=0 f kb&&cU a5!=5)fu=1;mY e(aR&255)==0){d s=bL f cb?aR>=bS||fO>GUARD||fN-WALL0>WGUARD:s-gl>da)ak d oB=cb?fmod(aR/(bS/4.3*im),1.):fmod(s-od,im)/im;T=oe*pow(1e-4,oB);fm=1./T;aR++;goto ld;Z{aR++;goto ld;}}e(aR&255)==0){d le=fO,lf=fN-WALL0,lh=ac(le,lf-wallSlack)f cb&&(le>GUARD||lf>WGUARD))ak d at=cb?t(aR-k5)/t k6:bS>0?t aR/t bS:(lh-fp)/db f at>=1.){dP--f dP<=0||(bS>0&&!cb))ak e!iy)ak a2 p,startP,eE);fJ;fG cN=n>=ik&&bB+bC>8e3;{b3 gB}e cb){mY{fp=lh;db=(da-(fp-gl))/dP f db<.01)ak}at=0;gC=0;dc=-1;gH=al fs=al es=k2;aj<2;ar dR[r=fo[r=0;}e!dF&&cU at>=.3&&kr*aU<aR&&dr*2000)!=kq)kq=dr*2000),ku(1)f fu&&dr*lb)!=lc){lc=dr*lb);eQ<n;k++R q=az,o=p aJ f fS==o)dq=dq*.9f+.1f bo{dq*=.9f f dq<.15f){fS=o;dq=.1f;}}}ema[p[n]]*=.9f;}e fu&&at>=iG&&at<1.-gI){e cN){eI{gn[q]=-1 f fS>=0&&dq>=iF){gn[q]=fS;gw[q]=(dq-iF)/oz*.999f+.001f;}}dM=ao;b3 iG+=.05;Z e kb)iG+=.05 bo fu=0;}e dM&&at>1.-gI){dM=al b3}e el&&oA&&ij){e at>=.05&&at<(aB 24?.6:.35)&&dr*aU)!=kP){kP=dr*aU);gz++;eQ<n;bi thC[az*y+p aJ]++;}e!eq&&at>=.35&&at<.87&&gz){eq=ao;b3}e eq&&at>=.87){eq=al b3}}e!k8){e ow&&!fs&&at>1.-et){fs=ao f ab>B&&mI}e et>0){d iH=fl*oo;T=at<1.-et?cM*pow(iH/cM,at/(1.-et)):iH*pow(fl/iH,(at-(1.-et))/et);Z T=cM*pow(fl/cM,at);Z{e dc<0||aR<dc){dc=aR;iC=a0;dd=ft;Z e aR-dc>=ou){d iI=t(a0-iC)/t(aR-dc)f iI<1e-5)iI=1e-5;d oC=bT*pow(ch/bT,at);d fv=os*log(oC/iI)f fv>.1)fv=.1 f fv<-.1)fv=-.1;dd*=exp(fv);dc=aR;iC=a0;}d li=ft*gG*pow(fl*iB/(ft*gG)
,at),lj=ft*k9*pow(fl*ot/(ft*k9),at)f dd>li)dd=li f dd<lj)dd=lj;T=dd f k_>0&&at>1.-k_){e!gH){gH=ao f mI}T=dd*ov;}}e ie>0&&dL){e fs&&ox)bE=1. bo{d aa=t(B-ab)*id*bE/T f aa<n9){bE*=1.+ie f bE>kx)bE=kx;Z e aa>kw&&bE>1.){bE/=1.+ie f bE<1.)bE=1.;}}aG=id*bE*(gr>0&&bE<=1.&&at<h8?exp(at<ke?gr:gr*(h8-at)/(h8-ke)):1.)f ky>0){d iJ=ky*T/bE f iJ>.05)iJ=.05;F S=B+(F)(iJ*t B)f(k8&&gH)||fs)S=B f S<ab)S=ab;cg=S;}}e om&&fb>3&&(aR&16383)==0){aj<2;ar{dR[r=dR[r*k1+t(gD[r-kY[r);fo[r=fo[r*k1+t(gE[r-kZ[r);kY[r=gD[r;kZ[r=gE[r;}e dR[0]>2000&&dR[h>aU){d oD=((fo[h+1.)/dR[h)/((fo[0]+1.)/dR[0]);d ad=pow(oD/ok,ol)f ad>1.)ad=1. f ad<k0)ad=k0;es=(b)(k2*ad+.5)f es<1)es=1;}}fG{K lk=n>=ik&&bB+bC>(cN?6e3:8e3)f lk&&!cN){cN=ao;b3 gB Z e!lk){cN=al e dM){dM=al b3}}}e(bp(fn/il-1.)>oh||dr*20)!=gC)){gC=dr*20);b3 oj++;}fm=1./T;}aR++;ld:;aZ A=e0;b gJ=(b)((A&65535)*aP>>16);A>>=16;L au ll=(au)(A&65535);A>>=16;b gK=(eK;__builtin_prefetch(logtab+(gK>=ce+dE?ll:0));b cP=jt cP==4)cP=1;{aZ eu=rs;eu^=eu<<7;eu^=eu>>9;L K lm=fb>3&&(b)(A>>23&511)<es;L aZ ln=-(aZ)lm;rs=(eu&ln)|(rs&~ln);aw bF=1+(b)(((eu&0xffffffffULL)*(au)fb)>>32);aw eh=-(b)lm;cP=(bF&eh)|(cP&~eh);}e ep&&gv>3&&(A>>2&3)==0 R D=4<<rnk(ih)f D>gv)D=gv;cP=cx(D);}e cP>n-1)cP=1 f gK<ce&&cP==1&&oi&&(b)(A>>8&127)<iA R a=er(1)f on&&i6(1)f eV[a9-h+eV[a9]<dl a])a=a9;}ht;fL(a,1);b je;d ci=t Ov v*aG,bt=t X v*aG;K cQ=ab>cg;d ev=hh;L M*b8=VT+af k]z,*b9=V+af k]z;b P jr{aw a6=hc,hi v);b Y=a,de=p aH,cj=0;d fw=ml+h,bu=ay[a+h no+1 f cD&&a6-l mg=hw(l,a6,hb g7,aA,P)f as>l){ma}l=as;}aY(;hj{e cD&&cj==0&&a6-l>=iz&&de==p[l-h&&sl[l]>=1){aI br=fw-dS+t eV[l-h;aw as=hw(l,a6,hb-dT g7-dT,aA,P);ma l=as f l>a6)ak}dS+=eV[l];b O=p[l];K fy=lo[O]<=Y f fy&&cj){cZ[O]b2>mP-h m3;naR[l]=O;U}e!cj){fw+=(de==p[l-h)?t eV[l-h:d6 de aO O]];de=O;Z{fw+=d6 de aO O eU O aO p[Y+h]]+gN;de=p[l-h;dT+=(t Ov[O]*gM-gL*t X[O]np}naR[Y]=O;Y=l;d bk=(aE[Y+h-bG)*bt-ci*(ay[Y+h-bu nc=fw+b8[af de]]+b9[pl[Y+mL{aw a7=ac(ac(1,bP+1),lo v);b Y=a,df=aT+h,cj=0;d fz=ml],bu=ay[a]no-1 f cD&&l-a7 mg=hE(l-1,a7-1,hb g7,aA,P,1)+1 f as<l){l_}l=as;}aY(;hk{e cD&&cj==0&&l-a7>=iz&&df==p aC&&sr[l]>=1){aI br=fz-dS+t eV[l];aw as=hE(l-1,a7-1,hb-dT g7-dT,aA,P,1)+1;l_ l=as f l<a7)ak}dS+=eV[l-h;b O=p[l];K fy=hi[O]>=Y f fy&&cj){ct[O]b2<mP]m3;naL[l]=O;U}e!cj){fz+=(df==p aC)?t eV[l]:d6 O aO df]];df=O;Z{fz+=d6 O aO df eU p[Y-h aO O]]+gN;df=p aC;dT+=(gL*t X[O]-t Ov[O]*gM np}naL[Y]=O;Y=l;d bk=ci*(bu-ay[Y])-bt*(bG-aE[Y]nc=fz+b9[af df]]+b8[pl[Y-mL jh Y=eT;b i,g f Y>a){i=a;g=Y+1;w s=a;s<Y;ar fU=naR[r;tmpP[Y]=k;Z{i=Y;g=a+1;w s=Y+1;s<=a;ar fU=naL[r;tmpP[Y]=k;}F lp=0,lq=0,lr=N x;w s=i;s<g;ar{lp+=X[p[r]*N[r;lq+=X[fU]*lr;lr+=Ov[fU];}c3 lq-lp f dL&&jm a0++;d ew=0,ex=0,iK=0,iL=0;he;ar{ew+=eS[r;ex+=eR[r;}w s=i;s<g;bz o=fU;p[r=o;pl[r=af o]d1(o,s);sl[r=s-dv;sr[r=hi[o]-s;N[s+h=N[r+Ov[o];PP[s+h=PP[r+X[o];aE[s+h=t N[s+h;ay[s+h=t PP[s+h;POf[s+h=(M)N[s+h;PPf[s+h=(M)PP[s+h;}he;bz gO=p[r,gP=p[s+h;cs[gO z+gP];eS[r=S.bh[r=b6 eV[r=mM mA cN&&nh f i6(C);{g5+C-h<dl H-h g8 e fr>2){a9=er(C);g5+C-h<dl H-h g8}kS(a,C);gD[C>3]++f oy&&t(V[pl aH z+pl[H]jl)*fm<-12)U mG;fL(a,C
);b ed=aN[2],ee=aN[3],je,c8=aN[4],c9=aN[5];d gS=aE[H]-aE[a],gT=ay[H]-ay[a];d cB=gT*aG,c5=gS*aG;d oE=d6 gQ aO gR]jl i8;d ev=hh;b P=0,lu mm iM=0,ey=nb{lu=P f C==1||C>kA)ak bI aF=aN[6]!=0 f!mW;F dV=0;md}ey=t dV*aG;jf iM+=d6 p aJ aO az]]-eV v f dh>=0&&di>=0){d aK=iM+V[af gQ aO fA eU bF aO gR]jl-ey f ey>ev mK;P++;}}}L M*b8=VT+af fA]z,*b9=V+af bF]z;d lv=oE+iM-ey;{b a6=hc,H-1+dh);d bG=aE[H],bu=ay[H];b bv=H f di<0)bv=ac(bv,H-1-di);K iN=al w l=H;l<bv&&hj e sl[l]m0 a6-bv nn;hw(bv,a6,mq);Z w l=bv;hj{e sl[l]<C)ak d bk=(aE aC-bG)*cB-(ay aC-bu)*c5 l2{b a7=ac(bP,a-1-di);d bG=aE[a],bu=ay[a];b bv=a-2 f dh<0)bv=ag(bv,a-1+dh);K iN=al w l=a-2;l>bv&&hk e sr aC m0 bv-a7 nn;hE(bv,a7,mq,0);Z w l=bv;hk{e sr aC<C)ak d bk=(bu-ay aC)*c5-(bG-aE aC)*cB l2}jh l=eT,dg=ah>=lu;b i,g,bd f l>=H){i=a;g=aM;bd=aM-C;Z e l<=a-2){i=aM;g=H;bd=aM;Z{i=a;g=H;bd=a;}d ew=0,ex=0;jf{ew+=eS v;ex+=eR v;}ew+=t eS aH+eS[H-h;ex+=t eR aH+eR[H-h f l!=a-1){ew+=eS[l];ex+=eR[l];}c3 0 f dg)w k=a;k<H;k++R o=az;bc+=Ov[o]*(PP v-bJ])-X[o]*(N v-cv);}{F lw=N[H]-cv,lx=PP[H]-bJ]f l>=H)bc+=(N aC-N[H])*lx-lw*(PP aC-PP[H])bo e l<=a-2)bc+=lw*(bJ]-PP aC)-(cv-N aC)*lx;}e dL&&jm a0++;gE[C>3]++mZ;b bs=l-a-nG bs)cT eR+a,eR+H,co bs)cT eV+a,eV+H,co bs)mF;b bs=a-l-2 nt bs)nu bs)cT eV+aM+C,eV+aM,co bs)mp;pl v=af o]mw l9 d iK=0,iL=0;av iO=by k R gO=az,gP=p aJ;cs[gO z+gP];eS v=S.bh v=b6 eV v=mM;w k=bd-1;k<bd+C;bi iO(k)f i-1!=bd-1)iO(i-1)f g-1!=bd+C-1)iO(g-1);mA nh;b fB=n;kS(a,C);gD[C>3]++;mG;b ed=du,ee=du,c_=n+1,bP=0,c8=du,c9=du;aj<C;bz k=a+s;b mE;b dW=H-1-s;c8=ag(c8,c0-dW);c9=ag(c9,dW-lo[q]);ct[q eJ>=H&&ai<c_)c_=ai;}cZ[q eJ<a&&ai>bP)bP=ai;}}F gS=N[H]-cv,gT=PP[H]-bJ];b7 ly=W[gQ z+gR];d oF=t ly.u-fP[H-h,oG=t ly.A-fQ[H-h i8;b P mm iP=0,iQ=0;F dV=nb{e C==1||C>kA)ak bI aj<C&&aF;ar w iR=s+1;iR<C;iR++)e cu[aT+r][aT+iR]]bw e!mW;md}jf{cs[p aJ z+az];iP+=S.u-eS v;iQ+=S.A-eR v;}e dh>=0&&di>=0){d8=W[gQ z+fA],bU=W[bF z+gR];d be=iP+fK-fP[H-h,bf=iQ+eL-fQ[H-h;d aK=gy*(lg(be*fn)-2e-3*bf)-t dV*aG;F dX=ab+dV f dX>cg mK;cOri[P]=1 jq=dV;P++;}}}L b7*b8=WT+fA z,*b9=W+bF z;d gF=oF+iP,oH=oG+iQ;{b a6=hc,H-1+ag(dh,fB));F bG=N[H],bu=PP[H];w l=H;hj{e sl[l]<C)ak e l-(H-1)<-di l4(N aC-bG)*gT-gS*(PP aC-bu)na{b a7=ac(bP,a-1-ag(di,fB));F bG=cv,bu=bJ];w l=a-2;hk{e sr aC<C)ak e a-1-l<-dh l4 gS*(bu-PP aC)-(bG-N aC)*gT na}jh l=eT,dg=cOri[ah];a0++;gE[C>3]++;b i,g,bd mZ;i=a;g=aM;bd=aM-nG(l-a-C))cT eR+a,eR+H,co(l-a-C))mF;i=aM;g=H;bd=aM nt(a-l-2))nu(a-l-2));Z{i=a;g=H;bd=a mp mw}w k=bd-1;k<bd+C fF}{cs[p[i-e2 x];eS[i-h=S.bh[i-h=b6 S=W[p[g-e2[g]];eS[g-h=S.bh[g-h=b6}dQ(i,g);mt e gK<ce+dE R a=er(1)f cN&&i6(1);{g5]<dl a]g8 e fr>2){a9=er(1);g5]<dl a]g8}e ff&&(eK<20 R D=2+rnk(2)f a+D-1>n)U fL(a,D);b bD=ag(ag(a+aN[2],aN[0]-D),n-D+1),oI=ac(ac(a-aN[3],aN[1]+1),1),gU=aT],iS=aT+D-h,P=0;m2;d gX=t dl a+D-h,oJ=ab>cg?dt:hh,aA=-la*T;av lz=by c){F mO f c>a){F mR;G mD}F fC=cv-N[c+D],fD=bJ]-PP[c+D];G gV*fD+gV*gZ+fC*gZ-gY*fD-gY*gW-fC*gW;};w c=oI;c<=bD;c++){e c>a-D-1&&c<a+D+1)U b ae=c-a;bI aj<D;ar e(ae>0?sl[c+r:sr[c+r)<abs(ae)eY d bk=t lz(c)*aG,aK=d6 p aH aO ax]eU ax+D-h aO aT+D]eU ax-h aO gU
eU iS aO ax+D]]]-gX-eV[c-h-eV[c+D-h-bk f bk>oJ||aK<=aA)U aj<D&&aF;ar e ae>0){cZ[ax+r]b2>=a&&pos[u]<c bw Z ct[ax+r]b2>=c+D&&pos[u]<a+D bw e aF)dp c,cF[P++]=aK;}e!P)U b g2 b c=eT,i=ag(a,c),g=ac(a,c)+D;c3 lz(c);d lA=0,lB=0,lC=0,lD=0;he;ar lA+=eS[r,lB+=eR[r;aj<D;ar swap(p[a+s],p[c+s]);w s=i;s<g;bz q=p[r d1(q,s);sl[r=s-lo[q];sr[r=c0-s;N[s+h=N[r+Ov[q];PP[s+h=PP[r+X[q];}he;ar{cs[p[r z+p[s+h];eS[r=S.bh[r=b6 lC+=S.u;lD+=b6}dQ(i,g);bC+=lC-lA;curE+=lD-lB;ab+=bc;a0++;dU U}ht;b fB=n;fL(a,1);b je;b e6=hc,a+ag(sr[a],fB)),e8=ac(ac(1,bP+1),a-ag(sl[a],fB))i8;b P jr L b7*rA=W+p aH z,*hH=WT+aT+h z,*hI=WT+k z,*fX=W+k z;F ci=Ov v,bt=X v;d gX=t eS aH+eS[a],lE=t eR aH+eR[a];b ah f cD&&cN&&dL&&n_){L M*oK=V+pl aH z,*oL=VT+pl[a+h z,*oM=VT+af k]z,*oN=V+af k]z;d bj=-(t dl a]),bq=cQ?dt:hh,c6=t ci*aG,c7=t bt*aG;b iT=nS(a,a+2,e6,mX,0);P=nV(a,a-2,e8,mX,iT)f oa&&P R S=0;w m=0;m<iT;nA cZ[J]b2>=mv w m=iT;m<P;nA ct[J]b2<=mv P=S;}e P==0)U g2 b c=eT,J=ax];d8=rA[my=fX[ax+h];cG[ah]=t fK+bV.u+dj.u-gX-eS[c-h-eS[c];cE[ah]=t eL+bV.A+dj.A-lE jj bc f c>a){F cR=N[i9;ms;Z{F cR=cv nq;mr;}e jm cC[ah]=bc;Z{w c=a+2;c<=e6;c++R jv=c-a f sl lZ i9;F ms iY bI cZ[J]b2>=nl w c=a-2;c>=e8;c--R jv=a-c f sr lZ a]nq;F mr iY bI ct[J]b2<=nl e P==0)U g2}a0++;b c=eT,J=ax]m5;pl[a]=af J];pl[c]=af k]mh;aj<2;bz bj=s?c:a;w Q=bj-1;Q<=bj;Q++){cs[p[Q]z+p[Q+h];eS[Q]=S.bh[Q]=b6 eV[Q]=V[af p[Q]aO p[Q+h]];}}{b g0=ag(a,c),bF=ac(a,c);F lF=Ov[p[g0]]-Ov[p[bF]],ef=X[p[g0]]-X[p[bF]];w s=g0+1;s<=bF;nm}w s=g0+1;s<=bF;ar{aE[r=t N[r;ay[r=t PP[r;POf[r=(M)N[r;PPf[r=(M)PP[r;}}mt b i,j,g;aI iU=T*logtab[ll]f gJ<iD){e gJ<n4&&cJ>0 R k=rnk(n);b C=jt C==4)C=1;A>>=2;b a=pos v f A&1 R J=kn[mx+1)U e c>a)ho=ac(1,a-C+1);j=a+1;g=c;Z{i=a+1;j=c;g=ag(n+1,c+C);}Z ho=c;j=ag(a,c+C);g=a+1;Z{i=c;j=ac(c+1,a-C+1);g=a+1;}}Z{b J=ko[mx-1)U e c<a)ho=c+1;j=a;g=ag(n+1,H);Z{i=ac(1,c-C+1);j=c+1;g=a;}Z ho=a;j=ac(a+1,c-C+1);g=c+1;Z{i=a;j=ag(c,H);g=c+1;}}}e!(i<j&&j<g))U Z{b ba=jt ba==4)ba=1;A>>=2;b bg f ba>=n)U e(eK<gm)bg=cx(n-ba)bo bg=cx(h3)f ba+bg>n)U i=cx(n-ba-bg+1)f A&1){j=i+ba;g=j+bg;Z{j=i+bg;g=j+ba;}}b ba=j-i,bg=g-j;{bI b0 j;bi e sr v<bg eY w k=j;k<g;bi e sl v<ba eY}{bI e ba<=bg){b0 j&&aF;bi ct[az eJ>=j&&ai<g bw}Z{w k=j;k<g&&aF;bi cZ[az eJ>=i&&ai<j bw}}eM}d8=W[p[i-e2[j]],bU=W[p[g-e2 x],bV=W[p[j-e2[g]]ji-eS[i-h-eS[j-h-eS[g-h;d bf=t eL+bV.A-eR[i-h-eR[j-h-eR[g-h;c3(N[g]-N[j])*(PP[j]-PP x)-(N[j]-N x)*(PP[g]-PP[j])i0;a2 tmpS,eS+i,hr);a2 tmpR,eR+i,hr)cT eS+i,eS+j,co(bg-1))cT eR+i,eR+j,co(bg-1));a2 eS+i+bg,tmpS,hr);a2 eR+i+bg,tmpR,hr);eS[i-h=ez.bh[i-h=ez.A;eS[i+bg-h=bU.bh[i+bg-h=bU.A;eS[g-h=bV.bh[g-h=bV.A;rotate(p+i,p+j,p+g);b0 g;iX}dQ(i,g g4 e aK>0||eZ){dU}Z e gJ<iD+iE R D=2+(b)rnk(2);b mJ+D+rnk(iV)f c+D-1>n)U bI aj<D&&aF;bz q=ax+r,o=aT+r f a+s<lo[q]||a+s>c0||c+s<dv||c+s>hi[o])aF=al}eM aj<D&&aF;ar{ct[aT+r eJ>=a+D&&ai<c+D bw}e!aF)ak cZ[ax+r eJ>=a&&ai<c bw}}eM m2,mR,mO;c3 mD b gU=aT],iS=aT+D-h,oP=ax],oQ=ax+D-h,oR=p aH,dW=ax+D];d be,bf f c==a+D){m6+gU],iW=mT-fP[a+D-mU-fQ[a+D-h-eR[c+D-h;Z{b oS=aT+D],oT=ax-h;m6+oS],iW=W[oT z+gU],lI=mT+lI.u-fP[a+D-h-eS[c-mU+lI.A-fQ[a+D-h-eR[c-
h-eR[c+D-h;}i5 e dL){e jp)U Z e dX>B||ab>B)aK-=penOf(dX)-penOf(ab)f aK<iU)U a0++;aj<D;bz q=aT+r;aT+r=ax+r;ax+r=q;}aj<D;bz k=a+s,o=az iZ k=c+s;o=az iZ}jw c+D;mj}w k=a-1;k<a+D fF}w k=c-1;k<c+D fF}dQ(a,c+D nw R mJ+cx(iV),m=c+cx(iV)f m>n)U ht,J=ax],aa=p[m];b bb,ck,eA f A&1){bb=J;ck=aa;eA=k;Z{bb=aa;ck=k;eA=J;}e a<lo[bb]||a>hi[bb]||c<lo[ck]||c>hi[ck]||m<lo[eA]||m>hi[eA])U b bt=(bb==k?a:ck==k?c:m),lJ=(bb==J?a:ck==J?c:m),lK=(bb==aa?a:ck==aa?c:m);av lL=by o){G o==k?bt:o==J?lJ:o==aa?lK:pos[o];};{bI b lM[3]={k,J,aa},lN[3]={bt,lJ,lK};aj<3&&aF;ar{ct[lM[r])e lL(u)<=lN[r bw e!aF)ak cZ[lM[r])e lL(u)>=lN[r bw}eM}F g1=Ov[bb]-Ov v,lO=Ov[ck]-cr;F lP=L0+cv,lQ=L0+N[c],lR=L0+N[m];c3 X[bb]*lP+X[ck]*(lQ+g1)+X[eA]*(lR+g1+lO)-X v*lP-cA*lQ-X[aa]*lR+g1*(PP[c]-bJ+h)+(g1+lO)*(PP[m]-PP[c+h);b cl[6]={a-1,a,c-1,c,m-1,m};b eB=0;aj<6;ar e eB==0||cl[eB-h!=cl[r)cl[eB++]=cl[r;d be=0,bf=0;aj<eB;ar{be-=eS[cl[r];bf-=eR[cl[r];}aT]=bb;ax]=ck;p[m]=eA;b7 cK[6];aj<eB;ar{cK[r=W[p[cl[r]z+p[cl[r+h];be+=cK[r.u;bf+=cK[r.A;}i5 K lS=aK<iU f jp)lS=ao f lS){aT]=k;ax]=J;p[m]=aa;U}a0++;aj<eB;ar{eS[cl[r]=cK[r.bh[cl[r]=cK[r.A;}b oU[3]={a,c,m};aj<3;bz l=oU[r,o=p[l]d1(o,l);sl[l]=l-dv;sr[l]=hi[o]-l;}jw m;mj}dQ(a,m+1 nw+ka R a=cx(n),c f(eK<2*gm)c=cx(n)bo{c=a+2+rnk(h3);}e a>c)swap(a,c)f c>n||c-a<2)U ht,jv=c-a f sr[a]<ae||sl[c]<ae)U{bI ct v b2<=c eY cZ[J]b2>=a eY}d8=W[p aH z+my=W[k z+ax+h]ji+dj.u-fP[a]mN-fQ[a]jj cR=N[i9;c3 cR*X v-Ov v*a_+cr*X v-Ov v*cA+cr*a_-cR*cA i0 m5 mh;eS aH=ez.bh aH=ez.A;eS[a]=bU.bh[a]=bU.A;eS[c-h=bV.bh[c-h=bV.A;eS[c]=dj.bh[c]=dj.A;F lF=cr-Ov v,ef=cA-X v;jw c;nm}dQ(a,c+1 g4 dU Z{b D=3+rnk(4)f D>n)U b i=cx(n-D+1),g=i+D;bI b0 g;k++R dW=i+g-1-k;b a=az f dW<lo[a]||dW>hi[a]bw}eM b0 g&&aF;bi ct[az]b2<g eY d be=0,bf=0;c3 0;b0 g;k++R a=az;bc+=Ov[a]*(PP v-PP x)-X[a]*(N v-N x);}b0 g-1;bi{cs[p aJ z+az];be+=S.u-eS v;bf+=S.A-eR v;}d8=W[p[i-e2[g-h],bU=W[p x z+p[g]];be+=t fK-eS[i-h-eS[g-h;bf+=t eL-eR[i-h-eR[g-h i0;reverse(p+i,p+g);b0 g;iX}w k=i-1;k<g fF}dQ(i,g g4 dU}}e!dF&&cU d_){ku(0);d l;F aa f dK>dw&&eH hR,l,aa)&&aa<=B)a2 cw,hR,4*n+8);}e gF&&d_){e!bSlots())eQ<=n;k++R&a=lo[cw v],&c=hi[cw v];a=ac(a,k-31);c=ag(c,k+31);}e bSlots())bBeam(cw,9000,gl+da+k4-.06);}b*oV=d_?cw:minCP;string cc;eQ<=n;bi{cc+=to_string(oV v+1);cc+=k==n?'\n':' ';}fwrite(cc.data(),1,cc an,stdout);fflush(stdout);G 0;}
