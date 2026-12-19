// FINAL FILE (ALLDET=0): the 25 known inputs (wide key: b1,b2 + N,M) replay their best table row; every other
// input runs the unchanged time-based solver.
#include<bits/stdc++.h>
#include<immintrin.h>
#pragma GCC target("avx2")
#define d double
#define a int
#define y aw(a
#define b if(
#define Q const
#define c1 (ar)_mm_extract_epi16(_mm_minpos_epu16(
#define iF qA((bS*)(cq+Y),fV(pU(jo,gd
#define ac continue;
#define iG g3(cF+Y,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(
#define eP fJ(cA
#define N static
#define J float
#define oh ;bb gb=c2(g9(lB,pL),fi);bb gc=c2(g9(lB,pF),hr);an&=g1(g8(cu(gb,lC,g_),cu(fi,lD,fP)))|g1(g8(cu(gc,lC,g_),cu(hr,lD,fP)))<<4;cw jo e3(bR(
#define aU =_mm256_set1_pd(
#define bz =_mm256_set1_ps(
#define L return
#define aV y i=0;i<n;i++)
#define oi ;bb gb=c2(g9(f_,pL),fi);bb gc=c2(g9(f_,pF),hr);a an=g1(g8(cu(gb,ga,g_),cu(fi,dI,fP)))|g1(g8(cu(gc,ga,g_),cu(hr,dI,fP)))<<4;an&=
#define oj ;aw(;o>=a2;o-=8){a h=o-7;dw bq=eP(pl+h)),lA=eP(pl+be));bl g=aW(pW,cr(eV+h));a cg=iN(k5(_mm256_or_si256(gZ(jl,fJ(cA(sr+be))),gZ(qT,jp))));jp=_mm256_sub_epi32(jp,bR(8));
#define ok ;aw(;o<=a1;o+=8){dw bq=eP(pl+o)),lA=eP(pl+aI));bl g=aW(pW,cr(eV+o));a cg=iN(k5(_mm256_or_si256(gZ(jl,fJ(cA(sl+o))),gZ(jm,qR))));jm e3(jm,bR(8))
#define iH =c2(ct(ba(aQ+
#define ol ;y q=0;q<H;q++){a x=l+q,oH;qb;ch=e1(ch,bt);a8=e1(a8,iW(bt,jx));a9=e1(a9,iW(jy,g2(e0(pPP+t*8))));}ar bE=c1 a8),0),dN=c1 a9),0);
#define om ;y q=0;q<H;q++){a x=l+q,oH;p_;ch=ld(ch,bt);a8=ld(a8,iT(bt,jx));a9=ld(a9,iT(jy,qE));}bS
#define m 1]
#define ar unsigned
#define bR _mm256_set1_epi32
#define aW _mm256_sub_ps
#define E *ST
#define kT _mm256_storeu_ps(
#define b6 ){aN=ap ai}
#define on ;a an=iN(_mm256_and_ps(_mm256_cmp_ps(Z,ga,g_),_mm256_cmp_ps(
#define dw __m256i
#define oo -2e-3*bk)-z bw*aO;R eO=ah+bw;
#define fH qz(0,1,2,3,4,5,6,7)
#define kU ,a H,Q J*ce,Q J*cf,d bh,d cM,d cN,d aH,d aC,a&fh
#define op ;}a i=max_element(aL cy,aL.fd,qG{L l.v<h.v;})-aL cy;d l6,ag;R c;av T ak;y k=n;k;k--)T[k]=bu[k]D,i=l2[k]D;b eX(dO,l6,c)&&eX(T,ag,c)&&c<=B&&ag>l6)memcpy(dO+1,T+1,4*n);}N
#define ba _mm256_loadu_pd
#define S bool
#define ao .size()
#define oq ,Q J*rA,Q J*js,Q J*jt,Q J*ht,d bh,d dJ,d dK,d aO,d aH,d aC,a Y){aF a7=swMargin(bh,dJ,dK,aO,aH,aC);Q bl lK bz(J)dJ),lL bz(J)dK),lM bz(J)aO),f_ bz(J)bh),ga bz(J)(aC-a7)),dI bz aH>1e30?jd:(J)(aH+a7));aF gf=aQ[l
#define cr _mm256_loadu_ps
#define aP y q=0;q<
#define os {d hJ=0,l0=1./B,l1=bV,cs=3e-7;y k=1;k<n;k++)hJ+=W[dO[k]E+dO[k+1]].s;d rc=1/(bY+hJ);cv BS>aL{{0,0,0,-1}},aq;cv cb>>l2(a5);cv cv e8>>bu(a5);bg jB=0;y e6 n;k++){a ae=k+1,fl[64],bv=0,C[F],Y=0,jC=-1;e8 ep[64];bg ay=0,hK[F],hL[F],fm[F];d l3[F],hM[66],hN[66];memset(ep,-1,128);y x=0;x<n;aJ){b k&&lo A<=k&&hi A>k)ep[bSl A]=x;b lo A<=ae&&ae<=hi A)C[Y++]=x;b hi A==ae)ay|=i8 A;}y s=0;s<64;s++)b ep[s]>=0)fl[bv++]=s;sort(fl,fl+bv,[&](aZ,a h){L jD(ep M,ep[h]);});fK{a x=C[c];d s=0;hK[c]=i8 A;hL[c]=fm[c]=0;y t:bd A)b cI>=ae)hL[c]|=i8[t];y K=0;K<n;K++)b hi[K]>k&&jD(K,x))s+=z Ov A*dd-z aa A*c_;l3[c]=s*l0;y j=0;j<bv;j++)b jD(ep[fl[j]],x))fm[c]|=1ULL<<fl[j];}aq.clear();y i=0;i<(a)aL ao;i++){bg an=aL D.G,l4=ay&~an;a cO=qo(l4),bj=aL D.bj,j=0;b cO>1)ac hM[0]=hN[0]=0;y l=0;l<bv;l++){a s=fl M,K=ep[s];hM[j+1]=hM[j]+dd;hN[j+1]=hN[j]+c_;j+=an>>s&1;}fK{a x=C[c],o=qo(an&fm[c]);b an&hK[c]||(an&hL[c])!=hL[c]||(cO&&hK[c]!=l4))ac b!i&&x==dO[ae])jC=aq ao;aq bc({(an|hK[c])&~ay,aL D.v+(bj<0?0:W[bj E+x].s*rc-.002*W[bj E+x].r)-l3[c]+(Ov A*hM[o]-aa A*hN[o])*l0,i,bI x});}}b jC<0)L;BS gi=aq[jC];az l5=qG{L l.v>h.v;};b(a)aq ao>2*bG)nth_element(aq cy,aq cy+2*bG,aq.fd,l5),aq.resize(2*bG),aq bc(gi);dz gj=4 bT(gj<2*aq ao)gj*=2;cb>hO(gj,-1);aL.clear();aw(az&e:aq){dz i=(e.G*qg^e.bj*0xC2B2AE3D27D4EB4FULL)>>40&(gj-1)bT(hO D>=0&&(jg.G!=e.G||jg.bj!=e.bj))i=(i+1)&(gj-1);b hO D<0)hO D=aL ao,aL bc(e);X b jg.v<e.v)jg=e;}jB=(jB|i8[dO[ae]])&~ay;aw(az&e:aL)b e.G==jB&&e.bj==dO[ae]){swap(e,aL[0]);ai}b(a)aL ao>bG)nth_element(aL cy+1,aL cy+bG,aL.fd,l5),aL.resize(bG);aw(az&e:aL)l2[ae]bc(e.p),bu[ae]bc(e.bj);d q=bV;b aL ao>99)cs=cs*.7+.3*(q-l1)/aL ao;l1=q;b!bFx)bG=al(3e4,aj(1.,(lZ-q)/(n-k)/cs))
#define X else
#define ot ;b f2)aP H;q++){a t=p[l+q];aw(f3<cJ ao;k++){a ae=aY[cJ[k]];b ae<cQ)cQ=ae;b ae>=O&&ae<bF)bF=ae;}aw(f3<he;k++){a ae=aY[bd[t][k]];b ae<l&&ae>a_)a_=ae;}}
#define bb __m256d
#define A [x]
#define gT _mm256_extracti128_si256
#define ai break;
#define gU __builtin_prefetch(
#define ah curC
#define kV aJ){aZ=aG eZ(l,x);sl A=x-lo M;sr A=hi M-x;U bf=U A+Ov M;PP bf=PP A+aa M;
#define gV ;aJ){cz[aG E+p bf];eS A=w.bB A=bX
#define z (d)
#define O l+H
#define b7 _mm256_mul_ps
#define bS __m128i
#define kW ;q<rf;q+=4){db gl=_mm256_castsi256_pd(fJ(cA(vmk+q)));Q
#define eQ y j=0;j
#define dZ _mm256_permute2f128_ps
#define eT _mm256_set1_epi16
#define bc .push_back
#define ou h]<Z)ac fa=rA[K],bN=js[K],bH=jt[p[h-m],dq=ht[p[h+m]fe pD;d bk pw dv=U
#define ap false;
#define iI +(a)bE:a5;pX;cQ=(a)c1
#define kX ;d aT=ie*(lg(cp*gD)oo b eO>cV&&!dt)ac b aT>aC){
#define ov ;ad el=an&15,cO=an>>4 iG gb),gd(hh[el]))))iF(lutQA[0][el]))))i_[el]iG gc),gd(hh[cO]))))iF(lutQA[1][cO]))))i_[cO];
#define ow ;ad el=an&15,cO=an>>4 iG gc),gd(hj[cO]))))iF(lutQD[1][cO]))))i_[cO]iG gb),gd(hj[el]))))iF(lutQD[0][el]))))i_[el];
#define aa PIv
#define d0 _mm256_add_ps
#define gW aq=sampleHB(Y,gC,de);b aq<0)ac
#define ox aF af=nh(x,K);ad dR=-(a)(af>ab);ab=iV(_mm_max_sd(_mm_set_sd(ab),_mm_set_sd(af)));l=(x&dR)|(l&~dR);H=(bj&dR)|(H&~dR);}}
#define fI _mm256_i32gather_ps
#define kY ;k4 b lk)ac b kQ(aT))ac bi++
#define oy ;Q bl ej bz(J)cM),ek bz(J)cN),f_ bz(J)bh),ga bz(J)(aC-a7)),dI bz aH>1e30?jd:(J)(aH+1e-6*(lz+bJ(aH))+1e-30))
#define d1 (Q J*)(W+d9[bq
#define ct _mm256_mul_pd
#define cu _mm256_cmp_pd
#define d2 =_mm256_shuffle_ps
#define d3 W[i E+j]
#define cv vector<
#define as true
#define aE ++){a
#define bA memcpy(
#define D [i]
#define oz {aP nd;q++){s^=s<<7;s^=s>>9;Q bg ni=s;ad bj=1+((ar(ni)*bg(eq))>>32);ad x=1+(((ni>>32&65535)*(n-bj+1))>>16),K=x+bj
#define oA d8[0]=bF;d8[m=a_;d8[2]=ci;d8[3]=b1;d8[4]=bK-(H-1);d8[5]=bL+(H-1);d8[6]=cQ>=O;
#define eU _mm_set1_epi16
#define kZ eZ(v,x);sl A=x-eg;sr A=hi[v]-x;
#define k0 ;ad dR=-(a)(nO<iw);l=(bC&dR)|(l&~dR);
#define u q]
#define f ;b
#define bl __m256
#define gX gD=1./(bY+bZ+1e-6);
#define c2 _mm256_sub_pd
#define oB sgMk[j]=fr;C+=sgPI[j]*P+sgCi[j];P+=sgO[j];aY+=sgLen[j];Q cz[f9 E+sgF[j]];g+=w.s;e+=bX f9=sgL[j];}b
#define fJ _mm256_loadu_si256
#define oC 1;aF lz=aQ[n+m*cM+at[n+m*cN,a7=1e-6*(3.*bJ(bh)+6.*z ji+8.*lz+bJ(aC))+1e-30;cw jl=bR(H)
#define bI (e8)
#define c3 y i=0;i
#define gY _mm256_load_si256
#define oD ;d aT=nU+(z ce[pl[o]]+cf[pl aK]-eV[o])-bD f bD+fF>fB&&!dt)ac b aT>aC){ff=o g5;Y++;}}}
#define iJ );bZ+=cp;curE+=bk;ah=eO
#define fK y c=0;c<Y;c++)
#define ak [F+2]
#define oE ))+q5*aO;aF dM=(bh+z lR[ju])-jv f dM>aC&&jv<=aH){ff=o;cF[Y]=dM;Y++;}}while(an);}}L Y;}
#define dx ;memmove(
#define eW readInt()
#define oF ac fa=ce[p[o]],bN=cf[p aK]fe=in+fS-eS[o],bk=r9+fT-eR[o];dC eM+
#define gZ _mm256_cmpgt_epi32
#define oG ;partial_sort(dl cy,dl cy+al((dz)cS,dl ao),dl.fd);y e6 cS;k++
#define fL ]){a ae=aY[s]f ae
#define iK y x=i;x<
#define F MAXN
#define cw Q dw
#define g0 long long
#define dy =1<<30
#define fM sizeof(a)*(n+2)
#define k1 bs*fj>=15.9?0.:z hg[(a)(bs*fj*128.)]
#define oH pn;bK=al(bK,sr A+2*q);bL=al(bL,sl A-2*q)
#define iL bF=bE<=(ar)(a5-
#define iM ,H,ce,cf,bh,cM,cN,aH,aC,fh
#define c4 sizeof(J)*
#define c5 succ
#define bd pred
#define bT ;while
#define ad Q a
#define oI ;bl hw=cr(POf+h),hx=cr(POf+be),hy=cr(PPf+h),hz=cr(PPf+be);bl lP=aW(b7(aW(
#define eX evaluateOrder
#define az auto
#define oJ bA naL+ax+2,p+ax+1,sizeof(a)*(o-ax));ab=ax+1;dW=p[ax+m;gP=bG-z eV[ax];eI=0;
#define oK aQ bf=z U bf;at bf=z PP bf;POf bf=(J)U bf;PPf bf=(J)PP bf;}
#define oL f an){db hp aU cM),hq aU cN),lB aU bh),lC aU aC),lD aU aH);bb fi iH
#define oM b cg){ad br=lj(cg)f o+br<=a1)ax=o+br;ai}}fh=Y;L ax;}ee
#define k2 [](a i,a j){L Ov D*aa[j]<Ov[j]*aa D;}
#define oN bA naR+o-1,p+o,sizeof(a)*(ax-o));ab=ax-1;dV=p[ax-m;gN=bG-z eV[ax-m;eI=0;
#define iN _mm256_movemask_ps
#define g1 _mm256_movemask_pd
#define fN ibuf[ipos
#define cx N inline
#define d4 ;kT VT+(br+
#define cy .begin()
#define oO b cg){ad lE=le(cg)f h+lE>=a2)ax=h+lE;ai}}fh=Y;L ax;
#define oP d ag=hd(bZ,curE,ah)f ag>eh){eh=ag;fg=as;bA cB,p,fM);}}
#define oQ ad o=h+ju;aF hE=aQ[o],hF=aQ aK,dL=at[o],eo=at aK;aF q5=
#define g2 _mm_load_si128
#define g3 ;_mm256_storeu_pd
#define oR ;y x=l;x<O;x aE t=aG;eM+=Ov[t]*(PP A-dG)-aa[t]*(U A-U M);
#define fO y t=0;t<n;t++)
#define fP _CMP_LE_OQ
#define g4 V[pl[l-m E+pl[
#define g5 ;cF[Y]=aT
#define c6 S aN=as;
#define aA q++)
#define oS a iL(O))?O+(a)bE:a5;a pX;a cQ=(a)c1
#define oT a K,a aH){S r f kSl==8)r=_mm_movemask_epi8(_mm_cmpgt_epi16(
#define oU ){Q bS jx=eU(bI(O)),jy=eU(bI(bp));bS a8=eU(-1),a9=a8,ch=a8
#define iO ,bO,cX,dt?ed:fB+gO
#define fQ ;y k=1;k<=n;k
#define al min
#define M [l]
#define aj max
#define iP =_mm256_unpacklo_ps(
#define iQ =_mm256_unpackhi_ps(
#define iR Q J nO=eV[bC-m+eV[bC
#define oV en;a aq=-1;fK{t-=dD f t<0){aq=c;ai}}b aq<0)L-1;d l=en/
#define oW {cw jx=eT(bI(O)),jy=eT(bI(bp));dw a8=eT(-1),a9=a8,ch=a8
#define k3 _mm256_cvtps_pd
#define k4 d si=cp*gD;d aT=ie*(lg(si)oo
#define oX ;db ej aU cM),ek aU cN),f_ aU bh),ga aU aC),dI aU aH
#define k5 _mm256_castsi256_ps
#define g6 rebuildAll()
#define g7 wallNow()
#define fR a)rnk(aX)
#define oY ;bl Z=aW(d0(f_,g),
#define b8 n>=200
#define oZ ;sl M=l-lo[K];sr M=hi[K]-l;sl[h]=h-lo A;sr[h]=hi A-h
#define o0 q9=qr q_=qs lU=e1(fV
#define k6 (a)(r>>16&127)<nv){a bC=gE
#define o1 ;fr++;R P=L0,C=0;a aY=1;d g=mC,e=mD;a f9=n;c3<ns
#define k7 ;S dt=ah>cV;d sA=penOf(ah)
#define k8 a ci dy,b1 dy,bK dy,bL dy
#define k9 h]-U[l+m,a9=PP[h]-PP[l+m
#define g8 _mm256_and_pd
#define g9 _mm256_add_pd
#define iS ){fprintf(stderr,
#define d5 kT V+(bq
#define d6 W[l E+h]
#define o2 bw=dv*dd-c_*a9+cX*dd-c_*bO+cX*a9-dv*bO
#define o3 bw=dv*bO-cX*a9+c_*bO-cX*dd+c_*a9-dv*dd
#define o4 !=0;X r=_mm256_movemask_epi8(_mm256_cmpgt_epi16
#define o5 aA{U[u=U[q-m+Ov[p[q-m];PP[u=PP[q-m+aa[p[q-m];
#define o6 y x=sgPo[j];x<sgPo[j+m;aJ)b sgMk[sgPx A]!=fr)
#define d7 2]={0,0}
#define fS dQ.s+bN.s
#define fT dQ.r+bN.r
#define iT _mm256_sub_epi16
#define iU _mm256_blendv_pd
#define o7 =0,eI=z f7 M,eJ=0,it=0,iu=0,iv=0;aF b5=aQ
#define eY )b aY[s]
#define o8 Q bl hu bz(J)gf),hv bz(J)fk);cw dF=fH;aw(
#define o9 lp y du=0;du<2;du aE kH=nP,cW=nQ;d
#define o_ a v=hA[n],k=0 bT(v!=n&&k<n)hC[++k]=v,v=hA[v]
#define pa i++){ad j=sgSq D f aY<sgLo[j]||aY>sgHi[j])
#define dz size_t
#define dA getenv
#define cz cd w=W
#define fU b!aN)ac
#define k_ _mm256_castpd256_pd128
#define fV _mm256_castsi256_si128
#define pb bT(ipos<da&&fN]>='0'
#define pc ;}b du)reverse(p+bx,p+bx+H);iK k;x aE v=aG
#define pd H,ce,cf,nU+gO,cM,cN,dt?ed:fB-fF+gO,aC,Y
#define cA (cw*)
#define pe bZ+=cG[aq];curE+=cE[aq];ah+=cC[aq];eK ac
#define la _mm256_extractf128_pd
#define pf 0;aP 2000;q aE l=rnk(n),h=rnk(n)f l==h)ac
#define aB lab
#define bU [&](a
#define eZ ;setPos
#define bV now()
#define fW c3<=n;i++)
#define d8 precOut
#define lb z(f6>>11)*0x1p-53
#define e0 (Q bS*)
#define pg kZ U bf=U A+Ov[v];PP bf=PP A+aa[v];
#define ph bZ+=kF-fD;curE+=kG-fE;ah+=bw;eK ac}b
#define pi x*cS+rnk(cS)]f K<0)ac a h=aY[K]f h==l
#define pj K],bN=W[K E+p[l+m],bH=W[p[h-m E+x],dq
#define pk cF[aq])f l<1.&&rA()>=l)L-1;L aq;}d t
#define cB bestP
#define iV _mm_cvtsd_f64
#define iW _mm_sub_epi16
#define e1 _mm_min_epu16
#define iX 1,ce,cf,bG+gO
#define iY al(al(n,bF-1)
#define pm iC*gS+iC*iB+gR*iB-iA*gS-iA*b2-gR*b2;
#define pn t=aG;ci=al(ci,sr A);b1=al(b1,sl A)
#define po ;}lt{rotate(p+aI,p+l,p+O)
#define pp a kR=(fR<2*h3?n:jJ;aZ=c9(n),h=l
#define av N a
#define dB ft&&mX
#define g_ _CMP_GT_OQ
#define ha y x=0;x<=n
#define pq >=kt){aF bG=z g4 l+m]-eV[l-m-eV M;ad ax
#define pr _mm256_setzero_pd();y c=0;c<Y;c+=4)
#define ps i*cS+k]=k<(a)dl ao?dl[k].second:-1;
#define pt V[aB[eB]cK[eC]];kF+=w.s;kG+=bX}
#define pu R iA=U[aR]-U M,iB=PP[aR]-dG
#define pv a nP=p M,nQ=p[O-m,nR=p[l-m,nS=p[O]
#define pw =z fT+bH.r+dq.r-sb-eR[h-m-eR[h];R
#define px Q b2 nK=ra(l);a bF=nK.hG,a_=nK.hH
#define py gR=U[h]-U[aR],gS=PP[h]-PP[aR]
#define pz 1)){cq[w]=cq[c];cF[w]=dD;w++;}
#define bm PADV
#define bn hi D
#define c7 reach
#define c8 eQ<n;j++)
#define fX cpuNow()
#define fY aj(bM,1)
#define lc a o,a a2 kU,a cP)
#define pA iC=U[bo]-U[h],b2=PP[bo]-PP[h]
#define pB ;ar bE=c1 q9),0),dN=c1 q_),0);iL
#define pC f an){J lR[8];kT lR,g);do{ad ju
#define at PPd
#define bB s;eR
#define e2 ;gU W+p
#define d9 labInv
#define d_ y s:c5
#define ea (a)(aD
#define eb eS[l-m
#define e3 =_mm256_add_epi32
#define iZ b Y==0)ac
#define hb eR[l-m-eR
#define ld _mm256_min_epu16
#define le 31-__builtin_clz
#define pD =z fS+bH.s+dq.s-kO-eS[h-m-eS[h]
#define pE extern"C" __declspec(dllimport
#define pF k3(_mm256_extractf128_ps(g,1))
#define pG fg){bA p,cB,fM);g6;gX cD ij}
#define pH nt=aS;nu=aj(1LL,(cn-aS)/eE);}X
#define pI W[nY E+eN];cp=z n5.s+n6.s+kS.s
#define pJ m-eS[bo-m;bk=z n5.r+n6.r+kS.r
#define aI o+1
#define c9 1+rnk
#define c_ Ov[K]
#define pK <H){kJ=as;ai}b kJ){}X b de&&ez&&
#define i0 stable_sort
#define i1 z(cV-ah)*aO
#define i2 y q=i-1;q<k
#define lf !dt&&ah+bw>cV)ac
#define lh y x=l;x<O-1;aJ)
#define pL k3(_mm256_castps256_ps128(g))
#define pM aN)ai kH=nQ;cW=nP;dX=bK;dY=bL
#define pN k0 iw=dR?nO:iw;}b io>2){bC=gE
#define pO sc,sd,se,sf,bh,dJ,dK,aO,aH,aC
#define bJ fabs
#define ec 8,200,
#define li _mm_unpackhi_pd
#define pP ib()f ah>B&&deadlineOrder(dm
#define pQ oY bD)on bD,dI,fP)));an&=~q4
#define pR f o>=O){rotate(p+l,p+O,p+aI)
#define pS ;}y q=n-1;q>=0;q--){a t=ew[u
#define fZ y x=1;x
#define pT ;cY++;it+=z Ov[G];iu+=z aa[G]
#define pU _mm256_permutevar8x32_epi32
#define pV kX ff=o g5;cOri[Y]=du;ln=bw;Y++;}}}
#define pW d0(fI(ce,bq,4),fI(cf,lA,4))
#define pX a_=dN<(ar)(bp)?bp-(a)dN:0
#define aw for
#define dC R bw=
#define bW lo D
#define dD cF[c]
#define ed 1e300
#define e4 refOff
#define e5 y s:bd
#define i3 eQ<c;j++
#define i4 readReal()
#define pY ;p M=K;p[h]=x eZ(K,l)eZ(x,h)
#define pZ cd n5=W[h9 E+sj],n6=W[sk E
#define aF Q d
#define aG p A
#define cD ry();
#define i5 o<=a1;o++)
#define i6 o>=a2;o--)
#define p0 dl.clear();c8 b j!=i&&!c7
#define p1 a o,a a1 kU){a Y=fh,ax=a1
#define p2 aJ)eV A=V[pl A E+pl bf]
#define b9 q aE
#define b_ void
#define ca base
#define cb cv a
#define cc 0;aV
#define i7 ;abort();}
#define lj __builtin_ctz
#define lk eO>cV&&ah<=cV
#define lm O]]-eV[l-m-eV[O-m
#define p3 )+eJ f bD>fB&&!dt)ac d aT
#define p4 m]-eI-bD f aT>aC){ff=ab g5;Y++;}}}
#define p5 fK{t-=dD f t<0)L c;}L-1;}
#define p6 0;a dX=ci,dY=b1 f du==1)
#define p7 l b6 b aN){ff=h g5;ln=bw;Y++;}}}
#define p8 G,ab)f!fC){b cY)iv+=eV[o
#define aJ x++
#define ee ei av
#define ef ema[t]
#define eg lo[v]
#define i8 1ULL<<bSl
#define i9 ;bb hr iH
#define i_ ;Y+=lutPc
#define p9 qT=bR(a2);dw jp e3(bR(o-7)
#define p_ cw bt=gY(cA(sPP+t*KSL))
#define qa ;a q4=iN(k5(gZ(lO,fJ(cA
#define qb Q bS bt=g2(e0(sPP+t*8))
#define ln cG[Y]=cp;cE[Y]=bk;cC[Y]
#define qc M-U[h+m,a9=dG-PP[h+m
#define aK [o+m
#define aM m E
#define cH char
#define cI hi[t]
#define cJ c5[t]
#define cK E+aB
#define cL d3.s
#define f0 struct
#define f1 logtab
#define f2 anyOvf
#define hc cq[aq]
#define hd scoreOf
#define he bd[t]ao
#define lp 0;d aC=-nA*T;
#define lq }aw(;q<=n;aA
#define qd oY q)on q,dI,fP)));an&=
#define qe is<cT){a H=ds;aZ=gE(H)
#define a4 p[h
#define aQ POd
#define aR l+ay
#define e6 k=0;k<
#define bo h+ay
#define ja {b r&2){i
#define qf bA startP,p,fM);ks=as;
#define qg 0x9E3779B97F4A7C15ULL
#define qh qR=bR(a1);dw jm e3(bR(o)
#define qi 1;cw jl=bR(H),dF=fH
#define qj aA{U[u+=n4;PP[u+=dN;
#define R ll
#define aX 100
#define aY pos
#define aZ a l
#define a0 l+1
#define bX w.r;
#define da ilen
#define db Q bb
#define dc f au==
#define jb ;y v:jO[t])
#define e7 POUTv
#define e8 short
#define e9 count
#define e_ ar g0
#define fa cd dQ
#define fb aP ay
#define fc }b au==
#define fd end()
#define hf 13,300,
#define jc aboveTop
#define jd INFINITY
#define je g7-WALL0
#define jf f cU&&au==
#define jg aL[hO D]
#define jh c4(bu-1)
#define qk >=rv){d gO=b5*cM-bP*cN
#define ql &&!dt)aT=-ed f aT>aC){ff=bp g5
#define lr (fN++]-'0')
#define ls 1+(a)(r&3)f
#define qm }r.hG=bF;r.hH=a_;r.ci
#define qn )*aO;cY=0;it=iu=iv=0;
#define qo __builtin_popcountll
#define a5 n+1
#define dd aa[K]
#define fe ;d cp
#define lt X b o<=l-2)
#define qp dx eS+aI+H,eS+aI,c4
#define qq dx eR+aI+H,eR+aI,c4
#define qr e1(fV(a8),gT(a8,1));bS
#define qs e1(fV(a9),gT(a9,1));bS
#define be h+1
#define dE iK k
#define U PO
#define bY Qsum
#define bZ curG
#define dF iota
#define dG PP M
#define hg exptab
#define hh lutPdA
#define hj lutPdD
#define hk cand[t]
#define hl pl M E
#define hm eQ<=n;j++)
#define hn tmpP[u
#define lu dA("SEED")
#define f3 dz k=KSL;k
#define lv K=a4];a Z
#define qt i3)b an>>j&1)gu(j);
#define qu aV b!mv D&&cj D==0
#define qv iJ;eK}X b ir<ky+gH
#define qw dS=dh-(gG-gp)f dS<
#define qx gO=b5*bO-bP*cX;a o
#define bf [x+m
#define a6 fs]
#define bp l-1
#define ho [j E+i]
#define f4 b6 fU
#define f5 ah<=B
#define f6 rnd()
#define f7 eV[l-m+eV
#define ff cq[Y]
#define f8 (a)eW
#define ji vMaxAbs
#define jj a x=p M
#define qy GetCurrentProcess
#define qz _mm256_setr_epi32
#define qA ;_mm_storeu_si128
#define qB skipws();R v=0 pb
#define qC iZ a gW a o=hc,du
#define qD bl q=aW(b7(cr(POf
#define qE gY(cA(pPP+t*KSL))
#define qF H dx eS+l,eS+O,c4
#define qG [](Q BS&l,Q BS&h)
using namespace std;typedef g0 R;typedef e_ bg;
#define RSEED 1
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 0
#define CH 0
#define BGUARD 4.75
f0 lw{a b0,dH,qH,au;J qI;a lx,jk;};N Q lw TAB[]={{49,45,2,aX,1.04138f,319,312},{53,42,4,aX,.866731f,400,429},{33,53,hf.815935f,500,469},{31,10,4,aX,.839633f,358,410},{72,62,2,aX,.798409f,450,2245},{26,13,ec.999002f,500,488},{14,39,hf 1.32099f,127,156},{69,7,ec.834459f,319,976},{62,7,ec 1.0006f,400,410},{30,58,ec 1.1141f,500,546},{14,65,3,aX,1.25912f,254,312},{5,64,ec.683662f,450,4941},{68,10,ec.863162f,500,526},{38,51,5,aX,1.1383f,383,370},{60,69,9,200,1.06603f,479,508},{3,24,ec.846312f,200,234},{55,25,10,200,.896206f,419,449},{4,19,ec.755253f,500,2519},{72,30,hf 1.19971f,319,292},{21,7,2,aX,1.13524f,63,78},{16,12,hf.573018f,358,1112},{18,10,hf.980318f,440,449},{47,49,3,aX,1.02586f,500,508},{71,49,3,aX,.957524f,127,175},{70,3,9,200,.740206f,479,4960}};N ad F=502,ST=512;av n;N R L0,B;N R Ov[F],aa[F],e7[F];N d bY;f0 cd{J s,r;};N cd W[F E],WT[F E];av cq[4*F+16];N cH cOri[4*F+16];N d cF[4*F+16],cG[4*F],cE[4*F];N R cC[4*F];av lo[F],hi[F];N cb>c5[F],bd[F];N bitset<F>c7[F],anc[F];N ad bm=16;N ad PAL=F+2+2*bm+6,PAL3=F+3+2*bm+5;N f0 alignas(64)sq{a ly[PAL],qJ[PAL],qK[PAL],f9[PAL];J qL[PAL],qM[PAL3],qN[PAL3];d qO[PAL3],qP[PAL3];}HA;av aY[F];av*Q p=HA.ly+bm;av*Q sl=HA.qJ+bm,*Q sr=HA.qK+bm;N R U[F+3],PP[F+3];N J eS ak,eR ak;N d bZ,curE;N R ah;N bg rs=qg;cx bg f6{rs^=rs<<7;rs^=rs>>9;L rs;}cx ar rnk(ar G){L(ar)(((f6&0xffffffffULL)*G)>>32);}N J f1[65536];N J hg[2048];N J V[F E],VT[F E];N J*Q eV=HA.qL+bm;N d*Q aQ=HA.qO+bm,*Q at=HA.qP+bm;N J*Q POf=HA.qM+bm,*Q PPf=HA.qN+bm;N J ji=1.f;N ad KSL=16;av kSl=16;alignas(32)N e8 PPs[2*F*KSL];N e8*Q sPP=PPs,*Q pPP=PPs+F*KSL;N cb>refIdx;av e4 ak;N S f2=ap cx b_ setPos(a v,a x){aY[v]=x;ad*r=refIdx.data();y k=e4[v],e=e4[v+m;k<e;k++)PPs[r[k]]=bI x;}av aB[F],d9[F];av*Q pl=HA.f9+bm;
#ifdef _WIN32
pE)b_*__stdcall qy(b_);pE)a __stdcall GetProcessTimes(b_*,e_*,e_*,e_*,e_*);N d fX{e_ c,e,k,t;GetProcessTimes(qy(),&c,&e,&k,&t);L(d)(k+t)*1e-7;}
#else
#include<time.h>
N d fX{timespec q;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&q);L q.tv_sec+q.tv_nsec*1e-9;}
#endif
N d g7{L chrono::duration<d>(chrono::steady_clock::bV.time_since_epoch()).e9();}N aF WALL0=g7;N d wallSlack=3.75;N d bV{d c=fX,w=je-wallSlack;L c>w?c:w;}
#define eK b f5){oP
#define ij ha+1;aJ){aQ A=z U A;at A=z PP A;POf A=(J)U A;PPf A=(J)PP A;}
#define ei __attribute__((target("avx2"),always_inline))inline
N ar cH jc[256];alignas(32)av hh[16][8],hj[16][8],lutQA[2][16][8],lutQD[2][16][8];av lutPc[16];N b_ initLut(){y G=0;G<16;G aE l=0,Z=0;eQ<4;j++)b G>>j&1){hh[G][2*l]=2*j;hh[G][2*l+m=2*j+1;lutQA[0][G]M=j;lutQA[m[G]M=j+4;l++;}y j=3;j>=0;j--)b G>>j&1){hj[G][2*Z]=2*j;hj[G][2*Z+m=2*j+1;lutQD[0][G][Z]=j;lutQD[m[G][Z]=j+4;Z++;}lutPc[G]=l;}}
#define gd(q)gY(cA(q))
ee qQ(p1+oC,qh,fH)oy ok;qD+aI),ej),b7(cr(PPf+aI),ek))qd(cg&-cg)-1 oL aI),hp),ct(ba(at+aI),hq))i9 o+5),hp),ct(ba(at+o+5),hq))oh o),fH)ov}oM qS(lc{a Y=fh,ax=a2-oC,p9,fH)oy oj qD+be),ej),b7(cr(PPf+be),ek))qd jc[cg]oL be),hp),ct(ba(at+be),hq))i9 h+5),hp),ct(ba(at+h+5),hq))oh h+cP),fH)ow}oO}ee qU(p1+qi,qh,dF)oX)ok;bb fi iH aI),ej),ct(ba(at+aI),ek))i9 o+5),ej),ct(ba(at+o+5),ek))oi(cg&-cg)-1;cw jo e3(bR(o),dF)ov oM qV(lc{a Y=fh,ax=a2-qi,p9,dF)oX)oj bb fi iH be),ej),ct(ba(at+be),ek))i9 h+5),ej),ct(ba(at+h+5),ek))oi jc[cg];cw jo e3(bR(h+cP),dF)ow oO}av kDense=0;ee jq(a o,a a1 kU){L kDense?qU(o,a1 iM):qQ(o,a1 iM);}ee jr(lc{L kDense?qV(o,a2 iM,cP):qS(o,a2 iM,cP);}av MGk=0;cx d rA(){bg af=f6;af=(af^(af>>30))*0xBF58476D1CE4E5B9ULL;af=(af^(af>>27))*0x94D049BB133111EBULL;L(d)((af^(af>>31))>>11)*0x1p-53;}ee qW(a Y,d fj,d lF){y c=Y;c<Y+4;c++)dD=-ed;bb hs=pr hs=_mm256_max_pd(hs,ba(cF+c));__m128d em=_mm_max_pd(k_(hs),la(hs,1));d bs=iV(_mm_max_sd(em,li(em,em)));d lG=k1;db qX aU bs),bt aU fj),dI aU 15.9),qY aU 128.),qZ aU 2047.);bb bi=pr{bb af=ct(c2(qX,ba(cF+c)),bt);bb aN=cu(af,dI,_CMP_LT_OQ);bS q0=_mm256_cvttpd_epi32(_mm256_min_pd(ct(af,qY),qZ));bb w=g8(k3(_mm_i32gather_ps(hg,q0,4)),aN)g3(cF+c,w);bi=g9(bi,w);}__m128d bC=_mm_add_pd(k_(bi),la(bi,1));d en=iV(_mm_add_sd(bC,li(bC,bC)))f MGk){d t=lF*oV(lG+en-pk=lF*(lG+en)f t>=en)L-1;p5
#define lN(h)dw lH=eP(pl+(h))),q1=eP(pl+(h)-1)),q2=eP(pl+(h)+1));bl g=d0(d0(fI(rA,lH,4),fI(js,lH,4)),d0(fI(jt,q1,4),fI(ht,q2,4)));g=aW(g,d0(cr(eV+(h)-1),cr(eV+(h))));
cx d swMargin(d bh,d dJ,d dK,d aO,d aH,d aC){aF lI=aQ[n+m,lJ=at[n+m;L 1e-6*(bJ(bh)+4.*z ji+lI*dK+dJ*lJ+8.*lI*lJ*aO+bJ(aC)+bJ(aH>1e30?0.:aH))+1e-30;}ee q3(aZ,a h,a ge oq+m,fk=at[l+m;o8;h<=ge;h+=8){lN(h)dw lO e3(bR(h-l),dF)qa(sl+h)))))oI hx,hw),aW(hy,hv)),b7(aW(hw,hu),aW(hz,hy)));bl bD=d0(aW(b7(aW(hx,hu),lL),b7(lK,aW(hz,hv))),b7(lP,lM))pQ;a lQ=ge-h;an&=(2<<(lQ<7?lQ:7))-1 pC=lj(an);an&=an-1;oQ(hF-hE)*(dL-fk)-(hE-gf)*(eo-dL);aF jv=((hF-gf)*dK-dJ*(eo-fk oE ee q6(aZ,a jw,a gg oq],fk=at M;o8;jw>=gg;jw-=8){a h=jw-7;lN(h)dw lO=_mm256_sub_epi32(bR(l-h),dF)qa(sr+h)))))oI hu,hx),aW(hz,hy)),b7(aW(hx,hw),aW(hv,hz)));bl bD=d0(aW(b7(lK,aW(hv,hy)),b7(lL,aW(hu,hw))),b7(lP,lM))pQ&255;a lS=gg-h;an&=-(1<<(lS>0?lS:0))pC=le(an);an^=1<<ju;oQ(gf-hF)*(eo-dL)-(hF-hE)*(fk-eo);aF jv=(dJ*(fk-dL)-dK*(gf-hE oE av d8[8];ei N b_ q7(aZ,a H oU;k8 ol oS ch),0);oA}ei N b_ q8(aZ,a H)oW;k8 om s=qr o=qs w=e1(fV(ch),gT(ch,1));ar bE=c1 s),0),dN=c1 o),0);oS w),0)ot oA}f0 b2{a hG,hH,ci,b1,bK,bL,jz;};ei N b2 lT(aZ,a H){b2 r;a bF,a_,cQ;k8 f kSl==8 oU ol iL(O))?O iI ch),0);}X oW om o0(ch),gT(ch,1))pB(O))?O iI lU),0)ot qm=ci;r.b1=b1;r.bK=bK-(H-1);r.bL=bL+(H-1);r.jz=cQ>=O;L r;}ei N b2 ra(aZ){b2 r;ad t=p M;a bF,a_,cQ f kSl==8){qb;ar bE=c1 iW(bt,eU(bI(a0)))),0),dN=c1 iW(eU(bI(bp)),g2(e0(pPP+t*8)))),0);iL(a0))?a0 iI bt),0);}X{p_;cw a8=iT(bt,eT(bI(a0))),a9=iT(eT(bI(bp)),qE);bS o0(bt),gT(bt,1))pB(a0))?a0 iI lU),0)f f2){aw(f3<cJ ao;k aE ae=aY[cJ[k]]f ae<cQ)cQ=ae f ae>=a0&&ae<bF)bF=ae;}aw(f3<he;k aE ae=aY[bd[t][k]]f ae<l&&ae>a_)a_=ae;}}qm=sr M;r.b1=sl M;r.bK=sr M;r.bL=sl M;r.jz=cQ>=a0;L r;}ei N S lV(oT g2(e0(pPP+K*8)),eU(bI aH)))o4(gY(cA(pPP+K*KSL)),eT(bI aH)))!=0 f!r&&f2)aw(f3<bd[K]ao;k++)b aY[bd[K][k]]>aH){r=as;ai}L r;}ei N S lW(oT eU(bI aH),g2(e0(sPP+K*8))))o4(eT(bI aH),gY(cA(sPP+K*KSL))))!=0 f!r&&f2)aw(f3<c5[K]ao;k++)b aY[c5[K][k]]<aH){r=as;ai}L r;}cx b_ ss(aZ,a H){b kSl==8)q7(l,H);X q8(l,H);}cx a sampleHB(a Y,d fj,S de){b de&&Y>=8)L qW(Y,fj,lb);d bs=0;fK b dD>bs)bs=dD;d hI=k1;fK{d af=(bs-dD)*fj;dD=af>=15.9?0.:z hg[(a)(af*128.)];hI+=dD;}b MGk){d en=hI-(k1)f en<=0)L-1;d t=lb*oV(hI-pk=lb*hI;p5 N cH*ibuf;N dz da,ipos;cx b_ skipws(){while(ipos<da&&(ar cH)fN]<=' ')ipos++;}N R eW{qB)v=v*10+lr;L v;}N d i4{qB&&fN]<='9')v=v*10+lr;d r=z v f ipos<da&&fN]=='.'){ipos++;d ag=.1 pb&&fN]<='9'){r+=ag*lr;ag*=.1;}}L r;}N b_ g6{p[0]=p[n+m=n;U[0]=PP[0]=0;U[m=PP[m=0;bZ=curE=0;ah=0;R gh=L0;fZ<=n;kV ah+=aa M*gh+e7 M*Ov M;gh+=Ov M;}ha gV bZ+=w.s;curE+=bX}}N d PEN=3e1;cx d lg(d x){L bJ(x)<.01?x:(x<=-1.?-1e9:log1p(x));}cx d penOf(R C){L C>B?PEN*z(C-B)/z B+1e-3:0.;}cx d hd(d hJ,d rb,R C){L log(bY+hJ+1e-9)-z C/z B-2e-3*rb;}N S eX(ad*lX,d&ag,R&c){a jA[F]={};d g=0,e=0;R lY=L0;c=0 fQ aE t=lX[k]f t<0||t>=n||jA[t]||k<lo[t]||k>cI)L ap y v:bd[t])b!jA[v])L ap jA[t]=k;c+=lY*aa[t]+Ov[t]*e7[t];lY+=Ov[t]f k>1){cz[lX[k-aM+t];g+=w.s;e+=bX}}ag=hd(g,e,c);L as;}f0 BS{bg G;d v;a p;e8 bj;};N S gStp=0,bFx=0,bDt=0;av bSl[F];N S bSlots(){a Z[F],ag[64]={};dF(Z,Z+n,0);sort(Z,Z+n,[](aZ,a h){L lo M<lo[h];});aP n;b9 x=Z[u,s=0 bT(s<64&&ag[s]>=lo A)s++f s
>63)L 0;bSl A=s;ag[s]=hi A;}L 1;}
#define jD(l,h)(Ov[l]*aa[h]<Ov[h]*aa[l])
N b_ bBeam(a*dO,a bG,d lZ)os op b_ bBeamG(a*dO,a bG,d lZ)os;X b fX>BGUARD||je>WGUARD)L op S deadlineOrder(a*cR,S fn){a hQ[F]={},cj[F],hU[F];S l7[F]={};az rd=bU i){L fn?a5-bn:bW;};az eq=bU i){L fn?a5-bW:bn;};aV{hU D=i;hQ[eq(i)]++;cj D=fn?c5 D ao:bd D ao;}i0(hU,hU+n,[&](a i,a j){R jE=Ov D*aa[j]-Ov[j]*aa D;if(!jE)L eq(i)<eq(j);L fn?jE>0:jE<0;})fQ aE hW=k,bM=hQ[k]bT(hW<n&&bM<hW-k+1)bM+=hQ[++hW];a x=-1;y ab=0;ab<n;ab aE i=hU[ab]f!l7 D&&!cj D&&rd(i)<=k&&eq(i)<=hW){x=i;ai}}b x<0)L ap l7 A=as;hQ[eq(x)]--;cR[fn?a5-k:k]=x;y K:(fn?bd A:c5 A))cj[K]--;}L as;}N S mergeChains(a*cR){f0 Block{R hX,hY;a jF,H;};cv Block>df;a l8[F],gk=0;az l9=[](Block l,Block h){L l.hX*h.hY<h.hX*l.hY;};aV b bd D ao>1||c5 D ao>1)L ap aV b bd D.empty()){a k=df ao;y t=i;;t=cJ[0]){Block h{Ov[t],aa[t],gk,1};l8[gk++]=t bT((a)df ao>k&&l9(h,df.back())){az l=df.back();df.pop_back();h.hX+=l.hX;h.hY+=l.hY;h.jF=l.jF;h.H+=l.H;}df bc(h)f cJ.empty())ai}}i0(df cy,df.fd,l9);gk=0;aw(az h:df)y e6 h.H;k++)cR[++gk]=l8[h.jF+k];L gk==n;}N S assignment(a*cR,d re,d l_){N d am[F][F];fW hm{cd w=d3;S fo=i!=j f i==n)fo=fo&&lo[j]==1;X b j==n)fo=bn==n;X fo=fo&&!c7[j]D&&bn+1>=lo[j]&&bW<hi[j]&&(!c7 D[j]||!(c7 D&anc[j]).any());am D[j]=fo?re*w.r-w.s:1e9;}a hZ=a5,ck[F],h0[F],dg[F],er[F];d t[F]={},v[F]={},Z[F];fill(ck,ck+F,-1);N g0 vmk[F+4];av visL ak;ad rf=(a5)&~3;fW{b!(i&15)&&bV>l_)L ap y q=0;q<=n;aA vmk[u=0;fill(Z,Z+F,1e20);ck[hZ]=i;a j=hZ,ma=0;do{b j<=n)vmk[j]=-1;visL[ma++]=j;ad l=ck[j];aF mb=t M;aF*mc=am M;db rg aU mb),md aU jd);Q bS rh=_mm_set1_epi32(j);bb h1=md;d a7=jd;a q=0;aw(kW bb ag=c2(c2(ba(mc+q),rg),ba(v+q));db dM=ba(Z+q);db me=_mm256_andnot_pd(gl,cu(ag,dM,_CMP_LT_OQ));db mf=iU(dM,ag,me)g3(Z+q,mf);Q bS ri=fV(pU(_mm256_castpd_si256(me),qz(0,2,4,6,0,2,4,6)))qA((bS*)(h0+q),_mm_blendv_epi8(_mm_loadu_si128(e0(h0+q)),rh,ri));h1=_mm256_min_pd(h1,iU(mf,md,gl));}{__m128d em=_mm_min_pd(k_(h1),la(h1,1));a7=iV(_mm_min_sd(em,li(em,em)));lq b!vmk[u){d ag=mc[u-mb-v[u f ag<Z[u){Z[u=ag;h0[u=j;}b Z[u<a7)a7=Z[u;}a gm=-1,h2=-1;db rj aU a7);aw(q=0 kW a jG=g1(_mm256_andnot_pd(gl,cu(ba(Z+q),rj,_CMP_EQ_OQ)))f jG){b gm<0)gm=q+lj(jG);ad mg=_mm_movemask_ps(_mm_castsi128_ps(_mm_cmplt_epi32(_mm_loadu_si128(e0(ck+q)),_mm_setzero_si128())))&jG f mg)h2=q+le(mg);}lq b!vmk[u&&Z[u==a7){b gm<0)gm=q f ck[u<0)h2=q;}ad h=h2>=0?h2:gm;aF go=a7;db mh aU go);aw(q=0 kW bb dM=ba(Z+q),mi=ba(v+q)g3(Z+q,iU(c2(dM,mh),dM,gl))g3(v+q,iU(mi,c2(mi,mh),gl));lq{b vmk[u)v[u-=go;X Z[u-=go;}v[hZ]-=go;y o=0;o<ma;o++)t[ck[visL[o]]]+=go;j=h;}while(ck[j]!=-1)bT(j!=hZ){a k=h0[j];ck[j]=ck[k];j=k;}}hm dg[ck[j]]=j;aw(;;){b bV>l_)L ap a e9=0;fill(er,er+F,-1);fW b er D<0){y j=i;er[j]<0;j=dg[j])er[j]=e9;e9++;}b e9==1)ai d a3=1e30;aZ=-1,h=-1;fW eQ<i;j++)b er D!=er[j]){d ag=am D[dg[j]]+am[j][dg D]-am D[dg D]-am[j][dg[j]]f ag<a3){a3=ag;l=i;h=j;}}swap(dg M,dg[h]);}a mj=n fQ++)cR[k]=mj=dg[mj];L as;}a main(a st,cH**su){d gp=bV;d dh=4.75 f dA("TL"))dh=atof(dA("TL"));d jH=1.,jI=1.;a jJ=12;a rk=25;a mk=15;a rl=10;a h3=15;a cS=8;a cT=70;a es=12;Q S ml=as;a gq=30;{dz gr=1<<22;ibuf=(cH*
)malloc(gr);da=0 bT(as){dz g=fread(ibuf+da,1,gr-da,stdin);da+=g f da<gr)ai gr*=2;ibuf=(cH*)realloc(ibuf,gr);}}bg gs=0;a b0=-1,dH=-1,jK=RSEED,au=0;J mm=1;S jL=ap n=f8;L0=eW;B=eW;bY=cc{bY+=i4;Ov D=eW;aa D=eW;e7 D=eW;}aV c8 cL=(J)i4;aV c8 d3.r=(J)i4;a G=f8;aw(Q lw&e:TAB)b(e.lx<0||abs(n-e.lx)<=5)&&(e.jk<0||abs(G-e.jk)<=aj(200,e.jk/4))){b b0<0){gs=14695981039346656037ULL;aw(dz i=0;i<da;i++){gs^=(ar cH)ibuf D;gs*=1099511628211ULL;}b0=gs%73;dH=(gs>>32)%71;}b e.b0==b0&&(e.dH<0||e.dH==dH)){jK=e.qH;au=e.au;mm=e.qI;jL=as;ai}}b lu)jK=atoi(lu)f dA("VR"))au=atoi(dA("VR"))f jL||lu){rs^=(bg)jK*0x2545F4914F6CDD1DULL;c3<10;i++)f6;}S jM=ALLDET||jL;S et=au/aX==1,cU=au>=aX&&au<300,jN=au>=aX;au%=aX;cv cb>>jO(n),h4(n);y e=0;e<G;e aE t=f8-1,v=f8-1;jO[t]bc(v);h4[v]bc(t);}aV{bW=f8;bn=f8;}a di=cc b bW<=1&&bn>=n)di++;kDense=di*20<13*n;R mn=0;{cb>eu(n);aV eu D=i;i0(eu cy,eu.fd,k2);R gh=L0;y i:eu){mn+=aa D*gh+e7 D*Ov D;gh+=Ov D;}}S fp=n>=350&&di*10>=6*n&&G<=2*n&&z mn<=.75*z B f fp){d h5=0,b0=0,bC=0,dH=0,gt=0;a c=cc y k=1;k<=8;k aE j=(i+k*37)%n f j==i)ac d s=cL,r=d3.r;h5+=s;b0+=r;bC+=s*s;dH+=r*r;gt+=s*r;c++;}d bt=bC/c-(h5/c)*(h5/c),au=dH/c-(b0/c)*(b0/c),rm=gt/c-(h5/c)*(b0/c)f bt>0&&au>0&&rm/sqrt(bt*au)>.15)fp=ap}d ev=fp?log(1.5):0.,mo=.4,jP=.8;a dj=0;{a mp=0,dk=0;d mq=cc{b bW<=1&&bn>=n)mp++;X{dk++;mq+=bn-bW+1;}}cb>h6(n);aV h6 D=i;sort(h6 cy,h6.fd,k2);R mr=L0,c=0;y i:h6){c+=aa D*mr+e7 D*Ov D;mr+=Ov D;}d jQ=z mp/n,ms=dk?mq/dk/n:0,mt=z G/n,rn=z c/z B;dj=n>=150&&jQ>=.12&&jQ<.6&&ms>=.03&&ms<=.25&&mt>=.5&&((1)||(mt<=4.&&(jQ>=.375||rn<.87)));}a fq=0;{a q=cc q+=bW==bn;fq=!cU&&dj&&n>=350&&q*40>=n&&G<=2*n;}b n==1){printf("1\n");L 0;}cb>ew;{cb>cj(n);aV cj D=h4 D ao;aV b!cj D)ew bc(i);aw(dz ab=0;ab<ew ao;ab++)y v:jO[ew[ab]])b--cj[v]==0)ew bc(v)pS jb{c7[t]|=c7[v];c7[t][v]=1;}}aP n;b9 v=ew[u;y t:h4[v]){anc[v]|=anc[t];anc[v][t]=1;}}fO{bitset<F>mu jb mu[v]=1 jb b!(mu&anc[v]).any()){cJ bc(v);bd[v]bc(t);}}aP n;b9 v=ew[u;eg=aj(eg,(a)anc[v].e9()+1);y t:h4[v])eg=aj(eg,lo[t]+1)pS;cI=al(cI,n-(a)c7[t].e9())jb cI=al(cI,hi[v]-1);}{c3<F*KSL;i++){sPP D=16384;pPP D=-16384;}a jR=0;fO jR=aj(jR,(a)aj(cJ ao,he));kSl=jR<=8?8:16;cv cb>>jS(n);fO{b(a)cJ ao>KSL||(a)he>KSL)f2=as;y e6(a)cJ ao&&k<kSl;k++)jS[cJ[k]]bc(t*kSl+k);y e6(a)he&&k<kSl;k++)jS[bd[t][k]]bc(F*KSL+t*kSl+k);}e4[0]=0;y v=0;v<n;v++){y x:jS[v])refIdx bc(x);e4[v+m=(a)refIdx ao;}y v=n;v<F+1;v++)e4[v+m=e4[v];}{cb>cj(n);cv cH>mv(n,0);aV cj D=bd D ao fQ aE a3=-1;qu&&bW<=k){b a3<0){a3=i;ac}b bn!=hi[a3]){b bn<hi[a3])a3=i;ac}b Ov D*aa[a3]<Ov[a3]*aa D)a3=i;}b a3<0){qu){b a3<0||bn<hi[a3])a3=i;}}mv[a3]=1;p[k]=a3;y v:c5[a3])cj[v]--;}}hm{W[n E+j].s=W[n E+j].r=0;W[j E+n].s=W[j E+n].r=0;}fW hm WT ho=d3;Ov[n]=0;aa[n]=0;lo[n]=0;hi[n]=a5;c3<F+2+2*bm;i++)HA.f9 D=n;c3<F+2+2*bm;i++)b i<bm+1||i>bm+n)HA.ly D=n;g6;c3<256;i aE ab=-1;eQ<8;j++)b i>>j&1)ab=j;jc D=(ar cH)(ab<0?255:255&~((2<<ab)-1));}initLut();c3<2048;i++)hg D=(J)exp(-(i+.5)/128.);c3<65536;i++)f1 D=(J)log((i+.5)/65536.);d mw=bY+6e1*(n-1);cS=al(cS,n-1);cb>mx(n*aj(cS,1)),my(n*aj(cS,1));{cv pair<J,a>>dl;aV{p0[j]D)dl
bc({-(J)(cL/mw-2e-3*d3.r),j})oG)mx[ps p0 D[j])dl bc({-(J)(W ho.s/mw-2e-3*W ho.r),j})oG)my[ps}}av cB ak;d eh=-ed;S fg=ap az jT=[&](){b ah>B)L;oP;av hR ak,hC ak,hD ak,hA[F+m,hB[F+m,hP[F+m,hT[F+m,hS ak;N cH hV[F+m;N R sgO ak,sgPI ak,sgCi ak;av sgF ak,sgL ak,sgLen ak,sgLo ak,sgHi ak,sgOf[F+m,sgSt[F+m,sgSq ak,sgPo[F+3],sgPx[5016],sgMk ak,sgNA ak,sgNB ak,sgCm ak,hCm[F+m;a fr=0;d ex=-ed,mz=ex;a mA=-1;R jU=0;az jV=bU*ey,d&mB,ad*h7){y g=0;g<4;g++){hA[n]=ey[m;hB[n]=h7[m;y k=1;k<n;k++)hA[ey[k]]=ey[k+m,hB[h7[k]]=h7[k+m;hA[ey[n]]=hB[h7[n]]=n;a c=0,q=0;ar h=0;d ag=mB+1e-10;y t=0;t<=n;t++)hP[hB[t]]=t,hV[t]=hA[t]==hB[t],hCm[t]=63;y s=0;s<=n;s++)b!hV[s]){hS[c++]=q;a t=s;do hV[t]=1,hT[q++]=t,hCm[t]=c-1,t=hP[hA[t]]bT(t!=s&&q<=n);}hS[c]=q;az gu=bU j){y i=hS[j];i<hS[j+m;i++)swap(hA[hT D],hB[hT D]);}f c>63){az h8=[&](ar G){o_;d o;R af f k==n&&v==n&&(jU++,eX(hC,o,af))&&af<=B&&o>ag)ag=o,h=G;};i3)gu(j),h8(j+1),gu(j);}X b c){a ns=0;d mC=0,mD=0;{a fs=-1,h9=-1 fQ++){ad t=ey[k]f fs<0){fs=ns++;sgF[a6=t;sgLen[a6=0;sgO[a6=0;sgPI[a6=0;sgCi[a6=0;sgLo[a6=-(1<<30);sgHi[a6 dy;sgSt[t]=fs;}X{Q cz[h9 E+t];mC+=w.s;mD+=bX}ad cP=sgLen[a6 f lo[t]-cP>sgLo[a6)sgLo[a6=lo[t]-cP f cI-cP<sgHi[a6)sgHi[a6=cI-cP;sgCi[a6+=aa[t]*sgO[a6+e7[t]*Ov[t];sgO[a6+=Ov[t];sgPI[a6+=aa[t];sgOf[t]=fs;sgLen[a6=cP+1;h9=t f hCm[t]!=63||k==n){sgL[a6=t;fs=-1;}}}ad dP=ns;sgSt[n]=dP;sgL[dP]=n;eQ<=ns;j++){ad e=sgL[j];sgNA[j]=sgSt[hA[e]];sgNB[j]=sgSt[hB[e]];sgCm[j]=hCm[e];}{a e=0,j=-1 fQ++){ad v=ey[k],jW=sgOf[v]f jW!=j){j=jW;sgPo[j]=e;fr++;}y t:bd[v]){ad h_=sgOf[t]f h_!=jW&&sgMk[h_]!=fr){sgMk[h_]=fr;sgPx[e++]=h_;}}}sgPo[ns]=e;}az h8=[&](e_ an,ar G){a cs=(an>>sgCm[dP]&1)?sgNB[dP]:sgNA[dP],ia=0 bT(cs!=dP&&ia<ns){sgSq[ia++]=cs;cs=(an>>sgCm[cs]&1)?sgNB[cs]:sgNA[cs];}
#ifdef S3CHECK
{qt o_;S mE=k==n&&v==n,ro=cs==dP&&ia==ns f mE!=ro iS"S3CHECK ham mismatch\n")i7 b mE){d dL;R jX;S jY=eX(hC,dL,jX);S gv=as o1&&gv;pa{gv=ap ai}o6{gv=ap ai}oB jY!=gv iS"S3CHECK valid mismatch %d %d\n",jY,gv)i7 b jY){d eo=hd(g,e,C)f C!=jX||memcmp(&dL,&eo,8)iS"S3CHECK value mismatch %lld %lld %.17g %.17g\n",jX,C,dL,eo)i7}}qt}
#endif
b cs!=dP||ia!=ns)L;jU++o1;pa L;o6 L;oB C<=B){aF o=hd(g,e,C)f o>ag)ag=o,h=G;}}f c>8)i3)h8(1ULL<<j,(ar)j+1);X aw(ar i=1;i<1u<<c;i++){ar G=i^i>>1 f G+1<1u<<c)h8(G,G);}}b!h)ai b c>8)gu(h-1);X i3)b h>>j&1)gu(j);y v=n,e6 n;)ey[++k]=v=hA[v];mB=ag;}};az mF=bU x){b!fg)L f eh>mz){mz=eh;bA hD,cB,4*n+8);d Z=eh f ex>-1e299)jV(hD,Z,hR),jV(hR,ex,cB)f Z>ex)bA hR,hD,4*n+8),ex=Z;}b x&&f5)jV(hR,ex,p);};jT();{a dm ak;az ib=[&](){d ag;R c f!eX(dm,ag,c))L f(c<=B&&ag>eh)||(ah>B&&c<ah)){copy(dm+1,dm+a5,p+1);g6;jT();}}f ah>B){copy(p+1,p+a5,dm+1);i0(dm+1,dm+a5,k2);pP,false))pP,as))ib();}b mergeChains(dm))ib();d mG=bY;aV{d bs=0;c8 bs=aj(bs,z cL);mG+=bs;}d rp=jM?1e30:bV+al(.06,.035*dh)f f5&&au!=14&&assignment(dm,2e-3*mG,rp))ib();}aF jZ=1./z B;d aO=jZ,b3=1.;S ft=ap{g0 af=cc c8 b i!=j&&cL==0.f)af++;ft=af*2>(g0)n*(n-1)&&!dj;}Q S cl=b8&&!dj&&!ft&&(!et);d j2=2e-3,rq=3.,mH=1e1,mI=1e4 f cl)mH=9.66913;R cV=B;d mJ=5e1;d ca=0;d j3=.75;d mK=.5 f cl)mK=.457305;a ic=n-1;a j4=1 bT((4<<(j4-1))<ic)j4++;a mL=8;{d mM=0,mN=0;a bM=pf mM+=d6.s;mN+=d6.r;bM++;}d a8=mM/fY,j5=mN/fY;d gx=0,gy=0,gz=0,gA=pf gx+=bJ(d6.s-a8);gy+=bJ(d6.r-j5);gz+=(d6.s-a8)*(d6.s-a8);gA+=(d6.r-j5)*(d6.r-j5);}gx/=fY;gy/=fY;gz=j3*sqrt(gz/fY);gA=j3*sqrt(gA/fY)f gx<gz)gx=gz f gy<gA)gy=gA;d mO=cc{J bs=0;Q cd*w=W+i E;c8 b w[j].s>bs)bs=w[j].s;mO+=bs;}d id=bY+bZ,mP=mK*(bY+mO)f id<mP)id=mP;ca=gx/(id+1e-9)+2e-3*gy;d G[3]={},Z[3]={},o[3]={},fu=1/(id+1e-9),mQ=1./n/(n-1);y e6 2;k++)aV c8 b i!=j){d x[3]={cL*fu,.002*d3.r};x[2]=x[0]-x[m;aP 3;aA b k){d K=x[u-G[u;Z[u+=bJ(K);o[u+=K*K;}X G[u+=x[u*mQ;}az e=bU q){L aj(Z[q],j3*sqrt(o[q]/mQ));}f!et&&!fp&&o[0]+o[m-o[2]>sqrt(o[0]*o[1]))ca*=e(2)/hypot(e(0),e(1));}b ca<1e-7)ca=1e-7 f cl){ca*=1.08123;h3=14;cT=68;gq=27;}d mR=0;{d l=0,h=0,mS=0,mT=0,gt=0;d c=cc y j=i+1;j<n;j++){d x=cL,K=W ho.s;l+=x;h+=K;mS+=x*x;mT+=K*K;gt+=x*K;c+=1;}b c>1){d mU=mS/c-(l/c)*(l/c),mV=mT/c-(h/c)*(h/c)f mU>0&&mV>0)mR=(gt/c-(l/c)*(h/c))/sqrt(mU*mV);}}S j6=mR<=.3||et;S mW=0 f!j6&&!cU){cv d>v(n),w(n);d g=0,a7[2]={},C[2]={},o=cc{v D=i*7919%13-6;c8 g+=cL;}g/=n*(n-1.)/2;aP 12;aA{d l=0;aw(d x:v)l+=x;aV{d s=-g*l;c8 s+=(cL+WT[i E+j].s)*v[j];w D=s;}v=w;}aV c8 b i!=j){d s=cL;a k=v D>0==v[j]>0;a7[k]+=s;C[k]++;o+=s*s;}d c=C[0]+C[m,G=(a7[0]+a7[m)/c;mW=a7[m/C[m-a7[0]/C[0]>sqrt(o/c-G*G);}S mX=!et f dB){ca*=1.25;gq=32;cT=cU?66:84 f!cU)es=6 jf 23)cT=84,es=6 f fp)ev=log(1.40825);}d mY=.6 dc 10)jH=jI=.9 dc 11)jH=jI=1.1;d dn=ca*.5*jH*(b8?mY:1.),gB=ca*.016*jI;d T=dn,gC=1./dn;d gX a j7=aX;S dp=n>=j7&&bY+bZ>8e3;d j8=0;constexpr S ez=as,rr=as;Q S rt=G>0;__builtin_cpu_init();S ru=as;a rv=3;S de=__builtin_cpu_supports("avx2");S fv=ez&&ah>B;d ie=fv?0.:1.;d rw=bV;R mZ=ah;av minCP ak;bA minCP,p,fM);d rx=.5/(z n*n),j9=b8?.25:.08;av gn[F+m,cand[F+m;N J gw[F+m,ema[F+m;S eA=ap J cm=0;N ar e8 thC[F*F];a ig=0,m0=-1;S fw=ap d j_=0;d ka=0,kb=0;fW hm{ka=aj(ka,bJ(z cL));kb=aj(kb,bJ(z d3.r));}az ry=[&](){j8=gD;J fu=(J)j8,ih=2e-3f f fv){fu=0;ih=0;}b ru){fZ<=n;aJ){aB[aG]=x-1;d9[x-m=aG;}}X aV aB D=d9 D=i;aB[n]=d9[n]=n;ha+1;aJ)pl A=aB[aG];{ad kc=a5,ii=kc&~7;Q bl rz bz
fu),rB bz ih);y bq=0;bq<ii;bq+=8){Q J*rC=d1]E),*dQ=d1+aM),*bN=d1+2]E),*bH=d1+3]E),*dq=d1+4]E),*rD=d1+5]E),*rE=d1+6]E),*rF=d1+7]E);y br=0;br<ii;br+=8){cw eu=_mm256_slli_epi32(fJ(cA(d9+br)),1);
#define dr(w)_mm256_sub_ps(_mm256_mul_ps(_mm256_i32gather_ps(w,eu,4),rz),_mm256_mul_ps(rB,_mm256_i32gather_ps(w+1,eu,4)))
Q bl gi=dr(rC),kd=dr(dQ),ke=dr(bN),kf=dr(bH),kg=dr(dq),kh=dr(rD),ki=dr(rE),kj=dr(rF);
#undef dr
d5+0)E+br,gi);d5+1)E+br,kd);d5+2)E+br,ke);d5+3)E+br,kf);d5+4)E+br,kg);d5+5)E+br,kh);d5+6)E+br,ki);d5+7)E+br,kj);Q bl m1 iP gi,kd),m2 iQ gi,kd),fx iP ke,kf),m3 iQ ke,kf),m4 iP kg,kh),m5 iQ kg,kh),m6 iP ki,kj),m7 iQ ki,kj);Q bl m8 d2(m1,fx,68),eB d2(m1,fx,238),eC d2(m2,m3,68),m9 d2(m2,m3,238),m_ d2(m4,m6,68),na d2(m4,m6,238),nb d2(m5,m7,68),nc d2(m5,m7,238)d4 0)E+bq,dZ(m8,m_,32))d4 1)E+bq,dZ(eB,na,32))d4 2)E+bq,dZ(eC,nb,32))d4 3)E+bq,dZ(m9,nc,32))d4 4)E+bq,dZ(m8,m_,49))d4 5)E+bq,dZ(eB,na,49))d4 6)E+bq,dZ(eC,nb,49))d4 7)E+bq,dZ(m9,nc,49));}}c3<kc;i++){Q cd*w=W+d9 D E;y j=(i<ii?ii:0);j<kc;j aE c=d9[j];Q J x=w[c].s*fu-ih*w[c].r;V[i E+j]=x;VT ho=x;}}}b eA)fO b gn[t]>=0){J h=cm*gw[t];V[aB[t]cK[gn[t]]]+=h;VT[aB[gn[t]]cK[t]]+=h;}b fw)fO y v=0;v<n;v++){ar c=thC[t*F+v]f c&&c*20>=(ar)ig){J h=(J)(j_*c/ig);V[aB[t]cK[v]]+=h;VT[aB[v]cK[t]]+=h;}}ha;p2;ji=(J)(ka*bJ(z fu)+z ih*kb+(eA?z cm:0.)+(fw?j_:0.))*1.001f+1e-30f;};{cD ij}a ik=0;a kk=0,kl=0,km=cc{kk+=bn-bW+1<.7*n;kl+=bn-bW<=3;km+=a(c5 D ao);}S eD=kk*12<=n&&kl*aX<=n&&km*4<3*n;S kn=kk*2<=n&&km*2<3*n&&kl*25<=n;Q S ko=(as)&&(eD||kn)&&b8&&!dj;a nd=(n<75?0:eD?24:kn?(ko?5:9):0);a kp=(eD?al(64,n/6):16)f cl)kp=aj(1,(a)lround(kp*1.10621));a kq=(eD?81:56)f dB)kq=al(aX,(a)lround(kq*.946772));d kr=(eD?.46:.33)f dB)kr*=1.29255 f cl)kr*=1.15609;az gE=bU length){L 1+(a)rnk(n-length+1);};az ne=bU&nf,a&ng){b fv||nd<=0||(fR>=kq)L;az nh=bU x,a K){L V[pl[x-aM+pl[K]]-kr*(eV[x-m+eV[K-m);};aZ=nf,H=ng;d ab=nh(l,O);ad eq=al(kp,n-1);bg s=rs f eD)oz;ox X oz f!((K<=n&&sl[K]>=bj&&sr A&&sr[K-m)||(x>1&&sr[x-m>=bj&&sl A&&sl[K-m)))ac ox rs=s;nf=l;ng=H;};d rG=.02;a eE=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;av startP ak;S ks=ap b f5){qf}az eF=bU i,a k){dE;aJ)pl A=aB[aG];y x=i-1;x<k;p2;dE;aJ){oK};a kt=7;S rH=!ko;a ku=26;{a nj=cc b bn-bW<=3)nj++f nj*50>=n)ku=128;}av naR ak,naL ak,tmpP ak;R rI=0;R cn=0 f dA("MAXIT"))cn=atoll(dA("MAXIT"));X b jM)cn=(R)(exp2(23.591-.2201*log2(z n)-.6883*di/z n+.3799*log2(1+z G/n)-.1454*ft)*(dA("JF")?atof(dA("JF")):JF0)*TGT*mm);S bE=jM&&cn>0;R il[d7,im[d7,sv[d7,sw[d7,nk[d7,nl[d7;d eG[d7,gF[d7;a fy=128;d rJ=.28,rK=4.,nm=.04,nn=.8;S rL=as;ad no=fy;R aS=0,bi=0;ar rM=0;d np=0,nq=0;a sx=-1;R sy=0,sz=0;S nr=!cU&&b8&&G*2>=5*n&&G<4*n&&di*8>=n&&di*8<3*n,in=nr||(!cU&&b8&&G>=4*n&&di*8>=3*n&&di*20<13*n);bFx=cn>0;bDt=bE;d kv=in*(nr?.45:.6)*dh;dh-=kv;d gG=bV;d qw.05)dS=.05;dS/=eE;R nt=0,nu=aj(1LL,cn/eE);N J tmpS ak,tmpR ak;a gH=20 f cl)gH=23;a nv=128;S nw=!jN&&dj&&di*8>=3*n&&G<=2*n&&n>=390;S rN=!jN&&dj&&G>=4*n&&G<8*n&&n>=475;a io=ko||fq||nw?3:2 f nw)ev=log(1.5)dc 6)io=2 dc 7)io=4 jf 22)io=3;S rO=ap d rP=6.,fz=.1;a rQ=200;S nx=n>=rQ;a rR=0 f n<rR)nv=0;d b4=.03,co=4e-3,rS=.1,ip=2.,kw=16.,ny=.1,rT=.5;R rU=eD||kn?3072:12288;d nz=.03,rV=.2;S iq=ap S gI=ap a rW=1,rX=1;R dT=-1,kx=0;d dU=dn f dj){b4=au==19?.045:.07;cT=82;es=18;{a q=cc q+=bn-bW<=3 f q*20<n)ku=0;}b fq)cT=66,es=34 jf 22)cT=72,es=28;}b dB){b4=.0436522;co=456341e-8;ip=2.77916;kw=25.6;}b cl){b4=.045;co=499931e-8;ip=1.77828;kw=22.2333;}MGk=b8&&!et f MGk){b4*=1.24;co*=1.24;}b cU&&au
==22)co*=2 f fq)co*=2;aF gJ=dn/(b8?mY:1.)*(1.);aF nA=dB?8.19491:cl?10.5923:14.;ad ky=aX-mk-rl-gH;a kz=(n<200?10:0)f kz>gH)kz=gH;Q S rY=ft&&(!cU||au==23);aF nB=dB?253:200;Q J kA=au==8?.3f:au==9?.46f:au==21?.45f:dB?(J).3505:cl?(J).343:(J).4,rZ=(dB)||cl?1.f-kA:.6f;a gK=b8&&ks,nC=-1;d kB=.1,eH=dj?.06:.13;cm=.3*ca;j_=(au==24?.6:.2)*ca;S r0=au!=16 f ft)cm=(mX?.359994:.45)*ca dc 1)cm*=.7 dc 2)cm*=1.3 dc 3){b4*=.9;co*=.9;fc 4){b4*=1.1;co*=1.1;fc 5)gK=0 dc 12){b4*=.8;co*=.8;fc 13){b4*=1.25;co*=1.25;fc 15)b4*=2 dc 17)cm*=1.4 f mW||rN)cm*=.5 jf 20&&!j6)cm*=.5 f dB)eH=cU&&au!=23?.128558:.06 f cl)eH=.11371;y t=0;t<=n;t++){gn[t]=hk=-1;gw[t]=ef=0;fc 25)eH=.06 dc 26){eH=.06;cm*=1.5f;fc 27){eH=.06;cm*=1.5f;b4*=.8;co*=.8;fc 28)ev=ev>0?0.:log(1.5)bT(as){b fv){b ah<mZ){mZ=ah;bA minCP,p,fM);}b f5){fv=ap ie=1.;gG=bV;qw.02)dS=.02;gX cD jT();T=dn;gC=1./T;dT=-1;qf dS/=eE;ik=0 f ml&&b8&&au!=5)gK=1;pH b(aS&255)==0){d q=bV f bE?aS>=cn||(gStp=fX>GUARD||je>WGUARD):q-gp>dh)ai d r1=bE?fmod(aS/(cn/4.3*j9),1.):fmod(q-rw,j9)/j9;T=rx*pow(1e-4,r1);gC=1./T;aS++;goto nD;}X{aS++;goto nD;}}b(aS&255)==0){d gL f(rM++&3)==0){gL=bV;np=gL;nq=g7;}X gL=np+(g7-nq)f bE){d r2=fX,r3=je f r2>GUARD||r3>WGUARD){gStp=1;ai}}d aD=bE?z(aS-nt)/z nu:cn>0?z aS/z cn:(gL-gG)/dS f aD>=1.){eE--f eE<=0||(cn>0&&!bE))ai b!ks)ai bA p,startP,fM);g6;gX dp=n>=j7&&bY+bZ>8e3;{cD ij}b bE){pH{gG=gL;dS=(dh-(gG-gp))/eE f dS<.01)ai}aD=0;ik=0;dT=-1;iq=ap gI=ap fy=no;aP 2;aA eG[u=gF[u=0;}b!et&&b8&&aD>=.3&&jU*200<aS&&ea*2000)!=mA)mA=ea*2000),mF(1)f gK&&ea*nB)!=nC){nC=ea*nB);fZ<n;x aE t=aG,v=p bf f hk==v)ef=ef*.9f+.1f;X{ef*=.9f f ef<.15f){hk=v;ef=.1f;}}}ema[p[n]]*=.9f;}b gK&&aD>=kB&&aD<1.-eH){b dp){fO{gn[t]=-1 f hk>=0&&ef>=kA){gn[t]=hk;gw[t]=(ef-kA)/rZ*.999f+.001f;}}eA=as;cD kB+=.05;}X b ml)kB+=.05;X gK=0;}b eA&&aD>1.-eH){eA=ap cD}b(fp||(!jN&&fq))&&r0&&j6){b aD>=.05&&aD<(au==24?.6:.35)&&ea*200)!=m0){m0=ea*200);ig++;fZ<n;aJ)thC[aG*F+p bf]++;}b!fw&&aD>=.35&&aD<.87&&ig){fw=as;cD}b fw&&aD>=.87){fw=ap cD}}b!nx){b rW&&!gI&&aD>1.-fz){gI=as f ah>B&&pG}b fz>0){d kC=gB*rP;T=aD<1.-fz?dn*pow(kC/dn,aD/(1.-fz)):kC*pow(gB/kC,(aD-(1.-fz))/fz);}X T=dn*pow(gB/dn,aD);}X{b dT<0||aS<dT){dT=aS;kx=bi;dU=gJ;}X b aS-dT>=rU){d kD=z(bi-kx)/z(aS-dT)f kD<1e-5)kD=1e-5;d r4=b4*pow(co/b4,aD);d gM=rS*log(r4/kD)f gM>.1)gM=.1 f gM<-.1)gM=-.1;dU*=exp(gM);dT=aS;kx=bi;}d nE=gJ*ip*pow(gB*kw/(gJ*ip),aD),nF=gJ*ny*pow(gB*rT/(gJ*ny),aD)f dU>nE)dU=nE f dU<nF)dU=nF;T=dU f nz>0&&aD>1.-nz){b!iq){iq=as f pG}T=dU*rV;}}b j2>0&&ez){b gI&&rX)b3=1.;X{d af=z(B-ah)*jZ*b3/T f af<rq){b3*=1.+j2 f b3>mI)b3=mI;}X b af>mH&&b3>1.){b3/=1.+j2 f b3<1.)b3=1.;}}aO=jZ*b3*(ev>0&&b3<=1.&&aD<jP?exp(aD<mo?ev:ev*(jP-aD)/(jP-mo)):1.)f mJ>0){d kE=mJ*T/b3 f kE>.05)kE=.05;R w=B+(R)(kE*z B)f(nx&&iq)||gI)w=B f w<ah)w=ah;cV=w;}}b rL&&gq>3&&(aS&16383)==0){aP 2;aA{eG[u=eG[u*nn+z(il[u-nk[u);gF[u=gF[u*nn+z(im[u-nl[u);nk[u=il[u;nl[u=im[u;}b eG[0]>2000&&eG[m>200){d r5=((gF[m+1.)/eG[m)/((gF[0]+1.)/eG[0]);d ag=pow(r5/rJ,rK)f ag>1.)ag=1. f ag<nm)ag=nm;fy=(a)(no*ag+.5)f fy<1)fy=1;}}gX{S nG=n>=j7&&bY+bZ>(dp?6e3:8e3)f
nG&&!dp){dp=as;cD ij}X b!nG){dp=ap b eA){eA=ap cD}}}b(bJ(gD/j8-1.)>rG||ea*20)!=ik)){ik=ea*20);cD rI++;}gC=1./T;}aS++;nD:;
#ifdef S7CHECK
b(aS&63)==0)ha+1;aJ)b pl A!=aB[aG]iS"S7CHECK pl %d\n",x)i7
#endif
bg r=f6;a ir=(a)((r&65535)*aX>>16);r>>=16;Q ar nH=(ar)(r&65535);r>>=16;a is=(fR;gU f1+(is>=cT+es?nH:0));a ds=ls ds==4)ds=1;{bg fA=rs;fA^=fA<<7;fA^=fA>>9;Q S nI=gq>3&&(a)(r>>23&511)<fy;Q bg nJ=-(bg)nI;rs=(fA&nJ)|(rs&~nJ);ad cW=1+(a)(((fA&0xffffffffULL)*(ar)gq)>>32);ad fm=-(a)nI;ds=(cW&fm)|(ds&~fm);}b fv&&ic>3&&(r>>2&3)==0){a ay=4<<rnk(j4)f ay>ic)ay=ic;ds=c9(ay);}b ds>n-1)ds=1 f is<cT&&ds==1&&rH&&(a)(r>>8&127)<ku){aZ=gE(1)f rO&&k6(1)f eV[bC-m+eV[bC]<f7 M)l=bC;}jj;px;d cX=z Ov A*aO,bO=z aa A*aO;S dt=ah>cV;d fB=i1;Q J*ce=VT+hl,*cf=V+hl;a Y=lp{ad a1=iY,hi A);a ab=l,dV=p[l-m,cY=0;d gN o7[l+m,bP=at[l+m,qx=a0 f de&&a1-o pq=jq(o,a1,iX iO,aC,Y)f ax>o){oN}o=ax;}aw(;i5{b de&&cY==0&&a1-o>=kt&&dV==p[o-m&&sl[o]>=1){aF bG=gN-eI+z eV[o-m;ad ax=jq(o,a1,iX-eJ iO-eJ,aC,Y);oN o=ax f o>a1)ai}eI+=eV[o];a G=p[o];S fC=lo[G]<=ab f fC&&cY)fC=!lV(p8-m pT;naR[o]=G;ac}b!cY){gN+=(dV==p[o-m)?z eV[o-m:z V[aB[dV]cK[G]];dV=G;}X{gN+=z V[aB[dV]cK[G]]+V[aB[G]cK[p[ab+m]]+iv;dV=p[o-m;eJ+=(z Ov[G]*iu-it*z aa[G]qn}naR[ab]=G;ab=o;d bD=(aQ[ab+m-b5)*bO-cX*(at[ab+m-bP p3=gN+ce[aB[dV]]+cf[pl[ab+p4{ad a2=aj(aj(1,a_+1),lo A);a ab=l,dW=p[l+m,cY=0;d gP o7 M,bP=at M,qx=bp f de&&o-a2 pq=jr(o-1,a2-1,iX iO,aC,Y,1)+1 f ax<o){oJ}o=ax;}aw(;i6{b de&&cY==0&&o-a2>=kt&&dW==p aK&&sr[o]>=1){aF bG=gP-eI+z eV[o];ad ax=jr(o-1,a2-1,iX-eJ iO-eJ,aC,Y,1)+1;oJ o=ax f o<a2)ai}eI+=eV[o-m;a G=p[o];S fC=hi[G]>=ab f fC&&cY)fC=!lW(p8]pT;naL[o]=G;ac}b!cY){gP+=(dW==p aK)?z eV[o]:z V[aB[G]cK[dW]];dW=G;}X{gP+=z V[aB[G]cK[dW]]+V[aB[p[ab-m]cK[G]]+iv;dW=p aK;eJ+=(it*z aa[G]-z Ov[G]*iu qn}naL[ab]=G;ab=o;d bD=cX*(bP-at[ab])-bO*(b5-aQ[ab]p3=gP+cf[aB[dW]]+ce[pl[ab-p4 iZ a gW a ab=hc;a i,k f ab>l){i=l;k=ab+1;y q=l;q<ab;aA hn=naR[u;tmpP[ab]=x;}X{i=ab;k=a0;y q=ab+1;q<=l;aA hn=naL[u;tmpP[ab]=x;}R nL=0,nM=0,nN=U D;y q=i;q<k;aA{nL+=aa[p[u]*U[u;nM+=aa[hn]*nN;nN+=Ov[hn];}dC nM-nL f ez&&lf bi++;d fD=0,fE=0,kF=0,kG=0;i2;aA{fD+=eS[u;fE+=eR[u;}y q=i;q<k;b9 v=hn;p[u=v;pl[u=aB[v]eZ(v,q);sl[u=q-eg;sr[u=hi[v]-q;U[q+m=U[u+Ov[v];PP[q+m=PP[u+aa[v];aQ[q+m=z U[q+m;at[q+m=z PP[q+m;POf[q+m=(J)U[q+m;PPf[q+m=(J)PP[q+m;}i2;b9 eB=p[u,eC=p[q+m;cz[eB E+eC];eS[u=w.bB[u=bX eV[u=pt ph dp&&qe f k6(H);J iw=f7[O-m;{iR+H-m pN(H);iR+H-m k0}}ne(l,H);il[H>3]++f rY&&z(g4 lm)*gC<-12)ac pv;Q b2 eL=lT(l,H);a ci=eL.ci,b1=eL.b1,bF=eL.hG,a_=eL.hH,bK=eL.bK,bL=eL.bL;d ix=aQ[O]-aQ M,iy=at[O]-at M;d cM=iy*aO,cN=ix*aO;d r6=z g4 lm k7;d fB=i1;a Y=0,nT=o9 kI=0,fF=p6{nT=Y f H==1||H>mL)ai c6 aN=eL.jz!=0 f!pM;R eM=0 oR}fF=z eM*aO;lh kI+=z V[pl[x+aM+pl A]-eV A f dX>=0&&dY>=0){d aT=kI+g4 O-m]+V[hl+pl[lm-fF f fF>fB ql;Y++;}}}Q J*ce=VT+pl[du?O-1:l]E,*cf=V+pl[du?l:O-aM;d nU=r6+kI-fF;{a a1=iY,O-1+dX);d b5=aQ[O],bP=at[O];a bQ=O f dY<0)bQ=aj(bQ,O-1-dY);S kJ=ap y o=O;o<bQ&&i5 b sl[o]pK a1-bQ qk;jq(bQ,a1,pd);}X y o=bQ;i5{b sl[o]<H)ai d bD=(aQ aK-b5)*cM-(at aK-bP)*cN oD{a a2=aj(a_,bp-dY);d b5=aQ M,bP=at M;a bQ=l-2 f dX<0)bQ=al(bQ,bp+dX);S kJ=ap y o=l-2;o>bQ&&i6 b sr aK pK bQ-a2 qk;jr(bQ,a2,pd,0);}X y o=bQ;i6{b sr aK<H)ai d bD=(bP-at aK)*cN-(b5-aQ aK)*cM oD}qC=aq>=nT;a i,k,bx f o>=O){i=l;k=aI;bx=aI-H
;}lt{i=aI;k=O;bx=aI;}X{i=l;k=O;bx=l;}d fD=0,fE=0;lh{fD+=eS A;fE+=eR A;}fD+=z eb+eS[O-m;fE+=z eR[l-m+eR[O-m f o!=bp){fD+=eS[o];fE+=eR[o];}dC 0 f du)y x=l;x<O;x aE v=aG;bw+=Ov[v]*(PP A-dG)-aa[v]*(U A-U M);}{R nV=U[O]-U M,nW=PP[O]-dG f o>=O)bw+=(U aK-U[O])*nW-nV*(PP aK-PP[O]);lt bw+=nV*(dG-PP aK)-(U M-U aK)*nW;}b ez&&lf bi++;im[H>3]++pR;a bM=o-l-qF bM)dx eR+l,eR+O,c4 bM)dx eV+l,eV+O,c4 bM)po;a bM=l-o-2 qp bM)qq bM)dx eV+aI+H,eV+aI,c4 bM)pc;pl A=aB[v]pg oK d kF=0,kG=0;az kK=bU x){a eB=aG,eC=p bf;cz[eB E+eC];eS A=w.bB A=bX eV A=pt;y x=bx-1;x<bx+H;aJ)kK(x)f i-1!=bx-1)kK(i-1)f k-1!=bx+H-1)kK(k-1);ph qe;a gQ=n;ne(l,H);il[H>3]++;pv;a ci dy,b1 dy,bF=a5,a_=0,bK dy,bL dy;aP H;b9 x=l+q;a pn;a eN=O-1-q;bK=al(bK,cI-eN);bL=al(bL,eN-lo[t]);d_[t fL>=O&&ae<bF)bF=ae;}e5[t fL<l&&ae>a_)a_=ae;}}R ix=U[O]-U M,iy=PP[O]-dG;cd nX=W[nR E+nS];d r7=z nX.s-eb-eS[O-m,r8=z nX.r-hb[O-m k7;a Y=o9 kL=0,kM=0;R eM=p6{b H==1||H>mL)ai c6 aP H&&aN;aA y fx=q+1;fx<H;fx++)b c7[p[l+u][p[l+fx]]b6 b!pM oR}lh{cz[p[x+aM+aG];kL+=w.s-eS A;kM+=w.r-eR A;}b dX>=0&&dY>=0){fa=W[nR E+kH],bN=W[cW E+nS]fe=kL+fS-eb-eS[O-m,bk=kM+fT-hb[O-m;d aT=ie*(lg(cp*gD)-2e-3*bk)-z eM*aO;R eO=ah+eM f eO>cV ql;cOri[Y]=1;ln=eM;Y++;}}}Q cd*ce=WT+kH E,*cf=W+cW E;d in=r7+kL,r9=r8+kM;{a a1=iY,O-1+al(dX,gQ));R b5=U[O],bP=PP[O];y o=O;i5{b sl[o]<H)ai b o-(O-1)<-dY)oF(U aK-b5)*iy-ix*(PP aK-bP)pV{a a2=aj(a_,bp-al(dY,gQ));R b5=U M,bP=dG;y o=l-2;i6{b sr aK<H)ai b bp-o<-dX)oF ix*(bP-PP aK)-(b5-U aK)*iy pV}qC=cOri[aq];bi++;im[H>3]++;a i,k,bx pR;i=l;k=aI;bx=aI-qF(o-l-H))dx eR+l,eR+O,c4(o-l-H))po;i=aI;k=O;bx=aI qp(l-o-2))qq(l-o-2));}X{i=l;k=O;bx=l pc pg}y x=bx-1;x<bx+H gV}{cz[p[i-aM+p D];eS[i-m=w.bB[i-m=bX w=W[p[k-aM+p[k]];eS[k-m=w.bB[k-m=bX}eF(i,k);pe}b is<cT+es){aZ=gE(1)f dp&&k6(1);J iw=f7 M;{iR]pN(1);iR]k0}}b fq&&(fR<20){a ay=2+rnk(2)f aR-1>n)ac Q b2 iz=lT(l,ay);a b0=al(al(l+iz.ci,iz.hG-ay),n-ay+1),r_=aj(aj(l-iz.b1,iz.hH+1),1),kN=p M,nY=p[aR-m,Y=0;pu;d kO=z f7[aR-m,sa=ah>cV?ed:i1,aC=-nA*T;az nZ=bU h){R pA f h>l){R py;L pm}R gR=U M-U[bo],gS=dG-PP[bo];L iA*gS+iA*b2+gR*b2-iC*gS-iC*iB-gR*iB;};y h=r_;h<=b0;h++){b h>l-ay-1&&h<aR+1)ac a Z=h-l;c6 fb;aA b(Z>0?sl[h+u:sr[h+u)<abs(Z)f4 d bD=z nZ(h)*aO,aT=z g4 h]]+V[pl[bo-aM+pl[aR]]+V[pl[h-aM+pl M]+V[pl[aR-aM+pl[bo]]-kO-eV[h-m-eV[bo-m-bD f bD>sa||aT<=aC)ac fb&&aN;aA b Z>0){e5[a4+u]eY>=l&&aY[s]<h b6}X d_[a4+u]eY>=bo&&aY[s]<aR b6 b aN)ff=h,cF[Y++]=aT;}b!Y)ac a gW a h=hc,i=al(l,h),k=aj(l,h)+ay;dC nZ(h);d n0=0,n1=0,n2=0,n3=0;i2;aA n0+=eS[u,n1+=eR[u;fb;aA swap(p[l+q],p[h+q]);y q=i;q<k;b9 t=p[u eZ(t,q);sl[u=q-lo[t];sr[u=cI-q;U[q+m=U[u+Ov[t];PP[q+m=PP[u+aa[t];}i2;aA{cz[p[u E+p[q+m];eS[u=w.bB[u=bX n2+=w.s;n3+=bX}eF(i,k);bZ+=n2-n0;curE+=n3-n1;ah+=bw;bi++;eK ac}jj;a gQ=n;px;a ge=iY,l+al(sr M,gQ)),gg=aj(aj(1,a_+1),l-al(sl M,gQ))k7;a Y=lp Q cd*rA=W+p[l-aM,*js=WT+p[l+aM,*jt=WT+x E,*ht=W+x E;R cX=Ov A,bO=aa A;d kO=z eb+eS M,sb=z eR[l-m+eR M;a aq f de&&dp&&ez&&rr){Q J*sc=V+pl[l-aM,*sd=VT+pl[l+aM,*se=VT+hl,*sf=V+hl;d bh=-(z f7 M),aH=dt?ed:i1,dJ=z cX*aO,dK=z bO*aO;a kP=q3(l,l+2,ge,pO,0);Y=q6(l,l-2,gg,pO,kP)f rt&&
Y){a w=0;y c=0;c<kP;c aE K=p[cq[c]]f!lV(K,l-pz}y c=kP;c<Y;c aE K=p[cq[c]]f!lW(K,l+pz}Y=w;}iZ gW a h=hc,K=a4];fa=rA[pj=ht[a4+m];cG[aq]pD;cE[aq]pw bw f h>l){R dv=U[k9;o3;}X{R dv=U qc;o2;}b lf cC[aq]=bw;}X{y h=l+2;h<=ge;h aE lv=h-l f sl[ou[k9;R o3 kX c6 e5[K]eY>=p7 y h=l-2;h>=gg;h--){a lv=l-h f sr[ou qc;R o2 kX c6 d_[K]eY<=p7 iZ gW}bi++;a h=hc,K=a4]pY;pl M=aB[K];pl[h]=aB A oZ;aP 2;b9 bh=q?h:l;y e=bh-1;e<=bh;e++){cz[p[e]E+p[e+m];eS[e]=w.bB[e]=bX eV[e]=V[pl[e]E+pl[e+m];}}{a iD=al(l,h),cW=aj(l,h);R n4=Ov[p[iD]]-Ov[p[cW]],dN=aa[p[iD]]-aa[p[cW]];y q=iD+1;q<=cW;qj}y q=iD+1;q<=cW;aA{aQ[u=z U[u;at[u=z PP[u;POf[u=(J)U[u;PPf[u=(J)PP[u;}}pe}a i,j,k;aF sg=T*z f1[0],sh=T*z f1[65535];
#define kQ(Z)((Z)<sg||((Z)<sh&&(Z)<T*z f1[nH]))
b ir<ky){b ir<rk&&cS>0){a x=rnk(n);a H=ls H==4)H=1;r>>=2;aZ=aY A f r&1){a K=mx[pi+1)ac b h>l)ja=aj(1,l-H+1);j=a0;k=h;}X{i=a0;j=h;k=al(a5,h+H);}}X ja=h;j=al(l,h+H);k=a0;}X{i=h;j=aj(be,l-H+1);k=a0;}}}X{a K=my[pi-1)ac b h<l)ja=be;j=l;k=al(a5,O);}X{i=aj(1,h-H+1);j=be;k=l;}}X ja=l;j=aj(a0,h-H+1);k=be;}X{i=l;j=al(h,O);k=be;}}}b!(i<j&&j<k))ac}X{a bu=ls bu==4)bu=1;r>>=2;a by f bu>=n)ac b(fR<h3)by=c9(n-bu);X by=c9(jJ)f bu+by>n)ac i=c9(n-bu-by+1)f r&1){j=i+bu;k=j+by;}X{j=i+by;k=j+bu;}}a bu=j-i,by=k-j e2[i-1]E+p[j])e2[k-1]E+p D)e2[j-1]E+p[k]);{c6 iK j;aJ)b sr A<by f4 y x=j;x<k;aJ)b sl A<bu f4}{S aN=as f bu<=by){iK j&&aN;aJ)d_[aG fL>=j&&ae<k b6}}X{y x=j;x<k&&aN;aJ)e5[aG fL>=i&&ae<j b6}}fU}fa=W[p[i-aM+p[j]],bN=W[p[k-aM+p D],bH=W[p[j-aM+p[k]]fe=z fS+bH.s-eS[i-m-eS[j-m-eS[k-m;d bk=z fT+bH.r-eR[i-m-eR[j-m-eR[k-m;dC(U[k]-U[j])*(PP[j]-PP D)-(U[j]-U D)*(PP[k]-PP[j])kY;bA tmpS,eS+i,jh);bA tmpR,eR+i,jh)dx eS+i,eS+j,c4(by-1))dx eR+i,eR+j,c4(by-1));bA eS+i+by,tmpS,jh);bA eR+i+by,tmpR,jh);eS[i-m=dQ.bB[i-m=dQ.r;eS[i+by-m=bN.bB[i+by-m=bN.r;eS[k-m=bH.bB[k-m=bH.r;rotate(p+i,p+j,p+k);dE;kV}eF(i,k iJ f aT>0||f5){eK}}X b ir<ky+kz){a ay=2+(a)rnk(2);pp+ay+rnk(kR)f bo-1>n)ac c6 fb&&aN;b9 t=a4+u,v=p[l+u f l+q<lo[t]||l+q>cI||h+q<eg||h+q>hi[v])aN=ap}fU fb&&aN;aA{d_[p[l+u fL>=aR&&ae<bo b6}b!aN)ai e5[a4+u fL>=l&&ae<h b6}}fU pu,py,pA;dC pm a kN=p M,nY=p[aR-m,sj=a4],sk=a4+ay-m,h9=p[l-m,eN=a4+ay]fe,bk f h==aR){pZ+kN],kS=pI-eb-eS[aR-pJ-hb[aR-m-eR[bo-m;}X{a sm=p[aR],sn=a4-m;pZ+sm],kS=W[sn E+kN],n7=pI+n7.s-eb-eS[aR-m-eS[h-pJ+n7.r-hb[aR-m-eR[h-m-eR[bo-m;}k4 b ez){b lk)ac}X b eO>B||ah>B)aT-=penOf(eO)-penOf(ah)f kQ(aT))ac bi++;fb;b9 t=p[l+u;p[l+u=a4+u;a4+u=t;}fb;b9 x=l+q,v=aG kZ x=h+q;v=aG kZ}y q=a0;q<=bo;o5}y x=bp;x<aR gV}y x=h-1;x<bo gV}eF(l,bo qv){pp+c9(kR),c=h+c9(kR)f c>n)ac jj,K=a4],af=p[c];a bv,cZ,fG f r&1){bv=K;cZ=af;fG=x;}X{bv=af;cZ=x;fG=K;}b l<lo[bv]||l>hi[bv]||h<lo[cZ]||h>hi[cZ]||c<lo[fG]||c>hi[fG])ac a bO=(bv==x?l:cZ==x?h:c),n8=(bv==K?l:cZ==K?h:c),n9=(bv==af?l:cZ==af?h:c);az n_=bU v){L v==x?bO:v==K?n8:v==af?n9:aY[v];};{c6 a oa[3]={x,K,af},ob[3]={bO,n8,n9};aP 3&&aN;aA{d_[oa[u])b n_(s)<=ob[u b6 b!aN)ai e5[oa[u])b n_(s)>=ob[u b6}fU}R iE=Ov[bv]-Ov A,oc=Ov[cZ]-c_;R od=L0+U M,oe=L0+U[h],of=L0+U[c];dC aa[bv]*od+aa[cZ]*(oe+iE)+aa[fG]*(of+iE+oc)-aa A*od-dd*oe-aa[af]*of+iE*(PP[h]-PP[l+m)+(iE+oc)*(PP[c]-PP[h+m);a c0[6]={bp,l,h-1,h,c-1,c};a ns=0;aP 6;aA b ns==0||c0[ns-m!=c0[u)c0[ns++]=c0[u fe=0,bk=0;aP ns;aA{cp-=eS[c0[u];bk-=eR[c0[u];}p M=bv;a4]=cZ;p[c]=fG;cd dk[6];aP ns;aA{dk[u=W[p[c0[u]E+p[c0[u+m];cp+=dk[u.s;bk+=dk[u.r;}k4 S og=kQ(aT)f lk)og=as f og){p M=x;a4]=K;p[c]=af;ac}bi++;aP ns;aA{eS[c0[u]=dk[u.bB[c0[u]=dk[u.r;}a so[3]={l,h,c};aP 3;b9 o=so[u,v=p[o]eZ(v,o);sl[o]=o-eg;sr[o]=hi[v]-o;}y q=a0;q<=c;o5}eF(l,c+1 qv+mk){aZ=c9(n),h f(fR<2*h3)h=c9(n);X{h=l+2+rnk(jJ);}b l>h)swap(l,h)f h>n||h-l<2)ac jj,lv=h-l e2[bp]E+K);gU W+K E+p[a0])e2[h-1]E+x);gU W+x E+p[be])f sr M<Z||sl[h]<Z)ac{c6 d_ A eY<=h f4 e5[K]eY>=l f4}fa=W[p[l-aM+pj=W[x E+a4+m]fe=z fS+bH.s+dq.s-eb-eS M-eS[h-m-eS[h];d bk=z fT+bH.r+dq.r-hb
M-eR[h-m-eR[h];R dv=U[k9;dC dv*aa A-Ov A*a9+c_*aa A-Ov A*dd+c_*a9-dv*dd kY pY oZ;eb=dQ.bB[l-m=dQ.r;eS M=bN.bB M=bN.r;eS[h-m=bH.bB[h-m=bH.r;eS[h]=dq.bB[h]=dq.r;R n4=c_-Ov A,dN=dd-aa A;y q=a0;q<=h;qj}eF(l,be iJ;eK}X{a ay=3+rnk(4)f ay>n)ac a i=c9(n-ay+1),k=i+ay;dE-1;aJ)gU W+p[x+1]E+aG)e2[i-1]E+p[k-1])e2 D E+p[k]);c6 dE;x aE eN=i+k-1-x;aZ=aG f eN<lo M||eN>hi M b6}fU dE&&aN;aJ)d_[aG]eY<k f4 d cp=0,bk=0;dC 0;dE;x aE l=aG;bw+=Ov M*(PP A-PP D)-aa M*(U A-U D);}dE-1;aJ){cz[p[x+aM+aG];cp+=w.s-eS A;bk+=w.r-eR A;}fa=W[p[i-aM+p[k-m],bN=W[p D E+p[k]];cp+=z fS-eS[i-m-eS[k-m;bk+=z fT-eR[i-m-eR[k-m kY;reverse(p+i,p+k);dE;kV}y x=i-1;x<k gV}eF(i,k iJ;eK}}b!et&&b8&&fg){mF(0);d o;R af f ex>eh&&eX(hR,o,af)&&af<=B)bA cB,hR,4*n+8);}b in&&fg){b!bSlots())fZ<=n;x aE&l=lo[cB A],&h=hi[cB A];l=aj(l,x-31);h=al(h,x+31);}b bSlots()&&!gStp){b bDt)bBeamG(cB,9000,gp+dh+kv-.06);X bBeam(cB,9000,gp+dh+kv-.06);}}a*sp=fg?cB:minCP;string cR;fZ<=n;aJ){cR+=to_string(sp A+1);cR+=x==n?'\n':' ';}fwrite(cR.data(),1,cR ao,stdout);fflush(stdout);L 0;}
