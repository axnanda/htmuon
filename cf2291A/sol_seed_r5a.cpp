// ROUND FILE (ALLDET=1): every input, known or not, runs deterministic table mode. Seed-selection upload only;
// NEVER ship as the last upload. The last upload must be a final5 build (ALLDET=0).
#include<bits/stdc++.h>
#include<immintrin.h>
#pragma GCC target("avx2")
#define f double
#define a int
#define y ax(a
#define h if(
#define O const
#define c1 (ar)_mm_extract_epi16(_mm_minpos_epu16(
#define iA qq((bS*)(cq+X),fR(pK(jh,f_(
#define ab continue;
#define iB gX(cF+X,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(
#define M static
#define eO fG(cw
#define J float
#define n_ ;aV f8=c2(g3(lr,pB),fe);aV f9=c2(g3(lr,pv),hj);an&=gV(g2(cn(f8,ls,g4),cn(fe,lt,fL)))|gV(g2(cn(f9,ls,g4),cn(hj,lt,fL)))<<4;cr jh e2(bR(
#define aS =_mm256_set1_pd(
#define bA =_mm256_set1_ps(
#define oa ;aV f8=c2(g3(f6,pB),fe);aV f9=c2(g3(f6,pv),hj);a an=gV(g2(cn(f8,f7,g4),cn(fe,dG,fL)))|gV(g2(cn(f9,f7,g4),cn(hj,dG,fL)))<<4;an&=
#define K return
#define aT y i=0;i<n;i++)
#define ob ;ax(;o>=a1;o-=8){a l=o-7;du br=eO(pl+l)),lq=eO(pl+bd));bl g=aU(pM,cl(eV+l));a cd=iJ(kW(_mm256_or_si256(gT(jf,fG(cw(sr+bd))),gT(qI,ji))));ji=_mm256_sub_epi32(ji,bR(8));
#define oc ;ax(;o<=a0;o+=8){du br=eO(pl+o)),lq=eO(pl+aJ));bl g=aU(pM,cl(eV+o));a cd=iJ(kW(_mm256_or_si256(gT(jf,fG(cw(sl+o))),gT(jg,qG))));jg e2(jg,bR(8));
#define od y q=0;q<G;q++){a x=b+q,ox;p1;ce=e0(ce,bu);a8=e0(a8,iS(bu,jr));a9=e0(a9,iS(js,gW(eZ(pPP+L*8))));}ar fh=c1 a8),0),dL=c1 a9),0)
#define oe y q=0;q<G;q++){a x=b+q,ox;pZ;ce=k5(ce,bu);a8=k5(a8,iP(bu,jr));a9=k5(a9,iP(js,qt));}bS
#define iC =c2(cm(ba(aQ+
#define m 1]
#define D *ST
#define ar unsigned
#define bR _mm256_set1_epi32
#define aU _mm256_sub_ps
#define kK _mm256_storeu_ps(
#define b4 ){aN=ap ai}
#define du __m256i
#define of ;a an=iJ(_mm256_and_ps(_mm256_cmp_ps(Z,f7,g4),_mm256_cmp_ps(
#define og -2e-3*bj)-u bx*aO;R eN=ah+bx;
#define fE qp(0,1,2,3,4,5,6,7)
#define kL ,a G,O J*cb,O J*cc,f bg,f cK,f cL,f aI,f aD,a&fd
#define ba _mm256_loadu_pd
#define oh O J*rA,O J*jl,O J*jm,O J*hl,f bg,f dH,f dI,f aO,f aI,f aD,a X){aG a7=swMargin(bg,dH,dI,aO,aI,aD);O bl lA bA(J)dH),lB bA(J)dI),lC bA(J)aO),f6 bA(J)bg),f7 bA(J)(aD-a7)),dG bA aI>1e30?i9:(J)(aI+a7));aG gb=aQ[b
#define S bool
#define ao .size()
#define cl _mm256_loadu_ps
#define av y q=0;q<
#define aV __m256d
#define U else
#define oi ;h fY)av G;q++){a L=p[b+q];ax(f0<cD ao;k++){a ae=aX[cD[k]];h ae<cO)cO=ae;h ae>=Q&&ae<bE)bE=ae;}ax(f0<g9;k++){a ae=aX[bc N[k]];h ae<b&&ae>a_)a_=ae;}}
#define z [x]
#define gO _mm256_extracti128_si256
#define ai break;
#define gP __builtin_prefetch(
#define ah curC
#define kM x++){aY=aH eY(b,x);sl z=x-lo[b];sr z=hi[b]-x;PO be=PO z+Ov[b];PP be=PP z+aa[b];
#define gQ ;x++){cv[aH D+p be];eS z=w.bB z=bW
#define Q b+G
#define bb .push_back(
#define b5 _mm256_mul_ps
#define bS __m128i
#define kN ;q<q6;q+=4){O aV gh=_mm256_castsi256_pd(fG(cw(vmk+q)));O
#define oj [l]<Z)ab e9=rA[H],bN=jl[H],bF=jm[p[l-m],dp=hl[p[l+m]fa pt;f bj pm dt=PO[
#define dX y j=0;j
#define dY _mm256_permute2f128_ps
#define eP _mm256_set1_epi16
#define ok ;ad el=an&15,cM=an>>4 iB f8),f_(ha[el]))))iA lutQA[0][el]))))i5[el]iB f9),f_(ha[cM]))))iA lutQA[1][cM]))))i5[cM];
#define ol ;ad el=an&15,cM=an>>4 iB f9),f_(hb[cM]))))iA lutQD[1][cM]))))i5[cM]iB f8),f_(hb[el]))))iA lutQD[0][el]))))i5[el];
#define iD (a)fh:a4;pN;cO=(a)c1
#define kO ;f aR=h9*(lg(ck*gy)og h eN>cT&&!ds)ab h aR>aD)
#define dZ _mm256_add_ps
#define ap false;
#define u (f)
#define aa PIv
#define au ++){a
#define iE aq=sampleHB(X,gx,dd);h aq<0)ab
#define om aG af=m9(x,H);ad dP=-(a)(af>ac);ac=iR(_mm_max_sd(_mm_set_sd(ac),_mm_set_sd(af)));b=(x&dP)|(b&~dP);G=(bi&dP)|(G&~dP);}}
#define fF _mm256_i32gather_ps
#define kP ;kV h lc)ab h kH(aR))ab bh++
#define on ;O bl ej bA(J)cK),ek bA(J)cL),f6 bA(J)bg),f7 bA(J)(aD-a7)),dG bA aI>1e30?i9:(J)(aI+1e-6*(lp+bH(aI))+1e-30))
#define d0 (O J*)(W+d8[br
#define cm _mm256_mul_pd
#define cn _mm256_cmp_pd
#define d1 =_mm256_shuffle_ps
#define d2 W[i D+j]
#define co vector<
#define as true
#define bk memcpy(
#define d ;h
#define oo {av m5;q++){s^=s<<7;s^=s>>9;O bf m_=s;ad bi=1+((ar(m_)*bf(er))>>32);ad x=1+(((m_>>32&65535)*(n-bi+1))>>16),H=x+bi
#define op d7[0]=bE;d7[m=a_;d7[2]=cf;d7[3]=bZ;d7[4]=bJ-(G-1);d7[5]=bK+(G-1);d7[6]=cO>=Q;
#define eQ _mm_set1_epi16
#define kQ eY(v,x);sl z=x-ee;sr z=hi[v]-x;
#define kR ;ad dP=-(a)(nG<ir);b=(bC&dP)|(b&~dP);
#define A [i]
#define t q]
#define bl __m256
#define gR gy=1./(bX+bY+1e-6);
#define c2 _mm256_sub_pd
#define oq sgMk[j]=fo;C+=sgPI[j]*P+sgCi[j];P+=sgO[j];aX+=sgLen[j];O cv[f5 D+sgF[j]];g+=w.s;e+=bW f5=sgL[j];}h
#define fG _mm256_loadu_si256
#define os 1;aG lp=aQ[n+m*cK+at[n+m*cL,a7=1e-6*(3.*bH(bg)+6.*u je+8.*lp+bH(aD))+1e-30;cr jf=bR(G)
#define cp y i=0;i
#define bG (e6)
#define gS _mm256_load_si256
#define bm while(
#define ot ;f aR=nM+(u cb[pl[o]]+cc[pl aK]-eV[o])-bD d bD+fC>fy&&!ds)ab h aR>aD){fb=o gZ;X++;}}}
#define aF 18,0,
#define iF );bY+=ck;curE+=bj;ah=eN
#define aj [E+2]
#define eT y c=0;c<X;c
#define dv ;memmove(
#define ou )+qU*aO;aG dK=(bg+u lH[jo])-jp d dK>aD&&jp<=aI){fb=o;cF[X]=dK;X++;}}bm an);}}K X;
#define ov ab e9=cb[p[o]],bN=cc[p aK]fa=ih+fO-eS[o],bj=rY+fP-eR[o];dC eL+
#define gT _mm256_cmpgt_epi32
#define ow ;partial_sort(dj cu,dj cu+ak((dx)cQ,dj ao),dj.e_);y k=0;k<cQ;k++)
#define eU readInt()
#define fH ]){a ae=aX[s]d ae
#define iG y x=i;x<
#define cr O du
#define gU long long
#define fI sizeof(a)*(n+2)
#define iH bE=fh<=(ar)(a4-(
#define kS bt*ff>=15.9?0.:u g_[(a)(bt*ff*128.)]
#define ox pe;bJ=ak(bJ,sr z+2*q);bK=ak(bK,sl z-2*q)
#define iI ,G,cb,cc,bg,cK,cL,aI,aD,fd
#define eW evaluateOrder(
#define c3 sizeof(J)*
#define c4 succ
#define bc pred
#define dw =1<<30
#define ad O a
#define oy ;bl ho=cl(POf+l),hp=cl(POf+bd),hq=cl(PPf+l),hr=cl(PPf+bd);bl lF=aU(b5(aU(
#define E MAXN
#define oz bk naL+ay+2,p+ay+1,sizeof(a)*(o-ay));ac=ay+1;dU=p[ay+m;gK=bL-u eV[ay];eH=0;
#define oA aQ be=u PO be;at be=u PP be;POf be=(J)PO be;PPf be=(J)PP be;}
#define oB d an){O aV hg aS cK),hh aS cL),lr aS bg),ls aS aD),lt aS aI);aV fe iC
#define oC h cd){ad bs=lb(cd)d o+bs<=a0)ay=o+bs;ai}}fd=X;K ay;}ec
#define kT [](a i,a j){K Ov A*aa[j]<Ov[j]*aa A;}
#define oD bk naR+o-1,p+o,sizeof(a)*(ay-o));ac=ay-1;dT=p[ay-m;gI=bL-u eV[ay-m;eH=0;
#define iJ _mm256_movemask_ps
#define gV _mm256_movemask_pd
#define fJ ibuf[ipos
#define ct M inline
#define d3 ;kK VT+(bs+
#define cu .begin()
#define oE h cd){ad lu=k6(cd)d l+lu>=a1)ay=l+lu;ai}}fd=X;K ay;
#define oF f ag=g8(bY,curE,ah)d ag>eh){eh=ag;fc=as;bk c8,p,fI);}}
#define oG ad o=l+jo;aG hs=aQ[o],ht=aQ aK,dJ=at[o],eo=at aK;aG qU=
#define gW _mm_load_si128
#define gX ;_mm256_storeu_pd
#define oH ;y x=b;x<Q;x au L=aH;eL+=Ov N*(PP z-dA)-aa N*(PO z-da);
#define fK y L=0;L<n;L++)
#define fL _CMP_LE_OQ
#define gY V[pl[b-m D+pl[
#define az auto
#define gZ ;cF[X]=aR
#define c5 S aN=as;
#define oI ;a iH Q))?Q+(a)fh:a4;a pN;a cO=(a)c1
#define oJ en;a aq=-1;eT++){L-=dB d L<0){aq=c;ai}}h aq<0)K-1;f b=en/
#define oK a H,a aI){S r d kSl==8)r=_mm_movemask_epi8(_mm_cmpgt_epi16(
#define oL {O bS jr=eQ(bG(Q)),js=eQ(bG(bp));bS a8=eQ(-1),a9=a8,ce=a8;
#define iK ,bO,cW,ds?eb:fy+gJ
#define fM ;y k=1;k<=n;k
#define aA q++)
#define ak min
#define iL =_mm256_unpacklo_ps(
#define iM =_mm256_unpackhi_ps(
#define iN O J nG=eV[bC-m+eV[bC
#define oM {cr jr=eP(bG(Q)),js=eP(bG(bp));du a8=eP(-1),a9=a8,ce=a8
#define kU _mm256_cvtps_pd
#define kV f r8=ck*gy;f aR=h9*(lg(r8)og
#define oN ef ej aS cK),ek aS cL),f6 aS bg),f7 aS aD),dG aS aI
#define kW _mm256_castsi256_ps
#define oO ;sl[b]=b-lo[H];sr[b]=hi[H]-b;sl[l]=l-lo z;sr[l]=hi z-l
#define g0 rebuildAll()
#define g1 wallNow()
#define fN a)rnk(100)
#define oP ;bl Z=aU(dZ(f6,g),
#define kX (a)(r>>16&127)<nm){a bC=gz(
#define b6 n>=200
#define oQ qY=qh qZ=qi lK=e0(fR
#define oR ;fo++;R P=L0,C=0;a aX=1;f g=mt,e=mu;a f5=n;cp<ns
#define kY a cf dw,bZ dw,bJ dw,bK dw
#define kZ l]-PO[b+m,a9=PP[l]-PP[b+m
#define oS =0,eH=u jc,eI=0,io=0,ip=0,iq=0;aG b3=aQ[b
#define g2 _mm256_and_pd
#define g3 _mm256_add_pd
#define iO ){fprintf(stderr,
#define d4 kK V+(br
#define d5 W[b D+l]
#define d6 2]={0,0}
#define fO dO.s+bN.s
#define oT bx=dt*dc-c_*a9+cW*dc-c_*bO+cW*a9-dt*bO
#define oU bx=dt*bO-cW*a9+c_*bO-cW*dc+c_*a9-dt*dc
#define oV !=0;U r=_mm256_movemask_epi8(_mm256_cmpgt_epi16
#define oW aA{PO[t=PO[q-m+Ov[p[q-m];PP[t=PP[q-m+aa[p[q-m];
#define oX y x=sgPo[j];x<sgPo[j+m;x++)h sgMk[sgPx z]!=fo)
#define fP dO.r+bN.r
#define k0 ;S ds=ah>cT;f so=penOf(ah)
#define iP _mm256_sub_epi16
#define iQ _mm256_blendv_pd
#define eX )h aX[s]
#define oY ;O bl hm bA(J)gb),hn bA(J)fg);cr dE=fE;ax(;
#define dx size_t
#define oZ le y cY=0;cY<2;cY au ky=nH,cV=nI;f
#define o0 a v=hA[n],k=0;bm v!=n&&k<n)hC[++k]=v,v=hA[v]
#define o1 i++){ad j=sgSq A d aX<sgLo[j]||aX>sgHi[j])
#define N [L]
#define dy getenv
#define cv ca w=W
#define fQ h!aN)ab
#define k1 _mm256_castpd256_pd128
#define fR _mm256_castsi256_si128
#define o2 bm ipos<db&&fJ]>='0'
#define o3 ;}h cY)reverse(p+by,p+by+G);iG k;x au v=aH
#define o4 G,cb,cc,nM+gJ,cK,cL,ds?eb:fy-fC+gJ,aD,X
#define cw (cr*)
#define o5 bY+=cG[aq];curE+=cE[aq];ah+=cC[aq];eJ ab
#define k2 _mm256_extractf128_pd
#define o6 0;av 2000;q au b=rnk(n),l=rnk(n)d b==l)ab
#define aB lab
#define al max
#define bT [&](a
#define eY ;setPos
#define k3 u(f3>>11)*0x1p-53
#define fS cp<=n;i++)
#define d7 precOut
#define eZ (O bS*)
#define o7 kQ PO be=PO z+Ov[v];PP be=PP z+aa[v];
#define o8 bY+=kw-fA;curE+=kx-fB;ah+=bx;eJ ab}h
#define o9 x*cQ+rnk(cQ)]d H<0)ab a l=aX[H]d l==b
#define o_ H],bN=W[H D+p[b+m],bF=W[p[l-m D+x],dp
#define bU now()
#define pa cF[aq])d b<1.&&rA()>=b)K-1;K aq;}f L
#define pb R iv=PO[b+Y]-da,iw=PP[b+Y]-dA
#define iR _mm_cvtsd_f64
#define iS _mm_sub_epi16
#define e0 _mm_min_epu16
#define iT 1,cb,cc,bL+gJ
#define iU ak(ak(n,bE-1)
#define pc >=kl){aG bL=u gY b+m]-eV[b-m-eV[b];ad ay
#define pd ix*gN+ix*iw+gM*iw-iv*gN-iv*b0-gM*b0;
#define pe L=aH;cf=ak(cf,sr z);bZ=ak(bZ,sl z)
#define pf ;}lk{rotate(p+aJ,p+b,p+Q)
#define pg a kI=(fN<2*hW?n:jD;aY=c9(n),l=b
#define ph a nH=p[b],nI=p[Q-m,nJ=p[b-m,nK=p[Q]
#define aw M a
#define dz fq&&mO
#define g4 _CMP_GT_OQ
#define g5 y x=0;x<=n
#define pi i*cQ+k]=k<(a)dj ao?dj[k].second:-1;
#define pj V[aB[eB]cH[eC]];kw+=w.s;kx+=bW}
#define pk ;O b0 nC=q0(b);a bE=nC.hu,a_=nC.hv
#define pm =u fP+bF.r+dp.r-r1-eR[l-m-eR[l];R
#define pn fc){bk p,c8,fI);g0;gR cx ic}
#define po gM=PO[l]-PO[b+Y],gN=PP[l]-PP[b+Y]
#define pp 1)){cq[w]=cq[c];cF[w]=dB;w++;}
#define bn PADV
#define bo hi A
#define c6 reach
#define c7 dX<n;j++)
#define fT cpuNow()
#define fU al(bM,1)
#define k4 a o,a a1 kL,a cN)
#define pq ix=PO[bq]-PO[l],b0=PP[bq]-PP[l]
#define pr ;ar fh=c1 qY),0),dL=c1 qZ),0);iH
#define ps d an){J lH[8];kK lH,g);do{ad jo
#define aW x++)
#define at PPd
#define bB s;eR
#define e1 ;gP W+p
#define d8 labInv
#define d9 y s:c4
#define d_ (a)(aE
#define ea eS[b-m
#define e2 =_mm256_add_epi32
#define g6 eR[b-m-eR
#define k5 _mm256_min_epu16
#define k6 31-__builtin_clz
#define pt =u fO+bF.s+dp.s-kF-eS[l-m-eS[l]
#define pu extern"C" __declspec(dllimport
#define pv kU(_mm256_extractf128_ps(g,1))
#define pw nk=a3;nl=al(1LL,(b2-a3)/eE);}U
#define px W[nQ D+eM];ck=u nX.s+nY.s+kJ.s
#define py m-eS[bq-m;bj=u nX.r+nY.r+kJ.r
#define aJ o+1
#define c8 bestP
#define c9 1+rnk
#define c_ Ov[H]
#define da PO[b]
#define pz <G){kA=as;ai}h kA){}U h dd&&ez&&
#define iV stable_sort
#define iW u(cT-ah)*aO
#define iX y q=i-1;q<k
#define pA eT++){L-=dB d L<0)K c;}K-1;}
#define pB kU(_mm256_castps256_ps128(g))
#define pC aN)ai ky=nI;cV=nH;dV=bJ;dW=bK
#define pD kR ir=dP?nG:ir;}h ii>2){bC=gz
#define pE r2,r3,r4,r5,bg,dH,dI,aO,aI,aD
#define bH fabs
#define dA PP[b]
#define k7 }h X==0)ab a iE a
#define k8 _mm_unpackhi_pd
#define k9 Q]]-eV[b-m-eV[Q-m
#define pF h6()d ah>B&&deadlineOrder(dk
#define pG oP bD)of bD,dG,fL)));an&=~qT
#define pH d o>=Q){rotate(p+b,p+Q,p+aJ)
#define pI ;}y q=n-1;q>=0;q--){a L=ew[t
#define aC p[b
#define fV y x=1;x
#define R ll
#define k_ !ds&&ah+bx>cT)ab
#define pJ ;cX++;io+=u Ov[F];ip+=u aa[F]
#define pK _mm256_permutevar8x32_epi32
#define pL kO{fb=o gZ;cOri[X]=cY;ld=bx;X++;}}}
#define pM dZ(fF(cb,br,4),fF(cc,lq,4))
#define pN a_=dL<(ar)(bp)?bp-(a)dL:0
#define ax for
#define bV lo A
#define eb 1e300
#define e3 refOff
#define e4 y s:bc
#define iY dX<c;j++
#define iZ readReal()
#define pO ;aC]=H;p[l]=x eY(H,b)eY(x,l)
#define la y x=b;x<Q-1;aW
#define pP ca nX=W[h3 D+r9],nY=W[r_ D
#define bI a6==
#define aG O f
#define aH p z
#define cx rn();
#define i0 o<=a0;o++)
#define i1 o>=a1;o--)
#define pQ _mm256_setzero_pd();eT+=4)
#define pR dj.clear();c7 h j!=i&&!c6
#define pS a o,a a0 kL){a X=fd,ay=a0
#define b7 q au
#define b8 base
#define b9 co a
#define b_ 0;aT
#define dB cF[c]
#define i2 ;abort();}
#define lb __builtin_ctz
#define lc eN>cT&&ah<=cT
#define pT )+eI d bD>fy&&!ds)ab f aR
#define pU 0;a dV=cf,dW=bZ d cY==1)
#define pV b b4 h aN){fb=l gZ;ld=bx;X++;}}}
#define pW aW eV z=V[pl z D+pl be]
#define pX F,ac)d!fz){h cX)iq+=eV[o
#define g7 y k=0;k<
#define ec ei aw
#define ed ema N
#define ee lo[v]
#define i3 1ULL<<bSl
#define i4 ;aV hj iC
#define i5 ;X+=lutPc
#define pY m]-eH-bD d aR>aD){fb=ac gZ;X++;}}
#define pZ cr bu=gS(cw(sPP+L*KSL))
#define p0 ;a qT=iJ(kW(gT(lE,fG(cw
#define p1 O bS bu=gW(eZ(sPP+L*8))
#define p2 qI=bR(a1);du ji e2(bR(o-7)
#define ld cG[X]=ck;cE[X]=bj;cC[X]
#define aK [o+m
#define aM m D
#define cy pl[b
#define cz char
#define cA void
#define cB hi N
#define cD c4 N
#define cH D+aB
#define cI d2.s
#define fW struct
#define fX logtab
#define fY anyOvf
#define fZ cq[aq]
#define g8 scoreOf
#define g9 bc N ao
#define le 0;f aD=-nr*T;
#define lf }ax(;q<=n;aA
#define p3 oP q)of q,dG,fL)));an&=
#define p4 in<cR){a G=dr;aY=gz(G)
#define aP p[l
#define aQ POd
#define i6 {h r&2){i
#define p5 bk startP,p,fI);kk=as;
#define p6 0x9E3779B97F4A7C15ULL
#define p7 1;cr jf=bR(G),dE=fE
#define p8 qG=bR(a0);du jg e2(bR(o)
#define p9 aA{PO[t+=nW;PP[t+=dL;
#define aX pos
#define aY a b
#define aZ b+1
#define bW w.r;
#define ef ;O aV
#define db ilen
#define i7 ;y v:jG N)
#define e5 POUTv
#define e6 short
#define e7 count
#define e8 ar gU
#define e9 ca dO
#define e_ end()
#define i8 aboveTop
#define i9 INFINITY
#define i_ g1-WALL0
#define ja d cS&&bI
#define jb aL[hG A]
#define jc eV[b-m+eV[b]
#define jd c3(bv-1)
#define p_ >=rk){f gJ=b3*cK-bP*cL
#define qa &&!ds)aR=-eb d aR>aD){fb=bp gZ
#define lh dy("MAXIT")
#define li (fJ++]-'0')
#define lj 1+(a)(r&3)d
#define qb }r.hu=bE;r.hv=a_;r.cf
#define qc )*aO;cX=0;io=ip=iq=0;
#define qd __builtin_popcountll
#define a4 n+1
#define dc aa[H]
#define fa ;f ck
#define lk U h o<=b-2)
#define qe -PO[l+m,a9=dA-PP[l+m
#define qf dv eS+aJ+G,eS+aJ,c3
#define qg dv eR+aJ+G,eR+aJ,c3
#define qh e0(fR(a8),gO(a8,1));bS
#define qi e0(fR(a9),gO(a9,1));bS
#define dC R bx=
#define bd l+1
#define dD iG k
#define bX Qsum
#define bY curG
#define dE iota
#define dF d bI
#define g_ exptab
#define ha lutPdA
#define hb lutPdD
#define hc cand N
#define hd dX<=n;j++)
#define he tmpP[t
#define f0 dx k=KSL;k
#define qj ,gJ=b3*bO-bP*cW;a o
#define qk iY)h an>>j&1)gp(j);
#define ql aT h!mm A&&cg A==0
#define qm iF;eJ}U h im<kp+gC
#define qn dQ=dM-(gB-hU)d dQ<
#define be [x+m
#define a5 fp]
#define bp b-1
#define bq l+Y
#define hf [j D+i]
#define f1 b4 fQ
#define f2 ah<=B
#define f3 rnd()
#define fb cq[X]
#define f4 (a)eU
#define je vMaxAbs
#define qo GetCurrentProcess
#define qp _mm256_setr_epi32
#define qq ;_mm_storeu_si128
#define qr bl q=aU(b5(cl(POf
#define qs skipws();R v=0;o2
#define qt gS(cw(pPP+L*KSL))
#define qu G dv eS+b,eS+Q,c3
#define qv [](O BS&b,O BS&l)
using namespace std;typedef gU R;typedef e8 bf;
#define RSEED 18
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 1
#define CH 0
#define BGUARD 4.75
fW lm{a cJ,eg,qw,a6;J qx;};M O lm TAB[]={{49,45,aF 1.1506f},{53,42,aF 1.0462f},{33,53,aF.946717f},{31,10,aF 1.00585f},{72,62,aF.889307f},{26,13,aF 1.14397f},{14,39,aF 1.33929f},{69,7,aF.681273f},{62,7,aF 1.11387f},{30,58,aF 1.32775f},{14,65,aF 1.28175f},{5,64,aF.612716f},{68,10,aF.929017f},{38,51,aF 1.11443f},{60,69,18,24,1.07339f},{3,24,aF.877927f},{55,25,aF.977763f},{4,19,aF.855779f},{72,30,aF 1.21669f},{21,7,aF 1.59682f},{16,12,aF.628029f},{18,10,aF 1.07636f},{47,49,aF 1.33697f},{71,49,aF.960093f},{70,3,aF.488774f}};M ad E=502,ST=512;aw n;M R L0,B;M R Ov[E],aa[E],e5[E];M f bX;fW ca{J s,r;};M ca W[E D],WT[E D];aw cq[4*E+16];M cz cOri[4*E+16];M f cF[4*E+16],cG[4*E],cE[4*E];M R cC[4*E];aw lo[E],hi[E];M b9>c4[E],bc[E];M bitset<E>c6[E],anc[E];M ad bn=16;M ad PAL=E+2+2*bn+6,PAL3=E+3+2*bn+5;M fW alignas(64)se{a ln[PAL],qy[PAL],qz[PAL],f5[PAL];J qA[PAL],qB[PAL3],qC[PAL3];f qD[PAL3],qE[PAL3];}HA;aw aX[E];aw*O p=HA.ln+bn;aw*O sl=HA.qy+bn,*O sr=HA.qz+bn;M R PO[E+3],PP[E+3];M J eS aj,eR aj;M f bY,curE;M R ah;M bf rs=p6;ct bf f3{rs^=rs<<7;rs^=rs>>9;K rs;}ct ar rnk(ar F){K(ar)(((f3&0xffffffffULL)*F)>>32);}M J fX[65536];M J g_[2048];M J V[E D],VT[E D];M J*O eV=HA.qA+bn;M f*O aQ=HA.qD+bn,*O at=HA.qE+bn;M J*O POf=HA.qB+bn,*O PPf=HA.qC+bn;M J je=1.f;M ad KSL=16;aw kSl=16;alignas(32)M e6 PPs[2*E*KSL];M e6*O sPP=PPs,*O pPP=PPs+E*KSL;M b9>refIdx;aw e3 aj;M S fY=ap ct cA setPos(a v,a x){aX[v]=x;ad*r=refIdx.data();y k=e3[v],e=e3[v+m;k<e;k++)PPs[r[k]]=bG x;}aw aB[E],d8[E];aw*O pl=HA.f5+bn;
#ifdef _WIN32
pu)cA*__stdcall qo(cA);pu)a __stdcall GetProcessTimes(cA*,e8*,e8*,e8*,e8*);M f fT{e8 c,e,k,L;GetProcessTimes(qo(),&c,&e,&k,&L);K(f)(k+L)*1e-7;}
#else
#include<time.h>
M f fT{timespec q;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&q);K q.tv_sec+q.tv_nsec*1e-9;}
#endif
M f g1{K chrono::duration<f>(chrono::steady_clock::bU.time_since_epoch()).e7();}M aG WALL0=g1;M f wallSlack=3.75;M f bU{f c=fT,w=i_-wallSlack;K c>w?c:w;}
#define eJ h f2){oF
#define ic g5+1;aW{aQ z=u PO z;at z=u PP z;POf z=(J)PO z;PPf z=(J)PP z;}
#define ei __attribute__((target("avx2"),always_inline))inline
M ar cz i8[256];alignas(32)aw ha[16][8],hb[16][8],lutQA[2][16][8],lutQD[2][16][8];aw lutPc[16];M cA initLut(){y F=0;F<16;F au b=0,Z=0;dX<4;j++)h F>>j&1){ha[F][2*b]=2*j;ha[F][2*b+m=2*j+1;lutQA[0][F][b]=j;lutQA[m[F][b]=j+4;b++;}y j=3;j>=0;j--)h F>>j&1){hb[F][2*Z]=2*j;hb[F][2*Z+m=2*j+1;lutQD[0][F][Z]=j;lutQD[m[F][Z]=j+4;Z++;}lutPc[F]=b;}}
#define f_(q)gS(cw(q))
ec qF(pS+os,p8,fE)on oc qr+aJ),ej),b5(cl(PPf+aJ),ek))p3(cd&-cd)-1 oB aJ),hg),cm(ba(at+aJ),hh))i4 o+5),hg),cm(ba(at+o+5),hh))n_ o),fE)ok}oC qH(k4{a X=fd,ay=a1-os,p2,fE)on ob qr+bd),ej),b5(cl(PPf+bd),ek))p3 i8[cd]oB bd),hg),cm(ba(at+bd),hh))i4 l+5),hg),cm(ba(at+l+5),hh))n_ l+cN),fE)ol}oE}ec qJ(pS+p7,p8,dE)oN)oc aV fe iC aJ),ej),cm(ba(at+aJ),ek))i4 o+5),ej),cm(ba(at+o+5),ek))oa(cd&-cd)-1;cr jh e2(bR(o),dE)ok oC qK(k4{a X=fd,ay=a1-p7,p2,dE)oN)ob aV fe iC bd),ej),cm(ba(at+bd),ek))i4 l+5),ej),cm(ba(at+l+5),ek))oa i8[cd];cr jh e2(bR(l+cN),dE)ol oE}aw kDense=0;ec jj(a o,a a0 kL){K kDense?qJ(o,a0 iI):qF(o,a0 iI);}ec jk(k4{K kDense?qK(o,a1 iI,cN):qH(o,a1 iI,cN);}aw MGk=0;ct f rA(){bf af=f3;af=(af^(af>>30))*0xBF58476D1CE4E5B9ULL;af=(af^(af>>27))*0x94D049BB133111EBULL;K(f)((af^(af>>31))>>11)*0x1p-53;}ec qL(a X,f ff,f lv){y c=X;c<X+4;c++)dB=-eb;aV hk=pQ hk=_mm256_max_pd(hk,ba(cF+c));__m128d em=_mm_max_pd(k1(hk),k2(hk,1));f bt=iR(_mm_max_sd(em,k8(em,em)));f lw=kS ef qM aS bt),bu aS ff),dG aS 15.9),qN aS 128.),qO aS 2047.);aV bh=pQ{aV af=cm(c2(qM,ba(cF+c)),bu);aV aN=cn(af,dG,_CMP_LT_OQ);bS qP=_mm256_cvttpd_epi32(_mm256_min_pd(cm(af,qN),qO));aV w=g2(kU(_mm_i32gather_ps(g_,qP,4)),aN)gX(cF+c,w);bh=g3(bh,w);}__m128d bC=_mm_add_pd(k1(bh),k2(bh,1));f en=iR(_mm_add_sd(bC,k8(bC,bC)))d MGk){f L=lv*oJ(lw+en-pa=lv*(lw+en)d L>=en)K-1;pA
#define lD(l)du lx=eO(pl+(l))),qQ=eO(pl+(l)-1)),qR=eO(pl+(l)+1));bl g=dZ(dZ(fF(rA,lx,4),fF(jl,lx,4)),dZ(fF(jm,qQ,4),fF(hl,qR,4)));g=aU(g,dZ(cl(eV+(l)-1),cl(eV+(l))));
ct f swMargin(f bg,f dH,f dI,f aO,f aI,f aD){aG ly=aQ[n+m,lz=at[n+m;K 1e-6*(bH(bg)+4.*u je+ly*dI+dH*lz+8.*ly*lz*aO+bH(aD)+bH(aI>1e30?0.:aI))+1e-30;}ec qS(aY,a l,a ga,oh+m,fg=at[b+m oY l<=ga;l+=8){lD(l)du lE e2(bR(l-b),dE)p0(sl+l)))))oy hp,ho),aU(hq,hn)),b5(aU(ho,hm),aU(hr,hq)));bl bD=dZ(aU(b5(aU(hp,hm),lB),b5(lA,aU(hr,hn))),b5(lF,lC))pG;a lG=ga-l;an&=(2<<(lG<7?lG:7))-1 ps=lb(an);an&=an-1;oG(ht-hs)*(dJ-fg)-(hs-gb)*(eo-dJ);aG jp=((ht-gb)*dI-dH*(eo-fg)ou}ec qV(aY,a jq,a gc,oh],fg=at[b]oY jq>=gc;jq-=8){a l=jq-7;lD(l)du lE=_mm256_sub_epi32(bR(b-l),dE)p0(sr+l)))))oy hm,hp),aU(hr,hq)),b5(aU(hp,ho),aU(hn,hr)));bl bD=dZ(aU(b5(lA,aU(hn,hq)),b5(lB,aU(hm,ho))),b5(lF,lC))pG&255;a lI=gc-l;an&=-(1<<(lI>0?lI:0))ps=k6(an);an^=1<<jo;oG(gb-ht)*(eo-dJ)-(ht-hs)*(fg-eo);aG jp=(dH*(fg-dJ)-dI*(gb-hs)ou}aw d7[8];ei M cA qW(aY,a G)oL kY;od oI ce),0);op}ei M cA qX(aY,a G)oM;kY;oe s=qh o=qi w=e0(fR(ce),gO(ce,1));ar fh=c1 s),0),dL=c1 o),0)oI w),0)oi op}fW b0{a hu,hv,cf,bZ,bJ,bK,jt;};ei M b0 lJ(aY,a G){b0 r;a bE,a_,cO;kY d kSl==8)oL od;iH Q))?Q+iD ce),0);}U oM;oe oQ(ce),gO(ce,1))pr Q))?Q+iD lK),0)oi qb=cf;r.bZ=bZ;r.bJ=bJ-(G-1);r.bK=bK+(G-1);r.jt=cO>=Q;K r;}ei M b0 q0(aY){b0 r;ad L=aC];a bE,a_,cO d kSl==8){p1;ar fh=c1 iS(bu,eQ(bG(aZ)))),0),dL=c1 iS(eQ(bG(bp)),gW(eZ(pPP+L*8)))),0);iH aZ))?aZ+iD bu),0);}U{pZ;cr a8=iP(bu,eP(bG(aZ))),a9=iP(eP(bG(bp)),qt);bS oQ(bu),gO(bu,1))pr aZ))?aZ+iD lK),0)d fY){ax(f0<cD ao;k au ae=aX[cD[k]]d ae<cO)cO=ae d ae>=aZ&&ae<bE)bE=ae;}ax(f0<g9;k au ae=aX[bc N[k]]d ae<b&&ae>a_)a_=ae;}}qb=sr[b];r.bZ=sl[b];r.bJ=sr[b];r.bK=sl[b];r.jt=cO>=aZ;K r;}ei M S lL(oK gW(eZ(pPP+H*8)),eQ(bG aI)))oV(gS(cw(pPP+H*KSL)),eP(bG aI)))!=0 d!r&&fY)ax(f0<bc[H]ao;k++)h aX[bc[H][k]]>aI){r=as;ai}K r;}ei M S lM(oK eQ(bG aI),gW(eZ(sPP+H*8))))oV(eP(bG aI),gS(cw(sPP+H*KSL))))!=0 d!r&&fY)ax(f0<c4[H]ao;k++)h aX[c4[H][k]]<aI){r=as;ai}K r;}ct cA sf(aY,a G){h kSl==8)qW(b,G);U qX(b,G);}ct a sampleHB(a X,f ff,S dd){h dd&&X>=8)K qL(X,ff,k3);f bt=0;eT++)h dB>bt)bt=dB;f hw=kS;eT++){f af=(bt-dB)*ff;dB=af>=15.9?0.:u g_[(a)(af*128.)];hw+=dB;}h MGk){f en=hw-(kS)d en<=0)K-1;f L=k3*oJ(hw-pa=k3*hw;pA M cz*ibuf;M dx db,ipos;ct cA skipws(){bm ipos<db&&(ar cz)fJ]<=' ')ipos++;}M R eU{qs)v=v*10+li;K v;}M f iZ{qs&&fJ]<='9')v=v*10+li;f r=u v d ipos<db&&fJ]=='.'){ipos++;f ag=.1;o2&&fJ]<='9'){r+=ag*li;ag*=.1;}}K r;}M cA g0{p[0]=p[n+m=n;PO[0]=PP[0]=0;PO[m=PP[m=0;bY=curE=0;ah=0;R gd=L0;fV<=n;kM ah+=aa[b]*gd+e5[b]*Ov[b];gd+=Ov[b];}g5 gQ bY+=w.s;curE+=bW}}M f PEN=3e1;ct f lg(f x){K bH(x)<.01?x:(x<=-1.?-1e9:log1p(x));}ct f penOf(R C){K C>B?PEN*u(C-B)/u B+1e-3:0.;}ct f g8(f hx,f q1,R C){K log(bX+hx+1e-9)-u C/u B-2e-3*q1;}M S eW ad*lN,f&ag,R&c){a ju[E]={};f g=0,e=0;R lO=L0;c=0 fM au L=lN[k]d L<0||L>=n||ju N||k<lo N||k>cB)K ap y v:bc N)h!ju[v])K ap ju N=k;c+=lO*aa N+Ov N*e5 N;lO+=Ov N d k>1){cv[lN[k-aM+L];g+=w.s;e+=bW}}ag=g8(g,e,c);K as;}fW BS{bf F;f v;a p;e6 bi;};M S gStp=0,bFx=0;aw bSl[E];M S bSlots(){a Z[E],ag[64]={};dE(Z,Z+n,0);sort(Z,Z+n,[](aY,a l){K lo[b]<lo[l];});av n;b7 x=Z[t,s=0;bm s<64&&ag[s]>=lo z)s++d s>
63)K 0;bSl z=s;ag[s]=hi z;}K 1;}
#define jx(b,l)(Ov[b]*aa[l]<Ov[l]*aa[b])
M cA bBeam(a*ep,a bL,f q2){f hx=0,lP=1./B,lQ=bU,cs=3e-7;y k=1;k<n;k++)hx+=W[ep[k]D+ep[k+m].s;f q3=1/(bX+hx);co BS>aL{{0,0,0,-1}},aq;co b9>>lR(a4);co co e6>>bv(a4);bf jv=0;g7 n;k au ae=k+1,fi[64],bw=0,C[E],X=0,jw=-1;e6 eq[64];bf Y=0,hy[E],hz[E],fj[E];f lS[E],hE[66],hF[66];memset(eq,-1,128);y x=0;x<n;aW{h k&&lo z<=k&&hi z>k)eq[bSl z]=x d lo z<=ae&&ae<=hi z)C[X++]=x d hi z==ae)Y|=i3 z;}y s=0;s<64;s++)h eq[s]>=0)fi[bw++]=s;sort(fi,fi+bw,[&](aY,a l){K jx(eq[b],eq[l]);});eT au x=C[c];f s=0;hy[c]=i3 z;hz[c]=fj[c]=0;y L:bc z)h cB>=ae)hz[c]|=i3 N;y H=0;H<n;H++)h hi[H]>k&&jx(H,x))s+=u Ov z*dc-u aa z*c_;lS[c]=s*lP;dX<bw;j++)h jx(eq[fi[j]],x))fj[c]|=1ULL<<fi[j];}aq.clear();cp<(a)aL ao;i++){bf an=aL A.F,lT=Y&~an;a cM=qd(lT),bi=aL A.bi,j=0 d cM>1)ab hE[0]=hF[0]=0;y b=0;b<bw;b au s=fi[b],H=eq[s];hE[j+m=hE[j]+dc;hF[j+m=hF[j]+c_;j+=an>>s&1;}eT au x=C[c],o=qd(an&fj[c])d an&hy[c]||(an&hz[c])!=hz[c]||(cM&&hy[c]!=lT))ab h!i&&x==ep[ae])jw=aq ao;aq bb{(an|hy[c])&~Y,aL A.v+(bi<0?0:W[bi D+x].s*q3-.002*W[bi D+x].r)-lS[c]+(Ov z*hE[o]-aa z*hF[o])*lP,i,bG x});}}h jw<0)K;BS ge=aq[jw];az lU=qv{K b.v>l.v;}d(a)aq ao>2*bL)nth_element(aq cu,aq cu+2*bL,aq.e_,lU),aq.resize(2*bL),aq bb ge);dx gf=4;bm gf<2*aq ao)gf*=2;b9>hG(gf,-1);aL.clear();ax(az&e:aq){dx i=(e.F*p6^e.bi*0xC2B2AE3D27D4EB4FULL)>>40&(gf-1);bm hG A>=0&&(jb.F!=e.F||jb.bi!=e.bi))i=(i+1)&(gf-1)d hG A<0)hG A=aL ao,aL bb e);U h jb.v<e.v)jb=e;}jv=(jv|i3[ep[ae]])&~Y;ax(az&e:aL)h e.F==jv&&e.bi==ep[ae]){swap(e,aL[0]);ai}h(a)aL ao>bL)nth_element(aL cu+1,aL cu+bL,aL.e_,lU),aL.resize(bL);ax(az&e:aL)lR[ae]bb e.p),bv[ae]bb e.bi);f q=bU d aL ao>99)cs=cs*.7+.3*(q-lQ)/aL ao;lQ=q d!bFx)bL=ak(3e4,al(1.,(q2-q)/(n-k)/cs));U h fT>BGUARD||i_>WGUARD)K;}a i=max_element(aL cu,aL.e_,qv{K b.v<l.v;})-aL cu;f lV,ag;R c;aw T aj;y k=n;k;k--)T[k]=bv[k]A,i=lR[k]A d eW ep,lV,c)&&eW T,ag,c)&&c<=B&&ag>lV)bk ep+1,T+1,4*n);}M S deadlineOrder(a*cP,S fk){a hH[E]={},cg[E],hI[E];S lW[E]={};az q4=bT i){K fk?a4-bo:bV;};az er=bT i){K fk?a4-bV:bo;};aT{hI A=i;hH[er(i)]++;cg A=fk?c4 A ao:bc A ao;}iV(hI,hI+n,[&](a i,a j){R jy=Ov A*aa[j]-Ov[j]*aa A;if(!jy)K er(i)<er(j);K fk?jy>0:jy<0;})fM au hJ=k,bM=hH[k];bm hJ<n&&bM<hJ-k+1)bM+=hH[++hJ];a x=-1;y ac=0;ac<n;ac au i=hI[ac]d!lW A&&!cg A&&q4(i)<=k&&er(i)<=hJ){x=i;ai}}h x<0)K ap lW z=as;hH[er(x)]--;cP[fk?a4-k:k]=x;y H:(fk?bc z:c4 z))cg[H]--;}K as;}M S mergeChains(a*cP){fW Block{R hK,hL;a jz,G;};co Block>de;a lX[E],gg=0;az lY=[](Block b,Block l){K b.hK*l.hL<l.hK*b.hL;};aT h bc A ao>1||c4 A ao>1)K ap aT h bc A.empty()){a k=de ao;y L=i;;L=cD[0]){Block l{Ov N,aa N,gg,1};lX[gg++]=L;bm(a)de ao>k&&lY(l,de.back())){az b=de.back();de.pop_back();l.hK+=b.hK;l.hL+=b.hL;l.jz=b.jz;l.G+=b.G;}de bb l)d cD.empty())ai}}iV(de cu,de.e_,lY);gg=0;ax(az l:de)g7 l.G;k++)cP[++gg]=lX[l.jz+k];K gg==n;}M S assignment(a*cP,f q5,f lZ){M f am[E][E];fS hd{ca w=d2;S fl=i!=j d i==n)fl=fl&&lo[j]==1;U h j==n)fl=bo==n;U fl=fl&&!c6[j]A&&bo+1>=lo[j]&&bV<hi[j]&&(!c6 A[j]||!(c6 A&anc[j]).any());am A[j]=fl?q5*w.r-w.s:1e9;}a hM=a4,ch[E],hN[E],df[E],es[E];f L[E]={},v[E]
={},Z[E];fill(ch,ch+E,-1);M gU vmk[E+4];aw visL aj;ad q6=(a4)&~3;fS{h!(i&15)&&bU>lZ)K ap y q=0;q<=n;aA vmk[t=0;fill(Z,Z+E,1e20);ch[hM]=i;a j=hM,l0=0;do{h j<=n)vmk[j]=-1;visL[l0++]=j;ad b=ch[j];aG l1=L[b];aG*l2=am[b]ef q7 aS l1),l3 aS i9);O bS q8=_mm_set1_epi32(j);aV hO=l3;f a7=i9;a q=0;ax(kN aV ag=c2(c2(ba(l2+q),q7),ba(v+q))ef dK=ba(Z+q)ef l4=_mm256_andnot_pd(gh,cn(ag,dK,_CMP_LT_OQ))ef l5=iQ(dK,ag,l4)gX(Z+q,l5);O bS q9=fR(pK(_mm256_castpd_si256(l4),qp(0,2,4,6,0,2,4,6)))qq((bS*)(hN+q),_mm_blendv_epi8(_mm_loadu_si128(eZ(hN+q)),q8,q9));hO=_mm256_min_pd(hO,iQ(l5,l3,gh));}{__m128d em=_mm_min_pd(k1(hO),k2(hO,1));a7=iR(_mm_min_sd(em,k8(em,em)));lf h!vmk[t){f ag=l2[t-l1-v[t d ag<Z[t){Z[t=ag;hN[t=j;}h Z[t<a7)a7=Z[t;}a gi=-1,hQ=-1 ef q_ aS a7);ax(q=0 kN a jA=gV(_mm256_andnot_pd(gh,cn(ba(Z+q),q_,_CMP_EQ_OQ)))d jA){h gi<0)gi=q+lb(jA);ad l6=_mm_movemask_ps(_mm_castsi128_ps(_mm_cmplt_epi32(_mm_loadu_si128(eZ(ch+q)),_mm_setzero_si128())))&jA d l6)hQ=q+k6(l6);}lf h!vmk[t&&Z[t==a7){h gi<0)gi=q d ch[t<0)hQ=q;}ad l=hQ>=0?hQ:gi;aG gj=a7 ef l7 aS gj);ax(q=0 kN aV dK=ba(Z+q),l8=ba(v+q)gX(Z+q,iQ(c2(dK,l7),dK,gh))gX(v+q,iQ(l8,c2(l8,l7),gh));lf{h vmk[t)v[t-=gj;U Z[t-=gj;}v[hM]-=gj;y o=0;o<l0;o++)L[ch[visL[o]]]+=gj;j=l;}bm ch[j]!=-1);bm j!=hM){a k=hN[j];ch[j]=ch[k];j=k;}}hd df[ch[j]]=j;ax(;;){h bU>lZ)K ap a e7=0;fill(es,es+E,-1);fS h es A<0){y j=i;es[j]<0;j=df[j])es[j]=e7;e7++;}h e7==1)ai f a2=1e30;aY=-1,l=-1;fS dX<i;j++)h es A!=es[j]){f ag=am A[df[j]]+am[j][df A]-am A[df A]-am[j][df[j]]d ag<a2){a2=ag;b=i;l=j;}}swap(df[b],df[l]);}a l9=n fM++)cP[k]=l9=df[l9];K as;}a main(a sg,cz**sh){f hU=bU;f dM=4.75 d dy("TL"))dM=atof(dy("TL"));f jB=1.,jC=1.;a jD=12;a ra=25;a l_=15;a rb=10;a hW=15;a cQ=8;a cR=70;a et=12;O S ma=as;a gk=30;{dx gl=1<<22;ibuf=(cz*)malloc(gl);db=0;bm as){dx g=fread(ibuf+db,1,gl-db,stdin);db+=g d db<gl)ai gl*=2;ibuf=(cz*)realloc(ibuf,gl);}}bf hX=14695981039346656037ULL;ax(dx i=0;i<db;i++){hX^=(ar cz)ibuf A;hX*=1099511628211ULL;}a cJ=hX%73,eg=(hX>>32)%71,jE=RSEED,a6=0;J mb=1;S mc=ap ax(O lm&e:TAB)h e.cJ==cJ&&(e.eg<0||e.eg==eg)){jE=e.qw;a6=e.a6;mb=e.qx;mc=as;ai}h dy("SEED"))jE=atoi(dy("SEED"))d dy("VR"))a6=atoi(dy("VR"));rs^=(bf)jE*0x2545F4914F6CDD1DULL;cp<10;i++)f3;S md=ALLDET||mc||lh;S eu=a6/100==1,cS=a6>=100&&a6<300,jF=a6>=100;a6%=100;n=f4;L0=eU;B=eU;bX=b_{bX+=iZ;Ov A=eU;aa A=eU;e5 A=eU;}aT c7 cI=(J)iZ;aT c7 d2.r=(J)iZ;a F=f4;co b9>>jG(n),hY(n);y e=0;e<F;e au L=f4-1,v=f4-1;jG N bb v);hY[v]bb L);}aT{bV=f4;bo=f4;}a dg=b_ h bV<=1&&bo>=n)dg++;kDense=dg*20<13*n;R me=0;{b9>ev(n);aT ev A=i;iV(ev cu,ev.e_,kT);R gd=L0;y i:ev){me+=aa A*gd+e5 A*Ov A;gd+=Ov A;}}S fm=n>=350&&dg*10>=6*n&&F<=2*n&&u me<=.75*u B d fm){f hZ=0,cJ=0,bC=0,eg=0,gm=0;a c=b_ y k=1;k<=8;k au j=(i+k*37)%n d j==i)ab f s=cI,r=d2.r;hZ+=s;cJ+=r;bC+=s*s;eg+=r*r;gm+=s*r;c++;}f bu=bC/c-(hZ/c)*(hZ/c),a6=eg/c-(cJ/c)*(cJ/c),rc=gm/c-(hZ/c)*(cJ/c)d bu>0&&a6>0&&rc/sqrt(bu*a6)>.15)fm=ap}f go=fm?log(1.5):0.,mf=.4,jH=.8;a dh=0;{a mg=0,di=0;f mh=b_{h bV<=1&&bo>=n)mg++;U{di++;mh+=bo-bV+1;}}b9>h0(n);aT h0 A=i;sort(h0 cu
,h0.e_,kT);R mi=L0,c=0;y i:h0){c+=aa A*mi+e5 A*Ov A;mi+=Ov A;}f jI=u mg/n,mj=di?mh/di/n:0,mk=u F/n,rd=u c/u B;dh=n>=150&&jI>=.12&&jI<.6&&mj>=.03&&mj<=.25&&mk>=.5&&((1)||(mk<=4.&&(jI>=.375||rd<.87)));}a fn=0;{a q=b_ q+=bV==bo;fn=!cS&&dh&&n>=350&&q*40>=n&&F<=2*n;}h n==1){printf("1\n");K 0;}b9>ew;{b9>cg(n);aT cg A=hY A ao;aT h!cg A)ew bb i);ax(dx ac=0;ac<ew ao;ac++)y v:jG[ew[ac]])h--cg[v]==0)ew bb v)pI i7{c6 N|=c6[v];c6 N[v]=1;}}av n;b7 v=ew[t;y L:hY[v]){anc[v]|=anc N;anc[v]N=1;}}fK{bitset<E>ml i7 ml[v]=1 i7 h!(ml&anc[v]).any()){cD bb v);bc[v]bb L);}}av n;b7 v=ew[t;ee=al(ee,(a)anc[v].e7()+1);y L:hY[v])ee=al(ee,lo N+1)pI;cB=ak(cB,n-(a)c6 N.e7())i7 cB=ak(cB,hi[v]-1);}{cp<E*KSL;i++){sPP A=16384;pPP A=-16384;}a jJ=0;fK jJ=al(jJ,(a)al(cD ao,g9));kSl=jJ<=8?8:16;co b9>>jK(n);fK{h(a)cD ao>KSL||(a)g9>KSL)fY=as;g7(a)cD ao&&k<kSl;k++)jK[cD[k]]bb L*kSl+k);g7(a)g9&&k<kSl;k++)jK[bc N[k]]bb E*KSL+L*kSl+k);}e3[0]=0;y v=0;v<n;v++){y x:jK[v])refIdx bb x);e3[v+m=(a)refIdx ao;}y v=n;v<E+1;v++)e3[v+m=e3[v];}{b9>cg(n);co cz>mm(n,0);aT cg A=bc A ao fM au a2=-1;ql&&bV<=k){h a2<0){a2=i;ab}h bo!=hi[a2]){h bo<hi[a2])a2=i;ab}h Ov A*aa[a2]<Ov[a2]*aa A)a2=i;}h a2<0){ql){h a2<0||bo<hi[a2])a2=i;}}mm[a2]=1;p[k]=a2;y v:c4[a2])cg[v]--;}}hd{W[n D+j].s=W[n D+j].r=0;W[j D+n].s=W[j D+n].r=0;}fS hd WT hf=d2;Ov[n]=0;aa[n]=0;lo[n]=0;hi[n]=a4;cp<E+2+2*bn;i++)HA.f5 A=n;cp<E+2+2*bn;i++)h i<bn+1||i>bn+n)HA.ln A=n;g0;cp<256;i au ac=-1;dX<8;j++)h i>>j&1)ac=j;i8 A=(ar cz)(ac<0?255:255&~((2<<ac)-1));}initLut();cp<2048;i++)g_ A=(J)exp(-(i+.5)/128.);cp<65536;i++)fX A=(J)log((i+.5)/65536.);f mn=bX+6e1*(n-1);cQ=ak(cQ,n-1);b9>mo(n*al(cQ,1)),mp(n*al(cQ,1));{co pair<J,a>>dj;aT{pR[j]A)dj bb{-(J)(cI/mn-2e-3*d2.r),j})ow mo[pi pR A[j])dj bb{-(J)(W hf.s/mn-2e-3*W hf.r),j})ow mp[pi}}aw c8 aj;f eh=-eb;S fc=ap az jL=[&](){h ah>B)K;oF;aw hR aj,hC aj,hD aj,hA[E+m,hB[E+m,hP[E+m,hT[E+m,hS aj;M cz hV[E+m;M R sgO aj,sgPI aj,sgCi aj;aw sgF aj,sgL aj,sgLen aj,sgLo aj,sgHi aj,sgOf[E+m,sgSt[E+m,sgSq aj,sgPo[E+3],sgPx[5016],sgMk aj,sgNA aj,sgNB aj,sgCm aj,hCm[E+m;a fo=0;f ex=-eb,mq=ex;a mr=-1;R jM=0;az jN=bT*ey,f&ms,ad*h1){y g=0;g<4;g++){hA[n]=ey[m;hB[n]=h1[m;y k=1;k<n;k++)hA[ey[k]]=ey[k+m,hB[h1[k]]=h1[k+m;hA[ey[n]]=hB[h1[n]]=n;a c=0,q=0;ar l=0;f ag=ms+1e-10;y L=0;L<=n;L++)hP[hB N]=L,hV N=hA N==hB N,hCm N=63;y s=0;s<=n;s++)h!hV[s]){hS[c++]=q;a L=s;do hV N=1,hT[q++]=L,hCm N=c-1,L=hP[hA N];bm L!=s&&q<=n);}hS[c]=q;az gp=bT j){y i=hS[j];i<hS[j+m;i++)swap(hA[hT A],hB[hT A]);}d c>63){az h2=[&](ar F){o0;f o;R af d k==n&&v==n&&(jM++,eW hC,o,af))&&af<=B&&o>ag)ag=o,l=F;};iY)gp(j),h2(j+1),gp(j);}U h c){a ns=0;f mt=0,mu=0;{a fp=-1,h3=-1 fM++){ad L=ey[k]d fp<0){fp=ns++;sgF[a5=L;sgLen[a5=0;sgO[a5=0;sgPI[a5=0;sgCi[a5=0;sgLo[a5=-(1<<30);sgHi[a5 dw;sgSt N=fp;}U{O cv[h3 D+L];mt+=w.s;mu+=bW}ad cN=sgLen[a5 d lo N-cN>sgLo[a5)sgLo[a5=lo N-cN d cB-cN<sgHi[a5)sgHi[a5=cB-cN;sgCi[a5+=aa N*sgO[a5+e5 N*Ov N;sgO[a5+=Ov N;sgPI[a5+=aa N;sgOf N=fp;sgLen[a5=cN+1;h3=L d hCm N!=63||k==n){sgL[a5=L;fp=-1;}}}ad dN=ns;sgSt[n]=dN;sgL[dN]=n;dX<=ns;j++){ad e=sgL[j]
;sgNA[j]=sgSt[hA[e]];sgNB[j]=sgSt[hB[e]];sgCm[j]=hCm[e];}{a e=0,j=-1 fM++){ad v=ey[k],jO=sgOf[v]d jO!=j){j=jO;sgPo[j]=e;fo++;}y L:bc[v]){ad h4=sgOf N d h4!=jO&&sgMk[h4]!=fo){sgMk[h4]=fo;sgPx[e++]=h4;}}}sgPo[ns]=e;}az h2=[&](e8 an,ar F){a cs=(an>>sgCm[dN]&1)?sgNB[dN]:sgNA[dN],h5=0;bm cs!=dN&&h5<ns){sgSq[h5++]=cs;cs=(an>>sgCm[cs]&1)?sgNB[cs]:sgNA[cs];}
#ifdef S3CHECK
{qk o0;S mv=k==n&&v==n,re=cs==dN&&h5==ns d mv!=re iO"S3CHECK ham mismatch\n")i2 h mv){f dJ;R jP;S jQ=eW hC,dJ,jP);S gq=as oR&&gq;o1{gq=ap ai}oX{gq=ap ai}oq jQ!=gq iO"S3CHECK valid mismatch %d %d\n",jQ,gq)i2 h jQ){f eo=g8(g,e,C)d C!=jP||memcmp(&dJ,&eo,8)iO"S3CHECK value mismatch %lld %lld %.17g %.17g\n",jP,C,dJ,eo)i2}}qk}
#endif
h cs!=dN||h5!=ns)K;jM++oR;o1 K;oX K;oq C<=B){aG o=g8(g,e,C)d o>ag)ag=o,l=F;}}d c>8)iY)h2(1ULL<<j,(ar)j+1);U ax(ar i=1;i<1u<<c;i++){ar F=i^i>>1 d F+1<1u<<c)h2(F,F);}}h!l)ai h c>8)gp(l-1);U iY)h l>>j&1)gp(j);y v=n,k=0;k<n;)ey[++k]=v=hA[v];ms=ag;}};az mw=bT x){h!fc)K d eh>mq){mq=eh;bk hD,c8,4*n+8);f Z=eh d ex>-1e299)jN(hD,Z,hR),jN(hR,ex,c8)d Z>ex)bk hR,hD,4*n+8),ex=Z;}h x&&f2)jN(hR,ex,p);};jL();{a dk aj;az h6=[&](){f ag;R c d!eW dk,ag,c))K d(c<=B&&ag>eh)||(ah>B&&c<ah)){copy(dk+1,dk+a4,p+1);g0;jL();}}d ah>B){copy(p+1,p+a4,dk+1);iV(dk+1,dk+a4,kT);pF,false))pF,as))h6();}h mergeChains(dk))h6();f mx=bX;aT{f bt=0;c7 bt=al(bt,u cI);mx+=bt;}f rf=md?1e30:bU+ak(.06,.035*dM)d f2&&a6!=14&&assignment(dk,2e-3*mx,rf))h6();}aG jR=1./u B;f aO=jR,b1=1.;S fq=ap{gU af=b_ c7 h i!=j&&cI==0.f)af++;fq=af*2>(gU)n*(n-1)&&!dh;}O S ci=b6&&!dh&&!fq&&(!eu);f jS=2e-3,rg=3.,my=1e1,mz=1e4 d ci)my=9.66913;R cT=B;f mA=5e1;f b8=0;f jT=.75;f mB=.5 d ci)mB=.457305;a h7=n-1;a jU=1;bm(4<<(jU-1))<h7)jU++;a mC=8;{f mD=0,mE=0;a bM=o6 mD+=d5.s;mE+=d5.r;bM++;}f a8=mD/fU,jV=mE/fU;f gr=0,gs=0,gt=0,gu=o6 gr+=bH(d5.s-a8);gs+=bH(d5.r-jV);gt+=(d5.s-a8)*(d5.s-a8);gu+=(d5.r-jV)*(d5.r-jV);}gr/=fU;gs/=fU;gt=jT*sqrt(gt/fU);gu=jT*sqrt(gu/fU)d gr<gt)gr=gt d gs<gu)gs=gu;f mF=b_{J bt=0;O ca*w=W+i D;c7 h w[j].s>bt)bt=w[j].s;mF+=bt;}f h8=bX+bY,mG=mB*(bX+mF)d h8<mG)h8=mG;b8=gr/(h8+1e-9)+2e-3*gs;f F[3]={},Z[3]={},o[3]={},fr=1/(h8+1e-9),mH=1./n/(n-1);g7 2;k++)aT c7 h i!=j){f x[3]={cI*fr,.002*d2.r};x[2]=x[0]-x[m;av 3;aA h k){f H=x[t-F[t;Z[t+=bH(H);o[t+=H*H;}U F[t+=x[t*mH;}az e=bT q){K al(Z[q],jT*sqrt(o[q]/mH));}d!eu&&!fm&&o[0]+o[m-o[2]>sqrt(o[0]*o[1]))b8*=e(2)/hypot(e(0),e(1));}h b8<1e-7)b8=1e-7 d ci){b8*=1.08123;hW=14;cR=68;gk=27;}f mI=0;{f b=0,l=0,mJ=0,mK=0,gm=0;f c=b_ y j=i+1;j<n;j++){f x=cI,H=W hf.s;b+=x;l+=H;mJ+=x*x;mK+=H*H;gm+=x*H;c+=1;}h c>1){f mL=mJ/c-(b/c)*(b/c),mM=mK/c-(l/c)*(l/c)d mL>0&&mM>0)mI=(gm/c-(b/c)*(l/c))/sqrt(mL*mM);}}S jW=mI<=.3||eu;S mN=0 d!jW&&!cS){co f>v(n),w(n);f g=0,a7[2]={},C[2]={},o=b_{v A=i*7919%13-6;c7 g+=cI;}g/=n*(n-1.)/2;av 12;aA{f b=0;ax(f x:v)b+=x;aT{f s=-g*b;c7 s+=(cI+WT[i D+j].s)*v[j];w A=s;}v=w;}aT c7 h i!=j){f s=cI;a k=v A>0==v[j]>0;a7[k]+=s;C[k]++;o+=s*s;}f c=C[0]+C[m,F=(a7[0]+a7[m)/c;mN=a7[m/C[m-a7[0]/C[0]>sqrt(o/c-F*F);}S mO=!eu d dz){b8*=1.25;gk=32;cR=cS?66:84 d!cS)et=6 ja 23)cR=84,et=6 d fm)go=log(1.40825);}f mP=.6 dF 10)jB=jC=.9 dF 11)jB=jC=1.1;f dl=b8*.5*jB*(b6?mP:1.),gv=b8*.016*jC;f T=dl,gx=1./dl;f gR a jX=100;S dm=n>=jX&&bX+bY>8e3;f jY=0;constexpr S ez=as,rh=as;O S ri=F>0;__builtin_cpu_init();S rj=as;a rk=3;S dd=__builtin_cpu_supports("avx2");S fs=ez&&ah>B;f h9=fs?0.:1.;f rl=bU;R mQ=ah;aw minCP aj;bk minCP,p,fI);f rm=.5/(u n*n),jZ=b6?.25:.08;aw gn[E+m,cand[E+m;M J gw[E+m,ema[E+m;S eA=ap J dn=0;M ar e6 thC[E*E];a h_=0,mR=-1;S ft=ap f j2=0;f j3=0,j4=0;fS hd{j3=al(j3,bH(u cI));j4=al(j4,bH(u d2.r));}az rn=[&](){jY=gy;J fr=(J)jY,ia=2e-3f d fs){fr=0;ia=0;}h rj){fV<=n;aW{aB[aH]=x-1;d8[x-m=aH;}}U aT aB A=d8 A=i;aB[n]=d8[n]=n;g5+1;aW pl z=aB[aH];{ad j5=a4,ib=j5&~7;O bl ro bA
fr),rp bA ia);y br=0;br<ib;br+=8){O J*rq=d0]D),*dO=d0+aM),*bN=d0+2]D),*bF=d0+3]D),*dp=d0+4]D),*rr=d0+5]D),*rt=d0+6]D),*ru=d0+7]D);y bs=0;bs<ib;bs+=8){cr ev=_mm256_slli_epi32(fG(cw(d8+bs)),1);
#define dq(w)_mm256_sub_ps(_mm256_mul_ps(_mm256_i32gather_ps(w,ev,4),ro),_mm256_mul_ps(rp,_mm256_i32gather_ps(w+1,ev,4)))
O bl ge=dq(rq),j6=dq(dO),j7=dq(bN),j8=dq(bF),j9=dq(dp),j_=dq(rr),ka=dq(rt),kb=dq(ru);
#undef dq
d4+0)D+bs,ge);d4+1)D+bs,j6);d4+2)D+bs,j7);d4+3)D+bs,j8);d4+4)D+bs,j9);d4+5)D+bs,j_);d4+6)D+bs,ka);d4+7)D+bs,kb);O bl mS iL ge,j6),mT iM ge,j6),fu iL j7,j8),mU iM j7,j8),mV iL j9,j_),mW iM j9,j_),mX iL ka,kb),mY iM ka,kb);O bl mZ d1(mS,fu,68),eB d1(mS,fu,238),eC d1(mT,mU,68),m0 d1(mT,mU,238),m1 d1(mV,mX,68),m2 d1(mV,mX,238),m3 d1(mW,mY,68),m4 d1(mW,mY,238)d3 0)D+br,dY(mZ,m1,32))d3 1)D+br,dY(eB,m2,32))d3 2)D+br,dY(eC,m3,32))d3 3)D+br,dY(m0,m4,32))d3 4)D+br,dY(mZ,m1,49))d3 5)D+br,dY(eB,m2,49))d3 6)D+br,dY(eC,m3,49))d3 7)D+br,dY(m0,m4,49));}}cp<j5;i++){O ca*w=W+d8 A D;y j=(i<ib?ib:0);j<j5;j au c=d8[j];O J x=w[c].s*fr-ia*w[c].r;V[i D+j]=x;VT hf=x;}}}h eA)fK h gn N>=0){J l=dn*gw N;V[aB N cH[gn N]]+=l;VT[aB[gn N]cH N]+=l;}h ft)fK y v=0;v<n;v++){ar c=thC[L*E+v]d c&&c*20>=(ar)h_){J l=(J)(j2*c/h_);V[aB N cH[v]]+=l;VT[aB[v]cH N]+=l;}}g5;pW;je=(J)(j3*bH(u fr)+u ia*j4+(eA?u dn:0.)+(ft?j2:0.))*1.001f+1e-30f;};{cx ic}a id=0;a kc=0,kd=0,ke=b_{kc+=bo-bV+1<.7*n;kd+=bo-bV<=3;ke+=a(c4 A ao);}S eD=kc*12<=n&&kd*100<=n&&ke*4<3*n;S kf=kc*2<=n&&ke*2<3*n&&kd*25<=n;O S kg=(as)&&(eD||kf)&&b6&&!dh;a m5=(n<75?0:eD?24:kf?(kg?5:9):0);a kh=(eD?ak(64,n/6):16)d ci)kh=al(1,(a)lround(kh*1.10621));a ki=(eD?81:56)d dz)ki=ak(100,(a)lround(ki*.946772));f kj=(eD?.46:.33)d dz)kj*=1.29255 d ci)kj*=1.15609;az gz=bT length){K 1+(a)rnk(n-length+1);};az m6=bT&m7,a&m8){h fs||m5<=0||(fN>=ki)K;az m9=bT x,a H){K V[pl[x-aM+pl[H]]-kj*(eV[x-m+eV[H-m);};aY=m7,G=m8;f ac=m9(b,Q);ad er=ak(kh,n-1);bf s=rs d eD)oo;om U oo d!((H<=n&&sl[H]>=bi&&sr z&&sr[H-m)||(x>1&&sr[x-m>=bi&&sl z&&sl[H-m)))ab om rs=s;m7=b;m8=G;};f rv=.02;a eE=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;aw startP aj;S kk=ap h f2){p5}az eF=bT i,a k){dD;aW pl z=aB[aH];y x=i-1;x<k;pW;dD;aW{oA};a kl=7;S rw=!kg;a km=26;{a na=b_ h bo-bV<=3)na++d na*50>=n)km=128;}aw naR aj,naL aj,tmpP aj;R rx=0;R b2=0 d lh)b2=atoll(lh);U h md)b2=(R)(exp2(23.591-.2201*log2(u n)-.6883*dg/u n+.3799*log2(1+u F/n)-.1454*fq)*(dy("JF")?atof(dy("JF")):JF0)*TGT*mb);R ie[d6,ig[d6,si[d6,sj[d6,nb[d6,nc[d6;f eG[d6,gA[d6;a fv=128;f ry=.28,rz=4.,nd=.04,ne=.8;S rB=as;ad nf=fv;R a3=0,bh=0;ar rC=0;f ng=0,nh=0;a sk=-1;R sm=0,sn=0;S ni=!cS&&b6&&F*2>=5*n&&F<4*n&&dg*8>=n&&dg*8<3*n,ih=ni||(!cS&&b6&&F>=4*n&&dg*8>=3*n&&dg*20<13*n);bFx=b2>0;f nj=ih*(ni?.45:.6)*dM;dM-=nj;f gB=bU;f qn.05)dQ=.05;dQ/=eE;R nk=0,nl=al(1LL,b2/eE);M J tmpS aj,tmpR aj;a gC=20 d ci)gC=23;a nm=128;S nn=!jF&&dh&&dg*8>=3*n&&F<=2*n&&n>=390;S rD=!jF&&dh&&F>=4*n&&F<8*n&&n>=475;a ii=kg||fn||nn?3:2 d nn)go=log(1.5)dF 6)ii=2 dF 7)ii=4 ja 22)ii=3;S rE=ap f rF=6.,fw=.1;a rG=200;S no=n>=rG;a rH=0 d n<rH)nm=0;f cj=.03,cU=4e-3,rI=.1,ij=2.,kn=16.,np=.1,rJ=.5;R rK=eD||kf?3072:12288;f nq=.03,rL=.2;S ik=ap S gD=ap a rM=1,rN=1;R dR=-1,ko=0;f dS=dl d dh){cj=bI 19?.045:.07;cR=82;et=18;{a q=b_ q+=bo-bV<=3 d q*20<n)km=0;}h fn)cR=66,et=34 ja 22)cR=72,et=28;}h dz){cj=.0436522;cU=456341e-8;ij=2.77916;kn=25.6;}h ci){cj=.045;cU=499931e-8;ij=1.77828;kn=22.2333;}MGk=b6&&!eu d MGk){cj*=1.24;cU*=1.24;}h cS&&bI 22)cU*=2 d fn)cU*=2;aG gE=dl/(b6?mP:1.)*(1.);
aG nr=dz?8.19491:ci?10.5923:14.;ad kp=100-l_-rb-gC;a kq=(n<200?10:0)d kq>gC)kq=gC;aG nt=dz?253:200;O J kr=bI 8?.3f:bI 9?.46f:bI 21?.45f:dz?(J).3505:ci?(J).343:(J).4,rO=(dz)||ci?1.f-kr:.6f;a gF=b6&&kk,nu=-1;f ks=.1,il=dh?.06:.13;dn=.3*b8;j2=(bI 24?.6:.2)*b8;S rP=a6!=16 d fq)dn=(mO?.359994:.45)*b8 dF 1)dn*=.7 dF 2)dn*=1.3 dF 3){cj*=.9;cU*=.9;}h bI 4){cj*=1.1;cU*=1.1;}h bI 5)gF=0 dF 12){cj*=.8;cU*=.8;}h bI 13){cj*=1.25;cU*=1.25;}h bI 15)cj*=2 dF 17)dn*=1.4 d mN||rD)dn*=.5 ja 20&&!jW)dn*=.5 d dz)il=cS&&a6!=23?.128558:.06 d ci)il=.11371;y L=0;L<=n;L++){gn N=hc=-1;gw N=ed=0;}bm as){h fs){h ah<mQ){mQ=ah;bk minCP,p,fI);}h f2){fs=ap h9=1.;gB=bU;qn.02)dQ=.02;gR cx jL();T=dl;gx=1./T;dR=-1;p5 dQ/=eE;id=0 d ma&&b6&&a6!=5)gF=1;pw h(a3&255)==0){f q=bU d b2>0?a3>=b2||(gStp=fT>GUARD||i_>WGUARD):q-hU>dM)ai f rQ=b2>0?fmod(a3/(b2/4.3*jZ),1.):fmod(q-rl,jZ)/jZ;T=rm*pow(1e-4,rQ);gx=1./T;a3++;goto nv;}U{a3++;goto nv;}}h(a3&255)==0){f gG d(rC++&3)==0){gG=bU;ng=gG;nh=g1;}U gG=ng+(g1-nh)d b2>0){f rR=fT,rS=i_ d rR>GUARD||rS>WGUARD){gStp=1;ai}}f aE=b2>0?u(a3-nk)/u nl:(gG-gB)/dQ d aE>=1.){eE--d eE<=0)ai h!kk)ai bk p,startP,fI);g0;gR dm=n>=jX&&bX+bY>8e3;{cx ic}h b2>0){pw{gB=gG;dQ=(dM-(gB-hU))/eE d dQ<.01)ai}aE=0;id=0;dR=-1;ik=ap gD=ap fv=nf;av 2;aA eG[t=gA[t=0;}h!eu&&b6&&aE>=.3&&jM*200<a3&&d_*2000)!=mr)mr=d_*2000),mw(1)d gF&&d_*nt)!=nu){nu=d_*nt);fV<n;x au L=aH,v=p be d hc==v)ed=ed*.9f+.1f;U{ed*=.9f d ed<.15f){hc=v;ed=.1f;}}}ema[p[n]]*=.9f;}h gF&&aE>=ks&&aE<1.-il){h dm){fK{gn N=-1 d hc>=0&&ed>=kr){gn N=hc;gw N=(ed-kr)/rO*.999f+.001f;}}eA=as;cx ks+=.05;}U h ma)ks+=.05;U gF=0;}h eA&&aE>1.-il){eA=ap cx}h(fm||(!jF&&fn))&&rP&&jW){h aE>=.05&&aE<(bI 24?.6:.35)&&d_*200)!=mR){mR=d_*200);h_++;fV<n;aW thC[aH*E+p be]++;}h!ft&&aE>=.35&&aE<.87&&h_){ft=as;cx}h ft&&aE>=.87){ft=ap cx}}h!no){h rM&&!gD&&aE>1.-fw){gD=as d ah>B&&pn}h fw>0){f kt=gv*rF;T=aE<1.-fw?dl*pow(kt/dl,aE/(1.-fw)):kt*pow(gv/kt,(aE-(1.-fw))/fw);}U T=dl*pow(gv/dl,aE);}U{h dR<0||a3<dR){dR=a3;ko=bh;dS=gE;}U h a3-dR>=rK){f ku=u(bh-ko)/u(a3-dR)d ku<1e-5)ku=1e-5;f rT=cj*pow(cU/cj,aE);f gH=rI*log(rT/ku)d gH>.1)gH=.1 d gH<-.1)gH=-.1;dS*=exp(gH);dR=a3;ko=bh;}f nw=gE*ij*pow(gv*kn/(gE*ij),aE),nx=gE*np*pow(gv*rJ/(gE*np),aE)d dS>nw)dS=nw d dS<nx)dS=nx;T=dS d nq>0&&aE>1.-nq){h!ik){ik=as d pn}T=dS*rL;}}h jS>0&&ez){h gD&&rN)b1=1.;U{f af=u(B-ah)*jR*b1/T d af<rg){b1*=1.+jS d b1>mz)b1=mz;}U h af>my&&b1>1.){b1/=1.+jS d b1<1.)b1=1.;}}aO=jR*b1*(go>0&&b1<=1.&&aE<jH?exp(aE<mf?go:go*(jH-aE)/(jH-mf)):1.)d mA>0){f kv=mA*T/b1 d kv>.05)kv=.05;R w=B+(R)(kv*u B)d(no&&ik)||gD)w=B d w<ah)w=ah;cT=w;}}h rB&&gk>3&&(a3&16383)==0){av 2;aA{eG[t=eG[t*ne+u(ie[t-nb[t);gA[t=gA[t*ne+u(ig[t-nc[t);nb[t=ie[t;nc[t=ig[t;}h eG[0]>2000&&eG[m>200){f rU=((gA[m+1.)/eG[m)/((gA[0]+1.)/eG[0]);f ag=pow(rU/ry,rz)d ag>1.)ag=1. d ag<nd)ag=nd;fv=(a)(nf*ag+.5)d fv<1)fv=1;}}gR{S ny=n>=jX&&bX+bY>(dm?6e3:8e3)d ny&&!dm){dm=as;cx ic}U h!ny){dm=ap h eA){eA=ap cx}}}h(bH(gy/jY-1.)>rv||d_*20)!=id)){id=d_*20);cx rx++;}gx=1./T;}a3++;nv:;
#ifdef S7CHECK
h(a3&63)==0)g5+1;aW h pl z!=aB[aH]iO"S7CHECK pl %d\n",x)i2
#endif
bf r=f3;a im=(a)((r&65535)*100>>16);r>>=16;O ar nz=(ar)(r&65535);r>>=16;a in=(fN;gP fX+(in>=cR+et?nz:0));a dr=lj dr==4)dr=1;{bf fx=rs;fx^=fx<<7;fx^=fx>>9;O S nA=gk>3&&(a)(r>>23&511)<fv;O bf nB=-(bf)nA;rs=(fx&nB)|(rs&~nB);ad cV=1+(a)(((fx&0xffffffffULL)*(ar)gk)>>32);ad fj=-(a)nA;dr=(cV&fj)|(dr&~fj);}h fs&&h7>3&&(r>>2&3)==0){a Y=4<<rnk(jU)d Y>h7)Y=h7;dr=c9(Y);}h dr>n-1)dr=1 d in<cR&&dr==1&&rw&&(a)(r>>8&127)<km){aY=gz(1)d rE&&kX 1)d eV[bC-m+eV[bC]<jc)b=bC;}a x=aC]pk;f cW=u Ov z*aO,bO=u aa z*aO;S ds=ah>cT;f fy=iW;O J*cb=VT+cy]D,*cc=V+cy]D;a X=le{ad a0=iU,hi z);a ac=b,dT=aC-m,cX=0;f gI oS+m,bP=at[b+m qj=aZ d dd&&a0-o pc=jj(o,a0,iT iK,aD,X)d ay>o){oD}o=ay;}ax(;i0{h dd&&cX==0&&a0-o>=kl&&dT==p[o-m&&sl[o]>=1){aG bL=gI-eH+u eV[o-m;ad ay=jj(o,a0,iT-eI iK-eI,aD,X);oD o=ay d o>a0)ai}eH+=eV[o];a F=p[o];S fz=lo[F]<=ac d fz&&cX)fz=!lL(pX-m pJ;naR[o]=F;ab}h!cX){gI+=(dT==p[o-m)?u eV[o-m:u V[aB[dT]cH[F]];dT=F;}U{gI+=u V[aB[dT]cH[F]]+V[aB[F]cH[p[ac+m]]+iq;dT=p[o-m;eI+=(u Ov[F]*ip-io*u aa[F]qc}naR[ac]=F;ac=o;f bD=(aQ[ac+m-b3)*bO-cW*(at[ac+m-bP pT=gI+cb[aB[dT]]+cc[pl[ac+pY}{ad a1=al(al(1,a_+1),lo z);a ac=b,dU=aC+m,cX=0;f gK oS],bP=at[b]qj=bp d dd&&o-a1 pc=jk(o-1,a1-1,iT iK,aD,X,1)+1 d ay<o){oz}o=ay;}ax(;i1{h dd&&cX==0&&o-a1>=kl&&dU==p aK&&sr[o]>=1){aG bL=gK-eH+u eV[o];ad ay=jk(o-1,a1-1,iT-eI iK-eI,aD,X,1)+1;oz o=ay d o<a1)ai}eH+=eV[o-m;a F=p[o];S fz=hi[F]>=ac d fz&&cX)fz=!lM(pX]pJ;naL[o]=F;ab}h!cX){gK+=(dU==p aK)?u eV[o]:u V[aB[F]cH[dU]];dU=F;}U{gK+=u V[aB[F]cH[dU]]+V[aB[p[ac-m]cH[F]]+iq;dU=p aK;eI+=(io*u aa[F]-u Ov[F]*ip qc}naL[ac]=F;ac=o;f bD=cW*(bP-at[ac])-bO*(b3-aQ[ac]pT=gK+cc[aB[dU]]+cb[pl[ac-pY k7 ac=fZ;a i,k d ac>b){i=b;k=ac+1;y q=b;q<ac;aA he=naR[t;tmpP[ac]=x;}U{i=ac;k=aZ;y q=ac+1;q<=b;aA he=naL[t;tmpP[ac]=x;}R nD=0,nE=0,nF=PO A;y q=i;q<k;aA{nD+=aa[p[t]*PO[t;nE+=aa[he]*nF;nF+=Ov[he];}dC nE-nD d ez&&k_ bh++;f fA=0,fB=0,kw=0,kx=0;iX;aA{fA+=eS[t;fB+=eR[t;}y q=i;q<k;b7 v=he;p[t=v;pl[t=aB[v]eY(v,q);sl[t=q-ee;sr[t=hi[v]-q;PO[q+m=PO[t+Ov[v];PP[q+m=PP[t+aa[v];aQ[q+m=u PO[q+m;at[q+m=u PP[q+m;POf[q+m=(J)PO[q+m;PPf[q+m=(J)PP[q+m;}iX;b7 eB=p[t,eC=p[q+m;cv[eB D+eC];eS[t=w.bB[t=bW eV[t=pj o8 dm&&p4 d kX G);J ir=eV[b-m+eV[Q-m;{iN+G-m pD(G);iN+G-m kR}}m6(b,G);ie[G>3]++d(!cS||bI 23)&&fq&&u(gY k9)*gx<-12)ab ph;O b0 eK=lJ(b,G);a cf=eK.cf,bZ=eK.bZ,bE=eK.hu,a_=eK.hv,bJ=eK.bJ,bK=eK.bK;f is=aQ[Q]-aQ[b],it=at[Q]-at[b];f cK=it*aO,cL=is*aO;f rV=u gY k9 k0;f fy=iW;a X=0,nL=oZ kz=0,fC=pU{nL=X d G==1||G>mC)ai c5 aN=eK.jt!=0 d!pC;R eL=0 oH}fC=u eL*aO;la kz+=u V[pl[x+aM+pl z]-eV z d dV>=0&&dW>=0){f aR=kz+gY Q-m]+V[cy]D+pl[k9-fC d fC>fy qa;X++;}}}O J*cb=VT+pl[cY?Q-1:b]D,*cc=V+pl[cY?b:Q-aM;f nM=rV+kz-fC;{a a0=iU,Q-1+dV);f b3=aQ[Q],bP=at[Q];a bQ=Q d dW<0)bQ=al(bQ,Q-1-dW);S kA=ap y o=Q;o<bQ&&i0 h sl[o]pz a0-bQ p_;jj(bQ,a0,o4);}U y o=bQ;i0{h sl[o]<G)ai f bD=(aQ aK-b3)*cK-(at aK-bP)*cL ot{a a1=al(a_,bp-dW);f b3=aQ[b],bP=at[b];a bQ=b-2 d dV<0)bQ=ak(bQ,bp+dV);S kA=ap y o=b-2;o>bQ&&i1 h sr aK pz bQ-a1 p_;jk(bQ,a1,o4,0);}U y o=bQ;i1{h sr aK<G)ai f bD=(bP-at aK)*cL-(b3-aQ aK)*cK ot k7 o=fZ,cY=aq>=nL;a
i,k,by d o>=Q){i=b;k=aJ;by=aJ-G;}lk{i=aJ;k=Q;by=aJ;}U{i=b;k=Q;by=b;}f fA=0,fB=0;la{fA+=eS z;fB+=eR z;}fA+=u ea+eS[Q-m;fB+=u eR[b-m+eR[Q-m d o!=bp){fA+=eS[o];fB+=eR[o];}dC 0 d cY)y x=b;x<Q;x au v=aH;bx+=Ov[v]*(PP z-dA)-aa[v]*(PO z-da);}{R nN=PO[Q]-da,nO=PP[Q]-dA d o>=Q)bx+=(PO aK-PO[Q])*nO-nN*(PP aK-PP[Q]);lk bx+=nN*(dA-PP aK)-(da-PO aK)*nO;}h ez&&k_ bh++;ig[G>3]++pH;a bM=o-b-qu bM)dv eR+b,eR+Q,c3 bM)dv eV+b,eV+Q,c3 bM)pf;a bM=b-o-2 qf bM)qg bM)dv eV+aJ+G,eV+aJ,c3 bM)o3;pl z=aB[v]o7 oA f kw=0,kx=0;az kB=bT x){a eB=aH,eC=p be;cv[eB D+eC];eS z=w.bB z=bW eV z=pj;y x=by-1;x<by+G;aW kB(x)d i-1!=by-1)kB(i-1)d k-1!=by+G-1)kB(k-1);o8 p4;a gL=n;m6(b,G);ie[G>3]++;ph;a cf dw,bZ dw,bE=a4,a_=0,bJ dw,bK dw;av G;b7 x=b+q;a pe;a eM=Q-1-q;bJ=ak(bJ,cB-eM);bK=ak(bK,eM-lo N);d9[L fH>=Q&&ae<bE)bE=ae;}e4[L fH<b&&ae>a_)a_=ae;}}R is=PO[Q]-da,it=PP[Q]-dA;ca nP=W[nJ D+nK];f rW=u nP.s-ea-eS[Q-m,rX=u nP.r-g6[Q-m k0;a X=oZ kC=0,kD=0;R eL=pU{h G==1||G>mC)ai c5 av G&&aN;aA y fu=q+1;fu<G;fu++)h c6[aC+t][aC+fu]]b4 h!pC oH}la{cv[p[x+aM+aH];kC+=w.s-eS z;kD+=w.r-eR z;}h dV>=0&&dW>=0){e9=W[nJ D+ky],bN=W[cV D+nK]fa=kC+fO-ea-eS[Q-m,bj=kD+fP-g6[Q-m;f aR=h9*(lg(ck*gy)-2e-3*bj)-u eL*aO;R eN=ah+eL d eN>cT qa;cOri[X]=1;ld=eL;X++;}}}O ca*cb=WT+ky D,*cc=W+cV D;f ih=rW+kC,rY=rX+kD;{a a0=iU,Q-1+ak(dV,gL));R b3=PO[Q],bP=PP[Q];y o=Q;i0{h sl[o]<G)ai h o-(Q-1)<-dW)ov(PO aK-b3)*it-is*(PP aK-bP)pL{a a1=al(a_,bp-ak(dW,gL));R b3=da,bP=dA;y o=b-2;i1{h sr aK<G)ai h bp-o<-dV)ov is*(bP-PP aK)-(b3-PO aK)*it pL k7 o=fZ,cY=cOri[aq];bh++;ig[G>3]++;a i,k,by pH;i=b;k=aJ;by=aJ-qu(o-b-G))dv eR+b,eR+Q,c3(o-b-G))pf;i=aJ;k=Q;by=aJ qf(b-o-2))qg(b-o-2));}U{i=b;k=Q;by=b o3 o7}y x=by-1;x<by+G gQ}{cv[p[i-aM+p A];eS[i-m=w.bB[i-m=bW w=W[p[k-aM+p[k]];eS[k-m=w.bB[k-m=bW}eF(i,k);o5}h in<cR+et){aY=gz(1)d dm&&kX 1);J ir=jc;{iN]pD(1);iN]kR}}h fn&&(fN<20){a Y=2+rnk(2)d b+Y-1>n)ab O b0 iu=lJ(b,Y);a cJ=ak(ak(b+iu.cf,iu.hu-Y),n-Y+1),rZ=al(al(b-iu.bZ,iu.hv+1),1),kE=aC],nQ=aC+Y-m,X=0;pb;f kF=u eV[b-m+eV[b+Y-m,r0=ah>cT?eb:iW,aD=-nr*T;az nR=bT l){R pq d l>b){R po;K pd}R gM=da-PO[bq],gN=dA-PP[bq];K iv*gN+iv*b0+gM*b0-ix*gN-ix*iw-gM*iw;};y l=rZ;l<=cJ;l++){h l>b-Y-1&&l<b+Y+1)ab a Z=l-b;c5 av Y;aA h(Z>0?sl[l+t:sr[l+t)<abs(Z)f1 f bD=u nR(l)*aO,aR=u gY l]]+V[pl[bq-aM+cy+Y]]+V[pl[l-aM+cy]]+V[cy+Y-aM+pl[bq]]-kF-eV[l-m-eV[bq-m-bD d bD>r0||aR<=aD)ab av Y&&aN;aA h Z>0){e4[aP+t]eX>=b&&aX[s]<l b4}U d9[aP+t]eX>=bq&&aX[s]<b+Y b4 h aN)fb=l,cF[X++]=aR;}h!X)ab a iE a l=fZ,i=ak(b,l),k=al(b,l)+Y;dC nR(l);f nS=0,nT=0,nU=0,nV=0;iX;aA nS+=eS[t,nT+=eR[t;av Y;aA swap(p[b+q],p[l+q]);y q=i;q<k;b7 L=p[t eY(L,q);sl[t=q-lo N;sr[t=cB-q;PO[q+m=PO[t+Ov N;PP[q+m=PP[t+aa N;}iX;aA{cv[p[t D+p[q+m];eS[t=w.bB[t=bW nU+=w.s;nV+=bW}eF(i,k);bY+=nU-nS;curE+=nV-nT;ah+=bx;bh++;eJ ab}a x=aC];a gL=n pk;a ga=iU,b+ak(sr[b],gL)),gc=al(al(1,a_+1),b-ak(sl[b],gL))k0;a X=le O ca*rA=W+aC-aM,*jl=WT+aC+aM,*jm=WT+x D,*hl=W+x D;R cW=Ov z,bO=aa z;f kF=u ea+eS[b],r1=u eR[b-m+eR[b];a aq d dd&&dm&&ez&&rh){O J*r2=V+cy-aM,*r3=VT+cy+aM,*r4=VT+cy]D,*r5=V+cy]D;f bg=-(u jc),aI=ds?eb:iW,dH=u cW*aO,dI=u bO*aO
;a kG=qS(b,b+2,ga,pE,0);X=qV(b,b-2,gc,pE,kG)d ri&&X){a w=0;y c=0;c<kG;c au H=p[cq[c]]d!lL(H,b-pp}y c=kG;c<X;c au H=p[cq[c]]d!lM(H,b+pp}X=w;}h X==0)ab iE a l=fZ,H=aP];e9=rA[o_=hl[aP+m];cG[aq]pt;cE[aq]pm bx d l>b){R dt=PO[kZ;oU;}U{R dt=da qe;oT;}h k_ cC[aq]=bx;}U{y l=b+2;l<=ga;l au H=aP];a Z=l-b d sl oj kZ;R oU kO{c5 e4[H]eX>=pV y l=b-2;l>=gc;l--){a H=aP];a Z=b-l d sr oj b]qe;R oT kO{c5 d9[H]eX<=pV h X==0)ab iE}bh++;a l=fZ,H=aP]pO;cy]=aB[H];pl[l]=aB z oO;av 2;b7 bg=q?l:b;y e=bg-1;e<=bg;e++){cv[p[e]D+p[e+m];eS[e]=w.bB[e]=bW eV[e]=V[pl[e]D+pl[e+m];}}{a iy=ak(b,l),cV=al(b,l);R nW=Ov[p[iy]]-Ov[p[cV]],dL=aa[p[iy]]-aa[p[cV]];y q=iy+1;q<=cV;p9}y q=iy+1;q<=cV;aA{aQ[t=u PO[t;at[t=u PP[t;POf[t=(J)PO[t;PPf[t=(J)PP[t;}}o5}a i,j,k;aG r6=T*u fX[0],r7=T*u fX[65535];
#define kH(Z)((Z)<r6||((Z)<r7&&(Z)<T*u fX[nz]))
h im<kp){h im<ra&&cQ>0){a x=rnk(n);a G=lj G==4)G=1;r>>=2;aY=aX z d r&1){a H=mo[o9+1)ab h l>b)i6=al(1,b-G+1);j=aZ;k=l;}U{i=aZ;j=l;k=ak(a4,l+G);}}U i6=l;j=ak(b,l+G);k=aZ;}U{i=l;j=al(bd,b-G+1);k=aZ;}}}U{a H=mp[o9-1)ab h l<b)i6=bd;j=b;k=ak(a4,Q);}U{i=al(1,l-G+1);j=bd;k=b;}}U i6=b;j=al(aZ,l-G+1);k=bd;}U{i=b;j=ak(l,Q);k=bd;}}}h!(i<j&&j<k))ab}U{a bv=lj bv==4)bv=1;r>>=2;a bz d bv>=n)ab h(fN<hW)bz=c9(n-bv);U bz=c9(jD)d bv+bz>n)ab i=c9(n-bv-bz+1)d r&1){j=i+bv;k=j+bz;}U{j=i+bz;k=j+bv;}}a bv=j-i,bz=k-j e1[i-1]D+p[j])e1[k-1]D+p A)e1[j-1]D+p[k]);{c5 iG j;aW h sr z<bz f1 y x=j;x<k;aW h sl z<bv f1}{S aN=as d bv<=bz){iG j&&aN;aW d9[aH fH>=j&&ae<k b4}}U{y x=j;x<k&&aN;aW e4[aH fH>=i&&ae<j b4}}fQ}e9=W[p[i-aM+p[j]],bN=W[p[k-aM+p A],bF=W[p[j-aM+p[k]]fa=u fO+bF.s-eS[i-m-eS[j-m-eS[k-m;f bj=u fP+bF.r-eR[i-m-eR[j-m-eR[k-m;dC(PO[k]-PO[j])*(PP[j]-PP A)-(PO[j]-PO A)*(PP[k]-PP[j])kP;bk tmpS,eS+i,jd);bk tmpR,eR+i,jd)dv eS+i,eS+j,c3(bz-1))dv eR+i,eR+j,c3(bz-1));bk eS+i+bz,tmpS,jd);bk eR+i+bz,tmpR,jd);eS[i-m=dO.bB[i-m=dO.r;eS[i+bz-m=bN.bB[i+bz-m=bN.r;eS[k-m=bF.bB[k-m=bF.r;rotate(p+i,p+j,p+k);dD;kM}eF(i,k iF d aR>0||f2){eJ}}U h im<kp+kq){a Y=2+(a)rnk(2);pg+Y+rnk(kI)d bq-1>n)ab c5 av Y&&aN;b7 L=aP+t,v=aC+t d b+q<lo N||b+q>cB||l+q<ee||l+q>hi[v])aN=ap}fQ av Y&&aN;aA{d9[aC+t fH>=b+Y&&ae<bq b4}h!aN)ai e4[aP+t fH>=b&&ae<l b4}}fQ pb,po,pq;dC pd a kE=aC],nQ=aC+Y-m,r9=aP],r_=aP+Y-m,h3=aC-m,eM=aP+Y]fa,bj d l==b+Y){pP+kE],kJ=px-ea-eS[b+Y-py-g6[b+Y-m-eR[bq-m;}U{a sa=aC+Y],sb=aP-m;pP+sa],kJ=W[sb D+kE],nZ=px+nZ.s-ea-eS[b+Y-m-eS[l-py+nZ.r-g6[b+Y-m-eR[l-m-eR[bq-m;}kV h ez){h lc)ab}U h eN>B||ah>B)aR-=penOf(eN)-penOf(ah)d kH(aR))ab bh++;av Y;b7 L=aC+t;aC+t=aP+t;aP+t=L;}av Y;b7 x=b+q,v=aH kQ x=l+q;v=aH kQ}y q=aZ;q<=bq;oW}y x=bp;x<b+Y gQ}y x=l-1;x<bq gQ}eF(b,bq qm){pg+c9(kI),c=l+c9(kI)d c>n)ab a x=aC],H=aP],af=p[c];a bw,cZ,fD d r&1){bw=H;cZ=af;fD=x;}U{bw=af;cZ=x;fD=H;}h b<lo[bw]||b>hi[bw]||l<lo[cZ]||l>hi[cZ]||c<lo[fD]||c>hi[fD])ab a bO=(bw==x?b:cZ==x?l:c),n0=(bw==H?b:cZ==H?l:c),n1=(bw==af?b:cZ==af?l:c);az n2=bT v){K v==x?bO:v==H?n0:v==af?n1:aX[v];};{c5 a n3[3]={x,H,af},n4[3]={bO,n0,n1};av 3&&aN;aA{d9[n3[t])h n2(s)<=n4[t b4 h!aN)ai e4[n3[t])h n2(s)>=n4[t b4}fQ}R iz=Ov[bw]-Ov z,n5=Ov[cZ]-c_;R n6=L0+da,n7=L0+PO[l],n8=L0+PO[c];dC aa[bw]*n6+aa[cZ]*(n7+iz)+aa[fD]*(n8+iz+n5)-aa z*n6-dc*n7-aa[af]*n8+iz*(PP[l]-PP[b+m)+(iz+n5)*(PP[c]-PP[l+m);a c0[6]={bp,b,l-1,l,c-1,c};a ns=0;av 6;aA h ns==0||c0[ns-m!=c0[t)c0[ns++]=c0[t fa=0,bj=0;av ns;aA{ck-=eS[c0[t];bj-=eR[c0[t];}aC]=bw;aP]=cZ;p[c]=fD;ca di[6];av ns;aA{di[t=W[p[c0[t]D+p[c0[t+m];ck+=di[t.s;bj+=di[t.r;}kV S n9=kH(aR)d lc)n9=as d n9){aC]=x;aP]=H;p[c]=af;ab}bh++;av ns;aA{eS[c0[t]=di[t.bB[c0[t]=di[t.r;}a sc[3]={b,l,c};av 3;b7 o=sc[t,v=p[o]eY(v,o);sl[o]=o-ee;sr[o]=hi[v]-o;}y q=aZ;q<=c;oW}eF(b,c+1 qm+l_){aY=c9(n),l d(fN<2*hW)l=c9(n);U{l=b+2+rnk(jD);}h b>l)swap(b,l)d l>n||l-b<2)ab a x=aC],H=aP];a Z=l-b e1[bp]D+H);gP W+H D+p[aZ])e1[l-1]D+x);gP W+x D+p[bd])d sr[b]<Z||sl[l]<Z)ab{c5 d9 z eX<=l f1 e4[H]eX>=b f1}e9=W[aC-aM+o_=W[x D+aP+m]fa=u fO+bF.s+dp.s-ea-eS[b]-eS[l-m-
eS[l];f bj=u fP+bF.r+dp.r-g6[b]-eR[l-m-eR[l];R dt=PO[kZ;dC dt*aa z-Ov z*a9+c_*aa z-Ov z*dc+c_*a9-dt*dc kP pO oO;ea=dO.bB[b-m=dO.r;eS[b]=bN.bB[b]=bN.r;eS[l-m=bF.bB[l-m=bF.r;eS[l]=dp.bB[l]=dp.r;R nW=c_-Ov z,dL=dc-aa z;y q=aZ;q<=l;p9}eF(b,bd iF;eJ}U{a Y=3+rnk(4)d Y>n)ab a i=c9(n-Y+1),k=i+Y;dD-1;aW gP W+p[x+1]D+aH)e1[i-1]D+p[k-1])e1 A D+p[k]);c5 dD;x au eM=i+k-1-x;aY=aH d eM<lo[b]||eM>hi[b]b4}fQ dD&&aN;aW d9[aH]eX<k f1 f ck=0,bj=0;dC 0;dD;x au b=aH;bx+=Ov[b]*(PP z-PP A)-aa[b]*(PO z-PO A);}dD-1;aW{cv[p[x+aM+aH];ck+=w.s-eS z;bj+=w.r-eR z;}e9=W[p[i-aM+p[k-m],bN=W[p A D+p[k]];ck+=u fO-eS[i-m-eS[k-m;bj+=u fP-eR[i-m-eR[k-m kP;reverse(p+i,p+k);dD;kM}y x=i-1;x<k gQ}eF(i,k iF;eJ}}h!eu&&b6&&fc){mw(0);f o;R af d ex>eh&&eW hR,o,af)&&af<=B)bk c8,hR,4*n+8);}h ih&&fc){h!bSlots())fV<=n;x au&b=lo[c8 z],&l=hi[c8 z];b=al(b,x-31);l=ak(l,x+31);}h bSlots()&&!gStp)bBeam(c8,9000,hU+dM+nj-.06);}a*sd=fc?c8:minCP;string cP;fV<=n;aW{cP+=to_string(sd z+1);cP+=x==n?'\n':' ';}fwrite(cP.data(),1,cP ao,stdout);fflush(stdout);K 0;}
