// DIAGNOSTIC FILE (best4d = sol_seed_best4.cpp + exit-reason memory tell after the output; NOT a final): judge memory ~ base +
// 16*xR + 2*round(wall-CPU s) MB; xR 1 = det run completed, 2 = CPU guard, 3 = wall guard, 4 = phase-0 guard, 0 = no table hit.
#include<bits/stdc++.h>
#include<immintrin.h>
#pragma GCC target("avx2")
#define f double
#define a int
#define y aw(a
#define d if(
#define Q const
#define c2 (ak)_mm_extract_epi16(_mm_minpos_epu16(
#define iH qB((bS*)(cq+Y),fW(pV(jm,gd
#define ac continue;
#define iI g4(cF+Y,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(
#define M static
#define eO fK(cD
#define J float
#define oi ;bb gb=c3(g_(lB,pM),fj);bb gc=c3(g_(lB,pF),hs);ao&=g1(g9(cv(gb,lC,ha),cv(fj,lD,fQ)))|g1(g9(cv(gc,lC,ha),cv(hs,lD,fQ)))<<4;cx jm e4(bR(
#define aU =_mm256_set1_pd(
#define bA =_mm256_set1_ps(
#define L return
#define aV y i=0;i<n;i++)
#define oj ;bb gb=c3(g_(f_,pM),fj);bb gc=c3(g_(f_,pF),hs);a ao=g1(g9(cv(gb,ga,ha),cv(fj,dI,fQ)))|g1(g9(cv(gc,ga,ha),cv(hs,dI,fQ)))<<4;ao&=
#define ok ;aw(;o>=a3;o-=8){a l=o-7;dx bi=eO(pl+l)),lA=eO(pl+be));bm g=aW(pX,ct(eV+l));a ch=iO(k4(_mm256_or_si256(gZ(jk,fK(cD(sr+be))),gZ(qU,jo))));jo=_mm256_sub_epi32(jo,bR(8));
#define ol ;aw(;o<=a2;o+=8){dx bi=eO(pl+o)),lA=eO(pl+aI));bm g=aW(pX,ct(eV+o));a ch=iO(k4(_mm256_or_si256(gZ(jk,fK(cD(sl+o))),gZ(jl,qS))));jl e4(jl,bR(8))
#define ak unsigned
#define iJ =c3(cu(ba(aP+
#define om ;y q=0;q<H;q++){a x=b+q,oI;qa;ci=ld(ci,bs);a8=ld(a8,iT(bs,jw));a9=ld(a9,iT(jx,qF));}bS
#define m 1]
#define on y q=0;q<H;q++){a x=b+q,oI;qc;ci e2(ci,bs);a8 e2(a8,iX(bs,jw));a9 e2(a9,iX(jx,g3(e1(pPP+t*8))));}ak bt=c2 a8),0),dN=c2 a9),0)
#define E *ST
#define bR _mm256_set1_epi32
#define aW _mm256_sub_ps
#define kS ;_mm256_storeu_ps(
#define b6 ){aR=aq ai}
#define oo ;a ao=iO(_mm256_and_ps(_mm256_cmp_ps(Z,ga,ha),_mm256_cmp_ps(
#define dx __m256i
#define op -2e-3*bl)-z bx*aN;R eN=ah+bx;
#define fI qA(0,1,2,3,4,5,6,7)
#define kT ,a H,Q J*cf,Q J*cg,f bh,f cN,f cO,f aH,f aC,a&fi
#define ba _mm256_loadu_pd
#define oq ;}a i=max_element(aL cz,aL.fe,qH{L b.v<l.v;})-aL cz;f l6,ag;R c;av T al;y k=n;k;k--)T[k]=bv[k]D,i=l2[k]D;d eW(dO,l6,c)&&eW(T,ag,c)&&c<=B&&ag>l6)memcpy(dO+1,T+1,4*n);}M
#define U bool
#define os Q J*rA,Q J*jr,Q J*js,Q J*hu,f bh,f dJ,f dK,f aN,f aH,f aC,a Y){aF a7=swMargin(bh,dJ,dK,aN,aH,aC);Q bm lK bA(J)dJ),lL bA(J)dK),lM bA(J)aN),f_ bA(J)bh),ga bA(J)(aC-a7)),dI bA aH>1e30?jd:(J)(aH+a7));aF gf=aP[b
#define ap .size()
#define ct _mm256_loadu_ps
#define aO y q=0;q<
#define ot {f hK=0,l0=1./B,l1=bV,cs=3e-7;y k=1;k<n;k++)hK+=W[dO[k]E+dO[k+1]].s;f rd=1/(bY+hK);cw BS>aL{{0,0,0,-1}},ar;cw cc>>l2(a0);cw cw e9>>bv(a0);bg jA=0;y e7 n;k++){a af=k+1,fm[64],bw=0,C[F],Y=0,jB=-1;e9 eo[64];bg ay=0,hL[F],hM[F],fn[F];f l3[F],hN[66],hO[66];memset(eo,-1,128);y x=0;x<n;aJ){d k&&lo A<=k&&hi A>k)eo[bSl A]=x;d lo A<=af&&af<=hi A)C[Y++]=x;d hi A==af)ay|=i8 A;}y s=0;s<64;s++)d eo[s]>=0)fm[bw++]=s;sort(fm,fm+bw,[&](aZ,a l){L jC(eo N,eo[l]);});fL{a x=C[c];f s=0;hL[c]=i8 A;hM[c]=fn[c]=0;y t:bd A)d cJ>=af)hM[c]|=i8[t];y K=0;K<n;K++)d hi[K]>k&&jC(K,x))s+=z Ov A*dd-z ab A*c_;l3[c]=s*l0;y j=0;j<bw;j++)d jC(eo[fm[j]],x))fn[c]|=1ULL<<fm[j];}ar.clear();y i=0;i<(a)aL ap;i++){bg ao=aL D.G,l4=ay&~ao;a cP=qp(l4),bk=aL D.bk,j=0;d cP>1)ac hN[0]=hO[0]=0;y b=0;b<bw;b++){a s=fm N,K=eo[s];hN[j+1]=hN[j]+dd;hO[j+1]=hO[j]+c_;j+=ao>>s&1;}fL{a x=C[c],o=qp(ao&fn[c]);d ao&hL[c]||(ao&hM[c])!=hM[c]||(cP&&hL[c]!=l4))ac d!i&&x==dO[af])jB=ar ap;ar bc({(ao|hL[c])&~ay,aL D.v+(bk<0?0:W[bk E+x].s*rd-.002*W[bk E+x].r)-l3[c]+(Ov A*hN[o]-ab A*hO[o])*l0,i,bH x});}}d jB<0)L;BS gi=ar[jB];az l5=qH{L b.v>l.v;};d(a)ar ap>2*bF)nth_element(ar cz,ar cz+2*bF,ar.fe,l5),ar.resize(2*bF),ar bc(gi);b8 gj=4 bT(gj<2*ar ap)gj*=2;cc>hQ(gj,-1);aL.clear();aw(az&e:ar){b8 i=(e.G*qh^e.bk*0xC2B2AE3D27D4EB4FULL)>>40&(gj-1)bT(hQ D>=0&&(jf.G!=e.G||jf.bk!=e.bk))i=(i+1)&(gj-1);d hQ D<0)hQ D=aL ap,aL bc(e);X d jf.v<e.v)jf=e;}jA=(jA|i8[dO[af]])&~ay;aw(az&e:aL)d e.G==jA&&e.bk==dO[af]){swap(e,aL[0]);ai}d(a)aL ap>bF)nth_element(aL cz+1,aL cz+bF,aL.fe,l5),aL.resize(bF);aw(az&e:aL)l2[af]bc(e.p),bv[af]bc(e.bk);f q=bV;d aL ap>99)cs=cs*.7+.3*(q-l1)/aL ap;l1=q;d!bFx)bF=an(3e4,aj(1.,(lZ-q)/(n-k)/cs))
#define X else
#define bb __m256d
#define ou ;d f2)aO H;q++){a t=p[b+q];aw(f3<cK ap;k++){a af=aY[cK[k]];d af<cR)cR=af;d af>=O&&af<bu)bu=af;}aw(f3<hg;k++){a af=aY[bd[t][k]];d af<b&&af>a_)a_=af;}}
#define A [x]
#define gT _mm256_extracti128_si256
#define ai break;
#define gU __builtin_prefetch(
#define ah curC
#define kU aJ){aZ=aG eY(b,x);sl A=x-lo N;sr A=hi N-x;S bf=S A+Ov N;PP bf=PP A+ab N;
#define gV ;aJ){cB[aG E+p bf];eS A=w.bC A=bX
#define z (f)
#define O b+H
#define b7 _mm256_mul_ps
#define bS __m128i
#define kV ;q<rg;q+=4){db gl=_mm256_castsi256_pd(fK(cD(vmk+q)));Q
#define eP y j=0;j
#define dZ _mm256_permute2f128_ps
#define eQ _mm256_set1_epi16
#define bc .push_back
#define ov l]<Z)ac fb=rA[K],bN=jr[K],bG=js[p[l-m],dr=hu[p[l+m]ff pD;f bl py dw=S
#define aq false;
#define iK +(a)bt:a0;pY;cR=(a)c2
#define kW ;f aT=ih*(lg(cr*gD)op d eN>cW&&!du)ac d aT>aC){
#define ow ;ae ek=ao&15,cP=ao>>4 iI gb),gd(hj[ek]))))iH(lutQA[0][ek]))))i_[ek]iI gc),gd(hj[cP]))))iH(lutQA[1][cP]))))i_[cP];
#define ox ;ae ek=ao&15,cP=ao>>4 iI gc),gd(hk[cP]))))iH(lutQD[1][cP]))))i_[cP]iI gb),gd(hk[ek]))))iH(lutQD[0][ek]))))i_[ek];
#define ab PIv
#define d0 _mm256_add_ps
#define gW ar=sampleHB(Y,gC,de);d ar<0)ac
#define oy aF ad=nh(x,K);ae dR=-(a)(ad>aa);aa=iW(_mm_max_sd(_mm_set_sd(aa),_mm_set_sd(ad)));b=(x&dR)|(b&~dR);H=(bk&dR)|(H&~dR);}}
#define fJ _mm256_i32gather_ps
#define kX ;k3 d lk)ac d kO(aT))ac bj++
#define oz ;Q bm ei bA(J)cN),ej bA(J)cO),f_ bA(J)bh),ga bA(J)(aC-a7)),dI bA aH>1e30?jd:(J)(aH+1e-6*(lz+bJ(aH))+1e-30))
#define d1 (Q J*)(W+d8[bi
#define cu _mm256_mul_pd
#define cv _mm256_cmp_pd
#define d2 =_mm256_shuffle_ps
#define d3 W[i E+j]
#define cw vector<
#define at true
#define aE ++){a
#define bB memcpy(
#define D [i]
#define oA {aO nd;q++){s^=s<<7;s^=s>>9;Q bg ni=s;ae bk=1+((ak(ni)*bg(ep))>>32);ae x=1+(((ni>>32&65535)*(n-bk+1))>>16),K=x+bk
#define oB d7[0]=bu;d7[m=a_;d7[2]=cj;d7[3]=b1;d7[4]=bK-(H-1);d7[5]=bL+(H-1);d7[6]=cR>=O;
#define eT _mm_set1_epi16
#define kY eY(v,x);sl A=x-ef;sr A=hi[v]-x;
#define kZ ;ae dR=-(a)(nP<iy);b=(bD&dR)|(b&~dR);
#define u q]
#define h ;d
#define bm __m256
#define gX gD=1./(bY+bZ+1e-6);
#define c3 _mm256_sub_pd
#define oC sgMk[j]=fs;C+=sgPI[j]*P+sgCi[j];P+=sgO[j];aY+=sgLen[j];Q cB[f9 E+sgF[j]];g+=w.s;e+=bX f9=sgL[j];}d
#define fK _mm256_loadu_si256
#define oD 1;aF lz=aP[n+m*cN+as[n+m*cO,a7=1e-6*(3.*bJ(bh)+6.*z jh+8.*lz+bJ(aC))+1e-30;cx jk=bR(H)
#define bH (e9)
#define c4 y i=0;i
#define gY _mm256_load_si256
#define oE ;f aT=nV+(z cf[pl[o]]+cg[pl aK]-eV[o])-bE h bE+fG>fC&&!du)ac d aT>aC){fg=o g2 Y++;}}}
#define iL );bZ+=cr;curE+=bl;ah=eN
#define fL y c=0;c<Y;c++)
#define al [F+2]
#define oF ))+q6*aN;aF dM=(bh+z lR[jt])-ju h dM>aC&&ju<=aH){fg=o;cF[Y]=dM;Y++;}}while(ao);}}L Y;}
#define dy ;memmove(
#define eU readInt()
#define oG ac fb=cf[p[o]],bN=cg[p aK]ff=ip+fT-eS[o],bl=r9+fU-eR[o];dC eL+
#define gZ _mm256_cmpgt_epi32
#define oH ;partial_sort(dl cz,dl cz+an((b8)cT,dl ap),dl.fe);y e7 cT;k++
#define fM ]){a af=aY[s]h af
#define iM y x=i;x<
#define F MAXN
#define cx Q dx
#define g0 long long
#define dz =1<<30
#define fN sizeof(a)*(n+2)
#define k0 br*fk>=15.9?0.:z hh[(a)(br*fk*128.)]
#define oI pj;bK=an(bK,sr A+2*q);bL=an(bL,sl A-2*q)
#define oJ ;a bu=bt<=(ak)(a0-(O))?O+(a)bt:a0;a pY;a cR=(a)c2
#define iN ,H,cf,cg,bh,cN,cO,aH,aC,fi
#define c5 sizeof(J)*
#define c6 succ
#define bd pred
#define bT ;while
#define ae Q a
#define oK ;bm hx=ct(POf+l),hy=ct(POf+be),hz=ct(PPf+l),hE=ct(PPf+be);bm lP=aW(b7(aW(
#define eW evaluateOrder
#define az auto
#define oL bB naL+ax+2,p+ax+1,sizeof(a)*(o-ax));aa=ax+1;dW=p[ax+m;gP=bF-z eV[ax];eH=0;
#define oM aP bf=z S bf;as bf=z PP bf;POf bf=(J)S bf;PPf bf=(J)PP bf;}
#define oN h ao){db hq aU cN),hr aU cO),lB aU bh),lC aU aC),lD aU aH);bb fj iJ
#define oO d ch){ae bq=lj(ch)h o+bq<=a2)ax=o+bq;ai}}fi=Y;L ax;}ed
#define k1 [](a i,a j){L Ov D*ab[j]<Ov[j]*ab D;}
#define oP bB naR+o-1,p+o,sizeof(a)*(ax-o));aa=ax-1;dV=p[ax-m;gN=bF-z eV[ax-m;eH=0;
#define iO _mm256_movemask_ps
#define g1 _mm256_movemask_pd
#define fO ibuf[ipos
#define cy M inline
#define cz .begin()
#define g2 ;cF[Y]=aT;
#define oQ d ch){ae lE=le(ch)h l+lE>=a3)ax=l+lE;ai}}fi=Y;L ax;
#define oR f ag=hf(bZ,curE,ah)h ag>eg){eg=ag;fh=at;bB cH,p,fN);}}
#define oS ae o=l+jt;aF hF=aP[o],hG=aP aK,dL=as[o],en=as aK;aF q6=
#define g3 _mm_load_si128
#define g4 ;_mm256_storeu_pd
#define oT ;y x=b;x<O;x aE t=aG;eL+=Ov[t]*(PP A-dG)-ab[t]*(S A-S N);
#define fP y t=0;t<n;t++)
#define g5 wallNow()
#define fQ _CMP_LE_OQ
#define g6 V[pl[b-m E+pl[
#define b8 size_t
#define d4 kS VT+(bq+
#define oU a K,a aH){U r h kSl==8)r=_mm_movemask_epi8(_mm_cmpgt_epi16
#define oV {Q bS jw=eT(bH(O)),jx=eT(bH(b-1));bS a8=eT(-1),a9=a8,ci=a8
#define iP bO,cY,du?ec:fC+gO
#define iQ Q J nP=eV[bD-m+eV[bD
#define oW em;a ar=-1;fL{t-=dD h t<0){ar=c;ai}}d ar<0)L-1;f b=em/
#define oX {cx jw=eQ(bH(O)),jx=eQ(bH(b-1));dx a8=eQ(-1),a9=a8,ci=a8
#define k2 _mm256_cvtps_pd
#define g7 fprintf(stderr,
#define cA U aR=at
#define fR ;y k=1;k<=n;k
#define g8 rebuildAll()
#define iR =_mm256_unpacklo_ps(
#define k3 f si=cr*gD;f aT=ih*(lg(si)op
#define oY ;db ei aU cN),ej aU cO),f_ aU bh),ga aU aC),dI aU aH
#define k4 _mm256_castsi256_ps
#define oZ ;sl N=b-lo[K];sr N=hi[K]-b;sl[l]=l-lo A;sr[l]=hi A-l
#define o0 0,eH=z f7 N,eI=0,iv=0,iw=0,ix=0;aF b5=aP[b
#define fS a)rnk(aX)
#define iS _mm256_unpackhi_ps
#define o1 ;bm Z=aW(d0(f_,g)
#define k5 (a)(r>>16&127)<nv){a bD=gE(
#define b9 n>=200
#define k6 [l]-S[b+m,a9=PP[l]-PP[b+m;
#define aA q++)
#define o2 q_ qs ra qt lU e2(fW(
#define o3 ;fs++;R P=L0,C=0;a aY=1;f g=mC,e=mD;a f9=n;c4<ns
#define k7 a cj dz,b1 dz,bK dz,bL dz
#define g9 _mm256_and_pd
#define g_ _mm256_add_pd
#define k8 ;bu=bt<=(ak)(a0-
#define d5 W[b E+l]
#define d6 2]={0,0}
#define fT dQ.s+bN.s
#define fU dQ.r+bN.r
#define eX )d aY[s]
#define k9 ;U du=ah>cW;f sA=penOf(ah);
#define o4 bx=dw*dd-c_*a9+cY*dd-c_*bO+cY*a9-dw*bO
#define o5 bx=dw*bO-cY*a9+c_*bO-cY*dd+c_*a9-dw*dd
#define o6 !=0;X r=_mm256_movemask_epi8(_mm256_cmpgt_epi16
#define o7 aA{S[u=S[q-m+Ov[p[q-m];PP[u=PP[q-m+ab[p[q-m];
#define o8 y x=sgPo[j];x<sgPo[j+m;aJ)d sgMk[sgPx A]!=fs)
#define iT _mm256_sub_epi16
#define iU _mm256_blendv_pd
#define o9 ;Q bm hv bA(J)gf),hw bA(J)fl);cx dF=fI;aw(;
#define dA getenv
#define cB ce w=W
#define o_ lp y dv=0;dv<2;dv aE kF=nQ,cX=nR;f
#define pa a v=hA[n],k=0 bT(v!=n&&k<n)hC[++k]=v,v=hA[v]
#define pb i++){ae j=sgSq D h aY<sgLo[j]||aY>sgHi[j])
#define fV d!aR)ac
#define k_ _mm256_castpd256_pd128
#define fW _mm256_castsi256_si128
#define pc bT(ipos<da&&fO]>='0'
#define pd ;}d dv)reverse(p+by,p+by+H);iM k;x aE v=aG
#define pe H,cf,cg,nV+gO,cN,cO,du?ec:fC-fG+gO,aC,Y
#define cD (cx*)
#define iV an(an(n,bu-1)
#define pf bZ+=cG[ar];curE+=cE[ar];ah+=cC[ar];eJ ac}
#define la _mm256_extractf128_pd
#define pg 0;aO 2000;q aE b=rnk(n),l=rnk(n)h b==l)ac
#define aj max
#define aB lab
#define bU [&](a
#define eY ;setPos
#define eZ cpuNow()
#define e0 kS V+(bi
#define lb z(f6>>11)*0x1p-53
#define bV now()
#define fX c4<=n;i++)
#define d7 precOut
#define e1 (Q bS*)
#define ph kY S bf=S A+Ov[v];PP bf=PP A+ab[v];
#define pi bZ+=kD-fE;curE+=kE-fF;ah+=bx;eJ ac}d
#define pj t=aG;cj=an(cj,sr A);b1=an(b1,sl A)
#define pk x*cT+rnk(cT)]h K<0)ac a l=aY[K]h l==b
#define pm K],bN=W[K E+p[b+m],bG=W[p[l-m E+x],dr
#define pn cF[ar])h b<1.&&rA()>=b)L-1;L ar;}f t
#define po R iC=S[aQ]-S N,iD=PP[aQ]-dG
#define av M a
#define cH bestP
#define e2 =_mm_min_epu16
#define iW _mm_cvtsd_f64
#define iX _mm_sub_epi16
#define iY 1,cf,cg,bF+gO
#define pp >=kr){aF bF=z g6 b+m]-eV[b-m-eV N;ae ax
#define pq iE*gS+iE*iD+gR*iD-iC*gS-iC*b2-gR*b2;
#define pr ;}lt{rotate(p+aI,p+b,p+O)
#define ps a kP=(fS<2*h4?n:jI;aZ=c9(n),l=b
#define pt a nQ=p N,nR=p[O-m,nS=p[b-m,nT=p[O]
#define dB fu&&mX
#define ha _CMP_GT_OQ
#define hb y x=0;x<=n
#define pu _mm256_setzero_pd();y c=0;c<Y;c+=4)
#define pv i*cT+k]=k<(a)dl ap?dl[k].second:-1;
#define pw V[aB[eA]cL[eB]];kD+=w.s;kE+=bX}
#define px ;Q b2 nL=rb(b);a bu=nL.hH,a_=nL.hI
#define py =z fU+bG.r+dr.r-sb-eR[l-m-eR[l];R
#define pz gR=S[l]-S[aQ],gS=PP[l]-PP[aQ]
#define pA 1)){cq[w]=cq[c];cF[w]=dD;w++;}
#define an min
#define bn PADV
#define bo hi D
#define c7 reach
#define c8 eP<n;j++)
#define fY aj(bM,1)
#define lc a o,a a3 kT,a cQ)
#define pB iE=S[bp]-S[l],b2=PP[bp]-PP[l]
#define pC ;ak bt=c2 q_),0),dN=c2 ra),0)k8
#define N [b]
#define as PPd
#define bC s;eR
#define e3 ;gU W+p
#define d8 labInv
#define d9 y s:c6
#define d_ (a)(aD
#define ea eS[b-m
#define e4 =_mm256_add_epi32
#define iZ d Y==0)ac
#define hc eR[b-m-eR
#define ld _mm256_min_epu16
#define le 31-__builtin_clz
#define pD =z fT+bG.s+dr.s-kM-eS[l-m-eS[l]
#define pE extern"C" __declspec(dllimport
#define pF k2(_mm256_extractf128_ps(g,1))
#define pG h ao){J lR[8]kS lR,g);do{ae jt
#define pH fh){bB p,cH,fN);g8;gX cI il}
#define pI nt=aS;nu=aj(1LL,(co-aS)/eD);}X
#define pJ W[nZ E+eM];cr=z n6.s+n7.s+kQ.s
#define pK m-eS[bp-m;bl=z n6.r+n7.r+kQ.r
#define aI o+1
#define c9 1+rnk
#define c_ Ov[K]
#define pL <H){kH=at;ai}d kH){}X d de&&ey&&
#define i0 stable_sort
#define i1 z(cW-ah)*aN
#define i2 y q=i-1;q<k
#define lf !du&&ah+bx>cW)ac
#define lh y x=b;x<O-1;aJ)
#define pM k2(_mm256_castps256_ps128(g))
#define pN aR)ai kF=nR;cX=nQ;dX=bK;dY=bL
#define pO kZ iy=dR?nP:iy;}d iq>2){bD=gE
#define pP sc,sd,se,sf,bh,dJ,dK,aN,aH,aC
#define bI char
#define bJ fabs
#define eb 8,200,
#define li _mm_unpackhi_pd
#define pQ id()h ah>B&&deadlineOrder(dm
#define pR o1,bE)oo bE,dI,fQ)));ao&=~q5
#define pS h o>=O){rotate(p+b,p+O,p+aI)
#define pT ;}y q=n-1;q>=0;q--){a t=ev[u
#define aw for
#define fZ y x=1;x
#define pU ;cZ++;iv+=z Ov[G];iw+=z ab[G]
#define pV _mm256_permutevar8x32_epi32
#define pW kW fg=o g2 cOri[Y]=dv;ln=bx;Y++;}}}
#define pX d0(fJ(cf,bi,4),fJ(cg,lA,4))
#define pY a_=dN<(ak)(b-1)?b-1-(a)dN:0
#define dC R bx=
#define bW lo D
#define dD cF[c]
#define ec 1e300
#define e5 refOff
#define e6 y s:bd
#define hd g5-WALL0
#define i3 eP<c;j++
#define i4 readReal()
#define pZ ;p N=K;p[l]=x eY(K,b)eY(x,l)
#define p0 ce n6=W[ia E+sj],n7=W[sk E
#define aF Q f
#define aG p A
#define cI rz();
#define i5 o<=a2;o++)
#define i6 o>=a3;o--)
#define p1 dl.clear();c8 d j!=i&&!c7
#define p2 a o,a a2 kT){a Y=fi,ax=a2
#define p3 aJ)eV A=V[pl A E+pl bf]
#define b_ q aE
#define ca void
#define cb base
#define cc cw a
#define cd 0;aV
#define i7 ;abort();}
#define lj __builtin_ctz
#define lk eN>cW&&ah<=cW
#define lm O]]-eV[b-m-eV[O-m
#define p4 )+eI h bE>fC&&!du)ac f aT
#define p5 m]-eH-bE h aT>aC){fg=aa g2 Y++;}}}
#define p6 fL{t-=dD h t<0)L c;}L-1;}
#define p7 b b6 d aR){fg=l g2 ln=bx;Y++;}}}
#define p8 0;a dX=cj,dY=b1 h dv==1)
#define p9 G,aa)h!fD){d cZ)ix+=eV[o
#define aJ x++
#define ed eh av
#define ee ema[t]
#define ef lo[v]
#define i8 1ULL<<bSl
#define i9 ;bb hs iJ
#define i_ ;Y+=lutPc
#define p_ qU=bR(a3);dx jo e4(bR(o-7)
#define qa cx bs=gY(cD(sPP+t*KSL))
#define qb ;a q5=iO(k4(gZ(lO,fK(cD
#define qc Q bS bs=g3(e1(sPP+t*8))
#define ln cG[Y]=cr;cE[Y]=bl;cC[Y]
#define qd N-S[l+m,a9=dG-PP[l+m
#define aK [o+m
#define aM m E
#define cJ hi[t]
#define cK c6[t]
#define cL E+aB
#define cM d3.s
#define f0 struct
#define f1 logtab
#define f2 anyOvf
#define he cq[ar]
#define hf scoreOf
#define hg bd[t]ap
#define lp 0;f aC=-nA*T;
#define lq }aw(;q<=n;aA
#define qe o1,q)oo q,dI,fQ)));ao&=
#define qf iu<cU){a H=dt;aZ=gE(H)
#define a5 p[l
#define aP POd
#define aQ b+ay
#define bp l+ay
#define e7 k=0;k<
#define ja {d r&2){i
#define qg bB startP,p,fN);kq=at;
#define qh 0x9E3779B97F4A7C15ULL
#define qi qS=bR(a2);dx jl e4(bR(o)
#define qj 1;cx jk=bR(H),dF=fI
#define qk aA{S[u+=n5;PP[u+=dN;
#define R ll
#define aX 100
#define aY pos
#define aZ a b
#define a0 n+1
#define a1 b+1
#define bX w.r;
#define da ilen
#define db Q bb
#define dc h au==
#define jb ;y v:jM[t])
#define e8 POUTv
#define e9 short
#define e_ count
#define fa ak g0
#define fb ce dQ
#define fc aO ay
#define fd }d au==
#define fe end()
#define jc aboveTop
#define jd INFINITY
#define je h cV&&au==
#define jf aL[hQ D]
#define jg c5(bv-1)
#define ql >=rw){f gO=b5*cN-bP*cO
#define qm &&!du)aT=-ec h aT>aC){fg=b-1 g2
#define lr (fO++]-'0')
#define ls 1+(a)(r&3)h
#define qn }r.hH=bu;r.hI=a_;r.cj
#define qo )*aN;cZ=0;iv=iw=ix=0;
#define qp __builtin_popcountll
#define dd ab[K]
#define ff ;f cr
#define lt X d o<=b-2)
#define qq dy eS+aI+H,eS+aI,c5
#define qr dy eR+aI+H,eR+aI,c5
#define qs e2(fW(a8),gT(a8,1));bS
#define qt e2(fW(a9),gT(a9,1));bS
#define be l+1
#define dE iM k
#define bY Qsum
#define S PO
#define bZ curG
#define dF iota
#define dG PP N
#define hh exptab
#define hj lutPdA
#define hk lutPdD
#define hl cand[t]
#define hm pl N E
#define hn eP<=n;j++)
#define ho tmpP[u
#define lu dA("SEED")
#define f3 b8 k=KSL;k
#define lv K=a5];a Z
#define qu i3)d ao>>j&1)gu(j);
#define qv aV d!mv D&&ck D==0
#define qw iL;eJ}X d it<kw+gH
#define qx dS=dh-(gG-gp)h dS<
#define qy gO=b5*bO-bP*cY;a o
#define bf [x+m
#define a6 ft]
#define hp [j E+i]
#define f4 b6 fV
#define f5 ah<=B
#define f6 rnd()
#define f7 eV[b-m+eV
#define fg cq[Y]
#define f8 (a)eU
#define jh vMaxAbs
#define ji a x=p N
#define qz GetCurrentProcess
#define qA _mm256_setr_epi32
#define qB ;_mm_storeu_si128
#define qC skipws();R v=0 pc
#define qD iZ a gW a o=he,dv
#define qE bm q=aW(b7(ct(POf
#define qF gY(cD(pPP+t*KSL))
#define qG H dy eS+b,eS+O,c5
#define qH [](Q BS&b,Q BS&l)
using namespace std;typedef g0 R;typedef fa bg;
#define RSEED 1
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 0
#define CH 0
#define BGUARD 4.75
f0 lw{a b0,dH,qI,au;J qJ;a lx,jj;};M Q lw TAB[]={{49,45,2,aX,1.04138f,319,312},{53,42,4,aX,.866731f,400,429},{33,53,13,300,.815935f,500,469},{31,10,4,aX,.839633f,358,410},{72,62,2,aX,.798409f,450,2245},{26,13,eb.999002f,500,488},{14,39,13,300,1.32099f,127,156},{69,7,eb.834459f,319,976},{62,7,eb 1.0006f,400,410},{30,58,eb 1.1141f,500,546},{14,65,3,aX,1.25912f,254,312},{5,64,eb.683662f,450,4941},{68,10,eb.863162f,500,526},{38,51,5,aX,1.1383f,383,370},{60,69,9,200,1.06603f,479,508},{3,24,eb.846312f,200,234},{55,25,10,200,.896206f,419,449},{4,19,eb.755253f,500,2519},{21,7,2,aX,1.13524f,63,78},{16,12,13,300,.573018f,358,1112},{18,10,13,300,.980318f,440,449},{47,49,3,aX,1.02586f,500,508},{71,49,3,aX,.957524f,127,175},{70,3,9,200,.740206f,479,4960}};M ae F=502,ST=512;av n;M R L0,B;M R Ov[F],ab[F],e8[F];M f bY;f0 ce{J s,r;};M ce W[F E],WT[F E];av cq[4*F+16];M bI cOri[4*F+16];M f cF[4*F+16],cG[4*F],cE[4*F];M R cC[4*F];av lo[F],hi[F];M cc>c6[F],bd[F];M bitset<F>c7[F],anc[F];M ae bn=16;M ae PAL=F+2+2*bn+6,PAL3=F+3+2*bn+5;M f0 alignas(64)sq{a ly[PAL],qK[PAL],qL[PAL],f9[PAL];J qM[PAL],qN[PAL3],qO[PAL3];f qP[PAL3],qQ[PAL3];}HA;av aY[F];av*Q p=HA.ly+bn;av*Q sl=HA.qK+bn,*Q sr=HA.qL+bn;M R S[F+3],PP[F+3];M J eS al,eR al;M f bZ,curE;M R ah;M bg rs=qh;cy bg f6{rs^=rs<<7;rs^=rs>>9;L rs;}cy ak rnk(ak G){L(ak)(((f6&0xffffffffULL)*G)>>32);}M J f1[65536];M J hh[2048];M J V[F E],VT[F E];M J*Q eV=HA.qM+bn;M f*Q aP=HA.qP+bn,*Q as=HA.qQ+bn;M J*Q POf=HA.qN+bn,*Q PPf=HA.qO+bn;M J jh=1.f;M ae KSL=16;av kSl=16;alignas(32)M e9 PPs[2*F*KSL];M e9*Q sPP=PPs,*Q pPP=PPs+F*KSL;M cc>refIdx;av e5 al;M U f2=aq cy ca setPos(a v,a x){aY[v]=x;ae*r=refIdx.data();y k=e5[v],e=e5[v+m;k<e;k++)PPs[r[k]]=bH x;}av aB[F],d8[F];av*Q pl=HA.f9+bn;
#ifdef _WIN32
pE)ca*__stdcall qz(ca);pE)a __stdcall GetProcessTimes(ca*,fa*,fa*,fa*,fa*);M f eZ{fa c,e,k,t;GetProcessTimes(qz(),&c,&e,&k,&t);L(f)(k+t)*1e-7;}
#else
#include<time.h>
M f eZ{timespec q;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&q);L q.tv_sec+q.tv_nsec*1e-9;}
#endif
M f g5{L chrono::duration<f>(chrono::steady_clock::bV.time_since_epoch()).e_();}M aF WALL0=g5;M f wallSlack=3.75;M f bV{f c=eZ,w=hd-wallSlack;L c>w?c:w;}
#define eJ d f5){oR
#define il hb+1;aJ){aP A=z S A;as A=z PP A;POf A=(J)S A;PPf A=(J)PP A;}
#define eh __attribute__((target("avx2"),always_inline))inline
M ak bI jc[256];alignas(32)av hj[16][8],hk[16][8],lutQA[2][16][8],lutQD[2][16][8];av lutPc[16];M ca initLut(){y G=0;G<16;G aE b=0,Z=0;eP<4;j++)d G>>j&1){hj[G][2*b]=2*j;hj[G][2*b+m=2*j+1;lutQA[0][G]N=j;lutQA[m[G]N=j+4;b++;}y j=3;j>=0;j--)d G>>j&1){hk[G][2*Z]=2*j;hk[G][2*Z+m=2*j+1;lutQD[0][G][Z]=j;lutQD[m[G][Z]=j+4;Z++;}lutPc[G]=b;}}
#define gd(q)gY(cD(q))
ed qR(p2+oD,qi,fI)oz ol;qE+aI),ei),b7(ct(PPf+aI),ej))qe(ch&-ch)-1 oN aI),hq),cu(ba(as+aI),hr))i9 o+5),hq),cu(ba(as+o+5),hr))oi o),fI)ow}oO qT(lc{a Y=fi,ax=a3-oD,p_,fI)oz ok qE+be),ei),b7(ct(PPf+be),ej))qe jc[ch]oN be),hq),cu(ba(as+be),hr))i9 l+5),hq),cu(ba(as+l+5),hr))oi l+cQ),fI)ox}oQ}ed qV(p2+qj,qi,dF)oY)ol;bb fj iJ aI),ei),cu(ba(as+aI),ej))i9 o+5),ei),cu(ba(as+o+5),ej))oj(ch&-ch)-1;cx jm e4(bR(o),dF)ow oO qW(lc{a Y=fi,ax=a3-qj,p_,dF)oY)ok bb fj iJ be),ei),cu(ba(as+be),ej))i9 l+5),ei),cu(ba(as+l+5),ej))oj jc[ch];cx jm e4(bR(l+cQ),dF)ox oQ}av kDense=0;ed jp(a o,a a2 kT){L kDense?qV(o,a2 iN):qR(o,a2 iN);}ed jq(lc{L kDense?qW(o,a3 iN,cQ):qT(o,a3 iN,cQ);}av MGk=0;cy f rA(){bg ad=f6;ad=(ad^(ad>>30))*0xBF58476D1CE4E5B9ULL;ad=(ad^(ad>>27))*0x94D049BB133111EBULL;L(f)((ad^(ad>>31))>>11)*0x1p-53;}ed qX(a Y,f fk,f lF){y c=Y;c<Y+4;c++)dD=-ec;bb ht=pu ht=_mm256_max_pd(ht,ba(cF+c));__m128d el=_mm_max_pd(k_(ht),la(ht,1));f br=iW(_mm_max_sd(el,li(el,el)));f lG=k0;db qY aU br),bs aU fk),dI aU 15.9),qZ aU 128.),q0 aU 2047.);bb bj=pu{bb ad=cu(c3(qY,ba(cF+c)),bs);bb aR=cv(ad,dI,_CMP_LT_OQ);bS q1=_mm256_cvttpd_epi32(_mm256_min_pd(cu(ad,qZ),q0));bb w=g9(k2(_mm_i32gather_ps(hh,q1,4)),aR)g4(cF+c,w);bj=g_(bj,w);}__m128d bD=_mm_add_pd(k_(bj),la(bj,1));f em=iW(_mm_add_sd(bD,li(bD,bD)))h MGk){f t=lF*oW(lG+em-pn=lF*(lG+em)h t>=em)L-1;p6
#define lN(l)dx lH=eO(pl+(l))),q2=eO(pl+(l)-1)),q3=eO(pl+(l)+1));bm g=d0(d0(fJ(rA,lH,4),fJ(jr,lH,4)),d0(fJ(js,q2,4),fJ(hu,q3,4)));g=aW(g,d0(ct(eV+(l)-1),ct(eV+(l))));
cy f swMargin(f bh,f dJ,f dK,f aN,f aH,f aC){aF lI=aP[n+m,lJ=as[n+m;L 1e-6*(bJ(bh)+4.*z jh+lI*dK+dJ*lJ+8.*lI*lJ*aN+bJ(aC)+bJ(aH>1e30?0.:aH))+1e-30;}ed q4(aZ,a l,a ge,os+m,fl=as[b+m o9 l<=ge;l+=8){lN(l)dx lO e4(bR(l-b),dF)qb(sl+l)))))oK hy,hx),aW(hz,hw)),b7(aW(hx,hv),aW(hE,hz)));bm bE=d0(aW(b7(aW(hy,hv),lL),b7(lK,aW(hE,hw))),b7(lP,lM))pR;a lQ=ge-l;ao&=(2<<(lQ<7?lQ:7))-1 pG=lj(ao);ao&=ao-1;oS(hG-hF)*(dL-fl)-(hF-gf)*(en-dL);aF ju=((hG-gf)*dK-dJ*(en-fl oF ed q7(aZ,a jv,a gg,os],fl=as N o9 jv>=gg;jv-=8){a l=jv-7;lN(l)dx lO=_mm256_sub_epi32(bR(b-l),dF)qb(sr+l)))))oK hv,hy),aW(hE,hz)),b7(aW(hy,hx),aW(hw,hE)));bm bE=d0(aW(b7(lK,aW(hw,hz)),b7(lL,aW(hv,hx))),b7(lP,lM))pR&255;a lS=gg-l;ao&=-(1<<(lS>0?lS:0))pG=le(ao);ao^=1<<jt;oS(gf-hG)*(en-dL)-(hG-hF)*(fl-en);aF ju=(dJ*(fl-dL)-dK*(gf-hF oF av d7[8];eh M ca q8(aZ,a H)oV;k7;on oJ ci),0);oB}eh M ca q9(aZ,a H)oX;k7 om s qs o qt w e2(fW(ci),gT(ci,1));ak bt=c2 s),0),dN=c2 o),0)oJ w),0)ou oB}f0 b2{a hH,hI,cj,b1,bK,bL,jy;};eh M b2 lT(aZ,a H){b2 r;a bu,a_,cR;k7 h kSl==8)oV;on k8(O))?O iK ci),0);}X oX om o2 ci),gT(ci,1))pC(O))?O iK lU),0)ou qn=cj;r.b1=b1;r.bK=bK-(H-1);r.bL=bL+(H-1);r.jy=cR>=O;L r;}eh M b2 rb(aZ){b2 r;ae t=p N;a bu,a_,cR h kSl==8){qc;ak bt=c2 iX(bs,eT(bH(a1)))),0),dN=c2 iX(eT(bH(b-1)),g3(e1(pPP+t*8)))),0)k8(a1))?a1 iK bs),0);}X{qa;cx a8=iT(bs,eQ(bH(a1))),a9=iT(eQ(bH(b-1)),qF);bS o2 bs),gT(bs,1))pC(a1))?a1 iK lU),0)h f2){aw(f3<cK ap;k aE af=aY[cK[k]]h af<cR)cR=af h af>=a1&&af<bu)bu=af;}aw(f3<hg;k aE af=aY[bd[t][k]]h af<b&&af>a_)a_=af;}}qn=sr N;r.b1=sl N;r.bK=sr N;r.bL=sl N;r.jy=cR>=a1;L r;}eh M U lV(oU(g3(e1(pPP+K*8)),eT(bH aH)))o6(gY(cD(pPP+K*KSL)),eQ(bH aH)))!=0 h!r&&f2)aw(f3<bd[K]ap;k++)d aY[bd[K][k]]>aH){r=at;ai}L r;}eh M U lW(oU(eT(bH aH),g3(e1(sPP+K*8))))o6(eQ(bH aH),gY(cD(sPP+K*KSL))))!=0 h!r&&f2)aw(f3<c6[K]ap;k++)d aY[c6[K][k]]<aH){r=at;ai}L r;}cy ca ss(aZ,a H){d kSl==8)q8(b,H);X q9(b,H);}cy a sampleHB(a Y,f fk,U de){d de&&Y>=8)L qX(Y,fk,lb);f br=0;fL d dD>br)br=dD;f hJ=k0;fL{f ad=(br-dD)*fk;dD=ad>=15.9?0.:z hh[(a)(ad*128.)];hJ+=dD;}d MGk){f em=hJ-(k0)h em<=0)L-1;f t=lb*oW(hJ-pn=lb*hJ;p6 M bI*ibuf;M b8 da,ipos;cy ca skipws(){while(ipos<da&&(ak bI)fO]<=' ')ipos++;}M R eU{qC)v=v*10+lr;L v;}M f i4{qC&&fO]<='9')v=v*10+lr;f r=z v h ipos<da&&fO]=='.'){ipos++;f ag=.1 pc&&fO]<='9'){r+=ag*lr;ag*=.1;}}L r;}M ca g8{p[0]=p[n+m=n;S[0]=PP[0]=0;S[m=PP[m=0;bZ=curE=0;ah=0;R gh=L0;fZ<=n;kU ah+=ab N*gh+e8 N*Ov N;gh+=Ov N;}hb gV bZ+=w.s;curE+=bX}}M f PEN=3e1;cy f lg(f x){L bJ(x)<.01?x:(x<=-1.?-1e9:log1p(x));}cy f penOf(R C){L C>B?PEN*z(C-B)/z B+1e-3:0.;}cy f hf(f hK,f rc,R C){L log(bY+hK+1e-9)-z C/z B-2e-3*rc;}M U eW(ae*lX,f&ag,R&c){a jz[F]={};f g=0,e=0;R lY=L0;c=0 fR aE t=lX[k]h t<0||t>=n||jz[t]||k<lo[t]||k>cJ)L aq y v:bd[t])d!jz[v])L aq jz[t]=k;c+=lY*ab[t]+Ov[t]*e8[t];lY+=Ov[t]h k>1){cB[lX[k-aM+t];g+=w.s;e+=bX}}ag=hf(g,e,c);L at;}f0 BS{bg G;f v;a p;e9 bk;};av xR=0;M U gStp=0,bFx=0,bDt=0;av bSl[F];M U bSlots(){a Z[F],ag[64]={};dF(Z,Z+n,0);sort(Z,Z+n,[](aZ,a l){L lo N<lo[l];});aO n;b_ x=Z[u,s=0 bT(s<64&&ag[s]>=lo
A)s++h s>63)L 0;bSl A=s;ag[s]=hi A;}L 1;}
#define jC(b,l)(Ov[b]*ab[l]<Ov[l]*ab[b])
M ca bBeam(a*dO,a bF,f lZ)ot oq ca bBeamG(a*dO,a bF,f lZ)ot;X d eZ>BGUARD||hd>WGUARD)L oq U deadlineOrder(a*cS,U fo){a hU[F]={},ck[F],hW[F];U l7[F]={};az re=bU i){L fo?a0-bo:bW;};az ep=bU i){L fo?a0-bW:bo;};aV{hW D=i;hU[ep(i)]++;ck D=fo?c6 D ap:bd D ap;}i0(hW,hW+n,[&](a i,a j){R jD=Ov D*ab[j]-Ov[j]*ab D;if(!jD)L ep(i)<ep(j);L fo?jD>0:jD<0;})fR aE hX=k,bM=hU[k]bT(hX<n&&bM<hX-k+1)bM+=hU[++hX];a x=-1;y aa=0;aa<n;aa aE i=hW[aa]h!l7 D&&!ck D&&re(i)<=k&&ep(i)<=hX){x=i;ai}}d x<0)L aq l7 A=at;hU[ep(x)]--;cS[fo?a0-k:k]=x;y K:(fo?bd A:c6 A))ck[K]--;}L at;}M U mergeChains(a*cS){f0 Block{R hY,hZ;a jE,H;};cw Block>df;a l8[F],gk=0;az l9=[](Block b,Block l){L b.hY*l.hZ<l.hY*b.hZ;};aV d bd D ap>1||c6 D ap>1)L aq aV d bd D.empty()){a k=df ap;y t=i;;t=cK[0]){Block l{Ov[t],ab[t],gk,1};l8[gk++]=t bT((a)df ap>k&&l9(l,df.back())){az b=df.back();df.pop_back();l.hY+=b.hY;l.hZ+=b.hZ;l.jE=b.jE;l.H+=b.H;}df bc(l)h cK.empty())ai}}i0(df cz,df.fe,l9);gk=0;aw(az l:df)y e7 l.H;k++)cS[++gk]=l8[l.jE+k];L gk==n;}M U assignment(a*cS,f rf,f l_){M f am[F][F];fX hn{ce w=d3;U fp=i!=j h i==n)fp=fp&&lo[j]==1;X d j==n)fp=bo==n;X fp=fp&&!c7[j]D&&bo+1>=lo[j]&&bW<hi[j]&&(!c7 D[j]||!(c7 D&anc[j]).any());am D[j]=fp?rf*w.r-w.s:1e9;}a h0=a0,cl[F],h1[F],dg[F],eq[F];f t[F]={},v[F]={},Z[F];fill(cl,cl+F,-1);M g0 vmk[F+4];av visL al;ae rg=(a0)&~3;fX{d!(i&15)&&bV>l_)L aq y q=0;q<=n;aA vmk[u=0;fill(Z,Z+F,1e20);cl[h0]=i;a j=h0,ma=0;do{d j<=n)vmk[j]=-1;visL[ma++]=j;ae b=cl[j];aF mb=t N;aF*mc=am N;db rh aU mb),md aU jd);Q bS ri=_mm_set1_epi32(j);bb h2=md;f a7=jd;a q=0;aw(kV bb ag=c3(c3(ba(mc+q),rh),ba(v+q));db dM=ba(Z+q);db me=_mm256_andnot_pd(gl,cv(ag,dM,_CMP_LT_OQ));db mf=iU(dM,ag,me)g4(Z+q,mf);Q bS rj=fW(pV(_mm256_castpd_si256(me),qA(0,2,4,6,0,2,4,6)))qB((bS*)(h1+q),_mm_blendv_epi8(_mm_loadu_si128(e1(h1+q)),ri,rj));h2=_mm256_min_pd(h2,iU(mf,md,gl));}{__m128d el=_mm_min_pd(k_(h2),la(h2,1));a7=iW(_mm_min_sd(el,li(el,el)));lq d!vmk[u){f ag=mc[u-mb-v[u h ag<Z[u){Z[u=ag;h1[u=j;}d Z[u<a7)a7=Z[u;}a gm=-1,h3=-1;db rk aU a7);aw(q=0 kV a jF=g1(_mm256_andnot_pd(gl,cv(ba(Z+q),rk,_CMP_EQ_OQ)))h jF){d gm<0)gm=q+lj(jF);ae mg=_mm_movemask_ps(_mm_castsi128_ps(_mm_cmplt_epi32(_mm_loadu_si128(e1(cl+q)),_mm_setzero_si128())))&jF h mg)h3=q+le(mg);}lq d!vmk[u&&Z[u==a7){d gm<0)gm=q h cl[u<0)h3=q;}ae l=h3>=0?h3:gm;aF go=a7;db mh aU go);aw(q=0 kV bb dM=ba(Z+q),mi=ba(v+q)g4(Z+q,iU(c3(dM,mh),dM,gl))g4(v+q,iU(mi,c3(mi,mh),gl));lq{d vmk[u)v[u-=go;X Z[u-=go;}v[h0]-=go;y o=0;o<ma;o++)t[cl[visL[o]]]+=go;j=l;}while(cl[j]!=-1)bT(j!=h0){a k=h1[j];cl[j]=cl[k];j=k;}}hn dg[cl[j]]=j;aw(;;){d bV>l_)L aq a e_=0;fill(eq,eq+F,-1);fX d eq D<0){y j=i;eq[j]<0;j=dg[j])eq[j]=e_;e_++;}d e_==1)ai f a4=1e30;aZ=-1,l=-1;fX eP<i;j++)d eq D!=eq[j]){f ag=am D[dg[j]]+am[j][dg D]-am D[dg D]-am[j][dg[j]]h ag<a4){a4=ag;b=i;l=j;}}swap(dg N,dg[l]);}a mj=n fR++)cS[k]=mj=dg[mj];L at;}a main(a st,bI**su){f gp=bV;f dh=4.75 h dA("TL"))dh=atof(dA("TL"));f jG=1.,jH=1.;a jI=12;a rl=25;a mk=15;a rm=10;a h4=15;a cT=8;a cU=70;a er=12;Q U ml=at;a gq=30;{b8 gr=1<<22;ibuf=(bI*
)malloc(gr);da=0 bT(at){b8 g=fread(ibuf+da,1,gr-da,stdin);da+=g h da<gr)ai gr*=2;ibuf=(bI*)realloc(ibuf,gr);}}bg gs=0;a b0=-1,dH=-1,jJ=RSEED,au=0;J mm=1;U h5=aq n=f8;L0=eU;B=eU;bY=cd{bY+=i4;Ov D=eU;ab D=eU;e8 D=eU;}aV c8 cM=(J)i4;aV c8 d3.r=(J)i4;a G=f8;aw(Q lw&e:TAB)d(e.lx<0||abs(n-e.lx)<=5)&&(e.jj<0||abs(G-e.jj)<=aj(200,e.jj/4))){d b0<0){gs=14695981039346656037ULL;aw(b8 i=0;i<da;i++){gs^=(ak bI)ibuf D;gs*=1099511628211ULL;}b0=gs%73;dH=(gs>>32)%71;}d e.b0==b0&&(e.dH<0||e.dH==dH)){jJ=e.qI;au=e.au;mm=e.qJ;h5=at;ai}}d lu)jJ=atoi(lu)h dA("VR"))au=atoi(dA("VR"))h h5||lu){rs^=(bg)jJ*0x2545F4914F6CDD1DULL;c4<10;i++)f6;}U jK=ALLDET||h5;U es=au/aX==1,cV=au>=aX&&au<300,jL=au>=aX;au%=aX;cw cc>>jM(n),h6(n);y e=0;e<G;e aE t=f8-1,v=f8-1;jM[t]bc(v);h6[v]bc(t);}aV{bW=f8;bo=f8;}a di=cd d bW<=1&&bo>=n)di++;kDense=di*20<13*n;R mn=0;{cc>et(n);aV et D=i;i0(et cz,et.fe,k1);R gh=L0;y i:et){mn+=ab D*gh+e8 D*Ov D;gh+=Ov D;}}U fq=n>=350&&di*10>=6*n&&G<=2*n&&z mn<=.75*z B h fq){f h7=0,b0=0,bD=0,dH=0,gt=0;a c=cd y k=1;k<=8;k aE j=(i+k*37)%n h j==i)ac f s=cM,r=d3.r;h7+=s;b0+=r;bD+=s*s;dH+=r*r;gt+=s*r;c++;}f bs=bD/c-(h7/c)*(h7/c),au=dH/c-(b0/c)*(b0/c),rn=gt/c-(h7/c)*(b0/c)h bs>0&&au>0&&rn/sqrt(bs*au)>.15)fq=aq}f eu=fq?log(1.5):0.,mo=.4,jN=.8;a dj=0;{a mp=0,dk=0;f mq=cd{d bW<=1&&bo>=n)mp++;X{dk++;mq+=bo-bW+1;}}cc>h8(n);aV h8 D=i;sort(h8 cz,h8.fe,k1);R mr=L0,c=0;y i:h8){c+=ab D*mr+e8 D*Ov D;mr+=Ov D;}f jO=z mp/n,ms=dk?mq/dk/n:0,mt=z G/n,ro=z c/z B;dj=n>=150&&jO>=.12&&jO<.6&&ms>=.03&&ms<=.25&&mt>=.5&&((1)||(mt<=4.&&(jO>=.375||ro<.87)));}a fr=0;{a q=cd q+=bW==bo;fr=!cV&&dj&&n>=350&&q*40>=n&&G<=2*n;}d n==1){printf("1\n");L 0;}cc>ev;{cc>ck(n);aV ck D=h6 D ap;aV d!ck D)ev bc(i);aw(b8 aa=0;aa<ev ap;aa++)y v:jM[ev[aa]])d--ck[v]==0)ev bc(v)pT jb{c7[t]|=c7[v];c7[t][v]=1;}}aO n;b_ v=ev[u;y t:h6[v]){anc[v]|=anc[t];anc[v][t]=1;}}fP{bitset<F>mu jb mu[v]=1 jb d!(mu&anc[v]).any()){cK bc(v);bd[v]bc(t);}}aO n;b_ v=ev[u;ef=aj(ef,(a)anc[v].e_()+1);y t:h6[v])ef=aj(ef,lo[t]+1)pT;cJ=an(cJ,n-(a)c7[t].e_())jb cJ=an(cJ,hi[v]-1);}{c4<F*KSL;i++){sPP D=16384;pPP D=-16384;}a jP=0;fP jP=aj(jP,(a)aj(cK ap,hg));kSl=jP<=8?8:16;cw cc>>jQ(n);fP{d(a)cK ap>KSL||(a)hg>KSL)f2=at;y e7(a)cK ap&&k<kSl;k++)jQ[cK[k]]bc(t*kSl+k);y e7(a)hg&&k<kSl;k++)jQ[bd[t][k]]bc(F*KSL+t*kSl+k);}e5[0]=0;y v=0;v<n;v++){y x:jQ[v])refIdx bc(x);e5[v+m=(a)refIdx ap;}y v=n;v<F+1;v++)e5[v+m=e5[v];}{cc>ck(n);cw bI>mv(n,0);aV ck D=bd D ap fR aE a4=-1;qv&&bW<=k){d a4<0){a4=i;ac}d bo!=hi[a4]){d bo<hi[a4])a4=i;ac}d Ov D*ab[a4]<Ov[a4]*ab D)a4=i;}d a4<0){qv){d a4<0||bo<hi[a4])a4=i;}}mv[a4]=1;p[k]=a4;y v:c6[a4])ck[v]--;}}hn{W[n E+j].s=W[n E+j].r=0;W[j E+n].s=W[j E+n].r=0;}fX hn WT hp=d3;Ov[n]=0;ab[n]=0;lo[n]=0;hi[n]=a0;c4<F+2+2*bn;i++)HA.f9 D=n;c4<F+2+2*bn;i++)d i<bn+1||i>bn+n)HA.ly D=n;g8;c4<256;i aE aa=-1;eP<8;j++)d i>>j&1)aa=j;jc D=(ak bI)(aa<0?255:255&~((2<<aa)-1));}initLut();c4<2048;i++)hh D=(J)exp(-(i+.5)/128.);c4<65536;i++)f1 D=(J)log((i+.5)/65536.);f mw=bY+6e1*(n-1);cT=an(cT,n-1);cc>mx(n*aj(cT,1)),my(n*aj(cT,1));{cw pair<J,a>>dl;aV{p1[j]D)dl
bc({-(J)(cM/mw-2e-3*d3.r),j})oH)mx[pv p1 D[j])dl bc({-(J)(W hp.s/mw-2e-3*W hp.r),j})oH)my[pv}}av cH al;f eg=-ec;U fh=aq az jR=[&](){d ah>B)L;oR;av hR al,hC al,hD al,hA[F+m,hB[F+m,hP[F+m,hT[F+m,hS al;M bI hV[F+m;M R sgO al,sgPI al,sgCi al;av sgF al,sgL al,sgLen al,sgLo al,sgHi al,sgOf[F+m,sgSt[F+m,sgSq al,sgPo[F+3],sgPx[5016],sgMk al,sgNA al,sgNB al,sgCm al,hCm[F+m;a fs=0;f ew=-ec,mz=ew;a mA=-1;R jS=0;az jT=bU*ex,f&mB,ae*h9){y g=0;g<4;g++){hA[n]=ex[m;hB[n]=h9[m;y k=1;k<n;k++)hA[ex[k]]=ex[k+m,hB[h9[k]]=h9[k+m;hA[ex[n]]=hB[h9[n]]=n;a c=0,q=0;ak l=0;f ag=mB+1e-10;y t=0;t<=n;t++)hP[hB[t]]=t,hV[t]=hA[t]==hB[t],hCm[t]=63;y s=0;s<=n;s++)d!hV[s]){hS[c++]=q;a t=s;do hV[t]=1,hT[q++]=t,hCm[t]=c-1,t=hP[hA[t]]bT(t!=s&&q<=n);}hS[c]=q;az gu=bU j){y i=hS[j];i<hS[j+m;i++)swap(hA[hT D],hB[hT D]);}h c>63){az h_=[&](ak G){pa;f o;R ad h k==n&&v==n&&(jS++,eW(hC,o,ad))&&ad<=B&&o>ag)ag=o,l=G;};i3)gu(j),h_(j+1),gu(j);}X d c){a ns=0;f mC=0,mD=0;{a ft=-1,ia=-1 fR++){ae t=ex[k]h ft<0){ft=ns++;sgF[a6=t;sgLen[a6=0;sgO[a6=0;sgPI[a6=0;sgCi[a6=0;sgLo[a6=-(1<<30);sgHi[a6 dz;sgSt[t]=ft;}X{Q cB[ia E+t];mC+=w.s;mD+=bX}ae cQ=sgLen[a6 h lo[t]-cQ>sgLo[a6)sgLo[a6=lo[t]-cQ h cJ-cQ<sgHi[a6)sgHi[a6=cJ-cQ;sgCi[a6+=ab[t]*sgO[a6+e8[t]*Ov[t];sgO[a6+=Ov[t];sgPI[a6+=ab[t];sgOf[t]=ft;sgLen[a6=cQ+1;ia=t h hCm[t]!=63||k==n){sgL[a6=t;ft=-1;}}}ae dP=ns;sgSt[n]=dP;sgL[dP]=n;eP<=ns;j++){ae e=sgL[j];sgNA[j]=sgSt[hA[e]];sgNB[j]=sgSt[hB[e]];sgCm[j]=hCm[e];}{a e=0,j=-1 fR++){ae v=ex[k],jU=sgOf[v]h jU!=j){j=jU;sgPo[j]=e;fs++;}y t:bd[v]){ae ib=sgOf[t]h ib!=jU&&sgMk[ib]!=fs){sgMk[ib]=fs;sgPx[e++]=ib;}}}sgPo[ns]=e;}az h_=[&](fa ao,ak G){a cs=(ao>>sgCm[dP]&1)?sgNB[dP]:sgNA[dP],ic=0 bT(cs!=dP&&ic<ns){sgSq[ic++]=cs;cs=(ao>>sgCm[cs]&1)?sgNB[cs]:sgNA[cs];}
#ifdef S3CHECK
{qu pa;U mE=k==n&&v==n,rp=cs==dP&&ic==ns h mE!=rp){g7"S3CHECK ham mismatch\n")i7 d mE){f dL;R jV;U jW=eW(hC,dL,jV);U gv=at o3&&gv;pb{gv=aq ai}o8{gv=aq ai}oC jW!=gv){g7"S3CHECK valid mismatch %d %d\n",jW,gv)i7 d jW){f en=hf(g,e,C)h C!=jV||memcmp(&dL,&en,8)){g7"S3CHECK value mismatch %lld %lld %.17g %.17g\n",jV,C,dL,en)i7}}qu}
#endif
d cs!=dP||ic!=ns)L;jS++o3;pb L;o8 L;oC C<=B){aF o=hf(g,e,C)h o>ag)ag=o,l=G;}}h c>8)i3)h_(1ULL<<j,(ak)j+1);X aw(ak i=1;i<1u<<c;i++){ak G=i^i>>1 h G+1<1u<<c)h_(G,G);}}d!l)ai d c>8)gu(l-1);X i3)d l>>j&1)gu(j);y v=n,e7 n;)ex[++k]=v=hA[v];mB=ag;}};az mF=bU x){d!fh)L h eg>mz){mz=eg;bB hD,cH,4*n+8);f Z=eg h ew>-1e299)jT(hD,Z,hR),jT(hR,ew,cH)h Z>ew)bB hR,hD,4*n+8),ew=Z;}d x&&f5)jT(hR,ew,p);};jR();{a dm al;az id=[&](){f ag;R c h!eW(dm,ag,c))L h(c<=B&&ag>eg)||(ah>B&&c<ah)){copy(dm+1,dm+a0,p+1);g8;jR();}}h ah>B){copy(p+1,p+a0,dm+1);i0(dm+1,dm+a0,k1);pQ,false))pQ,at))id();}d mergeChains(dm))id();f mG=bY;aV{f br=0;c8 br=aj(br,z cM);mG+=br;}f rq=jK?1e30:bV+an(.06,.035*dh)h f5&&au!=14&&assignment(dm,2e-3*mG,rq))id();}aF jX=1./z B;f aN=jX,b3=1.;U fu=aq{g0 ad=cd c8 d i!=j&&cM==0.f)ad++;fu=ad*2>(g0)n*(n-1)&&!dj;}Q U cm=b9&&!dj&&!fu&&(!es);f jY=2e-3,rr=3.,mH=1e1,mI=1e4 h cm)mH=9.66913;R cW=B;f mJ=5e1;f cb=0;f jZ=.75;f mK=.5 h cm)mK=.457305;a ie=n-1;a j2=1 bT((4<<(j2-1))<ie)j2++;a mL=8;{f mM=0,mN=0;a bM=pg mM+=d5.s;mN+=d5.r;bM++;}f a8=mM/fY,j3=mN/fY;f gx=0,gy=0,gz=0,gA=pg gx+=bJ(d5.s-a8);gy+=bJ(d5.r-j3);gz+=(d5.s-a8)*(d5.s-a8);gA+=(d5.r-j3)*(d5.r-j3);}gx/=fY;gy/=fY;gz=jZ*sqrt(gz/fY);gA=jZ*sqrt(gA/fY)h gx<gz)gx=gz h gy<gA)gy=gA;f mO=cd{J br=0;Q ce*w=W+i E;c8 d w[j].s>br)br=w[j].s;mO+=br;}f ig=bY+bZ,mP=mK*(bY+mO)h ig<mP)ig=mP;cb=gx/(ig+1e-9)+2e-3*gy;f G[3]={},Z[3]={},o[3]={},fv=1/(ig+1e-9),mQ=1./n/(n-1);y e7 2;k++)aV c8 d i!=j){f x[3]={cM*fv,.002*d3.r};x[2]=x[0]-x[m;aO 3;aA d k){f K=x[u-G[u;Z[u+=bJ(K);o[u+=K*K;}X G[u+=x[u*mQ;}az e=bU q){L aj(Z[q],jZ*sqrt(o[q]/mQ));}h!es&&!fq&&o[0]+o[m-o[2]>sqrt(o[0]*o[1]))cb*=e(2)/hypot(e(0),e(1));}d cb<1e-7)cb=1e-7 h cm){cb*=1.08123;h4=14;cU=68;gq=27;}f mR=0;{f b=0,l=0,mS=0,mT=0,gt=0;f c=cd y j=i+1;j<n;j++){f x=cM,K=W hp.s;b+=x;l+=K;mS+=x*x;mT+=K*K;gt+=x*K;c+=1;}d c>1){f mU=mS/c-(b/c)*(b/c),mV=mT/c-(l/c)*(l/c)h mU>0&&mV>0)mR=(gt/c-(b/c)*(l/c))/sqrt(mU*mV);}}U j4=mR<=.3||es;U mW=0 h!j4&&!cV){cw f>v(n),w(n);f g=0,a7[2]={},C[2]={},o=cd{v D=i*7919%13-6;c8 g+=cM;}g/=n*(n-1.)/2;aO 12;aA{f b=0;aw(f x:v)b+=x;aV{f s=-g*b;c8 s+=(cM+WT[i E+j].s)*v[j];w D=s;}v=w;}aV c8 d i!=j){f s=cM;a k=v D>0==v[j]>0;a7[k]+=s;C[k]++;o+=s*s;}f c=C[0]+C[m,G=(a7[0]+a7[m)/c;mW=a7[m/C[m-a7[0]/C[0]>sqrt(o/c-G*G);}U mX=!es h dB){cb*=1.25;gq=32;cU=cV?66:84 h!cV)er=6 je 23)cU=84,er=6 h fq)eu=log(1.40825);}f mY=.6 dc 10)jG=jH=.9 dc 11)jG=jH=1.1;f dn=cb*.5*jG*(b9?mY:1.),gB=cb*.016*jH;f T=dn,gC=1./dn;f gX a j5=aX;U dq=n>=j5&&bY+bZ>8e3;f j6=0;constexpr U ey=at,rt=at;Q U ru=G>0;__builtin_cpu_init();U rv=at;a rw=3;U de=__builtin_cpu_supports("avx2");U fw=ey&&ah>B;f ih=fw?0.:1.;f rx=bV;R mZ=ah;av minCP al;bB minCP,p,fN);f ry=.5/(z n*n),j7=b9?.25:.08;av gn[F+m,cand[F+m;M J gw[F+m,ema[F+m;U ez=aq J cn=0;M ak e9 thC[F*F];a ii=0,m0=-1;U fx=aq f j8=0;f j9=0,j_=0;fX hn{j9=aj(j9,bJ(z cM));j_=aj(j_,bJ(z d3.r));}az rz=[&](){j6=gD;J fv=(J)j6,ij=2e-3f h fw){fv=0;ij=0;}d rv){fZ<=n;aJ){aB[aG]=x-1;d8[x-m=aG;}}X aV aB D=d8 D=i;aB[n]=d8[n]=n;hb+1;aJ)pl A=aB[aG];{ae ka=a0,ik=ka&~7;Q bm rB bA
fv),rC bA ij);y bi=0;bi<ik;bi+=8){Q J*rD=d1]E),*dQ=d1+aM),*bN=d1+2]E),*bG=d1+3]E),*dr=d1+4]E),*rE=d1+5]E),*rF=d1+6]E),*rG=d1+7]E);y bq=0;bq<ik;bq+=8){cx et=_mm256_slli_epi32(fK(cD(d8+bq)),1);
#define ds(w)_mm256_sub_ps(_mm256_mul_ps(_mm256_i32gather_ps(w,et,4),rB),_mm256_mul_ps(rC,_mm256_i32gather_ps(w+1,et,4)))
Q bm gi=ds(rD),kb=ds(dQ),kc=ds(bN),kd=ds(bG),ke=ds(dr),kf=ds(rE),kg=ds(rF),kh=ds(rG);
#undef ds
_mm256_storeu_ps(V+(bi+0)E+bq,gi)e0+1)E+bq,kb)e0+2)E+bq,kc)e0+3)E+bq,kd)e0+4)E+bq,ke)e0+5)E+bq,kf)e0+6)E+bq,kg)e0+7)E+bq,kh);Q bm m1 iR gi,kb),m2=iS(gi,kb),fy iR kc,kd),m3=iS(kc,kd),m4 iR ke,kf),m5=iS(ke,kf),m6 iR kg,kh),m7=iS(kg,kh);Q bm m8 d2(m1,fy,68),eA d2(m1,fy,238),eB d2(m2,m3,68),m9 d2(m2,m3,238),m_ d2(m4,m6,68),na d2(m4,m6,238),nb d2(m5,m7,68),nc d2(m5,m7,238)d4 0)E+bi,dZ(m8,m_,32))d4 1)E+bi,dZ(eA,na,32))d4 2)E+bi,dZ(eB,nb,32))d4 3)E+bi,dZ(m9,nc,32))d4 4)E+bi,dZ(m8,m_,49))d4 5)E+bi,dZ(eA,na,49))d4 6)E+bi,dZ(eB,nb,49))d4 7)E+bi,dZ(m9,nc,49));}}c4<ka;i++){Q ce*w=W+d8 D E;y j=(i<ik?ik:0);j<ka;j aE c=d8[j];Q J x=w[c].s*fv-ij*w[c].r;V[i E+j]=x;VT hp=x;}}}d ez)fP d gn[t]>=0){J l=cn*gw[t];V[aB[t]cL[gn[t]]]+=l;VT[aB[gn[t]]cL[t]]+=l;}d fx)fP y v=0;v<n;v++){ak c=thC[t*F+v]h c&&c*20>=(ak)ii){J l=(J)(j8*c/ii);V[aB[t]cL[v]]+=l;VT[aB[v]cL[t]]+=l;}}hb;p3;jh=(J)(j9*bJ(z fv)+z ij*j_+(ez?z cn:0.)+(fx?j8:0.))*1.001f+1e-30f;};{cI il}a im=0;a ki=0,kj=0,kk=cd{ki+=bo-bW+1<.7*n;kj+=bo-bW<=3;kk+=a(c6 D ap);}U eC=ki*12<=n&&kj*aX<=n&&kk*4<3*n;U kl=ki*2<=n&&kk*2<3*n&&kj*25<=n;Q U km=(at)&&(eC||kl)&&b9&&!dj;a nd=(n<75?0:eC?24:kl?(km?5:9):0);a kn=(eC?an(64,n/6):16)h cm)kn=aj(1,(a)lround(kn*1.10621));a ko=(eC?81:56)h dB)ko=an(aX,(a)lround(ko*.946772));f kp=(eC?.46:.33)h dB)kp*=1.29255 h cm)kp*=1.15609;az gE=bU length){L 1+(a)rnk(n-length+1);};az ne=bU&nf,a&ng){d fw||nd<=0||(fS>=ko)L;az nh=bU x,a K){L V[pl[x-aM+pl[K]]-kp*(eV[x-m+eV[K-m);};aZ=nf,H=ng;f aa=nh(b,O);ae ep=an(kn,n-1);bg s=rs h eC)oA;oy X oA h!((K<=n&&sl[K]>=bk&&sr A&&sr[K-m)||(x>1&&sr[x-m>=bk&&sl A&&sl[K-m)))ac oy rs=s;nf=b;ng=H;};f rH=.02;a eD=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;av startP al;U kq=aq d f5){qg}az eE=bU i,a k){dE;aJ)pl A=aB[aG];y x=i-1;x<k;p3;dE;aJ){oM};a kr=7;U rI=!km;a ks=26;{a nj=cd d bo-bW<=3)nj++h nj*50>=n)ks=128;}av naR al,naL al,tmpP al;R rJ=0;R co=0 h dA("MAXIT"))co=atoll(dA("MAXIT"));X d jK)co=(R)(exp2(23.591-.2201*log2(z n)-.6883*di/z n+.3799*log2(1+z G/n)-.1454*fu)*(dA("JF")?atof(dA("JF")):JF0)*TGT*mm);U bt=jK&&co>0;R in[d6,io[d6,sv[d6,sw[d6,nk[d6,nl[d6;f eF[d6,gF[d6;a fz=128;f rK=.28,rL=4.,nm=.04,nn=.8;U rM=at;ae no=fz;R aS=0,bj=0;ak rN=0;f np=0,nq=0;a sx=-1;R sy=0,sz=0;U nr=!cV&&b9&&G*2>=5*n&&G<4*n&&di*8>=n&&di*8<3*n,ip=nr||(!cV&&b9&&G>=4*n&&di*8>=3*n&&di*20<13*n);bFx=co>0;bDt=bt;f kt=ip*(nr?.45:.6)*dh;dh-=kt;f gG=bV;f qx.05)dS=.05;dS/=eD;R nt=0,nu=aj(1LL,co/eD);M J tmpS al,tmpR al;a gH=20 h cm)gH=23;a nv=128;U nw=!jL&&dj&&di*8>=3*n&&G<=2*n&&n>=390;U rO=!jL&&dj&&G>=4*n&&G<8*n&&n>=475;a iq=km||fr||nw?3:2 h nw)eu=log(1.5)dc 6)iq=2 dc 7)iq=4 je 22)iq=3;U rP=aq f rQ=6.,fA=.1;a rR=200;U nx=n>=rR;a rS=0 h n<rS)nv=0;f b4=.03,cp=4e-3,rT=.1,ir=2.,ku=16.,ny=.1,rU=.5;R rV=eC||kl?3072:12288;f nz=.03,rW=.2;U is=aq U gI=aq a rX=1,rY=1;R dT=-1,kv=0;f dU=dn h dj){b4=au==19?.045:.07;cU=82;er=18;{a q=cd q+=bo-bW<=3 h q*20<n)ks=0;}d fr)cU=66,er=34 je 22)cU=72,er=28;}d dB){b4=.0436522;cp=456341e-8;ir=2.77916;ku=25.6;}d cm){b4=.045;cp=499931e-8;ir=1.77828;ku=22.2333;}MGk=b9&&!es h MGk){b4*=1.24;cp*=
1.24;}d cV&&au==22)cp*=2 h fr)cp*=2;aF gJ=dn/(b9?mY:1.)*(1.);aF nA=dB?8.19491:cm?10.5923:14.;ae kw=aX-mk-rm-gH;a kx=(n<200?10:0)h kx>gH)kx=gH;Q U rZ=fu&&(!cV||au==23);aF nB=dB?253:200;Q J ky=au==8?.3f:au==9?.46f:au==21?.45f:dB?(J).3505:cm?(J).343:(J).4,r0=(dB)||cm?1.f-ky:.6f;a gK=b9&&kq,nC=-1;f kz=.1,eG=dj?.06:.13;cn=.3*cb;j8=(au==24?.6:.2)*cb;U r1=au!=16 h fu)cn=(mX?.359994:.45)*cb dc 1)cn*=.7 dc 2)cn*=1.3 dc 3){b4*=.9;cp*=.9;fd 4){b4*=1.1;cp*=1.1;fd 5)gK=0 dc 12){b4*=.8;cp*=.8;fd 13){b4*=1.25;cp*=1.25;fd 15)b4*=2 dc 17)cn*=1.4 h mW||rO)cn*=.5 je 20&&!j4)cn*=.5 h dB)eG=cV&&au!=23?.128558:.06 h cm)eG=.11371;y t=0;t<=n;t++){gn[t]=hl=-1;gw[t]=ee=0;fd 25)eG=.06 dc 26){eG=.06;cn*=1.5f;fd 27){eG=.06;cn*=1.5f;b4*=.8;cp*=.8;fd 28)eu=eu>0?0.:log(1.5)bT(at){d fw){d ah<mZ){mZ=ah;bB minCP,p,fN);}d f5){fw=aq ih=1.;gG=bV;qx.02)dS=.02;gX cI jR();T=dn;gC=1./T;dT=-1;qg dS/=eD;im=0 h ml&&b9&&au!=5)gK=1;pI d(aS&255)==0){f q=bV h bt?aS>=co||(gStp=eZ>GUARD||hd>WGUARD):q-gp>dh)ai f r2=bt?fmod(aS/(co/4.3*j7),1.):fmod(q-rx,j7)/j7;T=ry*pow(1e-4,r2);gC=1./T;aS++;goto nD;}X{aS++;goto nD;}}d(aS&255)==0){f gL h(rN++&3)==0){gL=bV;np=gL;nq=g5;}X gL=np+(g5-nq)h bt){f nE=eZ,r3=hd h nE>GUARD||r3>WGUARD){gStp=1;xR=nE>GUARD?2:3;ai}}f aD=bt?z(aS-nt)/z nu:co>0?z aS/z co:(gL-gG)/dS h aD>=1.){eD--h eD<=0||(co>0&&!bt))ai d!kq)ai bB p,startP,fN);g8;gX dq=n>=j5&&bY+bZ>8e3;{cI il}d bt){pI{gG=gL;dS=(dh-(gG-gp))/eD h dS<.01)ai}aD=0;im=0;dT=-1;is=aq gI=aq fz=no;aO 2;aA eF[u=gF[u=0;}d!es&&b9&&aD>=.3&&jS*200<aS&&d_*2000)!=mA)mA=d_*2000),mF(1)h gK&&d_*nB)!=nC){nC=d_*nB);fZ<n;x aE t=aG,v=p bf h hl==v)ee=ee*.9f+.1f;X{ee*=.9f h ee<.15f){hl=v;ee=.1f;}}}ema[p[n]]*=.9f;}d gK&&aD>=kz&&aD<1.-eG){d dq){fP{gn[t]=-1 h hl>=0&&ee>=ky){gn[t]=hl;gw[t]=(ee-ky)/r0*.999f+.001f;}}ez=at;cI kz+=.05;}X d ml)kz+=.05;X gK=0;}d ez&&aD>1.-eG){ez=aq cI}d(fq||(!jL&&fr))&&r1&&j4){d aD>=.05&&aD<(au==24?.6:.35)&&d_*200)!=m0){m0=d_*200);ii++;fZ<n;aJ)thC[aG*F+p bf]++;}d!fx&&aD>=.35&&aD<.87&&ii){fx=at;cI}d fx&&aD>=.87){fx=aq cI}}d!nx){d rX&&!gI&&aD>1.-fA){gI=at h ah>B&&pH}d fA>0){f kA=gB*rQ;T=aD<1.-fA?dn*pow(kA/dn,aD/(1.-fA)):kA*pow(gB/kA,(aD-(1.-fA))/fA);}X T=dn*pow(gB/dn,aD);}X{d dT<0||aS<dT){dT=aS;kv=bj;dU=gJ;}X d aS-dT>=rV){f kB=z(bj-kv)/z(aS-dT)h kB<1e-5)kB=1e-5;f r4=b4*pow(cp/b4,aD);f gM=rT*log(r4/kB)h gM>.1)gM=.1 h gM<-.1)gM=-.1;dU*=exp(gM);dT=aS;kv=bj;}f nF=gJ*ir*pow(gB*ku/(gJ*ir),aD),nG=gJ*ny*pow(gB*rU/(gJ*ny),aD)h dU>nF)dU=nF h dU<nG)dU=nG;T=dU h nz>0&&aD>1.-nz){d!is){is=at h pH}T=dU*rW;}}d jY>0&&ey){d gI&&rY)b3=1.;X{f ad=z(B-ah)*jX*b3/T h ad<rr){b3*=1.+jY h b3>mI)b3=mI;}X d ad>mH&&b3>1.){b3/=1.+jY h b3<1.)b3=1.;}}aN=jX*b3*(eu>0&&b3<=1.&&aD<jN?exp(aD<mo?eu:eu*(jN-aD)/(jN-mo)):1.)h mJ>0){f kC=mJ*T/b3 h kC>.05)kC=.05;R w=B+(R)(kC*z B)h(nx&&is)||gI)w=B h w<ah)w=ah;cW=w;}}d rM&&gq>3&&(aS&16383)==0){aO 2;aA{eF[u=eF[u*nn+z(in[u-nk[u);gF[u=gF[u*nn+z(io[u-nl[u);nk[u=in[u;nl[u=io[u;}d eF[0]>2000&&eF[m>200){f r5=((gF[m+1.)/eF[m)/((gF[0]+1.)/eF[0]);f ag=pow(r5/rK,rL)h ag>1.)ag=1. h ag<nm)ag=nm;fz=(a)(no*ag+.5)h fz<1)fz=1;}}gX{U
nH=n>=j5&&bY+bZ>(dq?6e3:8e3)h nH&&!dq){dq=at;cI il}X d!nH){dq=aq d ez){ez=aq cI}}}d(bJ(gD/j6-1.)>rH||d_*20)!=im)){im=d_*20);cI rJ++;}gC=1./T;}aS++;nD:;
#ifdef S7CHECK
d(aS&63)==0)hb+1;aJ)d pl A!=aB[aG]){g7"S7CHECK pl %d\n",x)i7
#endif
bg r=f6;a it=(a)((r&65535)*aX>>16);r>>=16;Q ak nI=(ak)(r&65535);r>>=16;a iu=(fS;gU f1+(iu>=cU+er?nI:0));a dt=ls dt==4)dt=1;{bg fB=rs;fB^=fB<<7;fB^=fB>>9;Q U nJ=gq>3&&(a)(r>>23&511)<fz;Q bg nK=-(bg)nJ;rs=(fB&nK)|(rs&~nK);ae cX=1+(a)(((fB&0xffffffffULL)*(ak)gq)>>32);ae fn=-(a)nJ;dt=(cX&fn)|(dt&~fn);}d fw&&ie>3&&(r>>2&3)==0){a ay=4<<rnk(j2)h ay>ie)ay=ie;dt=c9(ay);}d dt>n-1)dt=1 h iu<cU&&dt==1&&rI&&(a)(r>>8&127)<ks){aZ=gE(1)h rP&&k5 1)h eV[bD-m+eV[bD]<f7 N)b=bD;}ji px;f cY=z Ov A*aN,bO=z ab A*aN;U du=ah>cW;f fC=i1;Q J*cf=VT+hm,*cg=V+hm;a Y=lp{ae a2=iV,hi A);a aa=b,dV=p[b-m,cZ=0;f gN=o0+m,bP=as[b+m,qy=a1 h de&&a2-o pp=jp(o,a2,iY,iP,aC,Y)h ax>o){oP}o=ax;}aw(;i5{d de&&cZ==0&&a2-o>=kr&&dV==p[o-m&&sl[o]>=1){aF bF=gN-eH+z eV[o-m;ae ax=jp(o,a2,iY-eI,iP-eI,aC,Y);oP o=ax h o>a2)ai}eH+=eV[o];a G=p[o];U fD=lo[G]<=aa h fD&&cZ)fD=!lV(p9-m pU;naR[o]=G;ac}d!cZ){gN+=(dV==p[o-m)?z eV[o-m:z V[aB[dV]cL[G]];dV=G;}X{gN+=z V[aB[dV]cL[G]]+V[aB[G]cL[p[aa+m]]+ix;dV=p[o-m;eI+=(z Ov[G]*iw-iv*z ab[G]qo}naR[aa]=G;aa=o;f bE=(aP[aa+m-b5)*bO-cY*(as[aa+m-bP p4=gN+cf[aB[dV]]+cg[pl[aa+p5{ae a3=aj(aj(1,a_+1),lo A);a aa=b,dW=p[b+m,cZ=0;f gP=o0],bP=as N,qy=b-1 h de&&o-a3 pp=jq(o-1,a3-1,iY,iP,aC,Y,1)+1 h ax<o){oL}o=ax;}aw(;i6{d de&&cZ==0&&o-a3>=kr&&dW==p aK&&sr[o]>=1){aF bF=gP-eH+z eV[o];ae ax=jq(o-1,a3-1,iY-eI,iP-eI,aC,Y,1)+1;oL o=ax h o<a3)ai}eH+=eV[o-m;a G=p[o];U fD=hi[G]>=aa h fD&&cZ)fD=!lW(p9]pU;naL[o]=G;ac}d!cZ){gP+=(dW==p aK)?z eV[o]:z V[aB[G]cL[dW]];dW=G;}X{gP+=z V[aB[G]cL[dW]]+V[aB[p[aa-m]cL[G]]+ix;dW=p aK;eI+=(iv*z ab[G]-z Ov[G]*iw qo}naL[aa]=G;aa=o;f bE=cY*(bP-as[aa])-bO*(b5-aP[aa]p4=gP+cg[aB[dW]]+cf[pl[aa-p5 iZ a gW a aa=he;a i,k h aa>b){i=b;k=aa+1;y q=b;q<aa;aA ho=naR[u;tmpP[aa]=x;}X{i=aa;k=a1;y q=aa+1;q<=b;aA ho=naL[u;tmpP[aa]=x;}R nM=0,nN=0,nO=S D;y q=i;q<k;aA{nM+=ab[p[u]*S[u;nN+=ab[ho]*nO;nO+=Ov[ho];}dC nN-nM h ey&&lf bj++;f fE=0,fF=0,kD=0,kE=0;i2;aA{fE+=eS[u;fF+=eR[u;}y q=i;q<k;b_ v=ho;p[u=v;pl[u=aB[v]eY(v,q);sl[u=q-ef;sr[u=hi[v]-q;S[q+m=S[u+Ov[v];PP[q+m=PP[u+ab[v];aP[q+m=z S[q+m;as[q+m=z PP[q+m;POf[q+m=(J)S[q+m;PPf[q+m=(J)PP[q+m;}i2;b_ eA=p[u,eB=p[q+m;cB[eA E+eB];eS[u=w.bC[u=bX eV[u=pw pi dq&&qf h k5 H);J iy=f7[O-m;{iQ+H-m pO(H);iQ+H-m kZ}}ne(b,H);in[H>3]++h rZ&&z(g6 lm)*gC<-12)ac pt;Q b2 eK=lT(b,H);a cj=eK.cj,b1=eK.b1,bu=eK.hH,a_=eK.hI,bK=eK.bK,bL=eK.bL;f iz=aP[O]-aP N,iA=as[O]-as N;f cN=iA*aN,cO=iz*aN;f r6=z g6 lm k9 f fC=i1;a Y=0,nU=o_ kG=0,fG=p8{nU=Y h H==1||H>mL)ai cA;aR=eK.jy!=0 h!pN;R eL=0 oT}fG=z eL*aN;lh kG+=z V[pl[x+aM+pl A]-eV A h dX>=0&&dY>=0){f aT=kG+g6 O-m]+V[hm+pl[lm-fG h fG>fC qm Y++;}}}Q J*cf=VT+pl[dv?O-1:b]E,*cg=V+pl[dv?b:O-aM;f nV=r6+kG-fG;{a a2=iV,O-1+dX);f b5=aP[O],bP=as[O];a bQ=O h dY<0)bQ=aj(bQ,O-1-dY);U kH=aq y o=O;o<bQ&&i5 d sl[o]pL a2-bQ ql;jp(bQ,a2,pe);}X y o=bQ;i5{d sl[o]<H)ai f bE=(aP aK-b5)*cN-(as aK-bP)*cO oE{a a3=aj(a_,b-1-dY);f b5=aP N,bP=as N;a bQ=b-2 h dX<0)bQ=an(bQ,b-1+dX);U kH=aq y o=b-2;o>bQ&&i6 d sr aK pL bQ-a3 ql;jq(bQ,a3,pe,0);}X y o=bQ;i6{d sr aK<H)ai f bE=(bP-as aK)*cO-(b5-aP aK)*cN oE}qD=ar>=nU;a i,k,by h o>=O){i=b;k=aI;by=aI-H
;}lt{i=aI;k=O;by=aI;}X{i=b;k=O;by=b;}f fE=0,fF=0;lh{fE+=eS A;fF+=eR A;}fE+=z ea+eS[O-m;fF+=z eR[b-m+eR[O-m h o!=b-1){fE+=eS[o];fF+=eR[o];}dC 0 h dv)y x=b;x<O;x aE v=aG;bx+=Ov[v]*(PP A-dG)-ab[v]*(S A-S N);}{R nW=S[O]-S N,nX=PP[O]-dG h o>=O)bx+=(S aK-S[O])*nX-nW*(PP aK-PP[O]);lt bx+=nW*(dG-PP aK)-(S N-S aK)*nX;}d ey&&lf bj++;io[H>3]++pS;a bM=o-b-qG bM)dy eR+b,eR+O,c5 bM)dy eV+b,eV+O,c5 bM)pr;a bM=b-o-2 qq bM)qr bM)dy eV+aI+H,eV+aI,c5 bM)pd;pl A=aB[v]ph oM f kD=0,kE=0;az kI=bU x){a eA=aG,eB=p bf;cB[eA E+eB];eS A=w.bC A=bX eV A=pw;y x=by-1;x<by+H;aJ)kI(x)h i-1!=by-1)kI(i-1)h k-1!=by+H-1)kI(k-1);pi qf;a gQ=n;ne(b,H);in[H>3]++;pt;a cj dz,b1 dz,bu=a0,a_=0,bK dz,bL dz;aO H;b_ x=b+q;a pj;a eM=O-1-q;bK=an(bK,cJ-eM);bL=an(bL,eM-lo[t]);d9[t fM>=O&&af<bu)bu=af;}e6[t fM<b&&af>a_)a_=af;}}R iz=S[O]-S N,iA=PP[O]-dG;ce nY=W[nS E+nT];f r7=z nY.s-ea-eS[O-m,r8=z nY.r-hc[O-m k9 a Y=o_ kJ=0,kK=0;R eL=p8{d H==1||H>mL)ai cA;aO H&&aR;aA y fy=q+1;fy<H;fy++)d c7[p[b+u][p[b+fy]]b6 d!pN oT}lh{cB[p[x+aM+aG];kJ+=w.s-eS A;kK+=w.r-eR A;}d dX>=0&&dY>=0){fb=W[nS E+kF],bN=W[cX E+nT]ff=kJ+fT-ea-eS[O-m,bl=kK+fU-hc[O-m;f aT=ih*(lg(cr*gD)-2e-3*bl)-z eL*aN;R eN=ah+eL h eN>cW qm cOri[Y]=1;ln=eL;Y++;}}}Q ce*cf=WT+kF E,*cg=W+cX E;f ip=r7+kJ,r9=r8+kK;{a a2=iV,O-1+an(dX,gQ));R b5=S[O],bP=PP[O];y o=O;i5{d sl[o]<H)ai d o-(O-1)<-dY)oG(S aK-b5)*iA-iz*(PP aK-bP)pW{a a3=aj(a_,b-1-an(dY,gQ));R b5=S N,bP=dG;y o=b-2;i6{d sr aK<H)ai d b-1-o<-dX)oG iz*(bP-PP aK)-(b5-S aK)*iA pW}qD=cOri[ar];bj++;io[H>3]++;a i,k,by pS;i=b;k=aI;by=aI-qG(o-b-H))dy eR+b,eR+O,c5(o-b-H))pr;i=aI;k=O;by=aI qq(b-o-2))qr(b-o-2));}X{i=b;k=O;by=b pd ph}y x=by-1;x<by+H gV}{cB[p[i-aM+p D];eS[i-m=w.bC[i-m=bX w=W[p[k-aM+p[k]];eS[k-m=w.bC[k-m=bX}eE(i,k);pf d iu<cU+er){aZ=gE(1)h dq&&k5 1);J iy=f7 N;{iQ]pO(1);iQ]kZ}}d fr&&(fS<20){a ay=2+rnk(2)h aQ-1>n)ac Q b2 iB=lT(b,ay);a b0=an(an(b+iB.cj,iB.hH-ay),n-ay+1),r_=aj(aj(b-iB.b1,iB.hI+1),1),kL=p N,nZ=p[aQ-m,Y=0;po;f kM=z f7[aQ-m,sa=ah>cW?ec:i1,aC=-nA*T;az n0=bU l){R pB h l>b){R pz;L pq}R gR=S N-S[bp],gS=dG-PP[bp];L iC*gS+iC*b2+gR*b2-iE*gS-iE*iD-gR*iD;};y l=r_;l<=b0;l++){d l>b-ay-1&&l<aQ+1)ac a Z=l-b;cA;fc;aA d(Z>0?sl[l+u:sr[l+u)<abs(Z)f4 f bE=z n0(l)*aN,aT=z g6 l]]+V[pl[bp-aM+pl[aQ]]+V[pl[l-aM+pl N]+V[pl[aQ-aM+pl[bp]]-kM-eV[l-m-eV[bp-m-bE h bE>sa||aT<=aC)ac fc&&aR;aA d Z>0){e6[a5+u]eX>=b&&aY[s]<l b6}X d9[a5+u]eX>=bp&&aY[s]<aQ b6 d aR)fg=l,cF[Y++]=aT;}d!Y)ac a gW a l=he,i=an(b,l),k=aj(b,l)+ay;dC n0(l);f n1=0,n2=0,n3=0,n4=0;i2;aA n1+=eS[u,n2+=eR[u;fc;aA swap(p[b+q],p[l+q]);y q=i;q<k;b_ t=p[u eY(t,q);sl[u=q-lo[t];sr[u=cJ-q;S[q+m=S[u+Ov[t];PP[q+m=PP[u+ab[t];}i2;aA{cB[p[u E+p[q+m];eS[u=w.bC[u=bX n3+=w.s;n4+=bX}eE(i,k);bZ+=n3-n1;curE+=n4-n2;ah+=bx;bj++;eJ ac}ji;a gQ=n px;a ge=iV,b+an(sr N,gQ)),gg=aj(aj(1,a_+1),b-an(sl N,gQ))k9 a Y=lp Q ce*rA=W+p[b-aM,*jr=WT+p[b+aM,*js=WT+x E,*hu=W+x E;R cY=Ov A,bO=ab A;f kM=z ea+eS N,sb=z eR[b-m+eR N;a ar h de&&dq&&ey&&rt){Q J*sc=V+pl[b-aM,*sd=VT+pl[b+aM,*se=VT+hm,*sf=V+hm;f bh=-(z f7 N),aH=du?ec:i1,dJ=z cY*aN,dK=z bO*aN;a kN=q4(b,b+2,ge,pP,0);Y=q7(b,b-2,gg,pP,kN)h
ru&&Y){a w=0;y c=0;c<kN;c aE K=p[cq[c]]h!lV(K,b-pA}y c=kN;c<Y;c aE K=p[cq[c]]h!lW(K,b+pA}Y=w;}iZ gW a l=he,K=a5];fb=rA[pm=hu[a5+m];cG[ar]pD;cE[ar]py bx h l>b){R dw=S k6 o5;}X{R dw=S qd;o4;}d lf cC[ar]=bx;}X{y l=b+2;l<=ge;l aE lv=l-b h sl[ov k6 R o5 kW cA;e6[K]eX>=p7 y l=b-2;l>=gg;l--){a lv=b-l h sr[ov qd;R o4 kW cA;d9[K]eX<=p7 iZ gW}bj++;a l=he,K=a5]pZ;pl N=aB[K];pl[l]=aB A oZ;aO 2;b_ bh=q?l:b;y e=bh-1;e<=bh;e++){cB[p[e]E+p[e+m];eS[e]=w.bC[e]=bX eV[e]=V[pl[e]E+pl[e+m];}}{a iF=an(b,l),cX=aj(b,l);R n5=Ov[p[iF]]-Ov[p[cX]],dN=ab[p[iF]]-ab[p[cX]];y q=iF+1;q<=cX;qk}y q=iF+1;q<=cX;aA{aP[u=z S[u;as[u=z PP[u;POf[u=(J)S[u;PPf[u=(J)PP[u;}}pf a i,j,k;aF sg=T*z f1[0],sh=T*z f1[65535];
#define kO(Z)((Z)<sg||((Z)<sh&&(Z)<T*z f1[nI]))
d it<kw){d it<rl&&cT>0){a x=rnk(n);a H=ls H==4)H=1;r>>=2;aZ=aY A h r&1){a K=mx[pk+1)ac d l>b)ja=aj(1,b-H+1);j=a1;k=l;}X{i=a1;j=l;k=an(a0,l+H);}}X ja=l;j=an(b,l+H);k=a1;}X{i=l;j=aj(be,b-H+1);k=a1;}}}X{a K=my[pk-1)ac d l<b)ja=be;j=b;k=an(a0,O);}X{i=aj(1,l-H+1);j=be;k=b;}}X ja=b;j=aj(a1,l-H+1);k=be;}X{i=b;j=an(l,O);k=be;}}}d!(i<j&&j<k))ac}X{a bv=ls bv==4)bv=1;r>>=2;a bz h bv>=n)ac d(fS<h4)bz=c9(n-bv);X bz=c9(jI)h bv+bz>n)ac i=c9(n-bv-bz+1)h r&1){j=i+bv;k=j+bz;}X{j=i+bz;k=j+bv;}}a bv=j-i,bz=k-j e3[i-1]E+p[j])e3[k-1]E+p D)e3[j-1]E+p[k]);{cA;iM j;aJ)d sr A<bz f4 y x=j;x<k;aJ)d sl A<bv f4}{cA h bv<=bz){iM j&&aR;aJ)d9[aG fM>=j&&af<k b6}}X{y x=j;x<k&&aR;aJ)e6[aG fM>=i&&af<j b6}}fV}fb=W[p[i-aM+p[j]],bN=W[p[k-aM+p D],bG=W[p[j-aM+p[k]]ff=z fT+bG.s-eS[i-m-eS[j-m-eS[k-m;f bl=z fU+bG.r-eR[i-m-eR[j-m-eR[k-m;dC(S[k]-S[j])*(PP[j]-PP D)-(S[j]-S D)*(PP[k]-PP[j])kX;bB tmpS,eS+i,jg);bB tmpR,eR+i,jg)dy eS+i,eS+j,c5(bz-1))dy eR+i,eR+j,c5(bz-1));bB eS+i+bz,tmpS,jg);bB eR+i+bz,tmpR,jg);eS[i-m=dQ.bC[i-m=dQ.r;eS[i+bz-m=bN.bC[i+bz-m=bN.r;eS[k-m=bG.bC[k-m=bG.r;rotate(p+i,p+j,p+k);dE;kU}eE(i,k iL h aT>0||f5){eJ}}X d it<kw+kx){a ay=2+(a)rnk(2);ps+ay+rnk(kP)h bp-1>n)ac cA;fc&&aR;b_ t=a5+u,v=p[b+u h b+q<lo[t]||b+q>cJ||l+q<ef||l+q>hi[v])aR=aq}fV fc&&aR;aA{d9[p[b+u fM>=aQ&&af<bp b6}d!aR)ai e6[a5+u fM>=b&&af<l b6}}fV po,pz,pB;dC pq a kL=p N,nZ=p[aQ-m,sj=a5],sk=a5+ay-m,ia=p[b-m,eM=a5+ay]ff,bl h l==aQ){p0+kL],kQ=pJ-ea-eS[aQ-pK-hc[aQ-m-eR[bp-m;}X{a sm=p[aQ],sn=a5-m;p0+sm],kQ=W[sn E+kL],n8=pJ+n8.s-ea-eS[aQ-m-eS[l-pK+n8.r-hc[aQ-m-eR[l-m-eR[bp-m;}k3 d ey){d lk)ac}X d eN>B||ah>B)aT-=penOf(eN)-penOf(ah)h kO(aT))ac bj++;fc;b_ t=p[b+u;p[b+u=a5+u;a5+u=t;}fc;b_ x=b+q,v=aG kY x=l+q;v=aG kY}y q=a1;q<=bp;o7}y x=b-1;x<aQ gV}y x=l-1;x<bp gV}eE(b,bp qw){ps+c9(kP),c=l+c9(kP)h c>n)ac ji,K=a5],ad=p[c];a bw,c0,fH h r&1){bw=K;c0=ad;fH=x;}X{bw=ad;c0=x;fH=K;}d b<lo[bw]||b>hi[bw]||l<lo[c0]||l>hi[c0]||c<lo[fH]||c>hi[fH])ac a bO=(bw==x?b:c0==x?l:c),n9=(bw==K?b:c0==K?l:c),n_=(bw==ad?b:c0==ad?l:c);az oa=bU v){L v==x?bO:v==K?n9:v==ad?n_:aY[v];};{cA;a ob[3]={x,K,ad},oc[3]={bO,n9,n_};aO 3&&aR;aA{d9[ob[u])d oa(s)<=oc[u b6 d!aR)ai e6[ob[u])d oa(s)>=oc[u b6}fV}R iG=Ov[bw]-Ov A,od=Ov[c0]-c_;R oe=L0+S N,of=L0+S[l],og=L0+S[c];dC ab[bw]*oe+ab[c0]*(of+iG)+ab[fH]*(og+iG+od)-ab A*oe-dd*of-ab[ad]*og+iG*(PP[l]-PP[b+m)+(iG+od)*(PP[c]-PP[l+m);a c1[6]={b-1,b,l-1,l,c-1,c};a ns=0;aO 6;aA d ns==0||c1[ns-m!=c1[u)c1[ns++]=c1[u ff=0,bl=0;aO ns;aA{cr-=eS[c1[u];bl-=eR[c1[u];}p N=bw;a5]=c0;p[c]=fH;ce dk[6];aO ns;aA{dk[u=W[p[c1[u]E+p[c1[u+m];cr+=dk[u.s;bl+=dk[u.r;}k3 U oh=kO(aT)h lk)oh=at h oh){p N=x;a5]=K;p[c]=ad;ac}bj++;aO ns;aA{eS[c1[u]=dk[u.bC[c1[u]=dk[u.r;}a so[3]={b,l,c};aO 3;b_ o=so[u,v=p[o]eY(v,o);sl[o]=o-ef;sr[o]=hi[v]-o;}y q=a1;q<=c;o7}eE(b,c+1 qw+mk){aZ=c9(n),l h(fS<2*h4)l=c9(n);X{l=b+2+rnk(jI);}d b>l)swap(b,l)h l>n||l-b<2)ac ji,lv=l-b e3[b-1]E+K);gU W+K E+p[a1])e3[l-1]E+x);gU W+x E+p[be])h sr N<Z||sl[l]<Z)ac{cA;d9 A eX<=l f4 e6[K]eX>=b f4}fb=W[p[b-aM+pm=W[x E+a5+m]ff=z fT+bG.s+dr.s-ea-eS N-eS[l-m-eS[l];f bl=z fU+bG.r+dr.r-hc N-
eR[l-m-eR[l];R dw=S k6 dC dw*ab A-Ov A*a9+c_*ab A-Ov A*dd+c_*a9-dw*dd kX pZ oZ;ea=dQ.bC[b-m=dQ.r;eS N=bN.bC N=bN.r;eS[l-m=bG.bC[l-m=bG.r;eS[l]=dr.bC[l]=dr.r;R n5=c_-Ov A,dN=dd-ab A;y q=a1;q<=l;qk}eE(b,be iL;eJ}X{a ay=3+rnk(4)h ay>n)ac a i=c9(n-ay+1),k=i+ay;dE-1;aJ)gU W+p[x+1]E+aG)e3[i-1]E+p[k-1])e3 D E+p[k]);cA;dE;x aE eM=i+k-1-x;aZ=aG h eM<lo N||eM>hi N b6}fV dE&&aR;aJ)d9[aG]eX<k f4 f cr=0,bl=0;dC 0;dE;x aE b=aG;bx+=Ov N*(PP A-PP D)-ab N*(S A-S D);}dE-1;aJ){cB[p[x+aM+aG];cr+=w.s-eS A;bl+=w.r-eR A;}fb=W[p[i-aM+p[k-m],bN=W[p D E+p[k]];cr+=z fT-eS[i-m-eS[k-m;bl+=z fU-eR[i-m-eR[k-m kX;reverse(p+i,p+k);dE;kU}y x=i-1;x<k gV}eE(i,k iL;eJ}}d!es&&b9&&fh){mF(0);f o;R ad h ew>eg&&eW(hR,o,ad)&&ad<=B)bB cH,hR,4*n+8);}d ip&&fh){d!bSlots())fZ<=n;x aE&b=lo[cH A],&l=hi[cH A];b=aj(b,x-31);l=an(l,x+31);}d bSlots()&&!gStp){d bDt)bBeamG(cH,9000,gp+dh+kt-.06);X bBeam(cH,9000,gp+dh+kt-.06);}}a*sp=fh?cH:minCP;string cS;fZ<=n;aJ){cS+=to_string(sp A+1);cS+=x==n?'\n':' ';}fwrite(cS.data(),1,cS ap,stdout);fflush(stdout)h h5&&!xR)xR=gStp?4:1;{f kR=(hd)-eZ;a g=kR<0?0:kR>7.4?7:(a)(kR+.5);b8 ad=(b8)(16*xR+2*g)<<20 h ad){M bI*dp;dp=(bI*)malloc(ad);ak aa=0 h dp)aw(b8 i=0;i<ad;i+=4096)aa+=dp D=(bI)(i>>12|1)h aa==7)g7"x\n");}}L 0;}
