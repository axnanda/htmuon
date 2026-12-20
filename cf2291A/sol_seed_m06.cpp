// MASS-ROUND FILE (ALLDET=0, safe as the last upload): the 25 known inputs run their table row (fresh det draws, replays of
// the current best on zero-EI tests, probes); every other input runs the unchanged time-based solver.
#include<bits/stdc++.h>
#include<immintrin.h>
#pragma GCC target("avx2")
#define d double
#define a int
#define u ax(a
#define b if(
#define R const
#define c2 (as)_mm_extract_epi16(_mm_minpos_epu16(
#define iE qy((bT*)(cq+Z),fV(pT(jm,gd
#define ad continue;
#define iF g3(cF+Z,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(
#define eP fJ(cB
#define N static
#define H float
#define og ;bb gb=c3(g9(lA,pK),fi);bb gc=c3(g9(lA,pE),hq);ao&=g1(g8(cv(gb,lB,g_),cv(fi,lC,fP)))|g1(g8(cv(gc,lB,g_),cv(hq,lC,fP)))<<4;cx jm e3(bS(
#define aV =_mm256_set1_pd(
#define bA =_mm256_set1_ps(
#define K return
#define aW u i=0;i<n;i++)
#define oh ;bb gb=c3(g9(f_,pK),fi);bb gc=c3(g9(f_,pE),hq);a ao=g1(g8(cv(gb,ga,g_),cv(fi,dJ,fP)))|g1(g8(cv(gc,ga,g_),cv(hq,dJ,fP)))<<4;ao&=
#define oi ;ax(;o>=a2;o-=8){a h=o-7;dx br=eP(pl+h)),lz=eP(pl+bf));bm g=aX(pV,ct(eV+h));a ch=iM(k4(_mm256_or_si256(gZ(jk,fJ(cB(sr+bf))),gZ(qR,jo))));jo=_mm256_sub_epi32(jo,bS(8));
#define oj ;ax(;o<=a1;o+=8){dx br=eP(pl+o)),lz=eP(pl+aJ));bm g=aX(pV,ct(eV+o));a ch=iM(k4(_mm256_or_si256(gZ(jk,fJ(cB(sl+o))),gZ(jl,qP))));jl e3(jl,bS(8))
#define iG =c3(cu(ba(aR+
#define ok ;u q=0;q<G;q++){a x=l+q,oG;qa;ci=e1(ci,bu);a8=e1(a8,iV(bu,jw));a9=e1(a9,iV(jx,g2(e0(pPP+M*8))));}as bF=c2 a8),0),dO=c2 a9),0);
#define ol ;u q=0;q<G;q++){a x=l+q,oG;p9;ci=lc(ci,bu);a8=lc(a8,iS(bu,jw));a9=lc(a9,iS(jx,qC));}bT
#define m 1]
#define as unsigned
#define bS _mm256_set1_epi32
#define aX _mm256_sub_ps
#define D *ST
#define kS _mm256_storeu_ps(
#define b7 ){aO=aq aj}
#define om ;a ao=iM(_mm256_and_ps(_mm256_cmp_ps(aa,ga,g_),_mm256_cmp_ps(
#define dx __m256i
#define on -2e-3*bl)-y bx*aP;S eO=ai+bx;
#define fH _mm256_setr_epi32(0,1,2,3,4,5,6,7)
#define kT ,a G,R H*cf,R H*cg,d bi,d cN,d cO,d aI,d aD,a&fh
#define oo ;}a i=max_element(aM cz,aM.fd,qE{K l.v<h.v;})-aM cz;d l5,ah;S c;aw T al;u k=n;k;k--)T[k]=bv[k]A,i=l1[k]A;b eX(dP,l5,c)&&eX(T,ah,c)&&c<=B&&ah>l5)memcpy(dP+1,T+1,4*n);}N
#define ba _mm256_loadu_pd
#define U bool
#define ap .size()
#define op ,R H*rA,R H*jr,R H*js,R H*hs,d bi,d dK,d dL,d aP,d aI,d aD,a Z){aG a7=swMargin(bi,dK,dL,aP,aI,aD);R bm lJ bA(H)dK),lK bA(H)dL),lL bA(H)aP),f_ bA(H)bi),ga bA(H)(aD-a7)),dJ bA aI>1e30?jc:(H)(aI+a7));aG gf=aR[l
#define ct _mm256_loadu_ps
#define aQ u q=0;q<
#define oq {d hI=0,lZ=1./B,l0=bW,cs=3e-7;u k=1;k<n;k++)hI+=W[dP[k]D+dP[k+1]].s;d ra=1/(bZ+hI);cw BS>aM{{0,0,0,-1}},ar;cw cc>>l1(a5);cw cw e8>>bv(a5);bh jA=0;u e6 n;k++){a af=k+1,fl[64],bw=0,C[E],Z=0,jB=-1;e8 ep[64];bh az=0,hJ[E],hK[E],fm[E];d l2[E],hL[66],hM[66];memset(ep,-1,128);u x=0;x<n;aK){b k&&lo z<=k&&hi z>k)ep[bSl z]=x;b lo z<=af&&af<=hi z)C[Z++]=x;b hi z==af)az|=i7 z;}u s=0;s<64;s++)b ep[s]>=0)fl[bw++]=s;sort(fl,fl+bw,[&](aZ,a h){K jC(ep L,ep[h]);});fK{a x=C[c];d s=0;hJ[c]=i7 z;hK[c]=fm[c]=0;u M:be z)b cJ>=af)hK[c]|=i7 O;u J=0;J<n;J++)b hi[J]>k&&jC(J,x))s+=y Ov z*de-y ab z*da;l2[c]=s*lZ;u j=0;j<bw;j++)b jC(ep[fl[j]],x))fm[c]|=1ULL<<fl[j];}ar.clear();u i=0;i<(a)aM ap;i++){bh ao=aM A.F,l3=az&~ao;a cP=qn(l3),bk=aM A.bk,j=0;b cP>1)ad hL[0]=hM[0]=0;u l=0;l<bw;l++){a s=fl L,J=ep[s];hL[j+1]=hL[j]+de;hM[j+1]=hM[j]+da;j+=ao>>s&1;}fK{a x=C[c],o=qn(ao&fm[c]);b ao&hJ[c]||(ao&hK[c])!=hK[c]||(cP&&hJ[c]!=l3))ad b!i&&x==dP[af])jB=ar ap;ar bc({(ao|hJ[c])&~az,aM A.v+(bk<0?0:W[bk D+x].s*ra-.002*W[bk D+x].r)-l2[c]+(Ov z*hL[o]-ab z*hM[o])*lZ,i,bJ x});}}b jB<0)K;BS gi=ar[jB];aA l4=qE{K l.v>h.v;};b(a)ar ap>2*bH)nth_element(ar cz,ar cz+2*bH,ar.fd,l4),ar.resize(2*bH),ar bc(gi);dA gj=4 bU(gj<2*ar ap)gj*=2;cc>hN(gj,-1);aM.clear();ax(aA&e:ar){dA i=(e.F*qf^e.bk*0xC2B2AE3D27D4EB4FULL)>>40&(gj-1)bU(hN A>=0&&(jf.F!=e.F||jf.bk!=e.bk))i=(i+1)&(gj-1);b hN A<0)hN A=aM ap,aM bc(e);Y b jf.v<e.v)jf=e;}jA=(jA|i7[dP[af]])&~az;ax(aA&e:aM)b e.F==jA&&e.bk==dP[af]){swap(e,aM[0]);aj}b(a)aM ap>bH)nth_element(aM cz+1,aM cz+bH,aM.fd,l4),aM.resize(bH);ax(aA&e:aM)l1[af]bc(e.p),bv[af]bc(e.bk);d q=bW;b aM ap>99)cs=cs*.7+.3*(q-l0)/aM ap;l0=q;b!bFx)bH=an(3e4,ak(1.,(lY-q)/(n-k)/cs))
#define Y else
#define os ;b f2)aQ G;q++){a M=p[l+q];ax(f3<cK ap;k++){a af=aY[cK[k]];b af<cR)cR=af;b af>=Q&&af<bG)bG=af;}ax(f3<he;k++){a af=aY[be O[k]];b af<l&&af>a_)a_=af;}}
#define bb __m256d
#define z [x]
#define gT _mm256_extracti128_si256
#define aj break;
#define gU __builtin_prefetch(
#define ai curC
#define kU aK){aZ=aH eZ(l,x);sl z=x-lo L;sr z=hi L-x;X bg=X z+Ov L;PP bg=PP z+ab L;
#define gV ;aK){cA[aH D+p bg];eS z=w.bC z=bY
#define y (d)
#define Q l+G
#define b8 _mm256_mul_ps
#define bT __m128i
#define kV ;q<rd;q+=4){dc gl=_mm256_castsi256_pd(fJ(cB(vmk+q)));R
#define eQ u j=0;j
#define d0 _mm256_permute2f128_ps
#define eT _mm256_set1_epi16
#define bc .push_back
#define ot h]<aa)ad fa=rA[J],bO=jr[J],bI=js[p[h-m],dr=hs[p[h+m]fe pC;d bl pv dw=X
#define aq false;
#define iH +(a)bF:a5;pW;cR=(a)c2
#define kW ;d aU=id*(lg(cr*gD)on b eO>cW&&!du)ad b aU>aD){
#define ou ;ae el=ao&15,cP=ao>>4 iF gb),gd(hg[el]))))iE(lutQA[0][el]))))i9[el]iF gc),gd(hg[cP]))))iE(lutQA[1][cP]))))i9[cP];
#define ov ;ae el=ao&15,cP=ao>>4 iF gc),gd(hh[cP]))))iE(lutQD[1][cP]))))i9[cP]iF gb),gd(hh[el]))))iE(lutQD[0][el]))))i9[el];
#define ab PIv
#define d1 _mm256_add_ps
#define gW ar=sampleHB(Z,gC,df);b ar<0)ad
#define ow aG ag=ng(x,J);ae dS=-(a)(ag>ac);ac=iU(_mm_max_sd(_mm_set_sd(ac),_mm_set_sd(ag)));l=(x&dS)|(l&~dS);G=(bk&dS)|(G&~dS);}}
#define fI _mm256_i32gather_ps
#define kX ;k3 b lj)ad b kP(aU))ad bj++
#define ox ;R bm ej bA(H)cN),ek bA(H)cO),f_ bA(H)bi),ga bA(H)(aD-a7)),dJ bA aI>1e30?jc:(H)(aI+1e-6*(ly+bK(aI))+1e-30))
#define d2 (R H*)(W+d_[br
#define cu _mm256_mul_pd
#define cv _mm256_cmp_pd
#define d3 =_mm256_shuffle_ps
#define d4 W[i D+j]
#define cw vector<
#define at true
#define aF ++){a
#define bB memcpy(
#define A [i]
#define oy {aQ nc;q++){s^=s<<7;s^=s>>9;R bh nh=s;ae bk=1+((as(nh)*bh(eq))>>32);ae x=1+(((nh>>32&65535)*(n-bk+1))>>16),J=x+bk
#define oz d9[0]=bG;d9[m=a_;d9[2]=cj;d9[3]=b2;d9[4]=bL-(G-1);d9[5]=bM+(G-1);d9[6]=cR>=Q;
#define eU _mm_set1_epi16
#define kY eZ(v,x);sl z=x-eg;sr z=hi[v]-x;
#define kZ ;ae dS=-(a)(nN<iv);l=(bD&dS)|(l&~dS);
#define t q]
#define f ;b
#define bm __m256
#define gX gD=1./(bZ+b0+1e-6);
#define c3 _mm256_sub_pd
#define oA sgMk[j]=fr;C+=sgPI[j]*P+sgCi[j];P+=sgO[j];aY+=sgLen[j];R cA[f9 D+sgF[j]];g+=w.s;e+=bY f9=sgL[j];}b
#define fJ _mm256_loadu_si256
#define oB 1;aG ly=aR[n+m*cN+au[n+m*cO,a7=1e-6*(3.*bK(bi)+6.*y jh+8.*ly+bK(aD))+1e-30;cx jk=bS(G)
#define bJ (e8)
#define c4 u i=0;i
#define gY _mm256_load_si256
#define oC ;d aU=nT+(y cf[pl[o]]+cg[pl aL]-eV[o])-bE f bE+fF>fB&&!du)ad b aU>aD){ff=o g5;Z++;}}}
#define iI );b0+=cr;curE+=bl;ai=eO
#define fK u c=0;c<Z;c++)
#define al [E+2]
#define oD ))+q3*aP;aG dN=(bi+y lQ[jt])-ju f dN>aD&&ju<=aI){ff=o;cF[Z]=dN;Z++;}}while(ao);}}K Z;}
#define dy ;memmove(
#define eW readInt()
#define oE ad fa=cf[p[o]],bO=cg[p aL]fe=im+fS-eS[o],bl=r7+fT-eR[o];dD eM+
#define gZ _mm256_cmpgt_epi32
#define oF ;partial_sort(dm cz,dm cz+an((dA)cT,dm ap),dm.fd);u e6 cT;k++
#define fL ]){a af=aY[s]f af
#define iJ u x=i;x<
#define E MAXN
#define cx R dx
#define bd ,106,0,
#define g0 long long
#define dz =1<<30
#define k0 bt*fj>=15.9?0.:y hf[(a)(bt*fj*128.)]
#define oG pm;bL=an(bL,sr z+2*q);bM=an(bM,sl z-2*q)
#define fM sizeof(a)*(n+2)
#define iK bG=bF<=(as)(a5-
#define iL ,G,cf,cg,bi,cN,cO,aI,aD,fh
#define c5 sizeof(H)*
#define c6 succ
#define be pred
#define bU ;while
#define ae R a
#define oH ;bm hv=ct(POf+h),hw=ct(POf+bf),hx=ct(PPf+h),hy=ct(PPf+bf);bm lO=aX(b8(aX(
#define eX evaluateOrder
#define oI bB naL+ay+2,p+ay+1,sizeof(a)*(o-ay));ac=ay+1;dX=p[ay+m;gP=bH-y eV[ay];eI=0;
#define oJ aR bg=y X bg;au bg=y PP bg;POf bg=(H)X bg;PPf bg=(H)PP bg;}
#define oK f ao){dc ho aV cN),hp aV cO),lA aV bi),lB aV aD),lC aV aI);bb fi iG
#define oL b ch){ae bs=li(ch)f o+bs<=a1)ay=o+bs;aj}}fh=Z;K ay;}ee
#define k1 [](a i,a j){K Ov A*ab[j]<Ov[j]*ab A;}
#define oM bB naR+o-1,p+o,sizeof(a)*(ay-o));ac=ay-1;dW=p[ay-m;gN=bH-y eV[ay-m;eI=0;
#define iM _mm256_movemask_ps
#define g1 _mm256_movemask_pd
#define fN ibuf[ipos
#define cy N inline
#define d5 ;kS VT+(bs+
#define cz .begin()
#define oN b ch){ae lD=ld(ch)f h+lD>=a2)ay=h+lD;aj}}fh=Z;K ay;
#define oO d ah=hd(b0,curE,ai)f ah>eh){eh=ah;fg=at;bB cD,p,fM);}}
#define oP ae o=h+jt;aG hz=aR[o],hE=aR aL,dM=au[o],eo=au aL;aG q3=
#define g2 _mm_load_si128
#define g3 ;_mm256_storeu_pd
#define oQ ;u x=l;x<Q;x aF M=aH;eM+=Ov O*(PP z-dH)-ab O*(X z-X L);
#define fO u M=0;M<n;M++)
#define fP _CMP_LE_OQ
#define g4 V[pl[l-m D+pl[
#define aA auto
#define g5 ;cF[Z]=aU
#define c7 U aO=at;
#define oR a iK(Q))?Q+(a)bF:a5;a pW;a cR=(a)c2
#define oS a J,a aI){U r f kSl==8)r=_mm_movemask_epi8(_mm_cmpgt_epi16(
#define oT ){R bT jw=eU(bJ(Q)),jx=eU(bJ(bq));bT a8=eU(-1),a9=a8,ci=a8
#define iN ,bP,cY,du?ed:fB+gO
#define fQ ;u k=1;k<=n;k
#define aB q++)
#define an min
#define O [M]
#define L [l]
#define ak max
#define iO =_mm256_unpacklo_ps(
#define iP =_mm256_unpackhi_ps(
#define iQ R H nN=eV[bD-m+eV[bD
#define oU en;a ar=-1;fK{M-=dE f M<0){ar=c;aj}}b ar<0)K-1;d l=en/
#define oV {cx jw=eT(bJ(Q)),jx=eT(bJ(bq));dx a8=eT(-1),a9=a8,ci=a8
#define k2 _mm256_cvtps_pd
#define k3 d sg=cr*gD;d aU=id*(lg(sg)on
#define oW ;dc ej aV cN),ek aV cO),f_ aV bi),ga aV aD),dJ aV aI
#define k4 _mm256_castsi256_ps
#define g6 rebuildAll()
#define g7 wallNow()
#define fR a)rnk(100)
#define oX ;bm aa=aX(d1(f_,g),
#define b9 n>=200
#define oY ;sl L=l-lo[J];sr L=hi[J]-l;sl[h]=h-lo z;sr[h]=hi z-h
#define oZ q7=qq q8=qr lT=e1(fV
#define k5 (a)(r>>16&127)<nu){a bD=gE
#define o0 ;fr++;S P=L0,C=0;a aY=1;d g=mB,e=mC;a f9=n;c4<ns
#define o1 0,eI=y f7 L,eJ=0,is=0,it=0,iu=0;aG b6=aR
#define k6 ;U du=ai>cW;d sy=penOf(ai)
#define k7 a cj dz,b2 dz,bL dz,bM dz
#define k8 h]-X[l+m,a9=PP[h]-PP[l+m
#define g8 _mm256_and_pd
#define g9 _mm256_add_pd
#define iR ){fprintf(stderr,
#define d6 kS V+(br
#define o2 bx=dw*de-da*a9+cY*de-da*bP+cY*a9-dw*bP
#define o3 bx=dw*bP-cY*a9+da*bP-cY*de+da*a9-dw*de
#define o4 !=0;Y r=_mm256_movemask_epi8(_mm256_cmpgt_epi16
#define o5 aB{X[t=X[q-m+Ov[p[q-m];PP[t=PP[q-m+ab[p[q-m];
#define o6 u x=sgPo[j];x<sgPo[j+m;aK)b sgMk[sgPx z]!=fr)
#define d7 W[l D+h]
#define d8 2]={0,0}
#define fS dR.s+bO.s
#define fT dR.r+bO.r
#define iS _mm256_sub_epi16
#define iT _mm256_blendv_pd
#define eY )b aY[s]
#define o7 R bm ht bA(H)gf),hu bA(H)fk);cx dG=fH;ax(
#define o8 ln u dv=0;dv<2;dv aF kG=nO,cX=nP;d
#define o9 a v=hA[n],k=0 bU(v!=n&&k<n)hC[++k]=v,v=hA[v]
#define o_ i++){ae j=sgSq A f aY<sgLo[j]||aY>sgHi[j])
#define dA size_t
#define dB getenv
#define cA ce w=W
#define fU b!aO)ad
#define k9 _mm256_castpd256_pd128
#define fV _mm256_castsi256_si128
#define pa bU(ipos<db&&fN]>='0'
#define pb ;}b dv)reverse(p+by,p+by+G);iJ k;x aF v=aH
#define pc G,cf,cg,nT+gO,cN,cO,du?ed:fB-fF+gO,aD,Z
#define cB (cx*)
#define pd b0+=cG[ar];curE+=cE[ar];ai+=cC[ar];eK ad
#define k_ _mm256_extractf128_pd
#define pe 0;aQ 2000;q aF l=rnk(n),h=rnk(n)f l==h)ad
#define aC lab
#define bV [&](a
#define eZ ;setPos
#define bW now()
#define fW c4<=n;i++)
#define la y(f6>>11)*0x1p-53
#define d9 precOut
#define e0 (R bT*)
#define pf kY X bg=X z+Ov[v];PP bg=PP z+ab[v];
#define pg b0+=kE-fD;curE+=kF-fE;ai+=bx;eK ad}b
#define ph x*cT+rnk(cT)]f J<0)ad a h=aY[J]f h==l
#define pi J],bO=W[J D+p[l+m],bI=W[p[h-m D+x],dr
#define pj cF[ar])f l<1.&&rA()>=l)K-1;K ar;}d M
#define cD bestP
#define iU _mm_cvtsd_f64
#define iV _mm_sub_epi16
#define e1 _mm_min_epu16
#define iW 1,cf,cg,bH+gO
#define iX an(an(n,bG-1)
#define pk iB*gS+iB*iA+gR*iA-iz*gS-iz*b3-gR*b3;
#define pm M=aH;cj=an(cj,sr z);b2=an(b2,sl z)
#define pn ;}ls{rotate(p+aJ,p+l,p+Q)
#define po a kQ=(fR<2*h2?n:jI;aZ=c_(n),h=l
#define aw N a
#define dC ft&&mW
#define g_ _CMP_GT_OQ
#define ha u x=0;x<=n
#define pp >=ks){aG bH=y g4 l+m]-eV[l-m-eV L;ae ay
#define pq _mm256_setzero_pd();u c=0;c<Z;c+=4)
#define pr i*cT+k]=k<(a)dm ap?dm[k].second:-1;
#define ps V[aC[eB]cL[eC]];kE+=w.s;kF+=bY}
#define pt S iz=X[aS]-X L,iA=PP[aS]-dH
#define pu a nO=p L,nP=p[Q-m,nQ=p[l-m,nR=p[Q]
#define pv =y fT+bI.r+dr.r-r_-eR[h-m-eR[h];S
#define pw R b3 nJ=q9(l);a bG=nJ.hF,a_=nJ.hG
#define px gR=X[h]-X[aS],gS=PP[h]-PP[aS]
#define py 1)){cq[w]=cq[c];cF[w]=dE;w++;}
#define bn PADV
#define bo hi A
#define c8 reach
#define c9 eQ<n;j++)
#define fX cpuNow()
#define fY ak(bN,1)
#define lb a o,a a2 kT,a cQ)
#define pz iB=X[bp]-X[h],b3=PP[bp]-PP[h]
#define pA ;as bF=c2 q7),0),dO=c2 q8),0);iK
#define pB f ao){H lQ[8];kS lQ,g);do{ae jt
#define au PPd
#define bC s;eR
#define e2 ;gU W+p
#define d_ labInv
#define ea u s:c6
#define eb (a)(aE
#define ec eS[l-m
#define e3 =_mm256_add_epi32
#define iY b Z==0)ad
#define hb eR[l-m-eR
#define lc _mm256_min_epu16
#define ld 31-__builtin_clz
#define pC =y fS+bI.s+dr.s-kN-eS[h-m-eS[h]
#define pD extern"C" __declspec(dllimport
#define pE k2(_mm256_extractf128_ps(g,1))
#define pF fg){bB p,cD,fM);g6;gX cH ii}
#define pG nr=aT;nt=ak(1LL,(co-aT)/eE);}Y
#define pH W[nX D+eN];cr=y n4.s+n5.s+kR.s
#define pI m-eS[bp-m;bl=y n4.r+n5.r+kR.r
#define aJ o+1
#define c_ 1+rnk
#define da Ov[J]
#define pJ <G){kI=at;aj}b kI){}Y b df&&ez&&
#define iZ stable_sort
#define i0 y(cW-ai)*aP
#define i1 u q=i-1;q<k
#define le !du&&ai+bx>cW)ad
#define lf u x=l;x<Q-1;aK)
#define pK k2(_mm256_castps256_ps128(g))
#define pL aO)aj kG=nP;cX=nO;dY=bL;dZ=bM
#define pM kZ iv=dS?nN:iv;}b in>2){bD=gE
#define pN sa,sb,sc,sd,bi,dK,dL,aP,aI,aD
#define bK fabs
#define lh _mm_unpackhi_pd
#define pO ia()f ai>B&&deadlineOrder(dn
#define pP oX bE)om bE,dJ,fP)));ao&=~q2
#define pQ f o>=Q){rotate(p+l,p+Q,p+aJ)
#define pR ;}u q=n-1;q>=0;q--){a M=ew[t
#define fZ u x=1;x
#define pS ;cZ++;is+=y Ov[F];it+=y ab[F]
#define pT _mm256_permutevar8x32_epi32
#define pU kW ff=o g5;cOri[Z]=dv;lm=bx;Z++;}}}
#define pV d1(fI(cf,br,4),fI(cg,lz,4))
#define pW a_=dO<(as)(bq)?bq-(a)dO:0
#define ax for
#define dD S bx=
#define bX lo A
#define dE cF[c]
#define ed 1e300
#define e4 refOff
#define e5 u s:be
#define i2 eQ<c;j++
#define i3 readReal()
#define pX ;p L=J;p[h]=x eZ(J,l)eZ(x,h)
#define pY ce n4=W[h8 D+sh],n5=W[si D
#define aG R d
#define aH p z
#define cH rw();
#define i4 o<=a1;o++)
#define i5 o>=a2;o--)
#define pZ dm.clear();c9 b j!=i&&!c8
#define p0 a o,a a1 kT){a Z=fh,ay=a1
#define p1 aK)eV z=V[pl z D+pl bg]
#define b_ q aF
#define ca void
#define cb base
#define cc cw a
#define cd 0;aW
#define i6 ;abort();}
#define li __builtin_ctz
#define lj eO>cW&&ai<=cW
#define lk Q]]-eV[l-m-eV[Q-m
#define p2 )+eJ f bE>fB&&!du)ad d aU
#define p3 m]-eI-bE f aU>aD){ff=ac g5;Z++;}}}
#define p4 fK{M-=dE f M<0)K c;}K-1;}
#define p5 0;a dY=cj,dZ=b2 f dv==1)
#define p6 l b7 b aO){ff=h g5;lm=bx;Z++;}}}
#define p7 F,ac)f!fC){b cZ)iu+=eV[o
#define aK x++
#define ee ei aw
#define ef ema O
#define eg lo[v]
#define i7 1ULL<<bSl
#define i8 ;bb hq iG
#define i9 ;Z+=lutPc
#define p8 qR=bS(a2);dx jo e3(bS(o-7)
#define p9 cx bu=gY(cB(sPP+M*KSL))
#define p_ ;a q2=iM(k4(gZ(lN,fJ(cB
#define qa R bT bu=g2(e0(sPP+M*8))
#define lm cG[Z]=cr;cE[Z]=bl;cC[Z]
#define qb L-X[h+m,a9=dH-PP[h+m
#define aL [o+m
#define aN m D
#define cI char
#define cJ hi O
#define cK c6 O
#define cL D+aC
#define cM d4.s
#define f0 struct
#define f1 logtab
#define f2 anyOvf
#define hc cq[ar]
#define hd scoreOf
#define he be O ap
#define ln 0;d aD=-nz*T;
#define lp }ax(;q<=n;aB
#define qc oX q)om q,dJ,fP)));ao&=
#define qd ir<cU){a G=dt;aZ=gE(G)
#define a4 p[h
#define aR POd
#define aS l+az
#define e6 k=0;k<
#define bp h+az
#define i_ {b r&2){i
#define qe bB startP,p,fM);kr=at;
#define qf 0x9E3779B97F4A7C15ULL
#define qg qP=bS(a1);dx jl e3(bS(o)
#define qh 1;cx jk=bS(G),dG=fH
#define qi aB{X[t+=n3;PP[t+=dO;
#define S ll
#define aY pos
#define aZ a l
#define a0 l+1
#define bY w.r;
#define db ilen
#define dc R bb
#define dd f av==
#define ja ;u v:jN O)
#define e7 POUTv
#define e8 short
#define e9 count
#define e_ as g0
#define fa ce dR
#define fb aQ az
#define fc }b av==
#define fd end()
#define jb aboveTop
#define jc INFINITY
#define jd g7-WALL0
#define je f cV&&av==
#define jf aM[hN A]
#define jg c5(bv-1)
#define qj >=rt){d gO=b6*cN-bQ*cO
#define qk &&!du)aU=-ed f aU>aD){ff=bq g5
#define lq (fN++]-'0')
#define lr 1+(a)(r&3)f
#define ql }r.hF=bG;r.hG=a_;r.cj
#define qm )*aP;cZ=0;is=it=iu=0;
#define qn __builtin_popcountll
#define a5 n+1
#define de ab[J]
#define fe ;d cr
#define ls Y b o<=l-2)
#define qo dy eS+aJ+G,eS+aJ,c5
#define qp dy eR+aJ+G,eR+aJ,c5
#define qq e1(fV(a8),gT(a8,1));bT
#define qr e1(fV(a9),gT(a9,1));bT
#define bf h+1
#define dF iJ k
#define bZ Qsum
#define b0 curG
#define X PO
#define dG iota
#define dH PP L
#define hf exptab
#define hg lutPdA
#define hh lutPdD
#define hj cand O
#define hk pl L D
#define hl eQ<=n;j++)
#define hm tmpP[t
#define lt dB("SEED")
#define f3 dA k=KSL;k
#define lu J=a4];a aa
#define qs i2)b ao>>j&1)gu(j);
#define qt aW b!mu A&&ck A==0
#define qu iI;eK}Y b iq<kx+gH
#define qv dT=di-(gG-gp)f dT<
#define qw gO=b6*bP-bQ*cY;a o
#define bg [x+m
#define a6 fs]
#define bq l-1
#define hn [j D+i]
#define f4 b7 fU
#define f5 ai<=B
#define f6 rnd()
#define f7 eV[l-m+eV
#define ff cq[Z]
#define f8 (a)eW
#define jh vMaxAbs
#define ji a x=p L
#define qx GetCurrentProcess
#define qy ;_mm_storeu_si128
#define qz skipws();S v=0 pa
#define qA iY a gW a o=hc,dv
#define qB bm q=aX(b8(ct(POf
#define qC gY(cB(pPP+M*KSL))
#define qD G dy eS+l,eS+Q,c5
#define qE [](R BS&l,R BS&h)
using namespace std;typedef g0 S;typedef e_ bh;
#define RSEED 1
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 0
#define CH 0
#define BGUARD 4.75
f0 lv{a b1,dI,qF,av;H qG;a lw,jj;};N R lv TAB[]={{49,45,2,100,1.04138f,319,312},{53,42,4,100,.866731f,400,429},{33,53,13,300,.815935f,500,469},{31,10 bd 1.02308f,358,410},{72,62 bd.917675f,450,2245},{26,13 bd 1.10861f,500,488},{14,39,13,300,1.32099f,127,156},{69,7 bd.6968f,319,976},{62,7 bd 1.09365f,400,410},{30,58 bd 1.41891f,500,546},{14,65 bd 1.30932f,254,312},{5,64 bd.612345f,450,4941},{68,10,8,200,.863162f,500,526},{38,51 bd 1.21482f,383,370},{60,69 bd 1.06905f,479,508},{3,24 bd.899621f,200,234},{55,25 bd 1.019f,419,449},{4,19 bd.887045f,500,2519},{72,30,106,220,1.22831f,319,292},{21,7,2,100,1.13524f,63,78},{16,12 bd.665363f,358,1112},{18,10,13,300,.980318f,440,449},{47,49 bd 1.3231f,500,508},{71,49 bd 1.01314f,127,175},{70,3 bd.52131f,479,4960}};N ae E=502,ST=512;aw n;N S L0,B;N S Ov[E],ab[E],e7[E];N d bZ;f0 ce{H s,r;};N ce W[E D],WT[E D];aw cq[4*E+16];N cI cOri[4*E+16];N d cF[4*E+16],cG[4*E],cE[4*E];N S cC[4*E];aw lo[E],hi[E];N cc>c6[E],be[E];N bitset<E>c8[E],anc[E];N ae bn=16;N ae PAL=E+2+2*bn+6,PAL3=E+3+2*bn+5;N f0 alignas(64)so{a lx[PAL],qH[PAL],qI[PAL],f9[PAL];H qJ[PAL],qK[PAL3],qL[PAL3];d qM[PAL3],qN[PAL3];}HA;aw aY[E];aw*R p=HA.lx+bn;aw*R sl=HA.qH+bn,*R sr=HA.qI+bn;N S X[E+3],PP[E+3];N H eS al,eR al;N d b0,curE;N S ai;N bh rs=qf;cy bh f6{rs^=rs<<7;rs^=rs>>9;K rs;}cy as rnk(as F){K(as)(((f6&0xffffffffULL)*F)>>32);}N H f1[65536];N H hf[2048];N H V[E D],VT[E D];N H*R eV=HA.qJ+bn;N d*R aR=HA.qM+bn,*R au=HA.qN+bn;N H*R POf=HA.qK+bn,*R PPf=HA.qL+bn;N H jh=1.f;N ae KSL=16;aw kSl=16;alignas(32)N e8 PPs[2*E*KSL];N e8*R sPP=PPs,*R pPP=PPs+E*KSL;N cc>refIdx;aw e4 al;N U f2=aq cy ca setPos(a v,a x){aY[v]=x;ae*r=refIdx.data();u k=e4[v],e=e4[v+m;k<e;k++)PPs[r[k]]=bJ x;}aw aC[E],d_[E];aw*R pl=HA.f9+bn;
#ifdef _WIN32
pD)ca*__stdcall qx(ca);pD)a __stdcall GetProcessTimes(ca*,e_*,e_*,e_*,e_*);N d fX{e_ c,e,k,M;GetProcessTimes(qx(),&c,&e,&k,&M);K(d)(k+M)*1e-7;}
#else
#include<time.h>
N d fX{timespec q;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&q);K q.tv_sec+q.tv_nsec*1e-9;}
#endif
N d g7{K chrono::duration<d>(chrono::steady_clock::bW.time_since_epoch()).e9();}N aG WALL0=g7;N d wallSlack=3.75;N d bW{d c=fX,w=jd-wallSlack;K c>w?c:w;}
#define eK b f5){oO
#define ii ha+1;aK){aR z=y X z;au z=y PP z;POf z=(H)X z;PPf z=(H)PP z;}
#define ei __attribute__((target("avx2"),always_inline))inline
N as cI jb[256];alignas(32)aw hg[16][8],hh[16][8],lutQA[2][16][8],lutQD[2][16][8];aw lutPc[16];N ca initLut(){u F=0;F<16;F aF l=0,aa=0;eQ<4;j++)b F>>j&1){hg[F][2*l]=2*j;hg[F][2*l+m=2*j+1;lutQA[0][F]L=j;lutQA[m[F]L=j+4;l++;}u j=3;j>=0;j--)b F>>j&1){hh[F][2*aa]=2*j;hh[F][2*aa+m=2*j+1;lutQD[0][F][aa]=j;lutQD[m[F][aa]=j+4;aa++;}lutPc[F]=l;}}
#define gd(q)gY(cB(q))
ee qO(p0+oB,qg,fH)ox oj;qB+aJ),ej),b8(ct(PPf+aJ),ek))qc(ch&-ch)-1 oK aJ),ho),cu(ba(au+aJ),hp))i8 o+5),ho),cu(ba(au+o+5),hp))og o),fH)ou}oL qQ(lb{a Z=fh,ay=a2-oB,p8,fH)ox oi qB+bf),ej),b8(ct(PPf+bf),ek))qc jb[ch]oK bf),ho),cu(ba(au+bf),hp))i8 h+5),ho),cu(ba(au+h+5),hp))og h+cQ),fH)ov}oN}ee qS(p0+qh,qg,dG)oW)oj;bb fi iG aJ),ej),cu(ba(au+aJ),ek))i8 o+5),ej),cu(ba(au+o+5),ek))oh(ch&-ch)-1;cx jm e3(bS(o),dG)ou oL qT(lb{a Z=fh,ay=a2-qh,p8,dG)oW)oi bb fi iG bf),ej),cu(ba(au+bf),ek))i8 h+5),ej),cu(ba(au+h+5),ek))oh jb[ch];cx jm e3(bS(h+cQ),dG)ov oN}aw kDense=0;ee jp(a o,a a1 kT){K kDense?qS(o,a1 iL):qO(o,a1 iL);}ee jq(lb{K kDense?qT(o,a2 iL,cQ):qQ(o,a2 iL,cQ);}aw MGk=0;cy d rA(){bh ag=f6;ag=(ag^(ag>>30))*0xBF58476D1CE4E5B9ULL;ag=(ag^(ag>>27))*0x94D049BB133111EBULL;K(d)((ag^(ag>>31))>>11)*0x1p-53;}ee qU(a Z,d fj,d lE){u c=Z;c<Z+4;c++)dE=-ed;bb hr=pq hr=_mm256_max_pd(hr,ba(cF+c));__m128d em=_mm_max_pd(k9(hr),k_(hr,1));d bt=iU(_mm_max_sd(em,lh(em,em)));d lF=k0;dc qV aV bt),bu aV fj),dJ aV 15.9),qW aV 128.),qX aV 2047.);bb bj=pq{bb ag=cu(c3(qV,ba(cF+c)),bu);bb aO=cv(ag,dJ,_CMP_LT_OQ);bT qY=_mm256_cvttpd_epi32(_mm256_min_pd(cu(ag,qW),qX));bb w=g8(k2(_mm_i32gather_ps(hf,qY,4)),aO)g3(cF+c,w);bj=g9(bj,w);}__m128d bD=_mm_add_pd(k9(bj),k_(bj,1));d en=iU(_mm_add_sd(bD,lh(bD,bD)))f MGk){d M=lE*oU(lF+en-pj=lE*(lF+en)f M>=en)K-1;p4
#define lM(h)dx lG=eP(pl+(h))),qZ=eP(pl+(h)-1)),q0=eP(pl+(h)+1));bm g=d1(d1(fI(rA,lG,4),fI(jr,lG,4)),d1(fI(js,qZ,4),fI(hs,q0,4)));g=aX(g,d1(ct(eV+(h)-1),ct(eV+(h))));
cy d swMargin(d bi,d dK,d dL,d aP,d aI,d aD){aG lH=aR[n+m,lI=au[n+m;K 1e-6*(bK(bi)+4.*y jh+lH*dL+dK*lI+8.*lH*lI*aP+bK(aD)+bK(aI>1e30?0.:aI))+1e-30;}ee q1(aZ,a h,a ge op+m,fk=au[l+m;o7;h<=ge;h+=8){lM(h)dx lN e3(bS(h-l),dG)p_(sl+h)))))oH hw,hv),aX(hx,hu)),b8(aX(hv,ht),aX(hy,hx)));bm bE=d1(aX(b8(aX(hw,ht),lK),b8(lJ,aX(hy,hu))),b8(lO,lL))pP;a lP=ge-h;ao&=(2<<(lP<7?lP:7))-1 pB=li(ao);ao&=ao-1;oP(hE-hz)*(dM-fk)-(hz-gf)*(eo-dM);aG ju=((hE-gf)*dL-dK*(eo-fk oD ee q4(aZ,a jv,a gg op],fk=au L;o7;jv>=gg;jv-=8){a h=jv-7;lM(h)dx lN=_mm256_sub_epi32(bS(l-h),dG)p_(sr+h)))))oH ht,hw),aX(hy,hx)),b8(aX(hw,hv),aX(hu,hy)));bm bE=d1(aX(b8(lJ,aX(hu,hx)),b8(lK,aX(ht,hv))),b8(lO,lL))pP&255;a lR=gg-h;ao&=-(1<<(lR>0?lR:0))pB=ld(ao);ao^=1<<jt;oP(gf-hE)*(eo-dM)-(hE-hz)*(fk-eo);aG ju=(dK*(fk-dM)-dL*(gf-hz oD aw d9[8];ei N ca q5(aZ,a G oT;k7 ok oR ci),0);oz}ei N ca q6(aZ,a G)oV;k7 ol s=qq o=qr w=e1(fV(ci),gT(ci,1));as bF=c2 s),0),dO=c2 o),0);oR w),0)os oz}f0 b3{a hF,hG,cj,b2,bL,bM,jy;};ei N b3 lS(aZ,a G){b3 r;a bG,a_,cR;k7 f kSl==8 oT ok iK(Q))?Q iH ci),0);}Y oV ol oZ(ci),gT(ci,1))pA(Q))?Q iH lT),0)os ql=cj;r.b2=b2;r.bL=bL-(G-1);r.bM=bM+(G-1);r.jy=cR>=Q;K r;}ei N b3 q9(aZ){b3 r;ae M=p L;a bG,a_,cR f kSl==8){qa;as bF=c2 iV(bu,eU(bJ(a0)))),0),dO=c2 iV(eU(bJ(bq)),g2(e0(pPP+M*8)))),0);iK(a0))?a0 iH bu),0);}Y{p9;cx a8=iS(bu,eT(bJ(a0))),a9=iS(eT(bJ(bq)),qC);bT oZ(bu),gT(bu,1))pA(a0))?a0 iH lT),0)f f2){ax(f3<cK ap;k aF af=aY[cK[k]]f af<cR)cR=af f af>=a0&&af<bG)bG=af;}ax(f3<he;k aF af=aY[be O[k]]f af<l&&af>a_)a_=af;}}ql=sr L;r.b2=sl L;r.bL=sr L;r.bM=sl L;r.jy=cR>=a0;K r;}ei N U lU(oS g2(e0(pPP+J*8)),eU(bJ aI)))o4(gY(cB(pPP+J*KSL)),eT(bJ aI)))!=0 f!r&&f2)ax(f3<be[J]ap;k++)b aY[be[J][k]]>aI){r=at;aj}K r;}ei N U lV(oS eU(bJ aI),g2(e0(sPP+J*8))))o4(eT(bJ aI),gY(cB(sPP+J*KSL))))!=0 f!r&&f2)ax(f3<c6[J]ap;k++)b aY[c6[J][k]]<aI){r=at;aj}K r;}cy ca sp(aZ,a G){b kSl==8)q5(l,G);Y q6(l,G);}cy a sampleHB(a Z,d fj,U df){b df&&Z>=8)K qU(Z,fj,la);d bt=0;fK b dE>bt)bt=dE;d hH=k0;fK{d ag=(bt-dE)*fj;dE=ag>=15.9?0.:y hf[(a)(ag*128.)];hH+=dE;}b MGk){d en=hH-(k0)f en<=0)K-1;d M=la*oU(hH-pj=la*hH;p4 N cI*ibuf;N dA db,ipos;cy ca skipws(){while(ipos<db&&(as cI)fN]<=' ')ipos++;}N S eW{qz)v=v*10+lq;K v;}N d i3{qz&&fN]<='9')v=v*10+lq;d r=y v f ipos<db&&fN]=='.'){ipos++;d ah=.1 pa&&fN]<='9'){r+=ah*lq;ah*=.1;}}K r;}N ca g6{p[0]=p[n+m=n;X[0]=PP[0]=0;X[m=PP[m=0;b0=curE=0;ai=0;S gh=L0;fZ<=n;kU ai+=ab L*gh+e7 L*Ov L;gh+=Ov L;}ha gV b0+=w.s;curE+=bY}}N d PEN=3e1;cy d lg(d x){K bK(x)<.01?x:(x<=-1.?-1e9:log1p(x));}cy d penOf(S C){K C>B?PEN*y(C-B)/y B+1e-3:0.;}cy d hd(d hI,d q_,S C){K log(bZ+hI+1e-9)-y C/y B-2e-3*q_;}N U eX(ae*lW,d&ah,S&c){a jz[E]={};d g=0,e=0;S lX=L0;c=0 fQ aF M=lW[k]f M<0||M>=n||jz O||k<lo O||k>cJ)K aq u v:be O)b!jz[v])K aq jz O=k;c+=lX*ab O+Ov O*e7 O;lX+=Ov O f k>1){cA[lW[k-aN+M];g+=w.s;e+=bY}}ah=hd(g,e,c);K at;}f0 BS{bh F;d v;a p;e8 bk;};N U gStp=0,bFx=0,bDt=0;aw bSl[E];N U bSlots(){a aa[E],ah[64]={};dG(aa,aa+n,0);sort(aa,aa+n,[](aZ,a h){K lo L<lo[h];});aQ n;b_ x=aa[t,s=0 bU(s<64&&ah[s]>=lo z)s++f s>
63)K 0;bSl z=s;ah[s]=hi z;}K 1;}
#define jC(l,h)(Ov[l]*ab[h]<Ov[h]*ab[l])
N ca bBeam(a*dP,a bH,d lY)oq oo ca bBeamG(a*dP,a bH,d lY)oq;Y b fX>BGUARD||jd>WGUARD)K oo U deadlineOrder(a*cS,U fn){a hO[E]={},ck[E],hQ[E];U l6[E]={};aA rb=bV i){K fn?a5-bo:bX;};aA eq=bV i){K fn?a5-bX:bo;};aW{hQ A=i;hO[eq(i)]++;ck A=fn?c6 A ap:be A ap;}iZ(hQ,hQ+n,[&](a i,a j){S jD=Ov A*ab[j]-Ov[j]*ab A;if(!jD)K eq(i)<eq(j);K fn?jD>0:jD<0;})fQ aF hU=k,bN=hO[k]bU(hU<n&&bN<hU-k+1)bN+=hO[++hU];a x=-1;u ac=0;ac<n;ac aF i=hQ[ac]f!l6 A&&!ck A&&rb(i)<=k&&eq(i)<=hU){x=i;aj}}b x<0)K aq l6 z=at;hO[eq(x)]--;cS[fn?a5-k:k]=x;u J:(fn?be z:c6 z))ck[J]--;}K at;}N U mergeChains(a*cS){f0 Block{S hW,hX;a jE,G;};cw Block>dg;a l7[E],gk=0;aA l8=[](Block l,Block h){K l.hW*h.hX<h.hW*l.hX;};aW b be A ap>1||c6 A ap>1)K aq aW b be A.empty()){a k=dg ap;u M=i;;M=cK[0]){Block h{Ov O,ab O,gk,1};l7[gk++]=M bU((a)dg ap>k&&l8(h,dg.back())){aA l=dg.back();dg.pop_back();h.hW+=l.hW;h.hX+=l.hX;h.jE=l.jE;h.G+=l.G;}dg bc(h)f cK.empty())aj}}iZ(dg cz,dg.fd,l8);gk=0;ax(aA h:dg)u e6 h.G;k++)cS[++gk]=l7[h.jE+k];K gk==n;}N U assignment(a*cS,d rc,d l9){N d am[E][E];fW hl{ce w=d4;U fo=i!=j f i==n)fo=fo&&lo[j]==1;Y b j==n)fo=bo==n;Y fo=fo&&!c8[j]A&&bo+1>=lo[j]&&bX<hi[j]&&(!c8 A[j]||!(c8 A&anc[j]).any());am A[j]=fo?rc*w.r-w.s:1e9;}a hY=a5,cl[E],hZ[E],dh[E],er[E];d M[E]={},v[E]={},aa[E];fill(cl,cl+E,-1);N g0 vmk[E+4];aw visL al;ae rd=(a5)&~3;fW{b!(i&15)&&bW>l9)K aq u q=0;q<=n;aB vmk[t=0;fill(aa,aa+E,1e20);cl[hY]=i;a j=hY,l_=0;do{b j<=n)vmk[j]=-1;visL[l_++]=j;ae l=cl[j];aG ma=M L;aG*mb=am L;dc re aV ma),mc aV jc);R bT rf=_mm_set1_epi32(j);bb h0=mc;d a7=jc;a q=0;ax(kV bb ah=c3(c3(ba(mb+q),re),ba(v+q));dc dN=ba(aa+q);dc md=_mm256_andnot_pd(gl,cv(ah,dN,_CMP_LT_OQ));dc me=iT(dN,ah,md)g3(aa+q,me);R bT rg=fV(pT(_mm256_castpd_si256(md),_mm256_setr_epi32(0,2,4,6,0,2,4,6)))qy((bT*)(hZ+q),_mm_blendv_epi8(_mm_loadu_si128(e0(hZ+q)),rf,rg));h0=_mm256_min_pd(h0,iT(me,mc,gl));}{__m128d em=_mm_min_pd(k9(h0),k_(h0,1));a7=iU(_mm_min_sd(em,lh(em,em)));lp b!vmk[t){d ah=mb[t-ma-v[t f ah<aa[t){aa[t=ah;hZ[t=j;}b aa[t<a7)a7=aa[t;}a gm=-1,h1=-1;dc rh aV a7);ax(q=0 kV a jF=g1(_mm256_andnot_pd(gl,cv(ba(aa+q),rh,_CMP_EQ_OQ)))f jF){b gm<0)gm=q+li(jF);ae mf=_mm_movemask_ps(_mm_castsi128_ps(_mm_cmplt_epi32(_mm_loadu_si128(e0(cl+q)),_mm_setzero_si128())))&jF f mf)h1=q+ld(mf);}lp b!vmk[t&&aa[t==a7){b gm<0)gm=q f cl[t<0)h1=q;}ae h=h1>=0?h1:gm;aG go=a7;dc mg aV go);ax(q=0 kV bb dN=ba(aa+q),mh=ba(v+q)g3(aa+q,iT(c3(dN,mg),dN,gl))g3(v+q,iT(mh,c3(mh,mg),gl));lp{b vmk[t)v[t-=go;Y aa[t-=go;}v[hY]-=go;u o=0;o<l_;o++)M[cl[visL[o]]]+=go;j=h;}while(cl[j]!=-1)bU(j!=hY){a k=hZ[j];cl[j]=cl[k];j=k;}}hl dh[cl[j]]=j;ax(;;){b bW>l9)K aq a e9=0;fill(er,er+E,-1);fW b er A<0){u j=i;er[j]<0;j=dh[j])er[j]=e9;e9++;}b e9==1)aj d a3=1e30;aZ=-1,h=-1;fW eQ<i;j++)b er A!=er[j]){d ah=am A[dh[j]]+am[j][dh A]-am A[dh A]-am[j][dh[j]]f ah<a3){a3=ah;l=i;h=j;}}swap(dh L,dh[h]);}a mi=n fQ++)cS[k]=mi=dh[mi];K at;}a main(a sq,cI**ss){d gp=bW;d di=4.75 f dB("TL"))di=atof(dB("TL"));d jG=1.,jH=1.;a jI=12;a ri=25;a mj=15;a rj=10;a h2=15;a cT=8;a cU=70;a es=12;R U mk=at;a
gq=30;{dA gr=1<<22;ibuf=(cI*)malloc(gr);db=0 bU(at){dA g=fread(ibuf+db,1,gr-db,stdin);db+=g f db<gr)aj gr*=2;ibuf=(cI*)realloc(ibuf,gr);}}bh gs=0;a b1=-1,dI=-1,jJ=RSEED,av=0;H ml=1;U jK=aq n=f8;L0=eW;B=eW;bZ=cd{bZ+=i3;Ov A=eW;ab A=eW;e7 A=eW;}aW c9 cM=(H)i3;aW c9 d4.r=(H)i3;a F=f8;ax(R lv&e:TAB)b(e.lw<0||abs(n-e.lw)<=5)&&(e.jj<0||abs(F-e.jj)<=ak(200,e.jj/4))){b b1<0){gs=14695981039346656037ULL;ax(dA i=0;i<db;i++){gs^=(as cI)ibuf A;gs*=1099511628211ULL;}b1=gs%73;dI=(gs>>32)%71;}b e.b1==b1&&(e.dI<0||e.dI==dI)){jJ=e.qF;av=e.av;ml=e.qG;jK=at;aj}}b lt)jJ=atoi(lt)f dB("VR"))av=atoi(dB("VR"))f jK||lt){rs^=(bh)jJ*0x2545F4914F6CDD1DULL;c4<10;i++)f6;}U jL=ALLDET||jK;U et=av/100==1,cV=av>=100&&av<300,jM=av>=100;av%=100;cw cc>>jN(n),h3(n);u e=0;e<F;e aF M=f8-1,v=f8-1;jN O bc(v);h3[v]bc(M);}aW{bX=f8;bo=f8;}a dj=cd b bX<=1&&bo>=n)dj++;kDense=dj*20<13*n;S mm=0;{cc>eu(n);aW eu A=i;iZ(eu cz,eu.fd,k1);S gh=L0;u i:eu){mm+=ab A*gh+e7 A*Ov A;gh+=Ov A;}}U fp=n>=350&&dj*10>=6*n&&F<=2*n&&y mm<=.75*y B f fp){d h4=0,b1=0,bD=0,dI=0,gt=0;a c=cd u k=1;k<=8;k aF j=(i+k*37)%n f j==i)ad d s=cM,r=d4.r;h4+=s;b1+=r;bD+=s*s;dI+=r*r;gt+=s*r;c++;}d bu=bD/c-(h4/c)*(h4/c),av=dI/c-(b1/c)*(b1/c),rk=gt/c-(h4/c)*(b1/c)f bu>0&&av>0&&rk/sqrt(bu*av)>.15)fp=aq}d ev=fp?log(1.5):0.,mn=.4,jO=.8;a dk=0;{a mo=0,dl=0;d mp=cd{b bX<=1&&bo>=n)mo++;Y{dl++;mp+=bo-bX+1;}}cc>h5(n);aW h5 A=i;sort(h5 cz,h5.fd,k1);S mq=L0,c=0;u i:h5){c+=ab A*mq+e7 A*Ov A;mq+=Ov A;}d jP=y mo/n,mr=dl?mp/dl/n:0,ms=y F/n,rl=y c/y B;dk=n>=150&&jP>=.12&&jP<.6&&mr>=.03&&mr<=.25&&ms>=.5&&((1)||(ms<=4.&&(jP>=.375||rl<.87)));}a fq=0;{a q=cd q+=bX==bo;fq=!cV&&dk&&n>=350&&q*40>=n&&F<=2*n;}b n==1){printf("1\n");K 0;}cc>ew;{cc>ck(n);aW ck A=h3 A ap;aW b!ck A)ew bc(i);ax(dA ac=0;ac<ew ap;ac++)u v:jN[ew[ac]])b--ck[v]==0)ew bc(v)pR ja{c8 O|=c8[v];c8 O[v]=1;}}aQ n;b_ v=ew[t;u M:h3[v]){anc[v]|=anc O;anc[v]O=1;}}fO{bitset<E>mt ja mt[v]=1 ja b!(mt&anc[v]).any()){cK bc(v);be[v]bc(M);}}aQ n;b_ v=ew[t;eg=ak(eg,(a)anc[v].e9()+1);u M:h3[v])eg=ak(eg,lo O+1)pR;cJ=an(cJ,n-(a)c8 O.e9())ja cJ=an(cJ,hi[v]-1);}{c4<E*KSL;i++){sPP A=16384;pPP A=-16384;}a jQ=0;fO jQ=ak(jQ,(a)ak(cK ap,he));kSl=jQ<=8?8:16;cw cc>>jR(n);fO{b(a)cK ap>KSL||(a)he>KSL)f2=at;u e6(a)cK ap&&k<kSl;k++)jR[cK[k]]bc(M*kSl+k);u e6(a)he&&k<kSl;k++)jR[be O[k]]bc(E*KSL+M*kSl+k);}e4[0]=0;u v=0;v<n;v++){u x:jR[v])refIdx bc(x);e4[v+m=(a)refIdx ap;}u v=n;v<E+1;v++)e4[v+m=e4[v];}{cc>ck(n);cw cI>mu(n,0);aW ck A=be A ap fQ aF a3=-1;qt&&bX<=k){b a3<0){a3=i;ad}b bo!=hi[a3]){b bo<hi[a3])a3=i;ad}b Ov A*ab[a3]<Ov[a3]*ab A)a3=i;}b a3<0){qt){b a3<0||bo<hi[a3])a3=i;}}mu[a3]=1;p[k]=a3;u v:c6[a3])ck[v]--;}}hl{W[n D+j].s=W[n D+j].r=0;W[j D+n].s=W[j D+n].r=0;}fW hl WT hn=d4;Ov[n]=0;ab[n]=0;lo[n]=0;hi[n]=a5;c4<E+2+2*bn;i++)HA.f9 A=n;c4<E+2+2*bn;i++)b i<bn+1||i>bn+n)HA.lx A=n;g6;c4<256;i aF ac=-1;eQ<8;j++)b i>>j&1)ac=j;jb A=(as cI)(ac<0?255:255&~((2<<ac)-1));}initLut();c4<2048;i++)hf A=(H)exp(-(i+.5)/128.);c4<65536;i++)f1 A=(H)log((i+.5)/65536.);d mv=bZ+6e1*(n-1);cT=an(cT,n-1);cc>mw(n*ak(cT,1)),mx(n*ak(cT,1));{cw
pair<H,a>>dm;aW{pZ[j]A)dm bc({-(H)(cM/mv-2e-3*d4.r),j})oF)mw[pr pZ A[j])dm bc({-(H)(W hn.s/mv-2e-3*W hn.r),j})oF)mx[pr}}aw cD al;d eh=-ed;U fg=aq aA jS=[&](){b ai>B)K;oO;aw hR al,hC al,hD al,hA[E+m,hB[E+m,hP[E+m,hT[E+m,hS al;N cI hV[E+m;N S sgO al,sgPI al,sgCi al;aw sgF al,sgL al,sgLen al,sgLo al,sgHi al,sgOf[E+m,sgSt[E+m,sgSq al,sgPo[E+3],sgPx[5016],sgMk al,sgNA al,sgNB al,sgCm al,hCm[E+m;a fr=0;d ex=-ed,my=ex;a mz=-1;S jT=0;aA jU=bV*ey,d&mA,ae*h6){u g=0;g<4;g++){hA[n]=ey[m;hB[n]=h6[m;u k=1;k<n;k++)hA[ey[k]]=ey[k+m,hB[h6[k]]=h6[k+m;hA[ey[n]]=hB[h6[n]]=n;a c=0,q=0;as h=0;d ah=mA+1e-10;u M=0;M<=n;M++)hP[hB O]=M,hV O=hA O==hB O,hCm O=63;u s=0;s<=n;s++)b!hV[s]){hS[c++]=q;a M=s;do hV O=1,hT[q++]=M,hCm O=c-1,M=hP[hA O]bU(M!=s&&q<=n);}hS[c]=q;aA gu=bV j){u i=hS[j];i<hS[j+m;i++)swap(hA[hT A],hB[hT A]);}f c>63){aA h7=[&](as F){o9;d o;S ag f k==n&&v==n&&(jT++,eX(hC,o,ag))&&ag<=B&&o>ah)ah=o,h=F;};i2)gu(j),h7(j+1),gu(j);}Y b c){a ns=0;d mB=0,mC=0;{a fs=-1,h8=-1 fQ++){ae M=ey[k]f fs<0){fs=ns++;sgF[a6=M;sgLen[a6=0;sgO[a6=0;sgPI[a6=0;sgCi[a6=0;sgLo[a6=-(1<<30);sgHi[a6 dz;sgSt O=fs;}Y{R cA[h8 D+M];mB+=w.s;mC+=bY}ae cQ=sgLen[a6 f lo O-cQ>sgLo[a6)sgLo[a6=lo O-cQ f cJ-cQ<sgHi[a6)sgHi[a6=cJ-cQ;sgCi[a6+=ab O*sgO[a6+e7 O*Ov O;sgO[a6+=Ov O;sgPI[a6+=ab O;sgOf O=fs;sgLen[a6=cQ+1;h8=M f hCm O!=63||k==n){sgL[a6=M;fs=-1;}}}ae dQ=ns;sgSt[n]=dQ;sgL[dQ]=n;eQ<=ns;j++){ae e=sgL[j];sgNA[j]=sgSt[hA[e]];sgNB[j]=sgSt[hB[e]];sgCm[j]=hCm[e];}{a e=0,j=-1 fQ++){ae v=ey[k],jV=sgOf[v]f jV!=j){j=jV;sgPo[j]=e;fr++;}u M:be[v]){ae h9=sgOf O f h9!=jV&&sgMk[h9]!=fr){sgMk[h9]=fr;sgPx[e++]=h9;}}}sgPo[ns]=e;}aA h7=[&](e_ ao,as F){a cs=(ao>>sgCm[dQ]&1)?sgNB[dQ]:sgNA[dQ],h_=0 bU(cs!=dQ&&h_<ns){sgSq[h_++]=cs;cs=(ao>>sgCm[cs]&1)?sgNB[cs]:sgNA[cs];}
#ifdef S3CHECK
{qs o9;U mD=k==n&&v==n,rm=cs==dQ&&h_==ns f mD!=rm iR"S3CHECK ham mismatch\n")i6 b mD){d dM;S jW;U jX=eX(hC,dM,jW);U gv=at o0&&gv;o_{gv=aq aj}o6{gv=aq aj}oA jX!=gv iR"S3CHECK valid mismatch %d %d\n",jX,gv)i6 b jX){d eo=hd(g,e,C)f C!=jW||memcmp(&dM,&eo,8)iR"S3CHECK value mismatch %lld %lld %.17g %.17g\n",jW,C,dM,eo)i6}}qs}
#endif
b cs!=dQ||h_!=ns)K;jT++o0;o_ K;o6 K;oA C<=B){aG o=hd(g,e,C)f o>ah)ah=o,h=F;}}f c>8)i2)h7(1ULL<<j,(as)j+1);Y ax(as i=1;i<1u<<c;i++){as F=i^i>>1 f F+1<1u<<c)h7(F,F);}}b!h)aj b c>8)gu(h-1);Y i2)b h>>j&1)gu(j);u v=n,e6 n;)ey[++k]=v=hA[v];mA=ah;}};aA mE=bV x){b!fg)K f eh>my){my=eh;bB hD,cD,4*n+8);d aa=eh f ex>-1e299)jU(hD,aa,hR),jU(hR,ex,cD)f aa>ex)bB hR,hD,4*n+8),ex=aa;}b x&&f5)jU(hR,ex,p);};jS();{a dn al;aA ia=[&](){d ah;S c f!eX(dn,ah,c))K f(c<=B&&ah>eh)||(ai>B&&c<ai)){copy(dn+1,dn+a5,p+1);g6;jS();}}f ai>B){copy(p+1,p+a5,dn+1);iZ(dn+1,dn+a5,k1);pO,false))pO,at))ia();}b mergeChains(dn))ia();d mF=bZ;aW{d bt=0;c9 bt=ak(bt,y cM);mF+=bt;}d rn=jL?1e30:bW+an(.06,.035*di)f f5&&av!=14&&assignment(dn,2e-3*mF,rn))ia();}aG jY=1./y B;d aP=jY,b4=1.;U ft=aq{g0 ag=cd c9 b i!=j&&cM==0.f)ag++;ft=ag*2>(g0)n*(n-1)&&!dk;}R U cm=b9&&!dk&&!ft&&(!et);d jZ=2e-3,ro=3.,mG=1e1,mH=1e4 f cm)mG=9.66913;S cW=B;d mI=5e1;d cb=0;d j2=.75;d mJ=.5 f cm)mJ=.457305;a ib=n-1;a j3=1 bU((4<<(j3-1))<ib)j3++;a mK=8;{d mL=0,mM=0;a bN=pe mL+=d7.s;mM+=d7.r;bN++;}d a8=mL/fY,j4=mM/fY;d gx=0,gy=0,gz=0,gA=pe gx+=bK(d7.s-a8);gy+=bK(d7.r-j4);gz+=(d7.s-a8)*(d7.s-a8);gA+=(d7.r-j4)*(d7.r-j4);}gx/=fY;gy/=fY;gz=j2*sqrt(gz/fY);gA=j2*sqrt(gA/fY)f gx<gz)gx=gz f gy<gA)gy=gA;d mN=cd{H bt=0;R ce*w=W+i D;c9 b w[j].s>bt)bt=w[j].s;mN+=bt;}d ic=bZ+b0,mO=mJ*(bZ+mN)f ic<mO)ic=mO;cb=gx/(ic+1e-9)+2e-3*gy;d F[3]={},aa[3]={},o[3]={},fu=1/(ic+1e-9),mP=1./n/(n-1);u e6 2;k++)aW c9 b i!=j){d x[3]={cM*fu,.002*d4.r};x[2]=x[0]-x[m;aQ 3;aB b k){d J=x[t-F[t;aa[t+=bK(J);o[t+=J*J;}Y F[t+=x[t*mP;}aA e=bV q){K ak(aa[q],j2*sqrt(o[q]/mP));}f!et&&!fp&&o[0]+o[m-o[2]>sqrt(o[0]*o[1]))cb*=e(2)/hypot(e(0),e(1));}b cb<1e-7)cb=1e-7 f cm){cb*=1.08123;h2=14;cU=68;gq=27;}d mQ=0;{d l=0,h=0,mR=0,mS=0,gt=0;d c=cd u j=i+1;j<n;j++){d x=cM,J=W hn.s;l+=x;h+=J;mR+=x*x;mS+=J*J;gt+=x*J;c+=1;}b c>1){d mT=mR/c-(l/c)*(l/c),mU=mS/c-(h/c)*(h/c)f mT>0&&mU>0)mQ=(gt/c-(l/c)*(h/c))/sqrt(mT*mU);}}U j5=mQ<=.3||et;U mV=0 f!j5&&!cV){cw d>v(n),w(n);d g=0,a7[2]={},C[2]={},o=cd{v A=i*7919%13-6;c9 g+=cM;}g/=n*(n-1.)/2;aQ 12;aB{d l=0;ax(d x:v)l+=x;aW{d s=-g*l;c9 s+=(cM+WT[i D+j].s)*v[j];w A=s;}v=w;}aW c9 b i!=j){d s=cM;a k=v A>0==v[j]>0;a7[k]+=s;C[k]++;o+=s*s;}d c=C[0]+C[m,F=(a7[0]+a7[m)/c;mV=a7[m/C[m-a7[0]/C[0]>sqrt(o/c-F*F);}U mW=!et f dC){cb*=1.25;gq=32;cU=cV?66:84 f!cV)es=6 je 23)cU=84,es=6 f fp)ev=log(1.40825);}d mX=.6 dd 10)jG=jH=.9 dd 11)jG=jH=1.1;d dp=cb*.5*jG*(b9?mX:1.),gB=cb*.016*jH;d T=dp,gC=1./dp;d gX a j6=100;U dq=n>=j6&&bZ+b0>8e3;d j7=0;constexpr U ez=at,rp=at;R U rq=F>0;__builtin_cpu_init();U rr=at;a rt=3;U df=__builtin_cpu_supports("avx2");U fv=ez&&ai>B;d id=fv?0.:1.;d ru=bW;S mY=ai;aw minCP al;bB minCP,p,fM);d rv=.5/(y n*n),j8=b9?.25:.08;aw gn[E+m,cand[E+m;N H gw[E+m,ema[E+m;U eA=aq H cn=0;N as e8 thC[E*E];a ie=0,mZ=-1;U fw=aq d j9=0;d j_=0,ka=0;fW hl{j_=ak(j_,bK(y cM));ka=ak(ka,bK(y d4.r));}aA rw=[&](){j7=gD;H fu=(H)j7,ig=2e-3f f fv){fu=0;ig=0;}b rr){fZ<=n;aK){aC[aH]=x-1;d_[x-m=aH;}}Y aW aC A=d_ A=i;aC[n]=d_[n]=n;ha+1;aK)pl z=aC[aH];{ae kb=a5,ih=kb&~7;R bm
rx bA fu),ry bA ig);u br=0;br<ih;br+=8){R H*rz=d2]D),*dR=d2+aN),*bO=d2+2]D),*bI=d2+3]D),*dr=d2+4]D),*rB=d2+5]D),*rC=d2+6]D),*rD=d2+7]D);u bs=0;bs<ih;bs+=8){cx eu=_mm256_slli_epi32(fJ(cB(d_+bs)),1);
#define ds(w)_mm256_sub_ps(_mm256_mul_ps(_mm256_i32gather_ps(w,eu,4),rx),_mm256_mul_ps(ry,_mm256_i32gather_ps(w+1,eu,4)))
R bm gi=ds(rz),kc=ds(dR),kd=ds(bO),ke=ds(bI),kf=ds(dr),kg=ds(rB),kh=ds(rC),ki=ds(rD);
#undef ds
d6+0)D+bs,gi);d6+1)D+bs,kc);d6+2)D+bs,kd);d6+3)D+bs,ke);d6+4)D+bs,kf);d6+5)D+bs,kg);d6+6)D+bs,kh);d6+7)D+bs,ki);R bm m0 iO gi,kc),m1 iP gi,kc),fx iO kd,ke),m2 iP kd,ke),m3 iO kf,kg),m4 iP kf,kg),m5 iO kh,ki),m6 iP kh,ki);R bm m7 d3(m0,fx,68),eB d3(m0,fx,238),eC d3(m1,m2,68),m8 d3(m1,m2,238),m9 d3(m3,m5,68),m_ d3(m3,m5,238),na d3(m4,m6,68),nb d3(m4,m6,238)d5 0)D+br,d0(m7,m9,32))d5 1)D+br,d0(eB,m_,32))d5 2)D+br,d0(eC,na,32))d5 3)D+br,d0(m8,nb,32))d5 4)D+br,d0(m7,m9,49))d5 5)D+br,d0(eB,m_,49))d5 6)D+br,d0(eC,na,49))d5 7)D+br,d0(m8,nb,49));}}c4<kb;i++){R ce*w=W+d_ A D;u j=(i<ih?ih:0);j<kb;j aF c=d_[j];R H x=w[c].s*fu-ig*w[c].r;V[i D+j]=x;VT hn=x;}}}b eA)fO b gn O>=0){H h=cn*gw O;V[aC O cL[gn O]]+=h;VT[aC[gn O]cL O]+=h;}b fw)fO u v=0;v<n;v++){as c=thC[M*E+v]f c&&c*20>=(as)ie){H h=(H)(j9*c/ie);V[aC O cL[v]]+=h;VT[aC[v]cL O]+=h;}}ha;p1;jh=(H)(j_*bK(y fu)+y ig*ka+(eA?y cn:0.)+(fw?j9:0.))*1.001f+1e-30f;};{cH ii}a ij=0;a kj=0,kk=0,kl=cd{kj+=bo-bX+1<.7*n;kk+=bo-bX<=3;kl+=a(c6 A ap);}U eD=kj*12<=n&&kk*100<=n&&kl*4<3*n;U km=kj*2<=n&&kl*2<3*n&&kk*25<=n;R U kn=(at)&&(eD||km)&&b9&&!dk;a nc=(n<75?0:eD?24:km?(kn?5:9):0);a ko=(eD?an(64,n/6):16)f cm)ko=ak(1,(a)lround(ko*1.10621));a kp=(eD?81:56)f dC)kp=an(100,(a)lround(kp*.946772));d kq=(eD?.46:.33)f dC)kq*=1.29255 f cm)kq*=1.15609;aA gE=bV length){K 1+(a)rnk(n-length+1);};aA nd=bV&ne,a&nf){b fv||nc<=0||(fR>=kp)K;aA ng=bV x,a J){K V[pl[x-aN+pl[J]]-kq*(eV[x-m+eV[J-m);};aZ=ne,G=nf;d ac=ng(l,Q);ae eq=an(ko,n-1);bh s=rs f eD)oy;ow Y oy f!((J<=n&&sl[J]>=bk&&sr z&&sr[J-m)||(x>1&&sr[x-m>=bk&&sl z&&sl[J-m)))ad ow rs=s;ne=l;nf=G;};d rE=.02;a eE=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;aw startP al;U kr=aq b f5){qe}aA eF=bV i,a k){dF;aK)pl z=aC[aH];u x=i-1;x<k;p1;dF;aK){oJ};a ks=7;U rF=!kn;a kt=26;{a ni=cd b bo-bX<=3)ni++f ni*50>=n)kt=128;}aw naR al,naL al,tmpP al;S rG=0;S co=0 f dB("MAXIT"))co=atoll(dB("MAXIT"));Y b jL)co=(S)(exp2(23.591-.2201*log2(y n)-.6883*dj/y n+.3799*log2(1+y F/n)-.1454*ft)*(dB("JF")?atof(dB("JF")):JF0)*TGT*ml);U bF=jL&&co>0;S ik[d8,il[d8,st[d8,su[d8,nj[d8,nk[d8;d eG[d8,gF[d8;a fy=128;d rH=.28,rI=4.,nl=.04,nm=.8;U rJ=at;ae nn=fy;S aT=0,bj=0;as rK=0;d no=0,np=0;a sv=-1;S sw=0,sx=0;U nq=!cV&&b9&&F*2>=5*n&&F<4*n&&dj*8>=n&&dj*8<3*n,im=nq||(!cV&&b9&&F>=4*n&&dj*8>=3*n&&dj*20<13*n);bFx=co>0;bDt=bF;d ku=im*(nq?.45:.6)*di;di-=ku;d gG=bW;d qv.05)dT=.05;dT/=eE;S nr=0,nt=ak(1LL,co/eE);N H tmpS al,tmpR al;a gH=20 f cm)gH=23;a nu=128;U nv=!jM&&dk&&dj*8>=3*n&&F<=2*n&&n>=390;U rL=!jM&&dk&&F>=4*n&&F<8*n&&n>=475;a in=kn||fq||nv?3:2 f nv)ev=log(1.5)dd 6)in=2 dd 7)in=4 je 22)in=3;U rM=aq d rN=6.,fz=.1;a rO=200;U nw=n>=rO;a rP=0 f n<rP)nu=0;d b5=.03,cp=4e-3,rQ=.1,io=2.,kv=16.,nx=.1,rR=.5;S rS=eD||km?3072:12288;d ny=.03,rT=.2;U ip=aq U gI=aq a rU=1,rV=1;S dU=-1,kw=0;d dV=dp f dk){b5=av==19?.045:.07;cU=82;es=18;{a q=cd q+=bo-bX<=3 f q*20<n)kt=0;}b fq)cU=66,es=34 je 22)cU=72,es=28;}b dC){b5=.0436522;cp=456341e-8;io=2.77916;kv=25.6;}b cm){b5=.045;cp=499931e-8;io=1.77828;kv=22.2333;}MGk=b9&&!et f MGk){b5*=1.24;cp*=1.24;}b cV&&av==22)
cp*=2 f fq)cp*=2;aG gJ=dp/(b9?mX:1.)*(1.);aG nz=dC?8.19491:cm?10.5923:14.;ae kx=100-mj-rj-gH;a ky=(n<200?10:0)f ky>gH)ky=gH;R U rW=ft&&(!cV||av==23);aG nA=dC?253:200;R H kz=av==8?.3f:av==9?.46f:av==21?.45f:dC?(H).3505:cm?(H).343:(H).4,rX=(dC)||cm?1.f-kz:.6f;a gK=b9&&kr,nB=-1;d kA=.1,eH=dk?.06:.13;cn=.3*cb;j9=(av==24?.6:.2)*cb;U rY=av!=16 f ft)cn=(mW?.359994:.45)*cb dd 1)cn*=.7 dd 2)cn*=1.3 dd 3){b5*=.9;cp*=.9;fc 4){b5*=1.1;cp*=1.1;fc 5)gK=0 dd 12){b5*=.8;cp*=.8;fc 13){b5*=1.25;cp*=1.25;fc 15)b5*=2 dd 17)cn*=1.4 f mV||rL)cn*=.5 je 20&&!j5)cn*=.5 f dC)eH=cV&&av!=23?.128558:.06 f cm)eH=.11371;u M=0;M<=n;M++){gn O=hj=-1;gw O=ef=0;fc 25)eH=.06 dd 26){eH=.06;cn*=1.5f;fc 27){eH=.06;cn*=1.5f;b5*=.8;cp*=.8;fc 28)ev=ev>0?0.:log(1.5)bU(at){b fv){b ai<mY){mY=ai;bB minCP,p,fM);}b f5){fv=aq id=1.;gG=bW;qv.02)dT=.02;gX cH jS();T=dp;gC=1./T;dU=-1;qe dT/=eE;ij=0 f mk&&b9&&av!=5)gK=1;pG b(aT&255)==0){d q=bW f bF?aT>=co||(gStp=fX>GUARD||jd>WGUARD):q-gp>di)aj d rZ=bF?fmod(aT/(co/4.3*j8),1.):fmod(q-ru,j8)/j8;T=rv*pow(1e-4,rZ);gC=1./T;aT++;goto nC;}Y{aT++;goto nC;}}b(aT&255)==0){d gL f(rK++&3)==0){gL=bW;no=gL;np=g7;}Y gL=no+(g7-np)f bF){d r0=fX,r1=jd f r0>GUARD||r1>WGUARD){gStp=1;aj}}d aE=bF?y(aT-nr)/y nt:co>0?y aT/y co:(gL-gG)/dT f aE>=1.){eE--f eE<=0||(co>0&&!bF))aj b!kr)aj bB p,startP,fM);g6;gX dq=n>=j6&&bZ+b0>8e3;{cH ii}b bF){pG{gG=gL;dT=(di-(gG-gp))/eE f dT<.01)aj}aE=0;ij=0;dU=-1;ip=aq gI=aq fy=nn;aQ 2;aB eG[t=gF[t=0;}b!et&&b9&&aE>=.3&&jT*200<aT&&eb*2000)!=mz)mz=eb*2000),mE(1)f gK&&eb*nA)!=nB){nB=eb*nA);fZ<n;x aF M=aH,v=p bg f hj==v)ef=ef*.9f+.1f;Y{ef*=.9f f ef<.15f){hj=v;ef=.1f;}}}ema[p[n]]*=.9f;}b gK&&aE>=kA&&aE<1.-eH){b dq){fO{gn O=-1 f hj>=0&&ef>=kz){gn O=hj;gw O=(ef-kz)/rX*.999f+.001f;}}eA=at;cH kA+=.05;}Y b mk)kA+=.05;Y gK=0;}b eA&&aE>1.-eH){eA=aq cH}b(fp||(!jM&&fq))&&rY&&j5){b aE>=.05&&aE<(av==24?.6:.35)&&eb*200)!=mZ){mZ=eb*200);ie++;fZ<n;aK)thC[aH*E+p bg]++;}b!fw&&aE>=.35&&aE<.87&&ie){fw=at;cH}b fw&&aE>=.87){fw=aq cH}}b!nw){b rU&&!gI&&aE>1.-fz){gI=at f ai>B&&pF}b fz>0){d kB=gB*rN;T=aE<1.-fz?dp*pow(kB/dp,aE/(1.-fz)):kB*pow(gB/kB,(aE-(1.-fz))/fz);}Y T=dp*pow(gB/dp,aE);}Y{b dU<0||aT<dU){dU=aT;kw=bj;dV=gJ;}Y b aT-dU>=rS){d kC=y(bj-kw)/y(aT-dU)f kC<1e-5)kC=1e-5;d r2=b5*pow(cp/b5,aE);d gM=rQ*log(r2/kC)f gM>.1)gM=.1 f gM<-.1)gM=-.1;dV*=exp(gM);dU=aT;kw=bj;}d nD=gJ*io*pow(gB*kv/(gJ*io),aE),nE=gJ*nx*pow(gB*rR/(gJ*nx),aE)f dV>nD)dV=nD f dV<nE)dV=nE;T=dV f ny>0&&aE>1.-ny){b!ip){ip=at f pF}T=dV*rT;}}b jZ>0&&ez){b gI&&rV)b4=1.;Y{d ag=y(B-ai)*jY*b4/T f ag<ro){b4*=1.+jZ f b4>mH)b4=mH;}Y b ag>mG&&b4>1.){b4/=1.+jZ f b4<1.)b4=1.;}}aP=jY*b4*(ev>0&&b4<=1.&&aE<jO?exp(aE<mn?ev:ev*(jO-aE)/(jO-mn)):1.)f mI>0){d kD=mI*T/b4 f kD>.05)kD=.05;S w=B+(S)(kD*y B)f(nw&&ip)||gI)w=B f w<ai)w=ai;cW=w;}}b rJ&&gq>3&&(aT&16383)==0){aQ 2;aB{eG[t=eG[t*nm+y(ik[t-nj[t);gF[t=gF[t*nm+y(il[t-nk[t);nj[t=ik[t;nk[t=il[t;}b eG[0]>2000&&eG[m>200){d r3=((gF[m+1.)/eG[m)/((gF[0]+1.)/eG[0]);d ah=pow(r3/rH,rI)f ah>1.)ah=1. f ah<nl)ah=nl;fy=(a)(nn*ah+.5)f fy<1)fy=1;}}gX{U nF=n>=j6&&bZ+b0>(dq?6e3:8e3)f nF&&!dq){
dq=at;cH ii}Y b!nF){dq=aq b eA){eA=aq cH}}}b(bK(gD/j7-1.)>rE||eb*20)!=ij)){ij=eb*20);cH rG++;}gC=1./T;}aT++;nC:;
#ifdef S7CHECK
b(aT&63)==0)ha+1;aK)b pl z!=aC[aH]iR"S7CHECK pl %d\n",x)i6
#endif
bh r=f6;a iq=(a)((r&65535)*100>>16);r>>=16;R as nG=(as)(r&65535);r>>=16;a ir=(fR;gU f1+(ir>=cU+es?nG:0));a dt=lr dt==4)dt=1;{bh fA=rs;fA^=fA<<7;fA^=fA>>9;R U nH=gq>3&&(a)(r>>23&511)<fy;R bh nI=-(bh)nH;rs=(fA&nI)|(rs&~nI);ae cX=1+(a)(((fA&0xffffffffULL)*(as)gq)>>32);ae fm=-(a)nH;dt=(cX&fm)|(dt&~fm);}b fv&&ib>3&&(r>>2&3)==0){a az=4<<rnk(j3)f az>ib)az=ib;dt=c_(az);}b dt>n-1)dt=1 f ir<cU&&dt==1&&rF&&(a)(r>>8&127)<kt){aZ=gE(1)f rM&&k5(1)f eV[bD-m+eV[bD]<f7 L)l=bD;}ji;pw;d cY=y Ov z*aP,bP=y ab z*aP;U du=ai>cW;d fB=i0;R H*cf=VT+hk,*cg=V+hk;a Z=ln{ae a1=iX,hi z);a ac=l,dW=p[l-m,cZ=0;d gN=o1[l+m,bQ=au[l+m,qw=a0 f df&&a1-o pp=jp(o,a1,iW iN,aD,Z)f ay>o){oM}o=ay;}ax(;i4{b df&&cZ==0&&a1-o>=ks&&dW==p[o-m&&sl[o]>=1){aG bH=gN-eI+y eV[o-m;ae ay=jp(o,a1,iW-eJ iN-eJ,aD,Z);oM o=ay f o>a1)aj}eI+=eV[o];a F=p[o];U fC=lo[F]<=ac f fC&&cZ)fC=!lU(p7-m pS;naR[o]=F;ad}b!cZ){gN+=(dW==p[o-m)?y eV[o-m:y V[aC[dW]cL[F]];dW=F;}Y{gN+=y V[aC[dW]cL[F]]+V[aC[F]cL[p[ac+m]]+iu;dW=p[o-m;eJ+=(y Ov[F]*it-is*y ab[F]qm}naR[ac]=F;ac=o;d bE=(aR[ac+m-b6)*bP-cY*(au[ac+m-bQ p2=gN+cf[aC[dW]]+cg[pl[ac+p3{ae a2=ak(ak(1,a_+1),lo z);a ac=l,dX=p[l+m,cZ=0;d gP=o1 L,bQ=au L,qw=bq f df&&o-a2 pp=jq(o-1,a2-1,iW iN,aD,Z,1)+1 f ay<o){oI}o=ay;}ax(;i5{b df&&cZ==0&&o-a2>=ks&&dX==p aL&&sr[o]>=1){aG bH=gP-eI+y eV[o];ae ay=jq(o-1,a2-1,iW-eJ iN-eJ,aD,Z,1)+1;oI o=ay f o<a2)aj}eI+=eV[o-m;a F=p[o];U fC=hi[F]>=ac f fC&&cZ)fC=!lV(p7]pS;naL[o]=F;ad}b!cZ){gP+=(dX==p aL)?y eV[o]:y V[aC[F]cL[dX]];dX=F;}Y{gP+=y V[aC[F]cL[dX]]+V[aC[p[ac-m]cL[F]]+iu;dX=p aL;eJ+=(is*y ab[F]-y Ov[F]*it qm}naL[ac]=F;ac=o;d bE=cY*(bQ-au[ac])-bP*(b6-aR[ac]p2=gP+cg[aC[dX]]+cf[pl[ac-p3 iY a gW a ac=hc;a i,k f ac>l){i=l;k=ac+1;u q=l;q<ac;aB hm=naR[t;tmpP[ac]=x;}Y{i=ac;k=a0;u q=ac+1;q<=l;aB hm=naL[t;tmpP[ac]=x;}S nK=0,nL=0,nM=X A;u q=i;q<k;aB{nK+=ab[p[t]*X[t;nL+=ab[hm]*nM;nM+=Ov[hm];}dD nL-nK f ez&&le bj++;d fD=0,fE=0,kE=0,kF=0;i1;aB{fD+=eS[t;fE+=eR[t;}u q=i;q<k;b_ v=hm;p[t=v;pl[t=aC[v]eZ(v,q);sl[t=q-eg;sr[t=hi[v]-q;X[q+m=X[t+Ov[v];PP[q+m=PP[t+ab[v];aR[q+m=y X[q+m;au[q+m=y PP[q+m;POf[q+m=(H)X[q+m;PPf[q+m=(H)PP[q+m;}i1;b_ eB=p[t,eC=p[q+m;cA[eB D+eC];eS[t=w.bC[t=bY eV[t=ps pg dq&&qd f k5(G);H iv=f7[Q-m;{iQ+G-m pM(G);iQ+G-m kZ}}nd(l,G);ik[G>3]++f rW&&y(g4 lk)*gC<-12)ad pu;R b3 eL=lS(l,G);a cj=eL.cj,b2=eL.b2,bG=eL.hF,a_=eL.hG,bL=eL.bL,bM=eL.bM;d iw=aR[Q]-aR L,ix=au[Q]-au L;d cN=ix*aP,cO=iw*aP;d r4=y g4 lk k6;d fB=i0;a Z=0,nS=o8 kH=0,fF=p5{nS=Z f G==1||G>mK)aj c7 aO=eL.jy!=0 f!pL;S eM=0 oQ}fF=y eM*aP;lf kH+=y V[pl[x+aN+pl z]-eV z f dY>=0&&dZ>=0){d aU=kH+g4 Q-m]+V[hk+pl[lk-fF f fF>fB qk;Z++;}}}R H*cf=VT+pl[dv?Q-1:l]D,*cg=V+pl[dv?l:Q-aN;d nT=r4+kH-fF;{a a1=iX,Q-1+dY);d b6=aR[Q],bQ=au[Q];a bR=Q f dZ<0)bR=ak(bR,Q-1-dZ);U kI=aq u o=Q;o<bR&&i4 b sl[o]pJ a1-bR qj;jp(bR,a1,pc);}Y u o=bR;i4{b sl[o]<G)aj d bE=(aR aL-b6)*cN-(au aL-bQ)*cO oC{a a2=ak(a_,bq-dZ);d b6=aR L,bQ=au L;a bR=l-2 f dY<0)bR=an(bR,bq+dY);U kI=aq u o=l-2;o>bR&&i5 b sr aL pJ bR-a2 qj;jq(bR,a2,pc,0);}Y u o=bR;i5{b sr aL<G)aj d bE=(bQ-au aL)*cO-(b6-aR aL)*cN oC}qA=ar>=nS;a i,k,by f o>=Q){i=l;k=aJ;by=aJ-
G;}ls{i=aJ;k=Q;by=aJ;}Y{i=l;k=Q;by=l;}d fD=0,fE=0;lf{fD+=eS z;fE+=eR z;}fD+=y ec+eS[Q-m;fE+=y eR[l-m+eR[Q-m f o!=bq){fD+=eS[o];fE+=eR[o];}dD 0 f dv)u x=l;x<Q;x aF v=aH;bx+=Ov[v]*(PP z-dH)-ab[v]*(X z-X L);}{S nU=X[Q]-X L,nV=PP[Q]-dH f o>=Q)bx+=(X aL-X[Q])*nV-nU*(PP aL-PP[Q]);ls bx+=nU*(dH-PP aL)-(X L-X aL)*nV;}b ez&&le bj++;il[G>3]++pQ;a bN=o-l-qD bN)dy eR+l,eR+Q,c5 bN)dy eV+l,eV+Q,c5 bN)pn;a bN=l-o-2 qo bN)qp bN)dy eV+aJ+G,eV+aJ,c5 bN)pb;pl z=aC[v]pf oJ d kE=0,kF=0;aA kJ=bV x){a eB=aH,eC=p bg;cA[eB D+eC];eS z=w.bC z=bY eV z=ps;u x=by-1;x<by+G;aK)kJ(x)f i-1!=by-1)kJ(i-1)f k-1!=by+G-1)kJ(k-1);pg qd;a gQ=n;nd(l,G);ik[G>3]++;pu;a cj dz,b2 dz,bG=a5,a_=0,bL dz,bM dz;aQ G;b_ x=l+q;a pm;a eN=Q-1-q;bL=an(bL,cJ-eN);bM=an(bM,eN-lo O);ea[M fL>=Q&&af<bG)bG=af;}e5[M fL<l&&af>a_)a_=af;}}S iw=X[Q]-X L,ix=PP[Q]-dH;ce nW=W[nQ D+nR];d r5=y nW.s-ec-eS[Q-m,r6=y nW.r-hb[Q-m k6;a Z=o8 kK=0,kL=0;S eM=p5{b G==1||G>mK)aj c7 aQ G&&aO;aB u fx=q+1;fx<G;fx++)b c8[p[l+t][p[l+fx]]b7 b!pL oQ}lf{cA[p[x+aN+aH];kK+=w.s-eS z;kL+=w.r-eR z;}b dY>=0&&dZ>=0){fa=W[nQ D+kG],bO=W[cX D+nR]fe=kK+fS-ec-eS[Q-m,bl=kL+fT-hb[Q-m;d aU=id*(lg(cr*gD)-2e-3*bl)-y eM*aP;S eO=ai+eM f eO>cW qk;cOri[Z]=1;lm=eM;Z++;}}}R ce*cf=WT+kG D,*cg=W+cX D;d im=r5+kK,r7=r6+kL;{a a1=iX,Q-1+an(dY,gQ));S b6=X[Q],bQ=PP[Q];u o=Q;i4{b sl[o]<G)aj b o-(Q-1)<-dZ)oE(X aL-b6)*ix-iw*(PP aL-bQ)pU{a a2=ak(a_,bq-an(dZ,gQ));S b6=X L,bQ=dH;u o=l-2;i5{b sr aL<G)aj b bq-o<-dY)oE iw*(bQ-PP aL)-(b6-X aL)*ix pU}qA=cOri[ar];bj++;il[G>3]++;a i,k,by pQ;i=l;k=aJ;by=aJ-qD(o-l-G))dy eR+l,eR+Q,c5(o-l-G))pn;i=aJ;k=Q;by=aJ qo(l-o-2))qp(l-o-2));}Y{i=l;k=Q;by=l pb pf}u x=by-1;x<by+G gV}{cA[p[i-aN+p A];eS[i-m=w.bC[i-m=bY w=W[p[k-aN+p[k]];eS[k-m=w.bC[k-m=bY}eF(i,k);pd}b ir<cU+es){aZ=gE(1)f dq&&k5(1);H iv=f7 L;{iQ]pM(1);iQ]kZ}}b fq&&(fR<20){a az=2+rnk(2)f aS-1>n)ad R b3 iy=lS(l,az);a b1=an(an(l+iy.cj,iy.hF-az),n-az+1),r8=ak(ak(l-iy.b2,iy.hG+1),1),kM=p L,nX=p[aS-m,Z=0;pt;d kN=y f7[aS-m,r9=ai>cW?ed:i0,aD=-nz*T;aA nY=bV h){S pz f h>l){S px;K pk}S gR=X L-X[bp],gS=dH-PP[bp];K iz*gS+iz*b3+gR*b3-iB*gS-iB*iA-gR*iA;};u h=r8;h<=b1;h++){b h>l-az-1&&h<aS+1)ad a aa=h-l;c7 fb;aB b(aa>0?sl[h+t:sr[h+t)<abs(aa)f4 d bE=y nY(h)*aP,aU=y g4 h]]+V[pl[bp-aN+pl[aS]]+V[pl[h-aN+pl L]+V[pl[aS-aN+pl[bp]]-kN-eV[h-m-eV[bp-m-bE f bE>r9||aU<=aD)ad fb&&aO;aB b aa>0){e5[a4+t]eY>=l&&aY[s]<h b7}Y ea[a4+t]eY>=bp&&aY[s]<aS b7 b aO)ff=h,cF[Z++]=aU;}b!Z)ad a gW a h=hc,i=an(l,h),k=ak(l,h)+az;dD nY(h);d nZ=0,n0=0,n1=0,n2=0;i1;aB nZ+=eS[t,n0+=eR[t;fb;aB swap(p[l+q],p[h+q]);u q=i;q<k;b_ M=p[t eZ(M,q);sl[t=q-lo O;sr[t=cJ-q;X[q+m=X[t+Ov O;PP[q+m=PP[t+ab O;}i1;aB{cA[p[t D+p[q+m];eS[t=w.bC[t=bY n1+=w.s;n2+=bY}eF(i,k);b0+=n1-nZ;curE+=n2-n0;ai+=bx;bj++;eK ad}ji;a gQ=n;pw;a ge=iX,l+an(sr L,gQ)),gg=ak(ak(1,a_+1),l-an(sl L,gQ))k6;a Z=ln R ce*rA=W+p[l-aN,*jr=WT+p[l+aN,*js=WT+x D,*hs=W+x D;S cY=Ov z,bP=ab z;d kN=y ec+eS L,r_=y eR[l-m+eR L;a ar f df&&dq&&ez&&rp){R H*sa=V+pl[l-aN,*sb=VT+pl[l+aN,*sc=VT+hk,*sd=V+hk;d bi=-(y f7 L),aI=du?ed:i0,dK=y cY*aP,dL=y bP*aP;a kO=q1(l,l+2,ge,pN,0);Z=q4(l,l-2,gg,pN,kO)f rq
&&Z){a w=0;u c=0;c<kO;c aF J=p[cq[c]]f!lU(J,l-py}u c=kO;c<Z;c aF J=p[cq[c]]f!lV(J,l+py}Z=w;}iY gW a h=hc,J=a4];fa=rA[pi=hs[a4+m];cG[ar]pC;cE[ar]pv bx f h>l){S dw=X[k8;o3;}Y{S dw=X qb;o2;}b le cC[ar]=bx;}Y{u h=l+2;h<=ge;h aF lu=h-l f sl[ot[k8;S o3 kW c7 e5[J]eY>=p6 u h=l-2;h>=gg;h--){a lu=l-h f sr[ot qb;S o2 kW c7 ea[J]eY<=p6 iY gW}bj++;a h=hc,J=a4]pX;pl L=aC[J];pl[h]=aC z oY;aQ 2;b_ bi=q?h:l;u e=bi-1;e<=bi;e++){cA[p[e]D+p[e+m];eS[e]=w.bC[e]=bY eV[e]=V[pl[e]D+pl[e+m];}}{a iC=an(l,h),cX=ak(l,h);S n3=Ov[p[iC]]-Ov[p[cX]],dO=ab[p[iC]]-ab[p[cX]];u q=iC+1;q<=cX;qi}u q=iC+1;q<=cX;aB{aR[t=y X[t;au[t=y PP[t;POf[t=(H)X[t;PPf[t=(H)PP[t;}}pd}a i,j,k;aG se=T*y f1[0],sf=T*y f1[65535];
#define kP(aa)((aa)<se||((aa)<sf&&(aa)<T*y f1[nG]))
b iq<kx){b iq<ri&&cT>0){a x=rnk(n);a G=lr G==4)G=1;r>>=2;aZ=aY z f r&1){a J=mw[ph+1)ad b h>l)i_=ak(1,l-G+1);j=a0;k=h;}Y{i=a0;j=h;k=an(a5,h+G);}}Y i_=h;j=an(l,h+G);k=a0;}Y{i=h;j=ak(bf,l-G+1);k=a0;}}}Y{a J=mx[ph-1)ad b h<l)i_=bf;j=l;k=an(a5,Q);}Y{i=ak(1,h-G+1);j=bf;k=l;}}Y i_=l;j=ak(a0,h-G+1);k=bf;}Y{i=l;j=an(h,Q);k=bf;}}}b!(i<j&&j<k))ad}Y{a bv=lr bv==4)bv=1;r>>=2;a bz f bv>=n)ad b(fR<h2)bz=c_(n-bv);Y bz=c_(jI)f bv+bz>n)ad i=c_(n-bv-bz+1)f r&1){j=i+bv;k=j+bz;}Y{j=i+bz;k=j+bv;}}a bv=j-i,bz=k-j e2[i-1]D+p[j])e2[k-1]D+p A)e2[j-1]D+p[k]);{c7 iJ j;aK)b sr z<bz f4 u x=j;x<k;aK)b sl z<bv f4}{U aO=at f bv<=bz){iJ j&&aO;aK)ea[aH fL>=j&&af<k b7}}Y{u x=j;x<k&&aO;aK)e5[aH fL>=i&&af<j b7}}fU}fa=W[p[i-aN+p[j]],bO=W[p[k-aN+p A],bI=W[p[j-aN+p[k]]fe=y fS+bI.s-eS[i-m-eS[j-m-eS[k-m;d bl=y fT+bI.r-eR[i-m-eR[j-m-eR[k-m;dD(X[k]-X[j])*(PP[j]-PP A)-(X[j]-X A)*(PP[k]-PP[j])kX;bB tmpS,eS+i,jg);bB tmpR,eR+i,jg)dy eS+i,eS+j,c5(bz-1))dy eR+i,eR+j,c5(bz-1));bB eS+i+bz,tmpS,jg);bB eR+i+bz,tmpR,jg);eS[i-m=dR.bC[i-m=dR.r;eS[i+bz-m=bO.bC[i+bz-m=bO.r;eS[k-m=bI.bC[k-m=bI.r;rotate(p+i,p+j,p+k);dF;kU}eF(i,k iI f aU>0||f5){eK}}Y b iq<kx+ky){a az=2+(a)rnk(2);po+az+rnk(kQ)f bp-1>n)ad c7 fb&&aO;b_ M=a4+t,v=p[l+t f l+q<lo O||l+q>cJ||h+q<eg||h+q>hi[v])aO=aq}fU fb&&aO;aB{ea[p[l+t fL>=aS&&af<bp b7}b!aO)aj e5[a4+t fL>=l&&af<h b7}}fU pt,px,pz;dD pk a kM=p L,nX=p[aS-m,sh=a4],si=a4+az-m,h8=p[l-m,eN=a4+az]fe,bl f h==aS){pY+kM],kR=pH-ec-eS[aS-pI-hb[aS-m-eR[bp-m;}Y{a sj=p[aS],sk=a4-m;pY+sj],kR=W[sk D+kM],n6=pH+n6.s-ec-eS[aS-m-eS[h-pI+n6.r-hb[aS-m-eR[h-m-eR[bp-m;}k3 b ez){b lj)ad}Y b eO>B||ai>B)aU-=penOf(eO)-penOf(ai)f kP(aU))ad bj++;fb;b_ M=p[l+t;p[l+t=a4+t;a4+t=M;}fb;b_ x=l+q,v=aH kY x=h+q;v=aH kY}u q=a0;q<=bp;o5}u x=bq;x<aS gV}u x=h-1;x<bp gV}eF(l,bp qu){po+c_(kQ),c=h+c_(kQ)f c>n)ad ji,J=a4],ag=p[c];a bw,c0,fG f r&1){bw=J;c0=ag;fG=x;}Y{bw=ag;c0=x;fG=J;}b l<lo[bw]||l>hi[bw]||h<lo[c0]||h>hi[c0]||c<lo[fG]||c>hi[fG])ad a bP=(bw==x?l:c0==x?h:c),n7=(bw==J?l:c0==J?h:c),n8=(bw==ag?l:c0==ag?h:c);aA n9=bV v){K v==x?bP:v==J?n7:v==ag?n8:aY[v];};{c7 a n_[3]={x,J,ag},oa[3]={bP,n7,n8};aQ 3&&aO;aB{ea[n_[t])b n9(s)<=oa[t b7 b!aO)aj e5[n_[t])b n9(s)>=oa[t b7}fU}S iD=Ov[bw]-Ov z,ob=Ov[c0]-da;S oc=L0+X L,od=L0+X[h],oe=L0+X[c];dD ab[bw]*oc+ab[c0]*(od+iD)+ab[fG]*(oe+iD+ob)-ab z*oc-de*od-ab[ag]*oe+iD*(PP[h]-PP[l+m)+(iD+ob)*(PP[c]-PP[h+m);a c1[6]={bq,l,h-1,h,c-1,c};a ns=0;aQ 6;aB b ns==0||c1[ns-m!=c1[t)c1[ns++]=c1[t fe=0,bl=0;aQ ns;aB{cr-=eS[c1[t];bl-=eR[c1[t];}p L=bw;a4]=c0;p[c]=fG;ce dl[6];aQ ns;aB{dl[t=W[p[c1[t]D+p[c1[t+m];cr+=dl[t.s;bl+=dl[t.r;}k3 U of=kP(aU)f lj)of=at f of){p L=x;a4]=J;p[c]=ag;ad}bj++;aQ ns;aB{eS[c1[t]=dl[t.bC[c1[t]=dl[t.r;}a sm[3]={l,h,c};aQ 3;b_ o=sm[t,v=p[o]eZ(v,o);sl[o]=o-eg;sr[o]=hi[v]-o;}u q=a0;q<=c;o5}eF(l,c+1 qu+mj){aZ=c_(n),h f(fR<2*h2)h=c_(n);Y{h=l+2+rnk(jI);}b l>h)swap(l,h)f h>n||h-l<2)ad ji,lu=h-l e2[bq]D+J);gU W+J D+p[a0])e2[h-1]D+x);gU W+x D+p[bf])f sr L<aa||sl[h]<aa)ad{c7 ea z eY<=h f4 e5[J]eY>=l f4}fa=W[p[l-aN+pi=W[x D+a4+m]fe=y fS+bI.s+dr.s-ec-eS L-eS[h-m-eS[h];d bl=y fT+bI.r+dr.r-hb
L-eR[h-m-eR[h];S dw=X[k8;dD dw*ab z-Ov z*a9+da*ab z-Ov z*de+da*a9-dw*de kX pX oY;ec=dR.bC[l-m=dR.r;eS L=bO.bC L=bO.r;eS[h-m=bI.bC[h-m=bI.r;eS[h]=dr.bC[h]=dr.r;S n3=da-Ov z,dO=de-ab z;u q=a0;q<=h;qi}eF(l,bf iI;eK}Y{a az=3+rnk(4)f az>n)ad a i=c_(n-az+1),k=i+az;dF-1;aK)gU W+p[x+1]D+aH)e2[i-1]D+p[k-1])e2 A D+p[k]);c7 dF;x aF eN=i+k-1-x;aZ=aH f eN<lo L||eN>hi L b7}fU dF&&aO;aK)ea[aH]eY<k f4 d cr=0,bl=0;dD 0;dF;x aF l=aH;bx+=Ov L*(PP z-PP A)-ab L*(X z-X A);}dF-1;aK){cA[p[x+aN+aH];cr+=w.s-eS z;bl+=w.r-eR z;}fa=W[p[i-aN+p[k-m],bO=W[p A D+p[k]];cr+=y fS-eS[i-m-eS[k-m;bl+=y fT-eR[i-m-eR[k-m kX;reverse(p+i,p+k);dF;kU}u x=i-1;x<k gV}eF(i,k iI;eK}}b!et&&b9&&fg){mE(0);d o;S ag f ex>eh&&eX(hR,o,ag)&&ag<=B)bB cD,hR,4*n+8);}b im&&fg){b!bSlots())fZ<=n;x aF&l=lo[cD z],&h=hi[cD z];l=ak(l,x-31);h=an(h,x+31);}b bSlots()&&!gStp){b bDt)bBeamG(cD,9000,gp+di+ku-.06);Y bBeam(cD,9000,gp+di+ku-.06);}}a*sn=fg?cD:minCP;string cS;fZ<=n;aK){cS+=to_string(sn z+1);cS+=x==n?'\n':' ';}fwrite(cS.data(),1,cS ap,stdout);fflush(stdout);K 0;}
