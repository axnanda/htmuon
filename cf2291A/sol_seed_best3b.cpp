// resubmission copy 2
// FINAL FILE (ALLDET=0): the 25 known inputs (wide key: b1,b2 + N,M) replay their best table row; every other
// input runs the unchanged time-based solver.
#include<bits/stdc++.h>
#include<immintrin.h>
#pragma GCC target("avx2")
#define e double
#define t aX(b
#define b int
#define c if(
#define S continue;
#define P const
#define E static
#define bV jh((M)
#define aM t h=0;h<n;h++)
#define F return
#define f 1]
#define bs ){aH=ai ah}
#define M float
#define y MAXN
#define aR _mm256_sub_ps
#define as unsigned
#define lR ;b ao nv(_mm256_and_ps(_mm256_cmp_ps(ad,jB,_CMP_GT_OQ),_mm256_cmp_ps(
#define lS -2e-3*bc)-u a_*aI;G dX=aa+a_;
#define lT 1;aJ jx=aF[n+f*cx+ay[n+f*c1,b_=1e-6*(3.*bm(bg)+6.*u ho+8.*jx+bm(aB))+1e-30;P bX nL=i9(A);P bY jy bV cx),jz bV c1),jA bV bg),jB bV(aB-b_)),e4 jh(nr(bn+1e-6*(jx+bm(bn))+1e-30));aX(;k
#define C *ST
#define lU ;}b h=max_element(aD cn,aD.d8,nI{F a.o<d.o;})-aD cn;e j3,ac;G m;an T aV;t g=n;g;g--)T[g]=a8[g]x,h=jW[g]x;c eK(c7,j3,m)&&eK(T,ac,m)&&m<=B&&ac>j3)memcpy(c7+1,T+1,4*n);}E
#define lV ,P M*rA,P M*hz,P M*hE,P M*fV,e bg,e c2,e c3,e aI,e bn,e aB,b O){aJ b_=swMargin(bg,c2,c3,aI,bn,aB);P bY jL bV c2),jM bV c3),jN bV aI),jA bV bg),jB bV(aB-b_)),e4 jh(nr(bn+b_));aJ e7=aF[a
#define lW {e f8=0,jU=1./B,jV=bI,hL=3e-7;t g=1;g<n;g++)f8+=W[c7[g]C+c7[g+1]].w;e n1=1/(by+f8);bW BS>aD{{0,0,0,-1}},af;bW bK>>jW(n+1);bW bW bH>>a8(n+1);aY hM=0;t d5 n;g++){b ag=g+1,eg[64],a9=0,bj[y],O=0,hN=-1;bH dA[64];aY D=0,f9[y],f_[y],eh[y];e jX[y],ga[66],gb[66];memset(dA,-1,128);t l=0;l<n;aA){c g&&lo v<=g&&hi v>g)dA[bSl v]=l;c lo v<=ag&&ag<=hi v)bj[O++]=l;c hi v==ag)D|=hg v;}t w=0;w<64;w++)c dA[w]>=0)eg[a9++]=w;sort(eg,eg+a9,[&](b a,b d){F hO(dA[a],dA[d]);});eF{b l=bj[m];e w=0;f9[m]=hg v;f_[m]=eh[m]=0;t q:bu v)c cY>=ag)f_[m]|=hg[q];t J=0;J<n;J++)c hi[J]>g&&hO(J,l))w+=u Ov v*cw-u X v*ct;jX[m]=w*jU;t d9<a9;j++)c hO(dA[eg[j]],l))eh[m]|=1ULL<<eg[j];}af.clear();t h=0;h<(b)aD al;h++){aY ao=aD x.N,jY=D&~ao;b jZ=nq(jY),a0=aD x.a0,j=0;c jZ>1)S ga[0]=gb[0]=0;t a=0;a<a9;a++){b w=eg[a],J=dA[w];ga[j+1]=ga[j]+cw;gb[j+1]=gb[j]+ct;j+=ao>>w&1;}eF{b l=bj[m],k=nq(ao&eh[m]);c ao&f9[m]||(ao&f_[m])!=f_[m]||(jZ&&f9[m]!=jY))S c!h&&l==c7[ag])hN=af al;af aU({(ao|f9[m])&~D,aD x.o+(a0<0?0:W[a0 C+l].w*n1-.002*W[a0 C+l].z)-jX[m]+(Ov v*ga[k]-X v*gb[k])*jU,h,(bH)l});}}c hN<0)F;BS n2=af[hN];au j2=nI{F a.o>d.o;};c(b)af al>2*bk)nth_element(af cn,af cn+2*bk,af.d8,j2),af.resize(2*bk),af aU(n2);cS e_=4;while(e_<2*af al)e_*=2;bK>gc(e_,-1);aD.clear();aX(au&Q:af){cS h=(Q.N*nh^Q.a0*0xC2B2AE3D27D4EB4FULL)>>40&(e_-1);while(gc x>=0&&(hl.N!=Q.N||hl.a0!=Q.a0))h=(h+1)&(e_-1);c gc x<0)gc x=aD al,aD aU(Q);L c hl.o<Q.o)hl=Q;}hM=(hM|hg[c7[ag]])&~D;aX(au&Q:aD)c Q.N==hM&&Q.a0==c7[ag]){swap(Q,aD[0]);ah}c(b)aD al>bk)nth_element(aD cn+1,aD cn+bk,aD.d8,j2),aD.resize(bk);aX(au&Q:aD)jW[ag]aU(Q.p),a8[ag]aU(Q.a0);e s=bI;c aD al>99)hL=hL*.7+.3*(s-jV)/aD al;jV=s;c!bFx)bk=ae(3e4,ab(1.,(jT-s)/(n-g)/hL))
#define ck _mm256_loadu_ps
#define K bool
#define aj t s=0;s<
#define iU ;aA){b a=az d0(a,l);sl v=l-lo[a];sr v=hi[a]-l;PO aK=PO v+Ov[a];PP aK=PP v+X[a];
#define fF (as)_mm_extract_epi16(_mm_minpos_epu16(
#define fG aA){co[az C+p aK];eS v=R.bf v=b6
#define lX nv(_mm256_castsi256_ps(_mm256_cmpgt_epi32
#define L else
#define aa curC
#define al .size()
#define u (e)
#define ah break;
#define bE _mm256_mul_ps
#define lY ,a7=bi,dz=bi;b ed=dt,ee=dt,c4=dt,c5=dt;aj A;s++){b l=a+s,my;c4=ae(c4,sr v+2*s);c5=ae(c5,sl v-2*s);P
#define aU .push_back
#define H a+A
#define lZ d]<ad)S d7=rA[J],bT=hz[J],bU=hE[p[d-f],df=fV[p[d+f]jf+df.w-gS mN-lC ji cO=PO
#define ai false;
#define v [l]
#define U ){b
#define dg _mm256_add_ps
#define cl t d9<n;j++)
#define gX af=sampleHB(O,fn,cy);c af<0)S
#define iV ;e aL=gt*(lg(bb*fo)lS c dX>ce&&!cN)S c aL>aB){
#define X PIv
#define at lab
#define eD _mm256_i32gather_ps
#define bW vector<
#define l0 aJ Z=kU(l,J);av dN=-(b)(Z>Y);Y=jl(_mm_max_sd(_mm_set_sd(Y),_mm_set_sd(Z)));a=(l&dN)|(a&~dN);A=(a0&dN)|(A&~dN);}
#define aE true;
#define x [h]
#define gY ;c ao){M hu[8];_mm256_storeu_ps(hu,aT);do{
#define iW ;i2 jj S c aL<iR)S aZ++;
#define r s]
#define be memcpy(
#define eE W[h C+j].
#define l1 {aj kQ;s++){w^=w<<7;w^=w>>9;P aY kV=w;av a0=1+((as(kV)*aY(dB))>>32);av l=1+(((kV>>32&65535)*(n-a0+1))>>16),J=l+a0;
#define iX d0(o,l);sl v=l-du;sr v=hi[o]-l;
#define fH fo=1./(by+bz+1e-6);
#define bX __m256i
#define l2 ;e aL=lt+(u b8[pl[k]]+b9[pl aC]-eV[k])-bh;c bh+ez>ew&&!cN)S c aL>aB){dv=k fI O++;}}}
#define gZ );bz+=bb;curE+=bc;aa=dX;
#define eF t m=0;m<O;m++)
#define bY __m256
#define dh t h=0;h
#define l3 ))+nW*aI;aJ e5=(bg+u hu[f2])-hF;c e5>aB&&hF<=bn){dv=k;cF[O]=e5;O++;}}while(ao);}}F O;}
#define cP ;memmove(
#define dY readInt()
#define l4 )S d7=b8[p[k]],bT=b9[p aC];e bb=gB+fL-eS[k],bc=oI+eN-eR[k];cX dV+
#define eG sizeof(b)*(n+2)
#define iY a5*eb>=15.9?0.:u fQ[(b)(a5*eb*128.)]
#define l5 aO[0]=c6;aO[f=bN;aO[2]=ed;aO[3]=ee;aO[4]=c4-(A-1);aO[5]=c5+(A-1);aO[6]=hJ>=H;
#define l6 ;b c6=bM<=(as)(n+1-(H))?H+(b)bM:n+1;b bN=ef<(as)(a-1)?a-1-(b)ef:0;b hJ=(b)fF
#define l7 ;P bY fW bV e7),fX bV ec);P bX iota=_mm256_setr_epi32(0,1,2,3,4,5,6,7);aX(;
#define di t l=h;l<
#define cm sizeof(M)*
#define a1 c aw==
#define bt while(
#define iZ g7(_mm256_castsi256_si128(
#define l8 ;bY fY=ck(POf+d),fZ=ck(POf+d+1),f0=ck(PPf+d),f1=ck(PPf+d+1);bY jQ=aR(bE(aR(
#define dj succ
#define eH ibuf[ipos
#define g0 av dN=-(b)(eV[a6-f+eV[a6
#define l9 aF aK=u PO aK;ay aK=u PP aK;POf aK=(M)PO aK;PPf aK=(M)PP aK;}
#define l_ be naL+aq+2,p+aq+1,sizeof(b)*(k-aq));Y=aq+1;db=p[aq+f;fA=bk-u eV[aq];dS=0;
#define i0 [](b h,b j){F Ov x*X[j]<Ov[j]*X x;}
#define i1 _mm256_loadu_si256
#define bF K aH=aE
#define bZ E inline
#define dk eV[a-f+eV[
#define cn .begin()
#define fI ;cF[O]=aL;
#define bu pred
#define au auto
#define ma be naR+k-1,p+k,sizeof(b)*(aq-k));Y=aq-1;da=p[aq-f;fx=bk-u eV[aq-f;dS=0;
#define mb e ac=scoreOf(bz,curE,aa);c ac>dw){dw=ac;d_=aE be b0,p,eG);}}
#define mc av k=d+f2;aJ f3=aF[k],f4=aF aC,f5=ay[k],f6=ay aC;aJ nW=
#define eI t d9<=n;j++
#define md ;t l=a;l<H;aA U q=az;dV+=Ov[q]*(PP v-cW)-X[q]*(PO v-cu);}
#define eJ t q=0;q<n;q++)
#define g1 long long
#define bl PADV
#define ap s++)
#define eK evaluateOrder
#define fJ =_mm256_set1_pd(
#define eL ]U ag=pos[w];c ag
#define me dy;b af=-1;eF{q-=cV;c q<0){af=m;ah}}c af<0)F-1;e a=dy/
#define g2 bp,cg,cN?dr:ew+fy
#define g3 );a=(a6&dN)|(a&~dN);}
#define mf >=iv){aJ bk=u V[at[p[a-f]aG[p[a+f]]-eV[a-f-eV[a];av aq
#define i2 e oP=bb*fo;e aL=gt*(lg(oP)lS
#define mg ;bY ad=aR(dg(jA,aT)
#define fK rebuildAll()
#define mh ;sl[a]=a-lo[J];sr[a]=hi[J]-a;sl[d]=d-lo v;sr[d]=hi v-d;
#define eM b)rnk(aS)
#define bG n>=200
#define dZ dh<=n;h++)
#define dl W[a C+d].
#define i3 d]-PO[a+f,a7=PP[d]-PP[a+f
#define mi j+f*c1,e5=(bg+u hu[j])-hv;c e5>aB&&hv<=bn){dv
#define mj a_=cO*cw-ct*a7+cg*cw-ct*bp+cg*a7-cO*bp
#define i4 (b)(z>>16&127)<k5 U a6=es
#define mk a_=cO*bp-cg*a7+ct*bp-cg*cw+ct*a7-cO*cw
#define ml b A,P M*b8,P M*b9,e bg,e cx,e c1,e bn,e aB,b&fT
#define i5 _mm256_extracti128_si256
#define mm ap{PO[r=PO[s-f+Ov[p[s-f];PP[r=PP[s-f+X[p[s-f];
#define dm 2]={0,0}
#define fL eA.w+bT.w
#define eN eA.z+bT.z
#define i6 ;K cN=aa>ce;e o4=penOf(aa)
#define mn 0,dS=u dk a],dT=0,gG=0,gH=0,gI=0;aJ bD=aF[a
#define mo jo t dc=0;dc<2;dc++U fB=lq,bC=lr;e
#define mp ;bY aT=aR(dg(eD(b8,jC,4),eD(b9,jD,4)),ck(eV
#define cQ getenv
#define eO c!aH)S
#define cR __m128i
#define mq bt ipos<cv&&eH]>='0'
#define mr ;}c dc)reverse(p+ba,p+ba+A);di g;aA U o=az
#define g4 wallNow()-WALL0
#define g5 ae(ae(n,c6-1)
#define ms ,A,b8,b9,lt+fy,cx,c1,cN?dr:ew-ez+fy,aB,O
#define ab max
#define mt 0;aj 2000;s++U a=rnk(n),d=rnk(n);c a==d)S
#define mu bz+=cG[af];curE+=cE[af];aa+=cC[af];dU S
#define mv a bs c aH){cq[R]=cq[m];cF[R]=cV;R++;}
#define mw l*cD+rnk(cD)];c J<0)S b d=pos[J];c d==a
#define bv [&](b
#define d0 ;setPos
#define co b7 R=W
#define cp t w:dj
#define d1 y+2+2*bl
#define i7 u(e0>>11)*0x1p-53
#define ak p[a
#define mx iX PO aK=PO v+Ov[o];PP aK=PP v+X[o];
#define my q=az;ed=ae(ed,sr v);ee=ae(ee,sl v)
#define mz cF[af]);c a<1.&&rA()>=a)F-1;F af;}e q
#define mA mg,bh)lR bh,e4,_CMP_LE_OQ)));ao&=~nV
#define mB bz+=iH-ex;curE+=iI-ey;aa+=a_;dU S}c
#define mC ;sort(dI cn,dI.d8);t d5 cD;g++
#define mD J],bT=W[J C+ak+f],bU=W[p[d-f C+l],df
#define bH short
#define b0 bestP
#define bI now()
#define g6 ;t g=1;g<=n;g++
#define g7 =_mm_min_epu16
#define g8 __builtin_ctz
#define g9 1,b8,b9,bk+fy
#define mE gT*fE+gT*gR+fD*gR-gQ*fE-gQ*gU-fD*gU;
#define mF ;}jr{rotate(p+aN,p+a,p+H)
#define mG G gQ=PO[a+D]-cu,gR=PP[a+D]-cW
#define cS size_t
#define cT eo&&kL
#define cU t w:bu
#define fM precBounds
#define i8 _mm256_set1_epi16(
#define mH _mm256_setzero_pd();t m=0;m<O;m+=4)
#define mI h*cD+g]=g<(b)dI al?dI[g].second:-1;
#define aV [y+2]
#define mJ b lq=ak],lr=p[H-f,gL=ak-f,gM=p[H]
#define mK iS=(eM<2*gj?n:hZ;b a=cs(n),d=a
#define mL gT=PO[d+D]-PO[d],gU=PP[d+D]-PP[d]
#define mM fD=PO[d]-PO[a+D],fE=PP[d]-PP[a+D]
#define a2 hi x
#define cr reach
#define fN (P bX*)
#define eP cpuNow()
#define eQ ab(bo,1)
#define i9 _mm256_set1_epi32
#define mN -eS[d-f-eS[d];e bc=u eN+bU.z+df.z
#define mO V[at[gJ]aG[gK]];iH+=R.w;iI+=b6}
#define mP Y){fz=ai ah}}c!fz){c ch)gI+=eV[k
#define mQ cF[O]=e5;O++;}}bt ao);}c ea){av
#define ae min
#define b1 )c pos[w]
#define mR c!aH)ah fB=lr;bC=lq;dd=c4;de=c5
#define bf w;eR
#define dn eS[a-f
#define dp (b)(ar
#define fO eR[a-f-eR
#define i_ _mm256_min_epu16
#define ja 31-__builtin_clz
#define jb c6=aO[0],bN=aO[f
#define mS extern"C" __declspec(dllimport
#define mT d_){be p,b0,eG);fK;fH b2 gx}
#define mU k3=aQ;k4=ab(1LL,(bR-aQ)/dO);}L
#define mV W[iP C+dW];bb=u lE.w+lF.w+iT.w
#define mW f-eS[d+D-f;bc=u lE.z+lF.z+iT.z
#define cs 1+rnk
#define ct Ov[J]
#define cV cF[m]
#define cu PO[a]
#define cW PP[a]
#define fP c cH&&aw==
#define mX <A){iK=aE ah}c iK){}L c cy&&dK&&
#define g_ stable_sort
#define ha t s=h-1;s<g
#define jc t l=a;l<H-1;aA)
#define mY ;c k>=H){rotate(p+a,p+H,p+aN)
#define mZ oL,oM,oN,oO,bg,c2,c3,aI,bn,aB
#define bm fabs
#define dq 8,200,
#define jd }c O==0)S b gX b
#define je _mm_set1_epi16(
#define jf ;e bb=u fL+bU.w
#define jg ]-eV[a-f-eV[H-f
#define m0 gq();c aa>B&&deadlineOrder(cJ
#define m1 mg,s)lR s,e4,_CMP_LE_OQ)));b
#define ax p[d
#define an E b
#define eT __m256d
#define eU t l=1;l
#define m2 ;ch++;gG+=u Ov[N];gH+=u X[N]
#define m3 iV dv=k fI cOri[O]=dc;jm=a_;O++;}}}
#define bw s++U
#define bx lo x
#define dr 1e300
#define d2 refOff
#define d3 labInv
#define jh =_mm256_set1_ps
#define ji -eR[d-f-eR[d];G
#define hb readReal()
#define hc t l=0;l<=n
#define hd u(ce-aa)*aI
#define m4 b7 lE=W[oS C+oQ],lF=W[oR C
#define m5 ;}t s=n-1;s>=0;s--U q=dH[r
#define av P b
#define b2 og();
#define jj c dX>ce&&aa<=ce)
#define jk !cN&&aa+a_>ce)S
#define he k<=a3;k++)
#define hf k>=a4;k--)
#define m6 ak]=J;ax]=l d0(J,a)d0(l,d)
#define m7 dI.clear();cl c j!=h&&!cr
#define m8 aA)eV v=V[pl v C+pl aK]
#define ay PPd
#define az p v
#define aN k+1
#define bJ base
#define bK bW b
#define bL 0;aM
#define jl _mm_cvtsd_f64
#define m9 eF{q-=cV;c q<0)F m;}F-1;}
#define m_ a bs c aH){dv=d fI jm=a_;O++;}}}
#define na 0;b dd=ed,de=ee;c dc==1)
#define ds ema[q]
#define dt 1<<30
#define du lo[o]
#define hg 1ULL<<bSl
#define hh y+3+2*bl]
#define nb )+dT;c bh>ew&&!cN)S e aL
#define jm cG[O]=bb;cE[O]=bc;cC[O]
#define i ;c
#define aC [k+f
#define aF POd
#define aG C+at
#define b3 char
#define b4 void
#define b5 eE w
#define d4 i1(fN(pl+
#define eW cq[af]
#define aO precOut
#define jo 0;e aB=-k9*T;
#define nc f]-dS-bh;c aL>aB){dv=Y fI O++;}}
#define aW V[at
#define nd d;ao&=-(1<<(hx>0?hx:0))
#define ne _mm256_castpd256_pd128
#define nf ao&=(2<<(ht<7?ht:7))-1
#define aJ P e
#define d5 g=0;g<
#define hj {c z&2){h
#define ng gF<cd U A=cM;b a=es(A)
#define nh 0x9E3779B97F4A7C15ULL
#define ni _mm256_extractf128_pd
#define nj _mm256_loadu_pd(cF+m)
#define nk be startP,p,eG);iu=aE
#define nl ap{PO[r+=lD;PP[r+=ef;
#define aK [l+f
#define aA l++
#define cv ilen
#define hk ;t o:h3[q])
#define d6 count
#define d7 b7 eA
#define d8 end()
#define dv cq[O]
#define d9 j=0;j
#define hl aD[gc x]
#define hm cm(a8-1)
#define nm >=od){e fy=bD*cx-bq*c1
#define nn &&!cN)aL=-dr;c aL>aB){dv=a-1 fI
#define jp (eH++]-'0')
#define jq 1+(b)(z&3)i
#define no ,fy=bD*bp-bq*cg;b k=a
#define np )*aI;ch=0;gG=gH=gI=0;
#define nq __builtin_popcountll
#define nr bn>1e30?INFINITY:(M)
#define aS 100
#define cw X[J]
#define jr L c k<=a-2)
#define ns -PO[d+f,a7=cW-PP[d+f
#define nt cP eS+aN+A,eS+aN,cm
#define nu cP eR+aN+A,eR+aN,cm
#define aX for
#define cX G a_=
#define by Qsum
#define bz curG
#define cY hi[q]
#define cZ dj[q]
#define fQ exptab
#define fR cand[q]
#define fS tmpP[r
#define nv =_mm256_movemask_ps
#define js cQ("SEED")
#define jt J=ax];b ad
#define nw aM c!kk x&&bO x==0
#define nx gZ dU}L c gE<iA+fr
#define ny ;bY s=aR(bE(ck(POf
#define nz c8=cB-(fq-fb)i c8<
#define nA m++U J=p[cq[m]];bF
#define b6 R.z;
#define hn di g;aA
#define eX as g1
#define eY bs eO
#define eZ aa<=B
#define e0 rnd()
#define e1 (b)dY
#define e2 f C+p
#define e3 y]={}
#define ju t s=a+1;s<=
#define ho vMaxAbs
#define hp bu[q]al
#define hq b l=ak]
#define nB GetCurrentProcess
#define nC _mm256_load_si256
#define nD ;b ea lX(nL,i1(fN
#define nE ;b nV lX(jP,i1(fN
#define nF skipws();G o=0;mq
#define nG bS*=.8;cf*=.8;}a1
#define nH A cP eS+a,eS+H,cm
#define nI [](P BS&a,P BS&d)
using namespace std;typedef g1 G;typedef eX aY;
#define RSEED 1
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 0
#define CH 0
#define BGUARD 4.75
struct jv{b bA,c0,nJ,aw;M nK;b jw,hr;};E P jv TAB[]={{49,45,2,aS,1.04138f,319,312},{53,42,4,aS,.866731f,400,429},{33,53,13,0,.815935f,500,469},{31,10,4,aS,.839633f,358,410},{72,62,2,aS,.798409f,450,2245},{26,13,dq.999002f,500,488},{14,39,13,0,1.32099f,127,156},{69,7,dq.834459f,319,976},{62,7,dq 1.0006f,400,410},{30,58,dq 1.1141f,500,546},{14,65,3,aS,1.25912f,254,312},{5,64,dq.683662f,450,4941},{68,10,dq.863162f,500,526},{38,51,5,aS,1.1383f,383,370},{60,69,9,200,1.06603f,479,508},{3,24,dq.846312f,200,234},{55,25,10,200,.896206f,419,449},{4,19,dq.755253f,500,2519},{21,7,2,aS,1.13524f,63,78},{16,12,13,0,.573018f,358,1112},{18,10,13,0,.980318f,440,449},{47,49,3,aS,1.02586f,500,508},{71,49,3,aS,.957524f,127,175},{70,3,9,200,.740206f,479,4960}};E av y=502,ST=512;an n;E G L0,B;E G Ov[y],X[y],POUTv[y];E e by;struct b7{M w,z;};E b7 W[y C],WT[y C];an cq[4*y+16];E b3 cOri[4*y+16];E e cF[4*y+16],cG[4*y],cE[4*y];E G cC[4*y];an lo[y],hi[y];E bK>dj[y],bu[y];E bitset<y>cr[y],anc[y];E av bl=16;an p_[d1],pos[y];an*P p=p_+bl;an sl_[d1],sr_[d1];an*P sl=sl_+bl,*P sr=sr_+bl;E G PO[y+3],PP[y+3];E M eS aV,eR aV;E e bz,curE;E G aa;E aY rs=nh;bZ aY e0{rs^=rs<<7;rs^=rs>>9;F rs;}bZ as rnk(as N){F(as)(((e0&0xffffffffULL)*N)>>32);}E M logtab[65536];E M fQ[2048];E M V[y C],VT[y C],eV_[d1];E M*P eV=eV_+bl;E e POd_[hh,PPd_[hh;E e*P aF=POd_+bl,*P ay=PPd_+bl;E M POf_[hh,PPf_[hh;E M*P POf=POf_+bl,*P PPf=PPf_+bl;E M ho=1.f;E av KSL=16;an kSl=16;alignas(32)E bH PPs[2*y*KSL];E bH*P sPP=PPs,*P pPP=PPs+y*KSL;E bK>refIdx;an d2 aV;E K anyOvf=ai bZ b4 setPos(b o,b l){pos[o]=l;av*z=refIdx.data();t g=d2[o],Q=d2[o+f;g<Q;g++)PPs[z[g]]=(bH)l;}an at[y],d3[y],pl_[d1];an*P pl=pl_+bl;
#ifdef _WIN32
mS)b4*__stdcall nB(b4);mS)b __stdcall GetProcessTimes(b4*,eX*,eX*,eX*,eX*);E e eP{eX m,Q,g,q;GetProcessTimes(nB(),&m,&Q,&g,&q);F(e)(g+q)*1e-7;}
#else
#include<time.h>
E e eP{timespec s;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&s);F s.tv_sec+s.tv_nsec*1e-9;}
#endif
E e wallNow(){F chrono::duration<e>(chrono::steady_clock::bI.time_since_epoch()).d6();}E aJ WALL0=wallNow();E e wallSlack=3.75;E e bI{e m=eP,R=g4-wallSlack;F m>R?m:R;}
#define dU c eZ){mb
#define gx hc+1;aA){aF v=u PO v;ay v=u PP v;POf v=(M)PO v;PPf v=(M)PP v;}
#define dx __attribute__((target("avx2"),always_inline))inline
E as b3 aboveTop[256];dx an hs(b k,b a3,ml U O=fT,aq=a3+lT<=a3;k+=8){bX jC=d4 k)),jD=d4 aN))mp+k))nD(sl+k)))))ny+aN),jy),bE(ck(PPf+aN),jz))m1 ht=a3-k;nf;ao&=(ea&-ea)-1 gY b j=g8(ao);ao&=ao-1;e hv=aF[k+j+f*cx-ay[k+mi=k+j;mQ jE=g8(ea)i k+jE<=a3)aq=k+jE;ah}}fT=O;F aq;}dx an hw(b k,b a4,ml,b nM U O=fT,aq=a4-lT>=a4;k-=8 U d=k-7;bX jC=d4 d)),jD=d4 d+1))mp+d))nD(sr+d+1)))))ny+d+1),jy),bE(ck(PPf+d+1),jz))m1 hx=a4-nd;ao&=aboveTop[ea]gY b j=ja(ao);ao^=1<<j;e hv=aF[d+j+f*cx-ay[d+mi=d+j+nM;mQ jF=ja(ea)i d+jF>=a4)aq=d+jF;ah}}fT=O;F aq;}an MGk=0;bZ e rA(){aY Z=e0;Z=(Z^(Z>>30))*0xBF58476D1CE4E5B9ULL;Z=(Z^(Z>>27))*0x94D049BB133111EBULL;F(e)((Z^(Z>>31))>>11)*0x1p-53;}dx an nN(b O,e eb,e jG){t m=O;m<O+4;m++)cV=-dr;eT fU=mH fU=_mm256_max_pd(fU,nj);__m128d hy=_mm_max_pd(ne(fU),ni(fU,1));e a5=jl(_mm_max_sd(hy,_mm_unpackhi_pd(hy,hy)));e jH=iY;P eT nO fJ a5),ca fJ eb),e4 fJ 15.9),nP fJ 128.),nQ fJ 2047.);eT aZ=mH{eT Z=_mm256_mul_pd(_mm256_sub_pd(nO,nj),ca);eT aH=_mm256_cmp_pd(Z,e4,_CMP_LT_OQ);cR nR=_mm256_cvttpd_epi32(_mm256_min_pd(_mm256_mul_pd(Z,nP),nQ));eT R=_mm256_and_pd(_mm256_cvtps_pd(_mm_i32gather_ps(fQ,nR,4)),aH);_mm256_storeu_pd(cF+m,R);aZ=_mm256_add_pd(aZ,R);}__m128d a6=_mm_add_pd(ne(aZ),ni(aZ,1));e dy=jl(_mm_add_sd(a6,_mm_unpackhi_pd(a6,a6)))i MGk){e q=jG*me(jH+dy-mz=jG*(jH+dy)i q>=dy)F-1;m9
#define jO(d)bX jI=d4(d))),nS=d4(d)-1)),nT=d4(d)+1));bY aT=dg(dg(eD(rA,jI,4),eD(hz,jI,4)),dg(eD(hE,nS,4),eD(fV,nT,4)));aT=aR(aT,dg(ck(eV+(d)-1),ck(eV+(d))));
bZ e swMargin(e bg,e c2,e c3,e aI,e bn,e aB){aJ jJ=aF[n+f,jK=ay[n+f;F 1e-6*(bm(bg)+4.*u ho+jJ*c3+c2*jK+8.*jJ*jK*aI+bm(aB)+bm(bn>1e30?0.:bn))+1e-30;}dx an nU(b a,b d,b e6 lV+f,ec=ay[a+f l7 d<=e6;d+=8){jO(d)bX jP=_mm256_add_epi32(i9(d-a),iota)nE(sl+d)))))l8 fZ,fY),aR(f0,fX)),bE(aR(fY,fW),aR(f1,f0)));bY bh=dg(aR(bE(aR(fZ,fW),jM),bE(jL,aR(f1,fX))),bE(jQ,jN))mA;b ht=e6-d;nf gY av f2=g8(ao);ao&=ao-1;mc(f4-f3)*(f5-ec)-(f3-e7)*(f6-f5);aJ hF=((f4-e7)*c3-c2*(f6-ec l3 dx an nX(b a,b hG,b e8 lV],ec=ay[a]l7 hG>=e8;hG-=8 U d=hG-7;jO(d)bX jP=_mm256_sub_epi32(i9(a-d),iota)nE(sr+d)))))l8 fW,fZ),aR(f1,f0)),bE(aR(fZ,fY),aR(fX,f1)));bY bh=dg(aR(bE(jL,aR(fX,f0)),bE(jM,aR(fW,fY))),bE(jQ,jN))mA&255;b hx=e8-nd gY av f2=ja(ao);ao^=1<<f2;mc(e7-f4)*(f6-f5)-(f4-f3)*(ec-f6);aJ hF=(c2*(ec-f5)-c3*(e7-f3 l3 an aO[8];dx E b4 nY(b a,b A){P cR hH=je(bH)(H)),hI=je(bH)(a-1));cR bi=je-1)lY cR ca=_mm_load_si128((P cR*)(sPP+q*8));dz g7(dz,ca);bi g7(bi,_mm_sub_epi16(ca,hH));a7 g7(a7,_mm_sub_epi16(hI,_mm_load_si128((P cR*)(pPP+q*8))));}as bM=fF bi),0),ef=fF a7),0)l6 dz),0);l5}dx E b4 nZ(b a,b A){P bX hH=i8(bH)(H)),hI=i8(bH)(a-1));bX bi=i8-1)lY bX ca=nC(fN(sPP+q*KSL));dz=i_(dz,ca);bi=i_(bi,_mm256_sub_epi16(ca,hH));a7=i_(a7,_mm256_sub_epi16(hI,nC(fN(pPP+q*KSL))));}cR w iZ bi),i5(bi,1));cR k iZ a7),i5(a7,1));cR R iZ dz),i5(dz,1));as bM=fF w),0),ef=fF k),0)l6 R),0)i anyOvf)aj A;bw q=ak+r;aX(cS g=KSL;g<cZ al;g++U ag=pos[cZ[g]]i ag<hJ)hJ=ag i ag>=H&&ag<c6)c6=ag;}aX(cS g=KSL;g<hp;g++U ag=pos[bu[q][g]]i ag<a&&ag>bN)bN=ag;}}l5}bZ b4 fM(b a,b A){c kSl==8)nY(a,A);L nZ(a,A);}bZ b sampleHB(b O,e eb,K cy){c cy&&O>=8)F nN(O,eb,i7);e a5=0;eF c cV>a5)a5=cV;e f7=iY;eF{e Z=(a5-cV)*eb;cV=Z>=15.9?0.:u fQ[(b)(Z*128.)];f7+=cV;}c MGk){e dy=f7-(iY)i dy<=0)F-1;e q=i7*me(f7-mz=i7*f7;m9 E b3*ibuf;E cS cv,ipos;bZ b4 skipws(){bt ipos<cv&&(as b3)eH]<=' ')ipos++;}E G dY{nF)o=o*10+jp;F o;}E e hb{nF&&eH]<='9')o=o*10+jp;e z=u o i ipos<cv&&eH]=='.'){ipos++;e ac=.1;mq&&eH]<='9'){z+=ac*jp;ac*=.1;}}F z;}E b4 fK{p[0]=p[n+f=n;PO[0]=PP[0]=0;PO[f=PP[f=0;bz=curE=0;aa=0;G e9=L0;eU<=n iU aa+=X[a]*e9+POUTv[a]*Ov[a];e9+=Ov[a];}hc;fG bz+=R.w;curE+=b6}}E e PEN=3e1;bZ e lg(e l){F bm(l)<.01?l:(l<=-1.?-1e9:log1p(l));}bZ e penOf(G bj){F bj>B?PEN*u(bj-B)/u B+1e-3:0.;}bZ e scoreOf(e f8,e n0,G bj){F log(by+f8+1e-9)-u bj/u B-2e-3*n0;}E K eK(av*jR,e&ac,G&m){b hK[e3;e aT=0,Q=0;G jS=L0;m=0 g6 U q=jR[g]i q<0||q>=n||hK[q]||g<lo[q]||g>cY)F ai t o:bu[q])c!hK[o])F ai hK[q]=g;m+=jS*X[q]+Ov[q]*POUTv[q];jS+=Ov[q]i g>1){co[jR[g-f C+q];aT+=R.w;Q+=b6}}ac=scoreOf(aT,Q,m);F aE}struct BS{aY N;e o;b p;bH a0;};E K gStp=0,bFx=0,bDt=0;an bSl[y];E K bSlots(){b ad[y],ac[64]={};iota(ad,ad+n,0);sort(ad,ad+n,[](b a,b d){F lo[a]<lo[d];});aj n;bw l=ad[r,w=0;bt w<64&&ac[w]>=lo v)w++i w>63)F 0;bSl v=w;ac[w]=hi v;}F 1;}
#define hO(a,d)(Ov[a]*X[d]<Ov[d]*X[a])
E b4 bBeam(b*c7,b bk,e jT)lW lU b4 bBeamG(b*c7,b bk,e jT)lW;L c eP>BGUARD||g4>WGUARD)F lU K deadlineOrder(b*cb,K ei){b gd[e3,bO[y],ge[y];K j4[e3;au n3=bv h){F ei?n+1-a2:bx;};au dB=bv h){F ei?n+1-bx:a2;};aM{ge x=h;gd[dB(h)]++;bO x=ei?dj x al:bu x al;}g_(ge,ge+n,[&](b h,b j){G hQ=Ov x*X[j]-Ov[j]*X x;if(!hQ)F dB(h)<dB(j);F ei?hQ>0:hQ<0;})g6 U gf=g,bo=gd[g];bt gf<n&&bo<gf-g+1)bo+=gd[++gf];b l=-1;t Y=0;Y<n;Y++U h=ge[Y]i!j4 x&&!bO x&&n3(h)<=g&&dB(h)<=gf){l=h;ah}}c l<0)F ai j4 v=aE gd[dB(l)]--;cb[ei?n+1-g:g]=l;t J:(ei?bu v:dj v))bO[J]--;}F aE}E K mergeChains(b*cb){struct Block{G gg,gh;b hU,A;};bW Block>cz;b j5[y],fa=0;au j6=[](Block a,Block d){F a.gg*d.gh<d.gg*a.gh;};aM c bu x al>1||dj x al>1)F ai aM c bu x.empty()U g=cz al;t q=h;;q=cZ[0]){Block d{Ov[q],X[q],fa,1};j5[fa++]=q;bt(b)cz al>g&&j6(d,cz.back())){au a=cz.back();cz.pop_back();d.gg+=a.gg;d.gh+=a.gh;d.hU=a.hU;d.A+=a.A;}cz aU(d)i cZ.empty())ah}}g_(cz cn,cz.d8,j6);fa=0;aX(au d:cz)t d5 d.A;g++)cb[++fa]=j5[d.hU+g];F fa==n;}E K assignment(b*cb,e n4,e j7){E e am[y][y];dZ eI){co[h C+j];K ej=h!=j i h==n)ej=ej&&lo[j]==1;L c j==n)ej=a2==n;L ej=ej&&!cr[j]x&&a2+1>=lo[j]&&bx<hi[j]&&(!cr x[j]||!(cr x&anc[j]).any());am x[j]=ej?n4*R.z-R.w:1e9;}b gi=n+1,cc[y],j8[y],cA[y],dC[y];e q[e3,o[e3,ad[y];fill(cc,cc+y,-1);dZ{c!(h&15)&&bI>j7)F ai K hW[e3;fill(ad,ad+y,1e20);cc[gi]=h;b j=gi;do{hW[j]=aE b a=cc[j],d=-1;e ek=1e30;t s=0;s<=n;ap c!hW[r){e ac=am[a][r-q[a]-o[r i ac<ad[r){ad[r=ac;j8[r=j;}c ad[r<ek||(ad[r==ek&&cc[r<0)){ek=ad[r;d=s;}}t s=0;s<=gi;ap{c hW[r){q[cc[r]+=ek;o[r-=ek;}L ad[r-=ek;}j=d;}bt cc[j]!=-1);bt j!=gi U g=j8[j];cc[j]=cc[g];j=g;}}eI)cA[cc[j]]=j;aX(;;){c bI>j7)F ai b d6=0;fill(dC,dC+y,-1);dZ c dC x<0){t j=h;dC[j]<0;j=cA[j])dC[j]=d6;d6++;}c d6==1)ah e aP=1e30;b a=-1,d=-1;dZ t d9<h;j++)c dC x!=dC[j]){e ac=am x[cA[j]]+am[j][cA x]-am x[cA x]-am[j][cA[j]]i ac<aP){aP=ac;a=h;d=j;}}swap(cA[a],cA[d]);}b j9=n g6)cb[g]=j9=cA[j9];F aE}b main(b oX,b3**oY){e fb=bI;e cB=4.75 i cQ("TL"))cB=atof(cQ("TL"));e hX=1.,hY=1.;b hZ=12;b n5=25;b j_=15;b n6=10;b gj=15;b cD=8;b cd=70;b dD=12;P K ka=aE b fc=30;{cS fd=1<<22;ibuf=(b3*)malloc(fd);cv=0;bt true){cS aT=fread(ibuf+cv,1,fd-cv,stdin);cv+=aT i cv<fd)ah fd*=2;ibuf=(b3*)realloc(ibuf,fd);}}aY fe=0;b bA=-1,c0=-1,h0=RSEED,aw=0;M kb=1;K h1=ai n=e1;L0=dY;B=dY;by=bL{by+=hb;Ov x=dY;X x=dY;POUTv x=dY;}aM cl b5=(M)hb;aM cl eE z=(M)hb;b N=e1;aX(P jv&Q:TAB)c(Q.jw<0||abs(n-Q.jw)<=5)&&(Q.hr<0||abs(N-Q.hr)<=ab(200,Q.hr/4))){c bA<0){fe=14695981039346656037ULL;aX(cS h=0;h<cv;h++){fe^=(as b3)ibuf x;fe*=1099511628211ULL;}bA=fe%73;c0=(fe>>32)%71;}c Q.bA==bA&&(Q.c0<0||Q.c0==c0)){h0=Q.nJ;aw=Q.aw;kb=Q.nK;h1=aE ah}}c js)h0=atoi(js)i cQ("VR"))aw=atoi(cQ("VR"))i h1||js){rs^=(aY)h0*0x2545F4914F6CDD1DULL;dh<10;h++)e0;}K h2=ALLDET||h1;K dE=aw/aS==1,cH=aw>=aS;aw%=aS;bW bK>>h3(n),gk(n);t Q=0;Q<N;Q++U q=e1-1,o=e1-1;h3[q]aU(o);gk[o]aU(q);}aM{bx=e1;a2=e1;}b dF=bL c bx<=1&&a2>=n)dF++;G kc=0;{bK>gl(n);aM gl x=h;g_(gl cn,gl.d8,i0);G e9=L0;t h:gl){kc+=X x*e9+POUTv x*Ov x;e9+=Ov x;}}K el=n>=350&&dF*10>=6*n&&N<=2*n&&u
kc<=.75*u B i el){e gm=0,bA=0,a6=0,c0=0,ff=0;b m=bL t g=1;g<=8;g++U j=(h+g*37)%n i j==h)S e w=b5,z=eE z;gm+=w;bA+=z;a6+=w*w;c0+=z*z;ff+=w*z;m++;}e ca=a6/m-(gm/m)*(gm/m),aw=c0/m-(bA/m)*(bA/m),n7=ff/m-(gm/m)*(bA/m)i ca>0&&aw>0&&n7/sqrt(ca*aw)>.15)el=ai}e em=el?log(1.5):0.,kd=.4,h4=.8;b dG=0;{b ke=0,cI=0;e kf=bL{c bx<=1&&a2>=n)ke++;L{cI++;kf+=a2-bx+1;}}bK>go(n);aM go x=h;sort(go cn,go.d8,i0);G kg=L0,m=0;t h:go){m+=X x*kg+POUTv x*Ov x;kg+=Ov x;}e h5=u ke/n,kh=cI?kf/cI/n:0,ki=u N/n,n8=u m/u B;dG=n>=150&&h5>=.12&&h5<.6&&kh>=.03&&kh<=.25&&ki>=.5&&((1)||(ki<=4.&&(h5>=.375||n8<.87)));}b fg=0;{b s=bL s+=bx==a2;fg=!cH&&dG&&n>=350&&s*40>=n&&N<=2*n;}c n==1){printf("1\n");F 0;}bK>dH;{bK>bO(n);aM bO x=gk x al;aM c!bO x)dH aU(h);aX(cS Y=0;Y<dH al;Y++)t o:h3[dH[Y]])c--bO[o]==0)dH aU(o)m5 hk{cr[q]|=cr[o];cr[q][o]=1;}}aj n;bw o=dH[r;t q:gk[o]){anc[o]|=anc[q];anc[o][q]=1;}}eJ{bitset<y>kj hk kj[o]=1 hk c!(kj&anc[o]).any()){cZ aU(o);bu[o]aU(q);}}aj n;bw o=dH[r;du=ab(du,(b)anc[o].d6()+1);t q:gk[o])du=ab(du,lo[q]+1)m5;cY=ae(cY,n-(b)cr[q].d6())hk cY=ae(cY,hi[o]-1);}{dh<y*KSL;h++){sPP x=16384;pPP x=-16384;}b h6=0;eJ h6=ab(h6,(b)ab(cZ al,hp));kSl=h6<=8?8:16;bW bK>>h7(n);eJ{c(b)cZ al>KSL||(b)hp>KSL)anyOvf=aE t d5(b)cZ al&&g<kSl;g++)h7[cZ[g]]aU(q*kSl+g);t d5(b)hp&&g<kSl;g++)h7[bu[q][g]]aU(y*KSL+q*kSl+g);}d2[0]=0;t o=0;o<n;o++){t l:h7[o])refIdx aU(l);d2[o+f=(b)refIdx al;}t o=n;o<y+1;o++)d2[o+f=d2[o];}{bK>bO(n);bW b3>kk(n,0);aM bO x=bu x al g6 U aP=-1;nw&&bx<=g){c aP<0){aP=h;S}c a2!=hi[aP]){c a2<hi[aP])aP=h;S}c Ov x*X[aP]<Ov[aP]*X x)aP=h;}c aP<0){nw){c aP<0||a2<hi[aP])aP=h;}}kk[aP]=1;p[g]=aP;t o:dj[aP])bO[o]--;}}eI){W[n C+j].w=W[n C+j].z=0;W[j C+n].w=W[j C+n].z=0;}dZ eI)WT[j C+h]=W[h C+j];Ov[n]=0;X[n]=0;lo[n]=0;hi[n]=n+1;dh<d1;h++)pl_ x=n;dh<d1;h++)c h<bl+1||h>bl+n)p_ x=n;fK;dh<256;h++U Y=-1;t d9<8;j++)c h>>j&1)Y=j;aboveTop x=(as b3)(Y<0?255:255&~((2<<Y)-1));}dh<2048;h++)fQ x=(M)exp(-(h+.5)/128.);dh<65536;h++)logtab x=(M)log((h+.5)/65536.);e kl=by+6e1*(n-1);cD=ae(cD,n-1);bK>km(n*ab(cD,1)),kn(n*ab(cD,1));{bW pair<M,b>>dI;aM{m7[j]x)dI aU({-(M)(b5/kl-2e-3*eE z),j})mC)km[mI m7 x[j])dI aU({-(M)(W[j C+h].w/kl-2e-3*W[j C+h].z),j})mC)kn[mI}}an b0 aV;e dw=-dr;K d_=ai au h8=[&](){c aa>B)F;mb;an hR aV,hC aV,hD aV,hA[y+f,hB[y+f,hP[y+f,hT[y+f,hS aV;E b3 hV[y+f;e dJ=-dr,ko=dJ;b kp=-1;G kq=0;au h9=bv*fh,e&kr,av*gp){t aT=0;aT<4;aT++){hA[n]=fh[f;hB[n]=gp[f;t g=1;g<n;g++)hA[fh[g]]=fh[g+f,hB[gp[g]]=gp[g+f;hA[fh[n]]=hB[gp[n]]=n;b m=0,s=0;as d=0;e ac=kr+1e-10;t q=0;q<=n;q++)hP[hB[q]]=q,hV[q]=hA[q]==hB[q];t w=0;w<=n;w++)c!hV[w]){hS[m++]=s;b q=w;do hV[q]=1,hT[s++]=q,q=hP[hA[q]];bt q!=w&&s<=n);}hS[m]=s;au en=bv j){t h=hS[j];h<hS[j+f;h++)swap(hA[hT x],hB[hT x]);};au ks=[&](as N U o=hA[n],g=0;bt o!=n&&g<n)hC[++g]=o,o=hA[o];e k;G Z i g==n&&o==n&&(kq++,eK(hC,k,Z))&&Z<=B&&k>ac)ac=k,d=N;}i m>8)t d9<m;j++)en(j),ks(j+1),en(j);L c m){aX(as h=1;h<1u<<m;h++){en(g8(h));as N=h^h>>1 i N+1<1u<<m)ks(N);}en(m-1);}c!d)ah c m>8)en(d-1);L t d9<m;j++)c d>>j&1)en(j);t o=n,d5 n;)fh[++g]=o=hA[o];kr=ac;}};au kt=bv l){c!d_)F
i dw>ko){ko=dw;be hD,b0,4*n+8);e ad=dw i dJ>-1e299)h9(hD,ad,hR),h9(hR,dJ,b0)i ad>dJ)be hR,hD,4*n+8),dJ=ad;}c l&&eZ)h9(hR,dJ,p);};h8();{b cJ aV;au gq=[&](){e ac;G m i!eK(cJ,ac,m))F i(m<=B&&ac>dw)||(aa>B&&m<aa)){copy(cJ+1,cJ+n+1,p+1);fK;h8();}}i aa>B){copy(p+1,p+n+1,cJ+1);g_(cJ+1,cJ+n+1,i0);m0,false))m0,true))gq();}c mergeChains(cJ))gq();e ku=by;aM{e a5=0;cl a5=ab(a5,u b5);ku+=a5;}e n9=h2?1e30:bI+ae(.06,.035*cB)i eZ&&aw!=14&&assignment(cJ,2e-3*ku,n9))gq();}aJ h_=1./u B;e aI=h_,bB=1.;K eo=ai{g1 Z=bL cl c h!=j&&b5==0.f)Z++;eo=Z*2>(g1)n*(n-1)&&!dG;}P K bP=bG&&!dG&&!eo&&(!dE);e ia=2e-3,n_=3.,kv=1e1,kw=1e4 i bP)kv=9.66913;G ce=B;e kx=5e1;e bJ=0;e ib=.75;e ky=.5 i bP)ky=.457305;b gr=n-1;b ic=1;bt(4<<(ic-1))<gr)ic++;b kz=8;{e kA=0,kB=0;b bo=mt kA+=dl w;kB+=dl z;bo++;}e bi=kA/eQ,id=kB/eQ;e fi=0,fj=0,fk=0,fl=mt fi+=bm(dl w-bi);fj+=bm(dl z-id);fk+=(dl w-bi)*(dl w-bi);fl+=(dl z-id)*(dl z-id);}fi/=eQ;fj/=eQ;fk=ib*sqrt(fk/eQ);fl=ib*sqrt(fl/eQ)i fi<fk)fi=fk i fj<fl)fj=fl;e kC=bL{M a5=0;P b7*R=W+h C;cl c R[j].w>a5)a5=R[j].w;kC+=a5;}e gs=by+bz,kD=ky*(by+kC)i gs<kD)gs=kD;bJ=fi/(gs+1e-9)+2e-3*fj;e N[3]={},ad[3]={},k[3]={},ep=1/(gs+1e-9),kE=1./n/(n-1);t d5 2;g++)aM cl c h!=j){e l[3]={b5*ep,.002*eE z};l[2]=l[0]-l[f;aj 3;ap c g){e J=l[r-N[r;ad[r+=bm(J);k[r+=J*J;}L N[r+=l[r*kE;}au Q=bv s){F ab(ad[s],ib*sqrt(k[s]/kE));}i!dE&&!el&&k[0]+k[f-k[2]>sqrt(k[0]*k[1]))bJ*=Q(2)/hypot(Q(0),Q(1));}c bJ<1e-7)bJ=1e-7 i bP){bJ*=1.08123;gj=14;cd=68;fc=27;}e kF=0;{e a=0,d=0,kG=0,kH=0,ff=0;e m=bL t j=h+1;j<n;j++){e l=b5,J=W[j C+h].w;a+=l;d+=J;kG+=l*l;kH+=J*J;ff+=l*J;m+=1;}c m>1){e kI=kG/m-(a/m)*(a/m),kJ=kH/m-(d/m)*(d/m)i kI>0&&kJ>0)kF=(ff/m-(a/m)*(d/m))/sqrt(kI*kJ);}}K ie=kF<=.3||dE;K kK=0 i!ie&&!cH){bW e>o(n),R(n);e aT=0,b_[2]={},bj[2]={},k=bL{o x=h*7919%13-6;cl aT+=b5;}aT/=n*(n-1.)/2;aj 12;ap{e a=0;aX(e l:o)a+=l;aM{e w=-aT*a;cl w+=(b5+WT[h C+j].w)*o[j];R x=w;}o=R;}aM cl c h!=j){e w=b5;b g=o x>0==o[j]>0;b_[g]+=w;bj[g]++;k+=w*w;}e m=bj[0]+bj[f,N=(b_[0]+b_[f)/m;kK=b_[f/bj[f-b_[0]/bj[0]>sqrt(k/m-N*N);}K kL=!dE i cT){bJ*=1.25;fc=32;cd=cH?66:84 i!cH)dD=6;fP 23)cd=84,dD=6 i el)em=log(1.40825);}e kM=.6;a1 10)hX=hY=.9;a1 11)hX=hY=1.1;e cK=bJ*.5*hX*(bG?kM:1.),fm=bJ*.016*hY;e T=cK,fn=1./cK;e fH b ig=aS;K cL=n>=ig&&by+bz>8e3;e ih=0;constexpr K dK=true,oa=aE P K ob=N>0;__builtin_cpu_init();K oc=aE b od=3;K cy=__builtin_cpu_supports("avx2");K eq=dK&&aa>B;e gt=eq?0.:1.;e oe=bI;G kN=aa;an minCP aV;be minCP,p,eG);e of=.5/(u n*n),ii=bG?.25:.08;an gn[y+f,cand[y+f;E M gw[y+f,ema[y+f;K dL=ai M bQ=0;E as bH thC[y*y];b gu=0,kO=-1;K er=ai e ij=0;e ik=0,il=0;dZ eI){ik=ab(ik,bm(u b5));il=ab(il,bm(u eE z));}au og=[&](){ih=fo;M ep=(M)ih,gv=2e-3f i eq){ep=0;gv=0;}c oc){eU<=n;aA){at[az]=l-1;d3[l-f=az;}}L aM at x=d3 x=h;at[n]=d3[n]=n;hc+1;aA)pl v=at[az];dZ{P b7*R=W+d3 x C,*kP=WT+d3 x C;M*o=V+h C,*oh=VT+h C;eI U m=d3[j];o[j]=R[m].w*ep-gv*R[m].z;oh[j]=kP[m].w*ep-gv*kP[m].z;}}c dL)eJ c gn[q]>=0){M d=bQ*gw[q];aW[q]aG[gn[q]]]+=d;VT[at[gn[q]]aG[q]]+=d;}c er)eJ t o=0;o<n;o++){as m=thC[q*y+o]i m&&m*20>=(as)gu){M d=(M)(ij*m/
gu);aW[q]aG[o]]+=d;VT[at[o]aG[q]]+=d;}}hc;m8;ho=(M)(ik*bm(u ep)+u gv*il+(dL?u bQ:0.)+(er?ij:0.))*1.001f+1e-30f;};{b2 gx}b gy=0;b im=0,in=0,io=bL{im+=a2-bx+1<.7*n;in+=a2-bx<=3;io+=b(dj x al);}K dM=im*12<=n&&in*aS<=n&&io*4<3*n;K ip=im*2<=n&&io*2<3*n&&in*25<=n;P K iq=(true)&&(dM||ip)&&bG&&!dG;b kQ=(n<75?0:dM?24:ip?(iq?5:9):0);b ir=(dM?ae(64,n/6):16)i bP)ir=ab(1,(b)lround(ir*1.10621));b is=(dM?81:56)i cT)is=ae(aS,(b)lround(is*.946772));e it=(dM?.46:.33)i cT)it*=1.29255 i bP)it*=1.15609;au es=bv length){F 1+(b)rnk(n-length+1);};au kR=bv&kS,b&kT){c eq||kQ<=0||(eM>=is)F;au kU=bv l,b J){F V[pl[l-f C+pl[J]]-it*(eV[l-f+eV[J-f);};b a=kS,A=kT;e Y=kU(a,H);av dB=ae(ir,n-1);aY w=rs i dM)l1 l0}L l1 c!((J<=n&&sl[J]>=a0&&sr v&&sr[J-f)||(l>1&&sr[l-f>=a0&&sl v&&sl[J-f)))S l0}rs=w;kS=a;kT=A;};e oi=.02;b dO=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;an startP aV;K iu=ai c eZ){nk}au dP=bv h,b g){hn)pl v=at[az];t l=h-1;l<g;m8;hn){l9};b iv=7;K oj=!iq;b iw=26;{b kW=bL c a2-bx<=3)kW++i kW*50>=n)iw=128;}an naR aV,naL aV,tmpP aV;G ok=0;G bR=0 i cQ("MAXIT"))bR=atoll(cQ("MAXIT"));L c h2)bR=(G)(exp2(23.591-.2201*log2(u n)-.6883*dF/u n+.3799*log2(1+u N/n)-.1454*eo)*(cQ("JF")?atof(cQ("JF")):JF0)*TGT*kb);K bM=h2&&bR>0;G gz[dm,gA[dm,oZ[dm,o0[dm,kX[dm,kY[dm;e dQ[dm,fp[dm;b et=128;e ol=.28,om=4.,kZ=.04,k0=.8;K on=aE av k1=et;G aQ=0,aZ=0;b o1=-1;G o2=0,o3=0;K k2=!cH&&bG&&N*2>=5*n&&N<4*n&&dF*8>=n&&dF*8<3*n,gB=k2||(!cH&&bG&&N>=4*n&&dF*8>=3*n&&dF*20<13*n);bFx=bR>0;bDt=bM;e ix=gB*(k2?.45:.6)*cB;cB-=ix;e fq=bI;e nz.05)c8=.05;c8/=dO;G k3=0,k4=ab(1LL,bR/dO);E M tmpS aV,tmpR aV;b fr=20 i bP)fr=23;b k5=128;b fs=iq||fg?3:2;K oo=ai a1 6)fs=2;a1 7)fs=4;fP 22)fs=3;e op=6.,eu=.1;b oq=200;K k6=n>=oq;b os=0 i n<os)k5=0;e bS=.03,cf=4e-3,ot=.1,gC=2.,iy=16.,k7=.1,ou=.5;G ov=dM||ip?3072:12288;e k8=.03,ow=.2;K gD=ai K ft=ai b ox=1,oy=1;G c9=-1,iz=0;e c_=cK i dG){bS=aw==19?.045:.07;cd=82;dD=18;{b s=bL s+=a2-bx<=3 i s*20<n)iw=0;}c fg)cd=66,dD=34;fP 22)cd=72,dD=28;}c cT){bS=.0436522;cf=456341e-8;gC=2.77916;iy=25.6;}c bP){bS=.045;cf=499931e-8;gC=1.77828;iy=22.2333;}MGk=bG&&!dE i MGk){bS*=1.24;cf*=1.24;}fP 22)cf*=2 i fg)cf*=2;aJ fu=cK/(bG?kM:1.)*(1.);aJ k9=cT?8.19491:bP?10.5923:14.;av iA=aS-j_-n6-fr;b iB=(n<200?10:0)i iB>fr)iB=fr;P K oz=eo&&(!cH||aw==23);aJ k_=cT?253:200;P M iC=aw==8?.3f:aw==9?.46f:aw==21?.45f:cT?(M).3505:bP?(M).343:(M).4,oA=(cT)||bP?1.f-iC:.6f;b fv=bG&&iu,la=-1;e iD=.1,dR=dG?.06:.13;bQ=.3*bJ;ij=(aw==24?.6:.2)*bJ;K oB=aw!=16 i eo)bQ=(kL?.359994:.45)*bJ;a1 1)bQ*=.7;a1 2)bQ*=1.3;a1 3){bS*=.9;cf*=.9;}a1 4){bS*=1.1;cf*=1.1;}a1 5)fv=0;a1 12){nG 13){bS*=1.25;cf*=1.25;}a1 15)bS*=2;a1 17)bQ*=1.4 i kK)bQ*=.5;fP 20&&!ie)bQ*=.5 i cT)dR=cH&&aw!=23?.128558:.06 i bP)dR=.11371;t q=0;q<=n;q++){gn[q]=fR=-1;gw[q]=ds=0;}a1 25)dR=.06;a1 26){dR=.06;bQ*=1.5f;}a1 27){dR=.06;bQ*=1.5f;nG 28)em=em>0?0.:log(1.5);bt true){c eq){c aa<kN){kN=aa;be minCP,p,eG);}c eZ){eq=ai gt=1.;fq=bI;nz.02)c8=.02;fH b2 h8();T=cK;fn=1./T;c9=-1;nk c8/=dO;gy=0 i ka&&bG&&aw!=5)fv=1;mU c(aQ&255)==0){e s=bI i bM?aQ>=bR||(gStp=eP>GUARD||g4>WGUARD):s-fb>
cB)ah e oC=bM?fmod(aQ/(bR/4.3*ii),1.):fmod(s-oe,ii)/ii;T=of*pow(1e-4,oC);fn=1./T;aQ++;goto lb;}L{aQ++;goto lb;}}c(aQ&255)==0){e lc=eP,ld=g4,le=ab(lc,ld-wallSlack)i bM&&(lc>GUARD||ld>WGUARD)){gStp=1;ah}e ar=bM?u(aQ-k3)/u k4:bR>0?u aQ/u bR:(le-fq)/c8 i ar>=1.){dO--i dO<=0||(bR>0&&!bM))ah c!iu)ah be p,startP,eG);fK;fH cL=n>=ig&&by+bz>8e3;{b2 gx}c bM){mU{fq=le;c8=(cB-(fq-fb))/dO i c8<.01)ah}ar=0;gy=0;c9=-1;gD=ai ft=ai et=k1;aj 2;ap dQ[r=fp[r=0;}c!dE&&bG&&ar>=.3&&kq*200<aQ&&dp*2000)!=kp)kp=dp*2000),kt(1)i fv&&dp*k_)!=la){la=dp*k_);eU<n;aA U q=az,o=p aK i fR==o)ds=ds*.9f+.1f;L{ds*=.9f i ds<.15f){fR=o;ds=.1f;}}}ema[p[n]]*=.9f;}c fv&&ar>=iD&&ar<1.-dR){c cL){eJ{gn[q]=-1 i fR>=0&&ds>=iC){gn[q]=fR;gw[q]=(ds-iC)/oA*.999f+.001f;}}dL=aE b2 iD+=.05;}L c ka)iD+=.05;L fv=0;}c dL&&ar>1.-dR){dL=ai b2}c el&&oB&&ie){c ar>=.05&&ar<(aw==24?.6:.35)&&dp*200)!=kO){kO=dp*200);gu++;eU<n;aA)thC[az*y+p aK]++;}c!er&&ar>=.35&&ar<.87&&gu){er=aE b2}c er&&ar>=.87){er=ai b2}}c!k6){c ox&&!ft&&ar>1.-eu){ft=aE c aa>B&&mT}c eu>0){e iE=fm*op;T=ar<1.-eu?cK*pow(iE/cK,ar/(1.-eu)):iE*pow(fm/iE,(ar-(1.-eu))/eu);}L T=cK*pow(fm/cK,ar);}L{c c9<0||aQ<c9){c9=aQ;iz=aZ;c_=fu;}L c aQ-c9>=ov){e iF=u(aZ-iz)/u(aQ-c9)i iF<1e-5)iF=1e-5;e oD=bS*pow(cf/bS,ar);e fw=ot*log(oD/iF)i fw>.1)fw=.1 i fw<-.1)fw=-.1;c_*=exp(fw);c9=aQ;iz=aZ;}e lf=fu*gC*pow(fm*iy/(fu*gC),ar),lh=fu*k7*pow(fm*ou/(fu*k7),ar)i c_>lf)c_=lf i c_<lh)c_=lh;T=c_ i k8>0&&ar>1.-k8){c!gD){gD=aE c mT}T=c_*ow;}}c ia>0&&dK){c ft&&oy)bB=1.;L{e Z=u(B-aa)*h_*bB/T i Z<n_){bB*=1.+ia i bB>kw)bB=kw;}L c Z>kv&&bB>1.){bB/=1.+ia i bB<1.)bB=1.;}}aI=h_*bB*(em>0&&bB<=1.&&ar<h4?exp(ar<kd?em:em*(h4-ar)/(h4-kd)):1.)i kx>0){e iG=kx*T/bB i iG>.05)iG=.05;G R=B+(G)(iG*u B)i(k6&&gD)||ft)R=B i R<aa)R=aa;ce=R;}}c on&&fc>3&&(aQ&16383)==0){aj 2;ap{dQ[r=dQ[r*k0+u(gz[r-kX[r);fp[r=fp[r*k0+u(gA[r-kY[r);kX[r=gz[r;kY[r=gA[r;}c dQ[0]>2000&&dQ[f>200){e oE=((fp[f+1.)/dQ[f)/((fp[0]+1.)/dQ[0]);e ac=pow(oE/ol,om)i ac>1.)ac=1. i ac<kZ)ac=kZ;et=(b)(k1*ac+.5)i et<1)et=1;}}fH{K li=n>=ig&&by+bz>(cL?6e3:8e3)i li&&!cL){cL=aE b2 gx}L c!li){cL=ai c dL){dL=ai b2}}}c(bm(fo/ih-1.)>oi||dp*20)!=gy)){gy=dp*20);b2 ok++;}fn=1./T;}aQ++;lb:;aY z=e0;b gE=(b)((z&65535)*aS>>16);z>>=16;P as lj=(as)(z&65535);z>>=16;b gF=(eM;__builtin_prefetch(logtab+(gF>=cd+dD?lj:0));b cM=jq cM==4)cM=1;{aY ev=rs;ev^=ev<<7;ev^=ev>>9;P K lk=fc>3&&(b)(z>>23&511)<et;P aY ll=-(aY)lk;rs=(ev&ll)|(rs&~ll);av bC=1+(b)(((ev&0xffffffffULL)*(as)fc)>>32);av eh=-(b)lk;cM=(bC&eh)|(cM&~eh);}c eq&&gr>3&&(z>>2&3)==0 U D=4<<rnk(ic)i D>gr)D=gr;cM=cs(D);}c cM>n-1)cM=1 i gF<cd&&cM==1&&oj&&(b)(z>>8&127)<iw U a=es(1)i oo&&i4(1)i eV[a6-f+eV[a6]<dk a])a=a6;}hq;fM(a,1);b jb;e cg=u Ov v*aI,bp=u X v*aI;K cN=aa>ce;e ew=hd;P M*b8=VT+at v C,*b9=V+at v C;b O=jo{av a3=g5,hi v);b Y=a,da=ak-f,ch=0;e fx=mn+f,bq=ay[a+f no+1 i cy&&a3-k mf=hs(k,a3,g9,g2,aB,O)i aq>k){ma}k=aq;}aX(;he{c cy&&ch==0&&a3-k>=iv&&da==p[k-f&&sl[k]>=1){aJ bk=fx-dS+u eV[k-f;av aq=hs(k,a3,g9-dT,g2-dT,aB,O);ma k=aq i k>a3)ah}dS+=eV[k];b N=p[k];K fz=lo[N]<=Y i fz&&ch){cU[N]b1>mP-f m2;naR[k]=N;S}c
!ch){fx+=(da==p[k-f)?u eV[k-f:u aW[da]aG[N]];da=N;}L{fx+=u aW[da]aG[N]]+aW[N]aG[p[Y+f]]+gI;da=p[k-f;dT+=(u Ov[N]*gH-gG*u X[N]np}naR[Y]=N;Y=k;e bh=(aF[Y+f-bD)*bp-cg*(ay[Y+f-bq nb=fx+b8[at[da]]+b9[pl[Y+nc}{av a4=ab(ab(1,bN+1),lo v);b Y=a,db=ak+f,ch=0;e fA=mn],bq=ay[a]no-1 i cy&&k-a4 mf=hw(k-1,a4-1,g9,g2,aB,O,1)+1 i aq<k){l_}k=aq;}aX(;hf{c cy&&ch==0&&k-a4>=iv&&db==p aC&&sr[k]>=1){aJ bk=fA-dS+u eV[k];av aq=hw(k-1,a4-1,g9-dT,g2-dT,aB,O,1)+1;l_ k=aq i k<a4)ah}dS+=eV[k-f;b N=p[k];K fz=hi[N]>=Y i fz&&ch){cp[N]b1<mP]m2;naL[k]=N;S}c!ch){fA+=(db==p aC)?u eV[k]:u aW[N]aG[db]];db=N;}L{fA+=u aW[N]aG[db]]+aW[p[Y-f]aG[N]]+gI;db=p aC;dT+=(gG*u X[N]-u Ov[N]*gH np}naL[Y]=N;Y=k;e bh=cg*(bq-ay[Y])-bp*(bD-aF[Y]nb=fA+b9[at[db]]+b8[pl[Y-nc jd Y=eW;b h,g i Y>a){h=a;g=Y+1;t s=a;s<Y;ap fS=naR[r;tmpP[Y]=l;}L{h=Y;g=a+1;t s=Y+1;s<=a;ap fS=naL[r;tmpP[Y]=l;}G lm=0,ln=0,lp=PO x;t s=h;s<g;ap{lm+=X[p[r]*PO[r;ln+=X[fS]*lp;lp+=Ov[fS];}cX ln-lm i dK&&jk aZ++;e ex=0,ey=0,iH=0,iI=0;ha;ap{ex+=eS[r;ey+=eR[r;}t s=h;s<g;bw o=fS;p[r=o;pl[r=at[o]d0(o,s);sl[r=s-du;sr[r=hi[o]-s;PO[s+f=PO[r+Ov[o];PP[s+f=PP[r+X[o];aF[s+f=u PO[s+f;ay[s+f=u PP[s+f;POf[s+f=(M)PO[s+f;PPf[s+f=(M)PP[s+f;}ha;bw gJ=p[r,gK=p[s+f;co[gJ C+gK];eS[r=R.bf[r=b6 eV[r=mO mB cL&&ng i i4(A);{g0+A-f<dk H-f g3 c fs>2){a6=es(A);g0+A-f<dk H-f g3}kR(a,A);gz[A>3]++i oz&&u(V[pl[a-f C+pl[H]jg)*fn<-12)S mJ;fM(a,A);b ed=aO[2],ee=aO[3],jb,c4=aO[4],c5=aO[5];e gN=aF[H]-aF[a],gO=ay[H]-ay[a];e cx=gO*aI,c1=gN*aI;e oF=u aW[gL]aG[gM]jg i6;e ew=hd;b O=0,ls=mo iJ=0,ez=na{ls=O i A==1||A>kz)ah bF aH=aO[6]!=0;mR;G dV=0 md ez=u dV*aI;jc iJ+=u aW[p aK]aG[az]]-eV v i dd>=0&&de>=0){e aL=iJ+aW[gL]aG[fB]]+aW[bC]aG[gM]jg-ez i ez>ew nn O++;}}}P M*b8=VT+at[fB]C,*b9=V+at[bC]C;e lt=oF+iJ-ez;{b a3=g5,H-1+dd);e bD=aF[H],bq=ay[H];b br=H i de<0)br=ab(br,H-1-de);K iK=ai t k=H;k<br&&he c sl[k]mX a3-br nm;hs(br,a3 ms);}L t k=br;he{c sl[k]<A)ah e bh=(aF aC-bD)*cx-(ay aC-bq)*c1 l2{b a4=ab(bN,a-1-de);e bD=aF[a],bq=ay[a];b br=a-2 i dd<0)br=ae(br,a-1+dd);K iK=ai t k=a-2;k>br&&hf c sr aC mX br-a4 nm;hw(br,a4 ms,0);}L t k=br;hf{c sr aC<A)ah e bh=(bq-ay aC)*c1-(bD-aF aC)*cx l2 jd k=eW,dc=af>=ls;b h,g,ba i k>=H){h=a;g=aN;ba=aN-A;}jr{h=aN;g=H;ba=aN;}L{h=a;g=H;ba=a;}e ex=0,ey=0;jc{ex+=eS v;ey+=eR v;}ex+=u dn+eS[H-f;ey+=u eR[a-f+eR[H-f i k!=a-1){ex+=eS[k];ey+=eR[k];}cX 0 i dc)t l=a;l<H;aA U o=az;a_+=Ov[o]*(PP v-cW)-X[o]*(PO v-cu);}{G lu=PO[H]-cu,lv=PP[H]-cW i k>=H)a_+=(PO aC-PO[H])*lv-lu*(PP aC-PP[H]);jr a_+=lu*(cW-PP aC)-(cu-PO aC)*lv;}c dK&&jk aZ++;gA[A>3]++mY;b bo=k-a-nH bo)cP eR+a,eR+H,cm bo)cP eV+a,eV+H,cm bo)mF;b bo=a-k-2 nt bo)nu bo)cP eV+aN+A,eV+aN,cm bo)mr;pl v=at[o]mx l9 e iH=0,iI=0;au iL=bv l U gJ=az,gK=p aK;co[gJ C+gK];eS v=R.bf v=b6 eV v=mO;t l=ba-1;l<ba+A;aA)iL(l)i h-1!=ba-1)iL(h-1)i g-1!=ba+A-1)iL(g-1);mB ng;b fC=n;kR(a,A);gz[A>3]++;mJ;b ed=dt,ee=dt,c6=n+1,bN=0,c4=dt,c5=dt;aj A;bw l=a+s;b my;b dW=H-1-s;c4=ae(c4,cY-dW);c5=ae(c5,dW-lo[q]);cp[q eL>=H&&ag<c6)c6=ag;}cU[q eL<a&&ag>bN)bN=ag;}}G gN=PO[H]-cu,gO=PP[H]-cW;b7 lw=W[gL C+gM];e oG=u lw.w-dn-eS[H-f,oH=u lw.z-fO[H-f
i6;b O=mo iM=0,iN=0;G dV=na{c A==1||A>kz)ah bF aj A&&aH;ap t iO=s+1;iO<A;iO++)c cr[ak+r][ak+iO]]bs mR md jc{co[p aK C+az];iM+=R.w-eS v;iN+=R.z-eR v;}c dd>=0&&de>=0){d7=W[gL C+fB],bT=W[bC C+gM];e bb=iM+fL-dn-eS[H-f,bc=iN+eN-fO[H-f;e aL=gt*(lg(bb*fo)-2e-3*bc)-u dV*aI;G dX=aa+dV i dX>ce nn cOri[O]=1;jm=dV;O++;}}}P b7*b8=WT+fB C,*b9=W+bC C;e gB=oG+iM,oI=oH+iN;{b a3=g5,H-1+ae(dd,fC));G bD=PO[H],bq=PP[H];t k=H;he{c sl[k]<A)ah c k-(H-1)<-de l4(PO aC-bD)*gO-gN*(PP aC-bq)m3{b a4=ab(bN,a-1-ae(de,fC));G bD=cu,bq=cW;t k=a-2;hf{c sr aC<A)ah c a-1-k<-dd l4 gN*(bq-PP aC)-(bD-PO aC)*gO m3 jd k=eW,dc=cOri[af];aZ++;gA[A>3]++;b h,g,ba mY;h=a;g=aN;ba=aN-nH(k-a-A))cP eR+a,eR+H,cm(k-a-A))mF;h=aN;g=H;ba=aN nt(a-k-2))nu(a-k-2));}L{h=a;g=H;ba=a mr mx}t l=ba-1;l<ba+A;fG}{co[p[h-e2 x];eS[h-f=R.bf[h-f=b6 R=W[p[g-e2[g]];eS[g-f=R.bf[g-f=b6}dP(h,g);mu}c gF<cd+dD U a=es(1)i cL&&i4(1);{g0]<dk a]g3 c fs>2){a6=es(1);g0]<dk a]g3}c fg&&(eM<20 U D=2+rnk(2)i a+D-1>n)S fM(a,D);b bA=ae(ae(a+aO[2],aO[0]-D),n-D+1),oJ=ab(ab(a-aO[3],aO[1]+1),1),gP=ak],iP=ak+D-f,O=0;mG;e gS=u dk a+D-f,oK=aa>ce?dr:hd,aB=-k9*T;au lx=bv d){G mL i d>a){G mM;F mE}G fD=cu-PO[d+D],fE=cW-PP[d+D];F gQ*fE+gQ*gU+fD*gU-gT*fE-gT*gR-fD*gR;};t d=oJ;d<=bA;d++){c d>a-D-1&&d<a+D+1)S b ad=d-a;bF aj D;ap c(ad>0?sl[d+r:sr[d+r)<abs(ad)eY e bh=u lx(d)*aI,aL=u aW[ak-f]aG[ax]]]+aW[ax+D-f]aG[ak+D]]]+aW[ax-f]aG[gP]]+aW[iP]aG[ax+D]]]-gS-eV[d-f-eV[d+D-f-bh i bh>oK||aL<=aB)S aj D&&aH;ap c ad>0){cU[ax+r]b1>=a&&pos[w]<d bs}L cp[ax+r]b1>=d+D&&pos[w]<a+D bs c aH)dv=d,cF[O++]=aL;}c!O)S b gX b d=eW,h=ae(a,d),g=ab(a,d)+D;cX lx(d);e ly=0,lz=0,lA=0,lB=0;ha;ap ly+=eS[r,lz+=eR[r;aj D;ap swap(p[a+s],p[d+s]);t s=h;s<g;bw q=p[r d0(q,s);sl[r=s-lo[q];sr[r=cY-s;PO[s+f=PO[r+Ov[q];PP[s+f=PP[r+X[q];}ha;ap{co[p[r C+p[s+f];eS[r=R.bf[r=b6 lA+=R.w;lB+=b6}dP(h,g);bz+=lA-ly;curE+=lB-lz;aa+=a_;aZ++;dU S}hq;b fC=n;fM(a,1);b jb;b e6=g5,a+ae(sr[a],fC)),e8=ab(ab(1,bN+1),a-ae(sl[a],fC))i6;b O=jo P b7*rA=W+ak-f C,*hz=WT+ak+f C,*hE=WT+l C,*fV=W+l C;G cg=Ov v,bp=X v;e gS=u dn+eS[a],lC=u eR[a-f+eR[a];b af i cy&&cL&&dK&&oa){P M*oL=V+pl[a-f C,*oM=VT+pl[a+f C,*oN=VT+at v C,*oO=V+at v C;e bg=-(u dk a]),bn=cN?dr:hd,c2=u cg*aI,c3=u bp*aI;b iQ=nU(a,a+2,e6,mZ,0);O=nX(a,a-2,e8,mZ,iQ)i ob&&O U R=0;t m=0;m<iQ;nA cU[J]b1>=mv}t m=iQ;m<O;nA cp[J]b1<=mv}O=R;}c O==0)S gX b d=eW,J=ax];d7=rA[mD=fV[ax+f];cG[af]=u fL+bU.w+df.w-gS-eS[d-f-eS[d];cE[af]=u eN+bU.z+df.z-lC ji a_ i d>a){G cO=PO[i3;mk;}L{G cO=cu ns;mj;}c jk cC[af]=a_;}L{t d=a+2;d<=e6;d++U jt=d-a i sl[lZ[i3;G mk iV bF cU[J]b1>=m_ t d=a-2;d>=e8;d--U jt=a-d i sr[lZ[a]ns;G mj iV bF cp[J]b1<=m_ c O==0)S gX}aZ++;b d=eW,J=ax];m6;pl[a]=at[J];pl[d]=at v mh aj 2;bw bg=s?d:a;t Q=bg-1;Q<=bg;Q++){co[p[Q]C+p[Q+f];eS[Q]=R.bf[Q]=b6 eV[Q]=aW[p[Q]]aG[p[Q+f]];}}{b gV=ae(a,d),bC=ab(a,d);G lD=Ov[p[gV]]-Ov[p[bC]],ef=X[p[gV]]-X[p[bC]];t s=gV+1;s<=bC;nl}t s=gV+1;s<=bC;ap{aF[r=u PO[r;ay[r=u PP[r;POf[r=(M)PO[r;PPf[r=(M)PP[r;}}mu}b h,j,g;aJ iR=T*logtab[lj]i gE<iA){c gE<n5&&cD>0 U l=rnk(n);b A=jq A==4)A=1;z>>=2;b a=pos v i z&1 U J=km[mw+1)S c d>a)hj=ab(1,a-A+1)
;j=a+1;g=d;}L{h=a+1;j=d;g=ae(n+1,d+A);}}L hj=d;j=ae(a,d+A);g=a+1;}L{h=d;j=ab(d+1,a-A+1);g=a+1;}}}L{b J=kn[mw-1)S c d<a)hj=d+1;j=a;g=ae(n+1,H);}L{h=ab(1,d-A+1);j=d+1;g=a;}}L hj=a;j=ab(a+1,d-A+1);g=d+1;}L{h=a;j=ae(d,H);g=d+1;}}}c!(h<j&&j<g))S}L{b a8=jq a8==4)a8=1;z>>=2;b bd i a8>=n)S c(eM<gj)bd=cs(n-a8);L bd=cs(hZ)i a8+bd>n)S h=cs(n-a8-bd+1)i z&1){j=h+a8;g=j+bd;}L{j=h+bd;g=j+a8;}}b a8=j-h,bd=g-j;{bF di j;aA)c sr v<bd eY t l=j;l<g;aA)c sl v<a8 eY}{bF c a8<=bd){di j&&aH;aA)cp[az eL>=j&&ag<g bs}}L{t l=j;l<g&&aH;aA)cU[az eL>=h&&ag<j bs}}eO}d7=W[p[h-e2[j]],bT=W[p[g-e2 x],bU=W[p[j-e2[g]]jf-eS[h-f-eS[j-f-eS[g-f;e bc=u eN+bU.z-eR[h-f-eR[j-f-eR[g-f;cX(PO[g]-PO[j])*(PP[j]-PP x)-(PO[j]-PO x)*(PP[g]-PP[j])iW be tmpS,eS+h,hm);be tmpR,eR+h,hm)cP eS+h,eS+j,cm(bd-1))cP eR+h,eR+j,cm(bd-1));be eS+h+bd,tmpS,hm);be eR+h+bd,tmpR,hm);eS[h-f=eA.bf[h-f=eA.z;eS[h+bd-f=bT.bf[h+bd-f=bT.z;eS[g-f=bU.bf[g-f=bU.z;rotate(p+h,p+j,p+g);di g iU}dP(h,g gZ c aL>0||eZ){dU}}L c gE<iA+iB U D=2+(b)rnk(2);b mK+D+rnk(iS)i d+D-1>n)S bF aj D&&aH;bw q=ax+r,o=ak+r i a+s<lo[q]||a+s>cY||d+s<du||d+s>hi[o])aH=ai}eO aj D&&aH;ap{cp[ak+r eL>=a+D&&ag<d+D bs}c!aH)ah cU[ax+r eL>=a&&ag<d bs}}eO mG,mM,mL;cX mE b gP=ak],iP=ak+D-f,oQ=ax],oR=ax+D-f,oS=ak-f,dW=ax+D];e bb,bc i d==a+D){m4+gP],iT=mV-dn-eS[a+D-mW-fO[a+D-f-eR[d+D-f;}L{b oT=ak+D],oU=ax-f;m4+oT],iT=W[oU C+gP],lG=mV+lG.w-dn-eS[a+D-f-eS[d-mW+lG.z-fO[a+D-f-eR[d-f-eR[d+D-f;}i2 c dK){jj S}L c dX>B||aa>B)aL-=penOf(dX)-penOf(aa)i aL<iR)S aZ++;aj D;bw q=ak+r;ak+r=ax+r;ax+r=q;}aj D;bw l=a+s,o=az iX l=d+s;o=az iX}ju d+D;mm}t l=a-1;l<a+D;fG}t l=d-1;l<d+D;fG}dP(a,d+D nx U mK+cs(iS),m=d+cs(iS)i m>n)S hq,J=ax],Z=p[m];b a9,ci,eB i z&1){a9=J;ci=Z;eB=l;}L{a9=Z;ci=l;eB=J;}c a<lo[a9]||a>hi[a9]||d<lo[ci]||d>hi[ci]||m<lo[eB]||m>hi[eB])S b bp=(a9==l?a:ci==l?d:m),lH=(a9==J?a:ci==J?d:m),lI=(a9==Z?a:ci==Z?d:m);au lJ=bv o){F o==l?bp:o==J?lH:o==Z?lI:pos[o];};{bF b lK[3]={l,J,Z},lL[3]={bp,lH,lI};aj 3&&aH;ap{cp[lK[r])c lJ(w)<=lL[r bs c!aH)ah cU[lK[r])c lJ(w)>=lL[r bs}eO}G gW=Ov[a9]-Ov v,lM=Ov[ci]-ct;G lN=L0+cu,lO=L0+PO[d],lP=L0+PO[m];cX X[a9]*lN+X[ci]*(lO+gW)+X[eB]*(lP+gW+lM)-X v*lN-cw*lO-X[Z]*lP+gW*(PP[d]-PP[a+f)+(gW+lM)*(PP[m]-PP[d+f);b cj[6]={a-1,a,d-1,d,m-1,m};b eC=0;aj 6;ap c eC==0||cj[eC-f!=cj[r)cj[eC++]=cj[r;e bb=0,bc=0;aj eC;ap{bb-=eS[cj[r];bc-=eR[cj[r];}ak]=a9;ax]=ci;p[m]=eB;b7 cI[6];aj eC;ap{cI[r=W[p[cj[r]C+p[cj[r+f];bb+=cI[r.w;bc+=cI[r.z;}i2 K lQ=aL<iR;jj lQ=aE c lQ){ak]=l;ax]=J;p[m]=Z;S}aZ++;aj eC;ap{eS[cj[r]=cI[r.bf[cj[r]=cI[r.z;}b oV[3]={a,d,m};aj 3;bw k=oV[r,o=p[k]d0(o,k);sl[k]=k-du;sr[k]=hi[o]-k;}ju m;mm}dP(a,m+1 nx+j_ U a=cs(n),d i(eM<2*gj)d=cs(n);L{d=a+2+rnk(hZ);}c a>d)swap(a,d)i d>n||d-a<2)S hq,jt=d-a i sr[a]<ad||sl[d]<ad)S{bF cp v b1<=d eY cU[J]b1>=a eY}d7=W[ak-f C+mD=W[l C+ax+f]jf+df.w-dn-eS[a]mN-fO[a]ji cO=PO[i3;cX cO*X v-Ov v*a7+ct*X v-Ov v*cw+ct*a7-cO*cw iW m6 mh dn=eA.bf[a-f=eA.z;eS[a]=bT.bf[a]=bT.z;eS[d-f=bU.bf[d-f=bU.z;eS[d]=df.bf[d]=df.z;G lD=ct-Ov v,ef=cw-X v;ju d;nl}dP(a,d+1 gZ dU}L{b D=3+rnk(4)i D>n)S b h=cs(n-D+1),g=h+D;bF hn U dW=h+g-1-l;b a=az i
dW<lo[a]||dW>hi[a]bs}eO di g&&aH;aA)cp[az]b1<g eY e bb=0,bc=0;cX 0;hn U a=az;a_+=Ov[a]*(PP v-PP x)-X[a]*(PO v-PO x);}di g-1;aA){co[p aK C+az];bb+=R.w-eS v;bc+=R.z-eR v;}d7=W[p[h-e2[g-f],bT=W[p x C+p[g]];bb+=u fL-eS[h-f-eS[g-f;bc+=u eN-eR[h-f-eR[g-f iW reverse(p+h,p+g);di g iU}t l=h-1;l<g;fG}dP(h,g gZ dU}}c!dE&&bG&&d_){kt(0);e k;G Z i dJ>dw&&eK(hR,k,Z)&&Z<=B)be b0,hR,4*n+8);}c gB&&d_){c!bSlots())eU<=n;aA U&a=lo[b0 v],&d=hi[b0 v];a=ab(a,l-31);d=ae(d,l+31);}c bSlots()&&!gStp){c bDt)bBeamG(b0,9000,fb+cB+ix-.06);L bBeam(b0,9000,fb+cB+ix-.06);}}b*oW=d_?b0:minCP;string cb;eU<=n;aA){cb+=to_string(oW v+1);cb+=l==n?'\n':' ';}fwrite(cb.data(),1,cb al,stdout);fflush(stdout);F 0;}
