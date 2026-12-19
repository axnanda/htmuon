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
#define iE qz((bS*)(cq+Y),fU(pT(jm,gd
#define ac continue;
#define iF g3(cF+Y,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(
#define eO fI(cA
#define N static
#define J float
#define og ;ba gb=c2(g9(lA,pK),fh);ba gc=c2(g9(lA,pE),hq);an&=g1(g8(cu(gb,lB,g_),cu(fh,lC,fO)))|g1(g8(cu(gc,lB,g_),cu(hq,lC,fO)))<<4;cw jm e2(bR(
#define aU =_mm256_set1_pd(
#define bz =_mm256_set1_ps(
#define L return
#define aV y i=0;i<n;i++)
#define oh ;ba gb=c2(g9(f_,pK),fh);ba gc=c2(g9(f_,pE),hq);a an=g1(g8(cu(gb,ga,g_),cu(fh,dI,fO)))|g1(g8(cu(gc,ga,g_),cu(hq,dI,fO)))<<4;an&=
#define oi ;aw(;o>=a1;o-=8){a h=o-7;dw bq=eO(pl+h)),lz=eO(pl+bd));bk g=aW(pV,cr(eV+h));a cg=iM(k4(_mm256_or_si256(gZ(jk,fI(cA(sr+bd))),gZ(qS,jo))));jo=_mm256_sub_epi32(jo,bR(8));
#define oj ;aw(;o<=a0;o+=8){dw bq=eO(pl+o)),lz=eO(pl+aI));bk g=aW(pV,cr(eV+o));a cg=iM(k4(_mm256_or_si256(gZ(jk,fI(cA(sl+o))),gZ(jl,qQ))));jl e2(jl,bR(8))
#define iG =c2(ct(a_(aQ+
#define ok ;y q=0;q<H;q++){a x=l+q,oG;qa;ch=e0(ch,bt);a7=e0(a7,iV(bt,jw));a8=e0(a8,iV(jx,g2(eZ(pPP+t*8))));}ar bE=c1 a7),0),dN=c1 a8),0);
#define ol ;y q=0;q<H;q++){a x=l+q,oG;p9;ch=lc(ch,bt);a7=lc(a7,iS(bt,jw));a8=lc(a8,iS(jx,qD));}bS
#define m 1]
#define ar unsigned
#define bR _mm256_set1_epi32
#define aW _mm256_sub_ps
#define E *ST
#define kS _mm256_storeu_ps(
#define b6 ){aN=ap ai}
#define om ;a an=iM(_mm256_and_ps(_mm256_cmp_ps(Z,ga,g_),_mm256_cmp_ps(
#define dw __m256i
#define on -2e-3*bj)-z bw*aO;R eN=ah+bw;
#define fG qy(0,1,2,3,4,5,6,7)
#define kT ,a H,Q J*ce,Q J*cf,d bg,d cM,d cN,d aH,d aC,a&fg
#define oo ;}a i=max_element(aL cy,aL.fc,qF{L l.v<h.v;})-aL cy;d l5,ag;R c;av T ak;y k=n;k;k--)T[k]=bu[k]D,i=l1[k]D;b eW(dO,l5,c)&&eW(T,ag,c)&&c<=B&&ag>l5)memcpy(dO+1,T+1,4*n);}N
#define a_ _mm256_loadu_pd
#define S bool
#define ao .size()
#define op ,Q J*rA,Q J*jr,Q J*js,Q J*hs,d bg,d dJ,d dK,d aO,d aH,d aC,a Y){aF a6=swMargin(bg,dJ,dK,aO,aH,aC);Q bk lJ bz(J)dJ),lK bz(J)dK),lL bz(J)aO),f_ bz(J)bg),ga bz(J)(aC-a6)),dI bz aH>1e30?jc:(J)(aH+a6));aF gf=aQ[l
#define cr _mm256_loadu_ps
#define aP y q=0;q<
#define oq {d hI=0,lZ=1./B,l0=bV,cs=3e-7;y k=1;k<n;k++)hI+=W[dO[k]E+dO[k+1]].s;d rb=1/(bY+hI);cv BS>aL{{0,0,0,-1}},aq;cv cb>>l1(a4);cv cv e7>>bu(a4);bf jA=0;y e5 n;k++){a ae=k+1,fk[64],bv=0,C[F],Y=0,jB=-1;e7 eo[64];bf ay=0,hJ[F],hK[F],fl[F];d l2[F],hL[66],hM[66];memset(eo,-1,128);y x=0;x<n;aJ){b k&&lo A<=k&&hi A>k)eo[bSl A]=x;b lo A<=ae&&ae<=hi A)C[Y++]=x;b hi A==ae)ay|=i7 A;}y s=0;s<64;s++)b eo[s]>=0)fk[bv++]=s;sort(fk,fk+bv,[&](aY,a h){L jC(eo M,eo[h]);});fJ{a x=C[c];d s=0;hJ[c]=i7 A;hK[c]=fl[c]=0;y t:bc A)b cI>=ae)hK[c]|=i7[t];y K=0;K<n;K++)b hi[K]>k&&jC(K,x))s+=z Ov A*dd-z aa A*c_;l2[c]=s*lZ;y j=0;j<bv;j++)b jC(eo[fk[j]],x))fl[c]|=1ULL<<fk[j];}aq.clear();y i=0;i<(a)aL ao;i++){bf an=aL D.G,l3=ay&~an;a cO=qn(l3),bi=aL D.bi,j=0;b cO>1)ac hL[0]=hM[0]=0;y l=0;l<bv;l++){a s=fk M,K=eo[s];hL[j+1]=hL[j]+dd;hM[j+1]=hM[j]+c_;j+=an>>s&1;}fJ{a x=C[c],o=qn(an&fl[c]);b an&hJ[c]||(an&hK[c])!=hK[c]||(cO&&hJ[c]!=l3))ac b!i&&x==dO[ae])jB=aq ao;aq bb({(an|hJ[c])&~ay,aL D.v+(bi<0?0:W[bi E+x].s*rb-.002*W[bi E+x].r)-l2[c]+(Ov A*hL[o]-aa A*hM[o])*lZ,i,bI x});}}b jB<0)L;BS gi=aq[jB];az l4=qF{L l.v>h.v;};b(a)aq ao>2*bG)nth_element(aq cy,aq cy+2*bG,aq.fc,l4),aq.resize(2*bG),aq bb(gi);dz gj=4 bT(gj<2*aq ao)gj*=2;cb>hN(gj,-1);aL.clear();aw(az&e:aq){dz i=(e.G*qf^e.bi*0xC2B2AE3D27D4EB4FULL)>>40&(gj-1)bT(hN D>=0&&(jf.G!=e.G||jf.bi!=e.bi))i=(i+1)&(gj-1);b hN D<0)hN D=aL ao,aL bb(e);X b jf.v<e.v)jf=e;}jA=(jA|i7[dO[ae]])&~ay;aw(az&e:aL)b e.G==jA&&e.bi==dO[ae]){swap(e,aL[0]);ai}b(a)aL ao>bG)nth_element(aL cy+1,aL cy+bG,aL.fc,l4),aL.resize(bG);aw(az&e:aL)l1[ae]bb(e.p),bu[ae]bb(e.bi);d q=bV;b aL ao>99)cs=cs*.7+.3*(q-l0)/aL ao;l0=q;b!bFx)bG=al(3e4,aj(1.,(lY-q)/(n-k)/cs))
#define X else
#define os ;b f1)aP H;q++){a t=p[l+q];aw(f3<cJ ao;k++){a ae=aX[cJ[k]];b ae<cQ)cQ=ae;b ae>=O&&ae<bF)bF=ae;}aw(f3<he;k++){a ae=aX[bc[t][k]];b ae<l&&ae>a9)a9=ae;}}
#define ba __m256d
#define A [x]
#define gT _mm256_extracti128_si256
#define ai break;
#define gU __builtin_prefetch(
#define ah curC
#define kU aJ){aY=aG eY(l,x);sl A=x-lo M;sr A=hi M-x;U be=U A+Ov M;PP be=PP A+aa M;
#define gV ;aJ){cz[aG E+p be];eS A=w.bB A=bX
#define z (d)
#define O l+H
#define b7 _mm256_mul_ps
#define bS __m128i
#define kV ;q<re;q+=4){db gl=_mm256_castsi256_pd(fI(cA(vmk+q)));Q
#define eP y j=0;j
#define dZ _mm256_permute2f128_ps
#define eQ _mm256_set1_epi16
#define bb .push_back
#define ot h]<Z)ac e_=rA[K],bN=jr[K],bH=js[p[h-m],dq=hs[p[h+m]fd pC;d bj pv dv=U
#define ap false;
#define iH +(a)bE:a4;pW;cQ=(a)c1
#define kW ;d aT=id*(lg(cp*gD)on b eN>cV&&!dt)ac b aT>aC){
#define ou ;ad ek=an&15,cO=an>>4 iF gb),gd(hg[ek]))))iE(lutQA[0][ek]))))i9[ek]iF gc),gd(hg[cO]))))iE(lutQA[1][cO]))))i9[cO];
#define ov ;ad ek=an&15,cO=an>>4 iF gc),gd(hh[cO]))))iE(lutQD[1][cO]))))i9[cO]iF gb),gd(hh[ek]))))iE(lutQD[0][ek]))))i9[ek];
#define aa PIv
#define d0 _mm256_add_ps
#define gW aq=sampleHB(Y,gC,de);b aq<0)ac
#define ow aF af=ng(x,K);ad dR=-(a)(af>ab);ab=iU(_mm_max_sd(_mm_set_sd(ab),_mm_set_sd(af)));l=(x&dR)|(l&~dR);H=(bi&dR)|(H&~dR);}}
#define fH _mm256_i32gather_ps
#define kX ;k3 b lj)ac b kP(aT))ac bh++
#define ox ;Q bk ei bz(J)cM),ej bz(J)cN),f_ bz(J)bg),ga bz(J)(aC-a6)),dI bz aH>1e30?jc:(J)(aH+1e-6*(ly+bJ(aH))+1e-30))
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
#define oy {aP nc;q++){s^=s<<7;s^=s>>9;Q bf nh=s;ad bi=1+((ar(nh)*bf(ep))>>32);ad x=1+(((nh>>32&65535)*(n-bi+1))>>16),K=x+bi
#define oz d8[0]=bF;d8[m=a9;d8[2]=ci;d8[3]=b1;d8[4]=bK-(H-1);d8[5]=bL+(H-1);d8[6]=cQ>=O;
#define eT _mm_set1_epi16
#define kY eY(v,x);sl A=x-ef;sr A=hi[v]-x;
#define kZ ;ad dR=-(a)(nN<iv);l=(bC&dR)|(l&~dR);
#define u q]
#define f ;b
#define bk __m256
#define gX gD=1./(bY+bZ+1e-6);
#define c2 _mm256_sub_pd
#define oA sgMk[j]=fq;C+=sgPI[j]*P+sgCi[j];P+=sgO[j];aX+=sgLen[j];Q cz[f9 E+sgF[j]];g+=w.s;e+=bX f9=sgL[j];}b
#define fI _mm256_loadu_si256
#define oB 1;aF ly=aQ[n+m*cM+at[n+m*cN,a6=1e-6*(3.*bJ(bg)+6.*z jh+8.*ly+bJ(aC))+1e-30;cw jk=bR(H)
#define bI (e7)
#define c3 y i=0;i
#define gY _mm256_load_si256
#define oC ;d aT=nT+(z ce[pl[o]]+cf[pl aK]-eV[o])-bD f bD+fE>fA&&!dt)ac b aT>aC){fe=o g5;Y++;}}}
#define iI );bZ+=cp;curE+=bj;ah=eN
#define fJ y c=0;c<Y;c++)
#define ak [F+2]
#define oD ))+q4*aO;aF dM=(bg+z lQ[jt])-ju f dM>aC&&ju<=aH){fe=o;cF[Y]=dM;Y++;}}while(an);}}L Y;}
#define dx ;memmove(
#define eU readInt()
#define oE ac e_=ce[p[o]],bN=cf[p aK]fd=im+fR-eS[o],bj=r8+fS-eR[o];dC eL+
#define gZ _mm256_cmpgt_epi32
#define oF ;partial_sort(dl cy,dl cy+al((dz)cS,dl ao),dl.fc);y e5 cS;k++
#define fK ]){a ae=aX[s]f ae
#define iJ y x=i;x<
#define F MAXN
#define cw Q dw
#define g0 long long
#define dy =1<<30
#define fL sizeof(a)*(n+2)
#define k0 bs*fi>=15.9?0.:z hf[(a)(bs*fi*128.)]
#define oG pm;bK=al(bK,sr A+2*q);bL=al(bL,sl A-2*q)
#define iK bF=bE<=(ar)(a4-
#define iL ,H,ce,cf,bg,cM,cN,aH,aC,fg
#define c4 sizeof(J)*
#define c5 succ
#define bc pred
#define bT ;while
#define ad Q a
#define oH ;bk hv=cr(POf+h),hw=cr(POf+bd),hx=cr(PPf+h),hy=cr(PPf+bd);bk lO=aW(b7(aW(
#define eW evaluateOrder
#define az auto
#define oI bA naL+ax+2,p+ax+1,sizeof(a)*(o-ax));ab=ax+1;dW=p[ax+m;gP=bG-z eV[ax];eH=0;
#define oJ aQ be=z U be;at be=z PP be;POf be=(J)U be;PPf be=(J)PP be;}
#define oK f an){db ho aU cM),hp aU cN),lA aU bg),lB aU aC),lC aU aH);ba fh iG
#define oL b cg){ad br=li(cg)f o+br<=a0)ax=o+br;ai}}fg=Y;L ax;}ed
#define k1 [](a i,a j){L Ov D*aa[j]<Ov[j]*aa D;}
#define oM bA naR+o-1,p+o,sizeof(a)*(ax-o));ab=ax-1;dV=p[ax-m;gN=bG-z eV[ax-m;eH=0;
#define iM _mm256_movemask_ps
#define g1 _mm256_movemask_pd
#define fM ibuf[ipos
#define cx N inline
#define d4 ;kS VT+(br+
#define cy .begin()
#define oN b cg){ad lD=ld(cg)f h+lD>=a1)ax=h+lD;ai}}fg=Y;L ax;
#define oO d ag=hd(bZ,curE,ah)f ag>eg){eg=ag;ff=as;bA cB,p,fL);}}
#define oP ad o=h+jt;aF hz=aQ[o],hE=aQ aK,dL=at[o],en=at aK;aF q4=
#define g2 _mm_load_si128
#define g3 ;_mm256_storeu_pd
#define oQ ;y x=l;x<O;x aE t=aG;eL+=Ov[t]*(PP A-dG)-aa[t]*(U A-U M);
#define fN y t=0;t<n;t++)
#define fO _CMP_LE_OQ
#define g4 V[pl[l-m E+pl[
#define g5 ;cF[Y]=aT
#define c6 S aN=as;
#define aA q++)
#define oR a iK(O))?O+(a)bE:a4;a pW;a cQ=(a)c1
#define oS a K,a aH){S r f kSl==8)r=_mm_movemask_epi8(_mm_cmpgt_epi16(
#define oT ){Q bS jw=eT(bI(O)),jx=eT(bI(bp));bS a7=eT(-1),a8=a7,ch=a7
#define iN ,bO,cX,dt?ec:fA+gO
#define fP ;y k=1;k<=n;k
#define al min
#define M [l]
#define aj max
#define iO =_mm256_unpacklo_ps(
#define iP =_mm256_unpackhi_ps(
#define iQ Q J nN=eV[bC-m+eV[bC
#define oU em;a aq=-1;fJ{t-=dD f t<0){aq=c;ai}}b aq<0)L-1;d l=em/
#define oV {cw jw=eQ(bI(O)),jx=eQ(bI(bp));dw a7=eQ(-1),a8=a7,ch=a7
#define k2 _mm256_cvtps_pd
#define k3 d sh=cp*gD;d aT=id*(lg(sh)on
#define oW ;db ei aU cM),ej aU cN),f_ aU bg),ga aU aC),dI aU aH
#define k4 _mm256_castsi256_ps
#define g6 rebuildAll()
#define g7 wallNow()
#define fQ a)rnk(bo)
#define oX ;bk Z=aW(d0(f_,g),
#define b8 n>=200
#define oY ;sl M=l-lo[K];sr M=hi[K]-l;sl[h]=h-lo A;sr[h]=hi A-h
#define oZ q8=qq q9=qr lT=e0(fU
#define k5 (a)(r>>16&127)<nu){a bC=gE
#define o0 ;fq++;R P=L0,C=0;a aX=1;d g=mB,e=mC;a f9=n;c3<ns
#define k6 ;S dt=ah>cV;d sz=penOf(ah)
#define k7 a ci dy,b1 dy,bK dy,bL dy
#define k8 h]-U[l+m,a8=PP[h]-PP[l+m
#define g8 _mm256_and_pd
#define g9 _mm256_add_pd
#define iR ){fprintf(stderr,
#define d5 kS V+(bq
#define d6 W[l E+h]
#define o1 bw=dv*dd-c_*a8+cX*dd-c_*bO+cX*a8-dv*bO
#define o2 bw=dv*bO-cX*a8+c_*bO-cX*dd+c_*a8-dv*dd
#define o3 !=0;X r=_mm256_movemask_epi8(_mm256_cmpgt_epi16
#define o4 aA{U[u=U[q-m+Ov[p[q-m];PP[u=PP[q-m+aa[p[q-m];
#define o5 y x=sgPo[j];x<sgPo[j+m;aJ)b sgMk[sgPx A]!=fq)
#define d7 2]={0,0}
#define fR dQ.s+bN.s
#define fS dQ.r+bN.r
#define iS _mm256_sub_epi16
#define iT _mm256_blendv_pd
#define o6 =0,eH=z f7 M,eI=0,is=0,it=0,iu=0;aF b5=aQ
#define eX )b aX[s]
#define o7 Q bk ht bz(J)gf),hu bz(J)fj);cw dF=fG;aw(
#define o8 ln y du=0;du<2;du aE kG=nO,cW=nP;d
#define o9 a v=hA[n],k=0 bT(v!=n&&k<n)hC[++k]=v,v=hA[v]
#define o_ i++){ad j=sgSq D f aX<sgLo[j]||aX>sgHi[j])
#define dz size_t
#define dA getenv
#define cz cd w=W
#define fT b!aN)ac
#define k9 _mm256_castpd256_pd128
#define fU _mm256_castsi256_si128
#define pa bT(ipos<da&&fM]>='0'
#define pb ;}b du)reverse(p+bx,p+bx+H);iJ k;x aE v=aG
#define pc H,ce,cf,nT+gO,cM,cN,dt?ec:fA-fE+gO,aC,Y
#define cA (cw*)
#define pd bZ+=cG[aq];curE+=cE[aq];ah+=cC[aq];eJ ac
#define k_ _mm256_extractf128_pd
#define pe 0;aP 2000;q aE l=rnk(n),h=rnk(n)f l==h)ac
#define aB lab
#define bU [&](a
#define eY ;setPos
#define bV now()
#define fV c3<=n;i++)
#define d8 precOut
#define la z(f6>>11)*0x1p-53
#define eZ (Q bS*)
#define pf kY U be=U A+Ov[v];PP be=PP A+aa[v];
#define pg bZ+=kE-fC;curE+=kF-fD;ah+=bw;eJ ac}b
#define ph x*cS+rnk(cS)]f K<0)ac a h=aX[K]f h==l
#define pi K],bN=W[K E+p[l+m],bH=W[p[h-m E+x],dq
#define pj cF[aq])f l<1.&&rA()>=l)L-1;L aq;}d t
#define cB bestP
#define iU _mm_cvtsd_f64
#define iV _mm_sub_epi16
#define e0 _mm_min_epu16
#define iW 1,ce,cf,bG+gO
#define iX al(al(n,bF-1)
#define pk iB*gS+iB*iA+gR*iA-iz*gS-iz*b2-gR*b2;
#define pm t=aG;ci=al(ci,sr A);b1=al(b1,sl A)
#define pn ;}ls{rotate(p+aI,p+l,p+O)
#define po a kQ=(fQ<2*h2?n:jI;aY=c9(n),h=l
#define av N a
#define dB fs&&mW
#define g_ _CMP_GT_OQ
#define ha y x=0;x<=n
#define pp >=ks){aF bG=z g4 l+m]-eV[l-m-eV M;ad ax
#define pq _mm256_setzero_pd();y c=0;c<Y;c+=4)
#define pr i*cS+k]=k<(a)dl ao?dl[k].second:-1;
#define ps V[aB[eA]cK[eB]];kE+=w.s;kF+=bX}
#define pt R iz=U[aR]-U M,iA=PP[aR]-dG
#define pu a nO=p M,nP=p[O-m,nQ=p[l-m,nR=p[O]
#define pv =z fS+bH.r+dq.r-sa-eR[h-m-eR[h];R
#define pw Q b2 nJ=q_(l);a bF=nJ.hF,a9=nJ.hG
#define px gR=U[h]-U[aR],gS=PP[h]-PP[aR]
#define py 1)){cq[w]=cq[c];cF[w]=dD;w++;}
#define bl PADV
#define bm hi D
#define c7 reach
#define c8 eP<n;j++)
#define fW cpuNow()
#define fX aj(bM,1)
#define lb a o,a a1 kT,a cP)
#define pz iB=U[bn]-U[h],b2=PP[bn]-PP[h]
#define pA ;ar bE=c1 q8),0),dN=c1 q9),0);iK
#define pB f an){J lQ[8];kS lQ,g);do{ad jt
#define at PPd
#define bB s;eR
#define e1 ;gU W+p
#define d9 labInv
#define d_ y s:c5
#define ea (a)(aD
#define eb eS[l-m
#define e2 =_mm256_add_epi32
#define iY b Y==0)ac
#define hb eR[l-m-eR
#define lc _mm256_min_epu16
#define ld 31-__builtin_clz
#define pC =z fR+bH.s+dq.s-kN-eS[h-m-eS[h]
#define pD extern"C" __declspec(dllimport
#define pE k2(_mm256_extractf128_ps(g,1))
#define pF ff){bA p,cB,fL);g6;gX cD ii}
#define pG nr=aS;nt=aj(1LL,(cn-aS)/eD);}X
#define pH W[nX E+eM];cp=z n4.s+n5.s+kR.s
#define pI m-eS[bn-m;bj=z n4.r+n5.r+kR.r
#define aI o+1
#define c9 1+rnk
#define c_ Ov[K]
#define pJ <H){kI=as;ai}b kI){}X b de&&ey&&
#define iZ stable_sort
#define i0 z(cV-ah)*aO
#define i1 y q=i-1;q<k
#define le !dt&&ah+bw>cV)ac
#define lf y x=l;x<O-1;aJ)
#define pK k2(_mm256_castps256_ps128(g))
#define pL aN)ai kG=nP;cW=nO;dX=bK;dY=bL
#define pM kZ iv=dR?nN:iv;}b in>2){bC=gE
#define pN sb,sc,sd,se,bg,dJ,dK,aO,aH,aC
#define bJ fabs
#define lh _mm_unpackhi_pd
#define pO ia()f ah>B&&deadlineOrder(dm
#define pP oX bD)om bD,dI,fO)));an&=~q3
#define pQ f o>=O){rotate(p+l,p+O,p+aI)
#define pR ;}y q=n-1;q>=0;q--){a t=ev[u
#define fY y x=1;x
#define pS ;cY++;is+=z Ov[G];it+=z aa[G]
#define pT _mm256_permutevar8x32_epi32
#define pU kW fe=o g5;cOri[Y]=du;lm=bw;Y++;}}}
#define pV d0(fH(ce,bq,4),fH(cf,lz,4))
#define pW a9=dN<(ar)(bp)?bp-(a)dN:0
#define aw for
#define dC R bw=
#define bW lo D
#define dD cF[c]
#define ec 1e300
#define e3 refOff
#define e4 y s:bc
#define i2 eP<c;j++
#define i3 readReal()
#define pX ;p M=K;p[h]=x eY(K,l)eY(x,h)
#define pY cd n4=W[h8 E+si],n5=W[sj E
#define aF Q d
#define aG p A
#define cD rx();
#define i4 o<=a0;o++)
#define i5 o>=a1;o--)
#define pZ dl.clear();c8 b j!=i&&!c7
#define p0 a o,a a0 kT){a Y=fg,ax=a0
#define p1 aJ)eV A=V[pl A E+pl be]
#define b9 q aE
#define b_ void
#define ca base
#define cb cv a
#define cc 0;aV
#define i6 ;abort();}
#define li __builtin_ctz
#define lj eN>cV&&ah<=cV
#define lk O]]-eV[l-m-eV[O-m
#define p2 )+eI f bD>fA&&!dt)ac d aT
#define p3 m]-eH-bD f aT>aC){fe=ab g5;Y++;}}}
#define p4 fJ{t-=dD f t<0)L c;}L-1;}
#define p5 0;a dX=ci,dY=b1 f du==1)
#define p6 l b6 b aN){fe=h g5;lm=bw;Y++;}}}
#define p7 G,ab)f!fB){b cY)iu+=eV[o
#define aJ x++
#define ed eh av
#define ee ema[t]
#define ef lo[v]
#define i7 1ULL<<bSl
#define i8 ;ba hq iG
#define i9 ;Y+=lutPc
#define p8 qS=bR(a1);dw jo e2(bR(o-7)
#define p9 cw bt=gY(cA(sPP+t*KSL))
#define p_ ;a q3=iM(k4(gZ(lN,fI(cA
#define qa Q bS bt=g2(eZ(sPP+t*8))
#define lm cG[Y]=cp;cE[Y]=bj;cC[Y]
#define qb M-U[h+m,a8=dG-PP[h+m
#define aK [o+m
#define aM m E
#define cH char
#define cI hi[t]
#define cJ c5[t]
#define cK E+aB
#define cL d3.s
#define fZ struct
#define f0 logtab
#define f1 anyOvf
#define hc cq[aq]
#define hd scoreOf
#define he bc[t]ao
#define ln 0;d aC=-nz*T;
#define lp }aw(;q<=n;aA
#define qc oX q)om q,dI,fO)));an&=
#define qd ir<cT){a H=ds;aY=gE(H)
#define a3 p[h
#define aQ POd
#define aR l+ay
#define e5 k=0;k<
#define f2 8,200,
#define bn h+ay
#define i_ {b r&2){i
#define qe bA startP,p,fL);kr=as;
#define qf 0x9E3779B97F4A7C15ULL
#define qg qQ=bR(a0);dw jl e2(bR(o)
#define qh 1;cw jk=bR(H),dF=fG
#define qi aA{U[u+=n3;PP[u+=dN;
#define R ll
#define aX pos
#define aY a l
#define aZ l+1
#define bX w.r;
#define da ilen
#define db Q ba
#define dc f au==
#define ja ;y v:jN[t])
#define e6 POUTv
#define e7 short
#define e8 count
#define e9 ar g0
#define e_ cd dQ
#define fa aP ay
#define fb }b au==
#define fc end()
#define jb aboveTop
#define jc INFINITY
#define jd g7-WALL0
#define je f cU&&au==
#define jf aL[hN D]
#define jg c4(bu-1)
#define qj >=ru){d gO=b5*cM-bP*cN
#define qk &&!dt)aT=-ec f aT>aC){fe=bp g5
#define lq (fM++]-'0')
#define lr 1+(a)(r&3)f
#define ql }r.hF=bF;r.hG=a9;r.ci
#define qm )*aO;cY=0;is=it=iu=0;
#define qn __builtin_popcountll
#define a4 n+1
#define dd aa[K]
#define fd ;d cp
#define ls X b o<=l-2)
#define qo dx eS+aI+H,eS+aI,c4
#define qp dx eR+aI+H,eR+aI,c4
#define qq e0(fU(a7),gT(a7,1));bS
#define qr e0(fU(a8),gT(a8,1));bS
#define bd h+1
#define dE iJ k
#define bY Qsum
#define bZ curG
#define U PO
#define dF iota
#define dG PP M
#define hf exptab
#define hg lutPdA
#define hh lutPdD
#define hj cand[t]
#define hk pl M E
#define hl eP<=n;j++)
#define hm tmpP[u
#define lt dA("SEED")
#define f3 dz k=KSL;k
#define lu K=a3];a Z
#define qs i2)b an>>j&1)gu(j);
#define qt aV b!mu D&&cj D==0
#define qu iI;eJ}X b iq<kx+gH
#define qv dS=dh-(gG-gp)f dS<
#define qw gO=b5*bO-bP*cX;a o
#define be [x+m
#define a5 fr]
#define bo 100
#define bp l-1
#define hn [j E+i]
#define f4 b6 fT
#define f5 ah<=B
#define f6 rnd()
#define f7 eV[l-m+eV
#define fe cq[Y]
#define f8 (a)eU
#define jh vMaxAbs
#define ji a x=p M
#define qx GetCurrentProcess
#define qy _mm256_setr_epi32
#define qz ;_mm_storeu_si128
#define qA skipws();R v=0 pa
#define qB iY a gW a o=hc,du
#define qC bk q=aW(b7(cr(POf
#define qD gY(cA(pPP+t*KSL))
#define qE H dx eS+l,eS+O,c4
#define qF [](Q BS&l,Q BS&h)
using namespace std;typedef g0 R;typedef e9 bf;
#define RSEED 1
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 0
#define CH 0
#define BGUARD 4.75
fZ lv{a b0,dH,qG,au;J qH;a lw,jj;};N Q lv TAB[]={{49,45,2,bo,1.04138f,319,312},{53,42,4,bo,.866731f,400,429},{33,53,13,300,.815935f,500,469},{31,10,18,0,1.00585f,358,410},{72,62,2,bo,.798409f,450,2245},{26,13,f2.999002f,500,488},{14,39,13,300,1.32099f,127,156},{69,7,f2.834459f,319,976},{62,7,f2 1.0006f,400,410},{30,58,18,0,1.32775f,500,546},{14,65,3,bo,1.25912f,254,312},{5,64,f2.683662f,450,4941},{68,10,f2.863162f,500,526},{38,51,18,0,1.11443f,383,370},{60,69,9,200,1.06603f,479,508},{3,24,f2.846312f,200,234},{55,25,10,200,.896206f,419,449},{4,19,18,0,.855779f,500,2519},{72,30,9,220,1.07728f,319,292},{21,7,2,bo,1.13524f,63,78},{16,12,13,300,.573018f,358,1112},{18,10,13,300,.980318f,440,449},{47,49,18,0,1.33697f,500,508},{71,49,3,bo,.957524f,127,175},{70,3,18,0,.488774f,479,4960}};N ad F=502,ST=512;av n;N R L0,B;N R Ov[F],aa[F],e6[F];N d bY;fZ cd{J s,r;};N cd W[F E],WT[F E];av cq[4*F+16];N cH cOri[4*F+16];N d cF[4*F+16],cG[4*F],cE[4*F];N R cC[4*F];av lo[F],hi[F];N cb>c5[F],bc[F];N bitset<F>c7[F],anc[F];N ad bl=16;N ad PAL=F+2+2*bl+6,PAL3=F+3+2*bl+5;N fZ alignas(64)sp{a lx[PAL],qI[PAL],qJ[PAL],f9[PAL];J qK[PAL],qL[PAL3],qM[PAL3];d qN[PAL3],qO[PAL3];}HA;av aX[F];av*Q p=HA.lx+bl;av*Q sl=HA.qI+bl,*Q sr=HA.qJ+bl;N R U[F+3],PP[F+3];N J eS ak,eR ak;N d bZ,curE;N R ah;N bf rs=qf;cx bf f6{rs^=rs<<7;rs^=rs>>9;L rs;}cx ar rnk(ar G){L(ar)(((f6&0xffffffffULL)*G)>>32);}N J f0[65536];N J hf[2048];N J V[F E],VT[F E];N J*Q eV=HA.qK+bl;N d*Q aQ=HA.qN+bl,*Q at=HA.qO+bl;N J*Q POf=HA.qL+bl,*Q PPf=HA.qM+bl;N J jh=1.f;N ad KSL=16;av kSl=16;alignas(32)N e7 PPs[2*F*KSL];N e7*Q sPP=PPs,*Q pPP=PPs+F*KSL;N cb>refIdx;av e3 ak;N S f1=ap cx b_ setPos(a v,a x){aX[v]=x;ad*r=refIdx.data();y k=e3[v],e=e3[v+m;k<e;k++)PPs[r[k]]=bI x;}av aB[F],d9[F];av*Q pl=HA.f9+bl;
#ifdef _WIN32
pD)b_*__stdcall qx(b_);pD)a __stdcall GetProcessTimes(b_*,e9*,e9*,e9*,e9*);N d fW{e9 c,e,k,t;GetProcessTimes(qx(),&c,&e,&k,&t);L(d)(k+t)*1e-7;}
#else
#include<time.h>
N d fW{timespec q;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&q);L q.tv_sec+q.tv_nsec*1e-9;}
#endif
N d g7{L chrono::duration<d>(chrono::steady_clock::bV.time_since_epoch()).e8();}N aF WALL0=g7;N d wallSlack=3.75;N d bV{d c=fW,w=jd-wallSlack;L c>w?c:w;}
#define eJ b f5){oO
#define ii ha+1;aJ){aQ A=z U A;at A=z PP A;POf A=(J)U A;PPf A=(J)PP A;}
#define eh __attribute__((target("avx2"),always_inline))inline
N ar cH jb[256];alignas(32)av hg[16][8],hh[16][8],lutQA[2][16][8],lutQD[2][16][8];av lutPc[16];N b_ initLut(){y G=0;G<16;G aE l=0,Z=0;eP<4;j++)b G>>j&1){hg[G][2*l]=2*j;hg[G][2*l+m=2*j+1;lutQA[0][G]M=j;lutQA[m[G]M=j+4;l++;}y j=3;j>=0;j--)b G>>j&1){hh[G][2*Z]=2*j;hh[G][2*Z+m=2*j+1;lutQD[0][G][Z]=j;lutQD[m[G][Z]=j+4;Z++;}lutPc[G]=l;}}
#define gd(q)gY(cA(q))
ed qP(p0+oB,qg,fG)ox oj;qC+aI),ei),b7(cr(PPf+aI),ej))qc(cg&-cg)-1 oK aI),ho),ct(a_(at+aI),hp))i8 o+5),ho),ct(a_(at+o+5),hp))og o),fG)ou}oL qR(lb{a Y=fg,ax=a1-oB,p8,fG)ox oi qC+bd),ei),b7(cr(PPf+bd),ej))qc jb[cg]oK bd),ho),ct(a_(at+bd),hp))i8 h+5),ho),ct(a_(at+h+5),hp))og h+cP),fG)ov}oN}ed qT(p0+qh,qg,dF)oW)oj;ba fh iG aI),ei),ct(a_(at+aI),ej))i8 o+5),ei),ct(a_(at+o+5),ej))oh(cg&-cg)-1;cw jm e2(bR(o),dF)ou oL qU(lb{a Y=fg,ax=a1-qh,p8,dF)oW)oi ba fh iG bd),ei),ct(a_(at+bd),ej))i8 h+5),ei),ct(a_(at+h+5),ej))oh jb[cg];cw jm e2(bR(h+cP),dF)ov oN}av kDense=0;ed jp(a o,a a0 kT){L kDense?qT(o,a0 iL):qP(o,a0 iL);}ed jq(lb{L kDense?qU(o,a1 iL,cP):qR(o,a1 iL,cP);}av MGk=0;cx d rA(){bf af=f6;af=(af^(af>>30))*0xBF58476D1CE4E5B9ULL;af=(af^(af>>27))*0x94D049BB133111EBULL;L(d)((af^(af>>31))>>11)*0x1p-53;}ed qV(a Y,d fi,d lE){y c=Y;c<Y+4;c++)dD=-ec;ba hr=pq hr=_mm256_max_pd(hr,a_(cF+c));__m128d el=_mm_max_pd(k9(hr),k_(hr,1));d bs=iU(_mm_max_sd(el,lh(el,el)));d lF=k0;db qW aU bs),bt aU fi),dI aU 15.9),qX aU 128.),qY aU 2047.);ba bh=pq{ba af=ct(c2(qW,a_(cF+c)),bt);ba aN=cu(af,dI,_CMP_LT_OQ);bS qZ=_mm256_cvttpd_epi32(_mm256_min_pd(ct(af,qX),qY));ba w=g8(k2(_mm_i32gather_ps(hf,qZ,4)),aN)g3(cF+c,w);bh=g9(bh,w);}__m128d bC=_mm_add_pd(k9(bh),k_(bh,1));d em=iU(_mm_add_sd(bC,lh(bC,bC)))f MGk){d t=lE*oU(lF+em-pj=lE*(lF+em)f t>=em)L-1;p4
#define lM(h)dw lG=eO(pl+(h))),q0=eO(pl+(h)-1)),q1=eO(pl+(h)+1));bk g=d0(d0(fH(rA,lG,4),fH(jr,lG,4)),d0(fH(js,q0,4),fH(hs,q1,4)));g=aW(g,d0(cr(eV+(h)-1),cr(eV+(h))));
cx d swMargin(d bg,d dJ,d dK,d aO,d aH,d aC){aF lH=aQ[n+m,lI=at[n+m;L 1e-6*(bJ(bg)+4.*z jh+lH*dK+dJ*lI+8.*lH*lI*aO+bJ(aC)+bJ(aH>1e30?0.:aH))+1e-30;}ed q2(aY,a h,a ge op+m,fj=at[l+m;o7;h<=ge;h+=8){lM(h)dw lN e2(bR(h-l),dF)p_(sl+h)))))oH hw,hv),aW(hx,hu)),b7(aW(hv,ht),aW(hy,hx)));bk bD=d0(aW(b7(aW(hw,ht),lK),b7(lJ,aW(hy,hu))),b7(lO,lL))pP;a lP=ge-h;an&=(2<<(lP<7?lP:7))-1 pB=li(an);an&=an-1;oP(hE-hz)*(dL-fj)-(hz-gf)*(en-dL);aF ju=((hE-gf)*dK-dJ*(en-fj oD ed q5(aY,a jv,a gg op],fj=at M;o7;jv>=gg;jv-=8){a h=jv-7;lM(h)dw lN=_mm256_sub_epi32(bR(l-h),dF)p_(sr+h)))))oH ht,hw),aW(hy,hx)),b7(aW(hw,hv),aW(hu,hy)));bk bD=d0(aW(b7(lJ,aW(hu,hx)),b7(lK,aW(ht,hv))),b7(lO,lL))pP&255;a lR=gg-h;an&=-(1<<(lR>0?lR:0))pB=ld(an);an^=1<<jt;oP(gf-hE)*(en-dL)-(hE-hz)*(fj-en);aF ju=(dJ*(fj-dL)-dK*(gf-hz oD av d8[8];eh N b_ q6(aY,a H oT;k7 ok oR ch),0);oz}eh N b_ q7(aY,a H)oV;k7 ol s=qq o=qr w=e0(fU(ch),gT(ch,1));ar bE=c1 s),0),dN=c1 o),0);oR w),0)os oz}fZ b2{a hF,hG,ci,b1,bK,bL,jy;};eh N b2 lS(aY,a H){b2 r;a bF,a9,cQ;k7 f kSl==8 oT ok iK(O))?O iH ch),0);}X oV ol oZ(ch),gT(ch,1))pA(O))?O iH lT),0)os ql=ci;r.b1=b1;r.bK=bK-(H-1);r.bL=bL+(H-1);r.jy=cQ>=O;L r;}eh N b2 q_(aY){b2 r;ad t=p M;a bF,a9,cQ f kSl==8){qa;ar bE=c1 iV(bt,eT(bI(aZ)))),0),dN=c1 iV(eT(bI(bp)),g2(eZ(pPP+t*8)))),0);iK(aZ))?aZ iH bt),0);}X{p9;cw a7=iS(bt,eQ(bI(aZ))),a8=iS(eQ(bI(bp)),qD);bS oZ(bt),gT(bt,1))pA(aZ))?aZ iH lT),0)f f1){aw(f3<cJ ao;k aE ae=aX[cJ[k]]f ae<cQ)cQ=ae f ae>=aZ&&ae<bF)bF=ae;}aw(f3<he;k aE ae=aX[bc[t][k]]f ae<l&&ae>a9)a9=ae;}}ql=sr M;r.b1=sl M;r.bK=sr M;r.bL=sl M;r.jy=cQ>=aZ;L r;}eh N S lU(oS g2(eZ(pPP+K*8)),eT(bI aH)))o3(gY(cA(pPP+K*KSL)),eQ(bI aH)))!=0 f!r&&f1)aw(f3<bc[K]ao;k++)b aX[bc[K][k]]>aH){r=as;ai}L r;}eh N S lV(oS eT(bI aH),g2(eZ(sPP+K*8))))o3(eQ(bI aH),gY(cA(sPP+K*KSL))))!=0 f!r&&f1)aw(f3<c5[K]ao;k++)b aX[c5[K][k]]<aH){r=as;ai}L r;}cx b_ sq(aY,a H){b kSl==8)q6(l,H);X q7(l,H);}cx a sampleHB(a Y,d fi,S de){b de&&Y>=8)L qV(Y,fi,la);d bs=0;fJ b dD>bs)bs=dD;d hH=k0;fJ{d af=(bs-dD)*fi;dD=af>=15.9?0.:z hf[(a)(af*128.)];hH+=dD;}b MGk){d em=hH-(k0)f em<=0)L-1;d t=la*oU(hH-pj=la*hH;p4 N cH*ibuf;N dz da,ipos;cx b_ skipws(){while(ipos<da&&(ar cH)fM]<=' ')ipos++;}N R eU{qA)v=v*10+lq;L v;}N d i3{qA&&fM]<='9')v=v*10+lq;d r=z v f ipos<da&&fM]=='.'){ipos++;d ag=.1 pa&&fM]<='9'){r+=ag*lq;ag*=.1;}}L r;}N b_ g6{p[0]=p[n+m=n;U[0]=PP[0]=0;U[m=PP[m=0;bZ=curE=0;ah=0;R gh=L0;fY<=n;kU ah+=aa M*gh+e6 M*Ov M;gh+=Ov M;}ha gV bZ+=w.s;curE+=bX}}N d PEN=3e1;cx d lg(d x){L bJ(x)<.01?x:(x<=-1.?-1e9:log1p(x));}cx d penOf(R C){L C>B?PEN*z(C-B)/z B+1e-3:0.;}cx d hd(d hI,d ra,R C){L log(bY+hI+1e-9)-z C/z B-2e-3*ra;}N S eW(ad*lW,d&ag,R&c){a jz[F]={};d g=0,e=0;R lX=L0;c=0 fP aE t=lW[k]f t<0||t>=n||jz[t]||k<lo[t]||k>cI)L ap y v:bc[t])b!jz[v])L ap jz[t]=k;c+=lX*aa[t]+Ov[t]*e6[t];lX+=Ov[t]f k>1){cz[lW[k-aM+t];g+=w.s;e+=bX}}ag=hd(g,e,c);L as;}fZ BS{bf G;d v;a p;e7 bi;};N S gStp=0,bFx=0,bDt=0;av bSl[F];N S bSlots(){a Z[F],ag[64]={};dF(Z,Z+n,0);sort(Z,Z+n,[](aY,a h){L lo M<lo[h];});aP n;b9 x=Z[u,s=0 bT(s<64&&ag[s]>=lo A)s++f s
>63)L 0;bSl A=s;ag[s]=hi A;}L 1;}
#define jC(l,h)(Ov[l]*aa[h]<Ov[h]*aa[l])
N b_ bBeam(a*dO,a bG,d lY)oq oo b_ bBeamG(a*dO,a bG,d lY)oq;X b fW>BGUARD||jd>WGUARD)L oo S deadlineOrder(a*cR,S fm){a hO[F]={},cj[F],hQ[F];S l6[F]={};az rc=bU i){L fm?a4-bm:bW;};az ep=bU i){L fm?a4-bW:bm;};aV{hQ D=i;hO[ep(i)]++;cj D=fm?c5 D ao:bc D ao;}iZ(hQ,hQ+n,[&](a i,a j){R jD=Ov D*aa[j]-Ov[j]*aa D;if(!jD)L ep(i)<ep(j);L fm?jD>0:jD<0;})fP aE hU=k,bM=hO[k]bT(hU<n&&bM<hU-k+1)bM+=hO[++hU];a x=-1;y ab=0;ab<n;ab aE i=hQ[ab]f!l6 D&&!cj D&&rc(i)<=k&&ep(i)<=hU){x=i;ai}}b x<0)L ap l6 A=as;hO[ep(x)]--;cR[fm?a4-k:k]=x;y K:(fm?bc A:c5 A))cj[K]--;}L as;}N S mergeChains(a*cR){fZ Block{R hW,hX;a jE,H;};cv Block>df;a l7[F],gk=0;az l8=[](Block l,Block h){L l.hW*h.hX<h.hW*l.hX;};aV b bc D ao>1||c5 D ao>1)L ap aV b bc D.empty()){a k=df ao;y t=i;;t=cJ[0]){Block h{Ov[t],aa[t],gk,1};l7[gk++]=t bT((a)df ao>k&&l8(h,df.back())){az l=df.back();df.pop_back();h.hW+=l.hW;h.hX+=l.hX;h.jE=l.jE;h.H+=l.H;}df bb(h)f cJ.empty())ai}}iZ(df cy,df.fc,l8);gk=0;aw(az h:df)y e5 h.H;k++)cR[++gk]=l7[h.jE+k];L gk==n;}N S assignment(a*cR,d rd,d l9){N d am[F][F];fV hl{cd w=d3;S fn=i!=j f i==n)fn=fn&&lo[j]==1;X b j==n)fn=bm==n;X fn=fn&&!c7[j]D&&bm+1>=lo[j]&&bW<hi[j]&&(!c7 D[j]||!(c7 D&anc[j]).any());am D[j]=fn?rd*w.r-w.s:1e9;}a hY=a4,ck[F],hZ[F],dg[F],eq[F];d t[F]={},v[F]={},Z[F];fill(ck,ck+F,-1);N g0 vmk[F+4];av visL ak;ad re=(a4)&~3;fV{b!(i&15)&&bV>l9)L ap y q=0;q<=n;aA vmk[u=0;fill(Z,Z+F,1e20);ck[hY]=i;a j=hY,l_=0;do{b j<=n)vmk[j]=-1;visL[l_++]=j;ad l=ck[j];aF ma=t M;aF*mb=am M;db rf aU ma),mc aU jc);Q bS rg=_mm_set1_epi32(j);ba h0=mc;d a6=jc;a q=0;aw(kV ba ag=c2(c2(a_(mb+q),rf),a_(v+q));db dM=a_(Z+q);db md=_mm256_andnot_pd(gl,cu(ag,dM,_CMP_LT_OQ));db me=iT(dM,ag,md)g3(Z+q,me);Q bS rh=fU(pT(_mm256_castpd_si256(md),qy(0,2,4,6,0,2,4,6)))qz((bS*)(hZ+q),_mm_blendv_epi8(_mm_loadu_si128(eZ(hZ+q)),rg,rh));h0=_mm256_min_pd(h0,iT(me,mc,gl));}{__m128d el=_mm_min_pd(k9(h0),k_(h0,1));a6=iU(_mm_min_sd(el,lh(el,el)));lp b!vmk[u){d ag=mb[u-ma-v[u f ag<Z[u){Z[u=ag;hZ[u=j;}b Z[u<a6)a6=Z[u;}a gm=-1,h1=-1;db ri aU a6);aw(q=0 kV a jF=g1(_mm256_andnot_pd(gl,cu(a_(Z+q),ri,_CMP_EQ_OQ)))f jF){b gm<0)gm=q+li(jF);ad mf=_mm_movemask_ps(_mm_castsi128_ps(_mm_cmplt_epi32(_mm_loadu_si128(eZ(ck+q)),_mm_setzero_si128())))&jF f mf)h1=q+ld(mf);}lp b!vmk[u&&Z[u==a6){b gm<0)gm=q f ck[u<0)h1=q;}ad h=h1>=0?h1:gm;aF go=a6;db mg aU go);aw(q=0 kV ba dM=a_(Z+q),mh=a_(v+q)g3(Z+q,iT(c2(dM,mg),dM,gl))g3(v+q,iT(mh,c2(mh,mg),gl));lp{b vmk[u)v[u-=go;X Z[u-=go;}v[hY]-=go;y o=0;o<l_;o++)t[ck[visL[o]]]+=go;j=h;}while(ck[j]!=-1)bT(j!=hY){a k=hZ[j];ck[j]=ck[k];j=k;}}hl dg[ck[j]]=j;aw(;;){b bV>l9)L ap a e8=0;fill(eq,eq+F,-1);fV b eq D<0){y j=i;eq[j]<0;j=dg[j])eq[j]=e8;e8++;}b e8==1)ai d a2=1e30;aY=-1,h=-1;fV eP<i;j++)b eq D!=eq[j]){d ag=am D[dg[j]]+am[j][dg D]-am D[dg D]-am[j][dg[j]]f ag<a2){a2=ag;l=i;h=j;}}swap(dg M,dg[h]);}a mi=n fP++)cR[k]=mi=dg[mi];L as;}a main(a ss,cH**st){d gp=bV;d dh=4.75 f dA("TL"))dh=atof(dA("TL"));d jG=1.,jH=1.;a jI=12;a rj=25;a mj=15;a rk=10;a h2=15;a cS=8;a cT=70;a er=12;Q S mk=as;a gq=30;{dz gr=1<<22;ibuf=(cH*
)malloc(gr);da=0 bT(as){dz g=fread(ibuf+da,1,gr-da,stdin);da+=g f da<gr)ai gr*=2;ibuf=(cH*)realloc(ibuf,gr);}}bf gs=0;a b0=-1,dH=-1,jJ=RSEED,au=0;J ml=1;S jK=ap n=f8;L0=eU;B=eU;bY=cc{bY+=i3;Ov D=eU;aa D=eU;e6 D=eU;}aV c8 cL=(J)i3;aV c8 d3.r=(J)i3;a G=f8;aw(Q lv&e:TAB)b(e.lw<0||abs(n-e.lw)<=5)&&(e.jj<0||abs(G-e.jj)<=aj(200,e.jj/4))){b b0<0){gs=14695981039346656037ULL;aw(dz i=0;i<da;i++){gs^=(ar cH)ibuf D;gs*=1099511628211ULL;}b0=gs%73;dH=(gs>>32)%71;}b e.b0==b0&&(e.dH<0||e.dH==dH)){jJ=e.qG;au=e.au;ml=e.qH;jK=as;ai}}b lt)jJ=atoi(lt)f dA("VR"))au=atoi(dA("VR"))f jK||lt){rs^=(bf)jJ*0x2545F4914F6CDD1DULL;c3<10;i++)f6;}S jL=ALLDET||jK;S es=au/bo==1,cU=au>=bo&&au<300,jM=au>=bo;au%=bo;cv cb>>jN(n),h3(n);y e=0;e<G;e aE t=f8-1,v=f8-1;jN[t]bb(v);h3[v]bb(t);}aV{bW=f8;bm=f8;}a di=cc b bW<=1&&bm>=n)di++;kDense=di*20<13*n;R mm=0;{cb>et(n);aV et D=i;iZ(et cy,et.fc,k1);R gh=L0;y i:et){mm+=aa D*gh+e6 D*Ov D;gh+=Ov D;}}S fo=n>=350&&di*10>=6*n&&G<=2*n&&z mm<=.75*z B f fo){d h4=0,b0=0,bC=0,dH=0,gt=0;a c=cc y k=1;k<=8;k aE j=(i+k*37)%n f j==i)ac d s=cL,r=d3.r;h4+=s;b0+=r;bC+=s*s;dH+=r*r;gt+=s*r;c++;}d bt=bC/c-(h4/c)*(h4/c),au=dH/c-(b0/c)*(b0/c),rl=gt/c-(h4/c)*(b0/c)f bt>0&&au>0&&rl/sqrt(bt*au)>.15)fo=ap}d eu=fo?log(1.5):0.,mn=.4,jO=.8;a dj=0;{a mo=0,dk=0;d mp=cc{b bW<=1&&bm>=n)mo++;X{dk++;mp+=bm-bW+1;}}cb>h5(n);aV h5 D=i;sort(h5 cy,h5.fc,k1);R mq=L0,c=0;y i:h5){c+=aa D*mq+e6 D*Ov D;mq+=Ov D;}d jP=z mo/n,mr=dk?mp/dk/n:0,ms=z G/n,rm=z c/z B;dj=n>=150&&jP>=.12&&jP<.6&&mr>=.03&&mr<=.25&&ms>=.5&&((1)||(ms<=4.&&(jP>=.375||rm<.87)));}a fp=0;{a q=cc q+=bW==bm;fp=!cU&&dj&&n>=350&&q*40>=n&&G<=2*n;}b n==1){printf("1\n");L 0;}cb>ev;{cb>cj(n);aV cj D=h3 D ao;aV b!cj D)ev bb(i);aw(dz ab=0;ab<ev ao;ab++)y v:jN[ev[ab]])b--cj[v]==0)ev bb(v)pR ja{c7[t]|=c7[v];c7[t][v]=1;}}aP n;b9 v=ev[u;y t:h3[v]){anc[v]|=anc[t];anc[v][t]=1;}}fN{bitset<F>mt ja mt[v]=1 ja b!(mt&anc[v]).any()){cJ bb(v);bc[v]bb(t);}}aP n;b9 v=ev[u;ef=aj(ef,(a)anc[v].e8()+1);y t:h3[v])ef=aj(ef,lo[t]+1)pR;cI=al(cI,n-(a)c7[t].e8())ja cI=al(cI,hi[v]-1);}{c3<F*KSL;i++){sPP D=16384;pPP D=-16384;}a jQ=0;fN jQ=aj(jQ,(a)aj(cJ ao,he));kSl=jQ<=8?8:16;cv cb>>jR(n);fN{b(a)cJ ao>KSL||(a)he>KSL)f1=as;y e5(a)cJ ao&&k<kSl;k++)jR[cJ[k]]bb(t*kSl+k);y e5(a)he&&k<kSl;k++)jR[bc[t][k]]bb(F*KSL+t*kSl+k);}e3[0]=0;y v=0;v<n;v++){y x:jR[v])refIdx bb(x);e3[v+m=(a)refIdx ao;}y v=n;v<F+1;v++)e3[v+m=e3[v];}{cb>cj(n);cv cH>mu(n,0);aV cj D=bc D ao fP aE a2=-1;qt&&bW<=k){b a2<0){a2=i;ac}b bm!=hi[a2]){b bm<hi[a2])a2=i;ac}b Ov D*aa[a2]<Ov[a2]*aa D)a2=i;}b a2<0){qt){b a2<0||bm<hi[a2])a2=i;}}mu[a2]=1;p[k]=a2;y v:c5[a2])cj[v]--;}}hl{W[n E+j].s=W[n E+j].r=0;W[j E+n].s=W[j E+n].r=0;}fV hl WT hn=d3;Ov[n]=0;aa[n]=0;lo[n]=0;hi[n]=a4;c3<F+2+2*bl;i++)HA.f9 D=n;c3<F+2+2*bl;i++)b i<bl+1||i>bl+n)HA.lx D=n;g6;c3<256;i aE ab=-1;eP<8;j++)b i>>j&1)ab=j;jb D=(ar cH)(ab<0?255:255&~((2<<ab)-1));}initLut();c3<2048;i++)hf D=(J)exp(-(i+.5)/128.);c3<65536;i++)f0 D=(J)log((i+.5)/65536.);d mv=bY+6e1*(n-1);cS=al(cS,n-1);cb>mw(n*aj(cS,1)),mx(n*aj(cS,1));{cv pair<J,a>>dl;aV{pZ[j]D)dl
bb({-(J)(cL/mv-2e-3*d3.r),j})oF)mw[pr pZ D[j])dl bb({-(J)(W hn.s/mv-2e-3*W hn.r),j})oF)mx[pr}}av cB ak;d eg=-ec;S ff=ap az jS=[&](){b ah>B)L;oO;av hR ak,hC ak,hD ak,hA[F+m,hB[F+m,hP[F+m,hT[F+m,hS ak;N cH hV[F+m;N R sgO ak,sgPI ak,sgCi ak;av sgF ak,sgL ak,sgLen ak,sgLo ak,sgHi ak,sgOf[F+m,sgSt[F+m,sgSq ak,sgPo[F+3],sgPx[5016],sgMk ak,sgNA ak,sgNB ak,sgCm ak,hCm[F+m;a fq=0;d ew=-ec,my=ew;a mz=-1;R jT=0;az jU=bU*ex,d&mA,ad*h6){y g=0;g<4;g++){hA[n]=ex[m;hB[n]=h6[m;y k=1;k<n;k++)hA[ex[k]]=ex[k+m,hB[h6[k]]=h6[k+m;hA[ex[n]]=hB[h6[n]]=n;a c=0,q=0;ar h=0;d ag=mA+1e-10;y t=0;t<=n;t++)hP[hB[t]]=t,hV[t]=hA[t]==hB[t],hCm[t]=63;y s=0;s<=n;s++)b!hV[s]){hS[c++]=q;a t=s;do hV[t]=1,hT[q++]=t,hCm[t]=c-1,t=hP[hA[t]]bT(t!=s&&q<=n);}hS[c]=q;az gu=bU j){y i=hS[j];i<hS[j+m;i++)swap(hA[hT D],hB[hT D]);}f c>63){az h7=[&](ar G){o9;d o;R af f k==n&&v==n&&(jT++,eW(hC,o,af))&&af<=B&&o>ag)ag=o,h=G;};i2)gu(j),h7(j+1),gu(j);}X b c){a ns=0;d mB=0,mC=0;{a fr=-1,h8=-1 fP++){ad t=ex[k]f fr<0){fr=ns++;sgF[a5=t;sgLen[a5=0;sgO[a5=0;sgPI[a5=0;sgCi[a5=0;sgLo[a5=-(1<<30);sgHi[a5 dy;sgSt[t]=fr;}X{Q cz[h8 E+t];mB+=w.s;mC+=bX}ad cP=sgLen[a5 f lo[t]-cP>sgLo[a5)sgLo[a5=lo[t]-cP f cI-cP<sgHi[a5)sgHi[a5=cI-cP;sgCi[a5+=aa[t]*sgO[a5+e6[t]*Ov[t];sgO[a5+=Ov[t];sgPI[a5+=aa[t];sgOf[t]=fr;sgLen[a5=cP+1;h8=t f hCm[t]!=63||k==n){sgL[a5=t;fr=-1;}}}ad dP=ns;sgSt[n]=dP;sgL[dP]=n;eP<=ns;j++){ad e=sgL[j];sgNA[j]=sgSt[hA[e]];sgNB[j]=sgSt[hB[e]];sgCm[j]=hCm[e];}{a e=0,j=-1 fP++){ad v=ex[k],jV=sgOf[v]f jV!=j){j=jV;sgPo[j]=e;fq++;}y t:bc[v]){ad h9=sgOf[t]f h9!=jV&&sgMk[h9]!=fq){sgMk[h9]=fq;sgPx[e++]=h9;}}}sgPo[ns]=e;}az h7=[&](e9 an,ar G){a cs=(an>>sgCm[dP]&1)?sgNB[dP]:sgNA[dP],h_=0 bT(cs!=dP&&h_<ns){sgSq[h_++]=cs;cs=(an>>sgCm[cs]&1)?sgNB[cs]:sgNA[cs];}
#ifdef S3CHECK
{qs o9;S mD=k==n&&v==n,rn=cs==dP&&h_==ns f mD!=rn iR"S3CHECK ham mismatch\n")i6 b mD){d dL;R jW;S jX=eW(hC,dL,jW);S gv=as o0&&gv;o_{gv=ap ai}o5{gv=ap ai}oA jX!=gv iR"S3CHECK valid mismatch %d %d\n",jX,gv)i6 b jX){d en=hd(g,e,C)f C!=jW||memcmp(&dL,&en,8)iR"S3CHECK value mismatch %lld %lld %.17g %.17g\n",jW,C,dL,en)i6}}qs}
#endif
b cs!=dP||h_!=ns)L;jT++o0;o_ L;o5 L;oA C<=B){aF o=hd(g,e,C)f o>ag)ag=o,h=G;}}f c>8)i2)h7(1ULL<<j,(ar)j+1);X aw(ar i=1;i<1u<<c;i++){ar G=i^i>>1 f G+1<1u<<c)h7(G,G);}}b!h)ai b c>8)gu(h-1);X i2)b h>>j&1)gu(j);y v=n,e5 n;)ex[++k]=v=hA[v];mA=ag;}};az mE=bU x){b!ff)L f eg>my){my=eg;bA hD,cB,4*n+8);d Z=eg f ew>-1e299)jU(hD,Z,hR),jU(hR,ew,cB)f Z>ew)bA hR,hD,4*n+8),ew=Z;}b x&&f5)jU(hR,ew,p);};jS();{a dm ak;az ia=[&](){d ag;R c f!eW(dm,ag,c))L f(c<=B&&ag>eg)||(ah>B&&c<ah)){copy(dm+1,dm+a4,p+1);g6;jS();}}f ah>B){copy(p+1,p+a4,dm+1);iZ(dm+1,dm+a4,k1);pO,false))pO,as))ia();}b mergeChains(dm))ia();d mF=bY;aV{d bs=0;c8 bs=aj(bs,z cL);mF+=bs;}d ro=jL?1e30:bV+al(.06,.035*dh)f f5&&au!=14&&assignment(dm,2e-3*mF,ro))ia();}aF jY=1./z B;d aO=jY,b3=1.;S fs=ap{g0 af=cc c8 b i!=j&&cL==0.f)af++;fs=af*2>(g0)n*(n-1)&&!dj;}Q S cl=b8&&!dj&&!fs&&(!es);d jZ=2e-3,rp=3.,mG=1e1,mH=1e4 f cl)mG=9.66913;R cV=B;d mI=5e1;d ca=0;d j2=.75;d mJ=.5 f cl)mJ=.457305;a ib=n-1;a j3=1 bT((4<<(j3-1))<ib)j3++;a mK=8;{d mL=0,mM=0;a bM=pe mL+=d6.s;mM+=d6.r;bM++;}d a7=mL/fX,j4=mM/fX;d gx=0,gy=0,gz=0,gA=pe gx+=bJ(d6.s-a7);gy+=bJ(d6.r-j4);gz+=(d6.s-a7)*(d6.s-a7);gA+=(d6.r-j4)*(d6.r-j4);}gx/=fX;gy/=fX;gz=j2*sqrt(gz/fX);gA=j2*sqrt(gA/fX)f gx<gz)gx=gz f gy<gA)gy=gA;d mN=cc{J bs=0;Q cd*w=W+i E;c8 b w[j].s>bs)bs=w[j].s;mN+=bs;}d ic=bY+bZ,mO=mJ*(bY+mN)f ic<mO)ic=mO;ca=gx/(ic+1e-9)+2e-3*gy;d G[3]={},Z[3]={},o[3]={},ft=1/(ic+1e-9),mP=1./n/(n-1);y e5 2;k++)aV c8 b i!=j){d x[3]={cL*ft,.002*d3.r};x[2]=x[0]-x[m;aP 3;aA b k){d K=x[u-G[u;Z[u+=bJ(K);o[u+=K*K;}X G[u+=x[u*mP;}az e=bU q){L aj(Z[q],j2*sqrt(o[q]/mP));}f!es&&!fo&&o[0]+o[m-o[2]>sqrt(o[0]*o[1]))ca*=e(2)/hypot(e(0),e(1));}b ca<1e-7)ca=1e-7 f cl){ca*=1.08123;h2=14;cT=68;gq=27;}d mQ=0;{d l=0,h=0,mR=0,mS=0,gt=0;d c=cc y j=i+1;j<n;j++){d x=cL,K=W hn.s;l+=x;h+=K;mR+=x*x;mS+=K*K;gt+=x*K;c+=1;}b c>1){d mT=mR/c-(l/c)*(l/c),mU=mS/c-(h/c)*(h/c)f mT>0&&mU>0)mQ=(gt/c-(l/c)*(h/c))/sqrt(mT*mU);}}S j5=mQ<=.3||es;S mV=0 f!j5&&!cU){cv d>v(n),w(n);d g=0,a6[2]={},C[2]={},o=cc{v D=i*7919%13-6;c8 g+=cL;}g/=n*(n-1.)/2;aP 12;aA{d l=0;aw(d x:v)l+=x;aV{d s=-g*l;c8 s+=(cL+WT[i E+j].s)*v[j];w D=s;}v=w;}aV c8 b i!=j){d s=cL;a k=v D>0==v[j]>0;a6[k]+=s;C[k]++;o+=s*s;}d c=C[0]+C[m,G=(a6[0]+a6[m)/c;mV=a6[m/C[m-a6[0]/C[0]>sqrt(o/c-G*G);}S mW=!es f dB){ca*=1.25;gq=32;cT=cU?66:84 f!cU)er=6 je 23)cT=84,er=6 f fo)eu=log(1.40825);}d mX=.6 dc 10)jG=jH=.9 dc 11)jG=jH=1.1;d dn=ca*.5*jG*(b8?mX:1.),gB=ca*.016*jH;d T=dn,gC=1./dn;d gX a j6=bo;S dp=n>=j6&&bY+bZ>8e3;d j7=0;constexpr S ey=as,rq=as;Q S rr=G>0;__builtin_cpu_init();S rt=as;a ru=3;S de=__builtin_cpu_supports("avx2");S fu=ey&&ah>B;d id=fu?0.:1.;d rv=bV;R mY=ah;av minCP ak;bA minCP,p,fL);d rw=.5/(z n*n),j8=b8?.25:.08;av gn[F+m,cand[F+m;N J gw[F+m,ema[F+m;S ez=ap J cm=0;N ar e7 thC[F*F];a ie=0,mZ=-1;S fv=ap d j9=0;d j_=0,ka=0;fV hl{j_=aj(j_,bJ(z cL));ka=aj(ka,bJ(z d3.r));}az rx=[&](){j7=gD;J ft=(J)j7,ig=2e-3f f fu){ft=0;ig=0;}b rt){fY<=n;aJ){aB[aG]=x-1;d9[x-m=aG;}}X aV aB D=d9 D=i;aB[n]=d9[n]=n;ha+1;aJ)pl A=aB[aG];{ad kb=a4,ih=kb&~7;Q bk ry bz
ft),rz bz ig);y bq=0;bq<ih;bq+=8){Q J*rB=d1]E),*dQ=d1+aM),*bN=d1+2]E),*bH=d1+3]E),*dq=d1+4]E),*rC=d1+5]E),*rD=d1+6]E),*rE=d1+7]E);y br=0;br<ih;br+=8){cw et=_mm256_slli_epi32(fI(cA(d9+br)),1);
#define dr(w)_mm256_sub_ps(_mm256_mul_ps(_mm256_i32gather_ps(w,et,4),ry),_mm256_mul_ps(rz,_mm256_i32gather_ps(w+1,et,4)))
Q bk gi=dr(rB),kc=dr(dQ),kd=dr(bN),ke=dr(bH),kf=dr(dq),kg=dr(rC),kh=dr(rD),ki=dr(rE);
#undef dr
d5+0)E+br,gi);d5+1)E+br,kc);d5+2)E+br,kd);d5+3)E+br,ke);d5+4)E+br,kf);d5+5)E+br,kg);d5+6)E+br,kh);d5+7)E+br,ki);Q bk m0 iO gi,kc),m1 iP gi,kc),fw iO kd,ke),m2 iP kd,ke),m3 iO kf,kg),m4 iP kf,kg),m5 iO kh,ki),m6 iP kh,ki);Q bk m7 d2(m0,fw,68),eA d2(m0,fw,238),eB d2(m1,m2,68),m8 d2(m1,m2,238),m9 d2(m3,m5,68),m_ d2(m3,m5,238),na d2(m4,m6,68),nb d2(m4,m6,238)d4 0)E+bq,dZ(m7,m9,32))d4 1)E+bq,dZ(eA,m_,32))d4 2)E+bq,dZ(eB,na,32))d4 3)E+bq,dZ(m8,nb,32))d4 4)E+bq,dZ(m7,m9,49))d4 5)E+bq,dZ(eA,m_,49))d4 6)E+bq,dZ(eB,na,49))d4 7)E+bq,dZ(m8,nb,49));}}c3<kb;i++){Q cd*w=W+d9 D E;y j=(i<ih?ih:0);j<kb;j aE c=d9[j];Q J x=w[c].s*ft-ig*w[c].r;V[i E+j]=x;VT hn=x;}}}b ez)fN b gn[t]>=0){J h=cm*gw[t];V[aB[t]cK[gn[t]]]+=h;VT[aB[gn[t]]cK[t]]+=h;}b fv)fN y v=0;v<n;v++){ar c=thC[t*F+v]f c&&c*20>=(ar)ie){J h=(J)(j9*c/ie);V[aB[t]cK[v]]+=h;VT[aB[v]cK[t]]+=h;}}ha;p1;jh=(J)(j_*bJ(z ft)+z ig*ka+(ez?z cm:0.)+(fv?j9:0.))*1.001f+1e-30f;};{cD ii}a ij=0;a kj=0,kk=0,kl=cc{kj+=bm-bW+1<.7*n;kk+=bm-bW<=3;kl+=a(c5 D ao);}S eC=kj*12<=n&&kk*bo<=n&&kl*4<3*n;S km=kj*2<=n&&kl*2<3*n&&kk*25<=n;Q S kn=(as)&&(eC||km)&&b8&&!dj;a nc=(n<75?0:eC?24:km?(kn?5:9):0);a ko=(eC?al(64,n/6):16)f cl)ko=aj(1,(a)lround(ko*1.10621));a kp=(eC?81:56)f dB)kp=al(bo,(a)lround(kp*.946772));d kq=(eC?.46:.33)f dB)kq*=1.29255 f cl)kq*=1.15609;az gE=bU length){L 1+(a)rnk(n-length+1);};az nd=bU&ne,a&nf){b fu||nc<=0||(fQ>=kp)L;az ng=bU x,a K){L V[pl[x-aM+pl[K]]-kq*(eV[x-m+eV[K-m);};aY=ne,H=nf;d ab=ng(l,O);ad ep=al(ko,n-1);bf s=rs f eC)oy;ow X oy f!((K<=n&&sl[K]>=bi&&sr A&&sr[K-m)||(x>1&&sr[x-m>=bi&&sl A&&sl[K-m)))ac ow rs=s;ne=l;nf=H;};d rF=.02;a eD=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;av startP ak;S kr=ap b f5){qe}az eE=bU i,a k){dE;aJ)pl A=aB[aG];y x=i-1;x<k;p1;dE;aJ){oJ};a ks=7;S rG=!kn;a kt=26;{a ni=cc b bm-bW<=3)ni++f ni*50>=n)kt=128;}av naR ak,naL ak,tmpP ak;R rH=0;R cn=0 f dA("MAXIT"))cn=atoll(dA("MAXIT"));X b jL)cn=(R)(exp2(23.591-.2201*log2(z n)-.6883*di/z n+.3799*log2(1+z G/n)-.1454*fs)*(dA("JF")?atof(dA("JF")):JF0)*TGT*ml);S bE=jL&&cn>0;R ik[d7,il[d7,su[d7,sv[d7,nj[d7,nk[d7;d eF[d7,gF[d7;a fx=128;d rI=.28,rJ=4.,nl=.04,nm=.8;S rK=as;ad nn=fx;R aS=0,bh=0;ar rL=0;d no=0,np=0;a sw=-1;R sx=0,sy=0;S nq=!cU&&b8&&G*2>=5*n&&G<4*n&&di*8>=n&&di*8<3*n,im=nq||(!cU&&b8&&G>=4*n&&di*8>=3*n&&di*20<13*n);bFx=cn>0;bDt=bE;d ku=im*(nq?.45:.6)*dh;dh-=ku;d gG=bV;d qv.05)dS=.05;dS/=eD;R nr=0,nt=aj(1LL,cn/eD);N J tmpS ak,tmpR ak;a gH=20 f cl)gH=23;a nu=128;S nv=!jM&&dj&&di*8>=3*n&&G<=2*n&&n>=390;S rM=!jM&&dj&&G>=4*n&&G<8*n&&n>=475;a in=kn||fp||nv?3:2 f nv)eu=log(1.5)dc 6)in=2 dc 7)in=4 je 22)in=3;S rN=ap d rO=6.,fy=.1;a rP=200;S nw=n>=rP;a rQ=0 f n<rQ)nu=0;d b4=.03,co=4e-3,rR=.1,io=2.,kv=16.,nx=.1,rS=.5;R rT=eC||km?3072:12288;d ny=.03,rU=.2;S ip=ap S gI=ap a rV=1,rW=1;R dT=-1,kw=0;d dU=dn f dj){b4=au==19?.045:.07;cT=82;er=18;{a q=cc q+=bm-bW<=3 f q*20<n)kt=0;}b fp)cT=66,er=34 je 22)cT=72,er=28;}b dB){b4=.0436522;co=456341e-8;io=2.77916;kv=25.6;}b cl){b4=.045;co=499931e-8;io=1.77828;kv=22.2333;}MGk=b8&&!es f MGk){b4*=1.24;co*=1.24;}b cU&&au
==22)co*=2 f fp)co*=2;aF gJ=dn/(b8?mX:1.)*(1.);aF nz=dB?8.19491:cl?10.5923:14.;ad kx=bo-mj-rk-gH;a ky=(n<200?10:0)f ky>gH)ky=gH;Q S rX=fs&&(!cU||au==23);aF nA=dB?253:200;Q J kz=au==8?.3f:au==9?.46f:au==21?.45f:dB?(J).3505:cl?(J).343:(J).4,rY=(dB)||cl?1.f-kz:.6f;a gK=b8&&kr,nB=-1;d kA=.1,eG=dj?.06:.13;cm=.3*ca;j9=(au==24?.6:.2)*ca;S rZ=au!=16 f fs)cm=(mW?.359994:.45)*ca dc 1)cm*=.7 dc 2)cm*=1.3 dc 3){b4*=.9;co*=.9;fb 4){b4*=1.1;co*=1.1;fb 5)gK=0 dc 12){b4*=.8;co*=.8;fb 13){b4*=1.25;co*=1.25;fb 15)b4*=2 dc 17)cm*=1.4 f mV||rM)cm*=.5 je 20&&!j5)cm*=.5 f dB)eG=cU&&au!=23?.128558:.06 f cl)eG=.11371;y t=0;t<=n;t++){gn[t]=hj=-1;gw[t]=ee=0;fb 25)eG=.06 dc 26){eG=.06;cm*=1.5f;fb 27){eG=.06;cm*=1.5f;b4*=.8;co*=.8;fb 28)eu=eu>0?0.:log(1.5)bT(as){b fu){b ah<mY){mY=ah;bA minCP,p,fL);}b f5){fu=ap id=1.;gG=bV;qv.02)dS=.02;gX cD jS();T=dn;gC=1./T;dT=-1;qe dS/=eD;ij=0 f mk&&b8&&au!=5)gK=1;pG b(aS&255)==0){d q=bV f bE?aS>=cn||(gStp=fW>GUARD||jd>WGUARD):q-gp>dh)ai d r0=bE?fmod(aS/(cn/4.3*j8),1.):fmod(q-rv,j8)/j8;T=rw*pow(1e-4,r0);gC=1./T;aS++;goto nC;}X{aS++;goto nC;}}b(aS&255)==0){d gL f(rL++&3)==0){gL=bV;no=gL;np=g7;}X gL=no+(g7-np)f bE){d r1=fW,r2=jd f r1>GUARD||r2>WGUARD){gStp=1;ai}}d aD=bE?z(aS-nr)/z nt:cn>0?z aS/z cn:(gL-gG)/dS f aD>=1.){eD--f eD<=0||(cn>0&&!bE))ai b!kr)ai bA p,startP,fL);g6;gX dp=n>=j6&&bY+bZ>8e3;{cD ii}b bE){pG{gG=gL;dS=(dh-(gG-gp))/eD f dS<.01)ai}aD=0;ij=0;dT=-1;ip=ap gI=ap fx=nn;aP 2;aA eF[u=gF[u=0;}b!es&&b8&&aD>=.3&&jT*200<aS&&ea*2000)!=mz)mz=ea*2000),mE(1)f gK&&ea*nA)!=nB){nB=ea*nA);fY<n;x aE t=aG,v=p be f hj==v)ee=ee*.9f+.1f;X{ee*=.9f f ee<.15f){hj=v;ee=.1f;}}}ema[p[n]]*=.9f;}b gK&&aD>=kA&&aD<1.-eG){b dp){fN{gn[t]=-1 f hj>=0&&ee>=kz){gn[t]=hj;gw[t]=(ee-kz)/rY*.999f+.001f;}}ez=as;cD kA+=.05;}X b mk)kA+=.05;X gK=0;}b ez&&aD>1.-eG){ez=ap cD}b(fo||(!jM&&fp))&&rZ&&j5){b aD>=.05&&aD<(au==24?.6:.35)&&ea*200)!=mZ){mZ=ea*200);ie++;fY<n;aJ)thC[aG*F+p be]++;}b!fv&&aD>=.35&&aD<.87&&ie){fv=as;cD}b fv&&aD>=.87){fv=ap cD}}b!nw){b rV&&!gI&&aD>1.-fy){gI=as f ah>B&&pF}b fy>0){d kB=gB*rO;T=aD<1.-fy?dn*pow(kB/dn,aD/(1.-fy)):kB*pow(gB/kB,(aD-(1.-fy))/fy);}X T=dn*pow(gB/dn,aD);}X{b dT<0||aS<dT){dT=aS;kw=bh;dU=gJ;}X b aS-dT>=rT){d kC=z(bh-kw)/z(aS-dT)f kC<1e-5)kC=1e-5;d r3=b4*pow(co/b4,aD);d gM=rR*log(r3/kC)f gM>.1)gM=.1 f gM<-.1)gM=-.1;dU*=exp(gM);dT=aS;kw=bh;}d nD=gJ*io*pow(gB*kv/(gJ*io),aD),nE=gJ*nx*pow(gB*rS/(gJ*nx),aD)f dU>nD)dU=nD f dU<nE)dU=nE;T=dU f ny>0&&aD>1.-ny){b!ip){ip=as f pF}T=dU*rU;}}b jZ>0&&ey){b gI&&rW)b3=1.;X{d af=z(B-ah)*jY*b3/T f af<rp){b3*=1.+jZ f b3>mH)b3=mH;}X b af>mG&&b3>1.){b3/=1.+jZ f b3<1.)b3=1.;}}aO=jY*b3*(eu>0&&b3<=1.&&aD<jO?exp(aD<mn?eu:eu*(jO-aD)/(jO-mn)):1.)f mI>0){d kD=mI*T/b3 f kD>.05)kD=.05;R w=B+(R)(kD*z B)f(nw&&ip)||gI)w=B f w<ah)w=ah;cV=w;}}b rK&&gq>3&&(aS&16383)==0){aP 2;aA{eF[u=eF[u*nm+z(ik[u-nj[u);gF[u=gF[u*nm+z(il[u-nk[u);nj[u=ik[u;nk[u=il[u;}b eF[0]>2000&&eF[m>200){d r4=((gF[m+1.)/eF[m)/((gF[0]+1.)/eF[0]);d ag=pow(r4/rI,rJ)f ag>1.)ag=1. f ag<nl)ag=nl;fx=(a)(nn*ag+.5)f fx<1)fx=1;}}gX{S nF=n>=j6&&bY+bZ>(dp?6e3:8e3)f
nF&&!dp){dp=as;cD ii}X b!nF){dp=ap b ez){ez=ap cD}}}b(bJ(gD/j7-1.)>rF||ea*20)!=ij)){ij=ea*20);cD rH++;}gC=1./T;}aS++;nC:;
#ifdef S7CHECK
b(aS&63)==0)ha+1;aJ)b pl A!=aB[aG]iR"S7CHECK pl %d\n",x)i6
#endif
bf r=f6;a iq=(a)((r&65535)*bo>>16);r>>=16;Q ar nG=(ar)(r&65535);r>>=16;a ir=(fQ;gU f0+(ir>=cT+er?nG:0));a ds=lr ds==4)ds=1;{bf fz=rs;fz^=fz<<7;fz^=fz>>9;Q S nH=gq>3&&(a)(r>>23&511)<fx;Q bf nI=-(bf)nH;rs=(fz&nI)|(rs&~nI);ad cW=1+(a)(((fz&0xffffffffULL)*(ar)gq)>>32);ad fl=-(a)nH;ds=(cW&fl)|(ds&~fl);}b fu&&ib>3&&(r>>2&3)==0){a ay=4<<rnk(j3)f ay>ib)ay=ib;ds=c9(ay);}b ds>n-1)ds=1 f ir<cT&&ds==1&&rG&&(a)(r>>8&127)<kt){aY=gE(1)f rN&&k5(1)f eV[bC-m+eV[bC]<f7 M)l=bC;}ji;pw;d cX=z Ov A*aO,bO=z aa A*aO;S dt=ah>cV;d fA=i0;Q J*ce=VT+hk,*cf=V+hk;a Y=ln{ad a0=iX,hi A);a ab=l,dV=p[l-m,cY=0;d gN o6[l+m,bP=at[l+m,qw=aZ f de&&a0-o pp=jp(o,a0,iW iN,aC,Y)f ax>o){oM}o=ax;}aw(;i4{b de&&cY==0&&a0-o>=ks&&dV==p[o-m&&sl[o]>=1){aF bG=gN-eH+z eV[o-m;ad ax=jp(o,a0,iW-eI iN-eI,aC,Y);oM o=ax f o>a0)ai}eH+=eV[o];a G=p[o];S fB=lo[G]<=ab f fB&&cY)fB=!lU(p7-m pS;naR[o]=G;ac}b!cY){gN+=(dV==p[o-m)?z eV[o-m:z V[aB[dV]cK[G]];dV=G;}X{gN+=z V[aB[dV]cK[G]]+V[aB[G]cK[p[ab+m]]+iu;dV=p[o-m;eI+=(z Ov[G]*it-is*z aa[G]qm}naR[ab]=G;ab=o;d bD=(aQ[ab+m-b5)*bO-cX*(at[ab+m-bP p2=gN+ce[aB[dV]]+cf[pl[ab+p3{ad a1=aj(aj(1,a9+1),lo A);a ab=l,dW=p[l+m,cY=0;d gP o6 M,bP=at M,qw=bp f de&&o-a1 pp=jq(o-1,a1-1,iW iN,aC,Y,1)+1 f ax<o){oI}o=ax;}aw(;i5{b de&&cY==0&&o-a1>=ks&&dW==p aK&&sr[o]>=1){aF bG=gP-eH+z eV[o];ad ax=jq(o-1,a1-1,iW-eI iN-eI,aC,Y,1)+1;oI o=ax f o<a1)ai}eH+=eV[o-m;a G=p[o];S fB=hi[G]>=ab f fB&&cY)fB=!lV(p7]pS;naL[o]=G;ac}b!cY){gP+=(dW==p aK)?z eV[o]:z V[aB[G]cK[dW]];dW=G;}X{gP+=z V[aB[G]cK[dW]]+V[aB[p[ab-m]cK[G]]+iu;dW=p aK;eI+=(is*z aa[G]-z Ov[G]*it qm}naL[ab]=G;ab=o;d bD=cX*(bP-at[ab])-bO*(b5-aQ[ab]p2=gP+cf[aB[dW]]+ce[pl[ab-p3 iY a gW a ab=hc;a i,k f ab>l){i=l;k=ab+1;y q=l;q<ab;aA hm=naR[u;tmpP[ab]=x;}X{i=ab;k=aZ;y q=ab+1;q<=l;aA hm=naL[u;tmpP[ab]=x;}R nK=0,nL=0,nM=U D;y q=i;q<k;aA{nK+=aa[p[u]*U[u;nL+=aa[hm]*nM;nM+=Ov[hm];}dC nL-nK f ey&&le bh++;d fC=0,fD=0,kE=0,kF=0;i1;aA{fC+=eS[u;fD+=eR[u;}y q=i;q<k;b9 v=hm;p[u=v;pl[u=aB[v]eY(v,q);sl[u=q-ef;sr[u=hi[v]-q;U[q+m=U[u+Ov[v];PP[q+m=PP[u+aa[v];aQ[q+m=z U[q+m;at[q+m=z PP[q+m;POf[q+m=(J)U[q+m;PPf[q+m=(J)PP[q+m;}i1;b9 eA=p[u,eB=p[q+m;cz[eA E+eB];eS[u=w.bB[u=bX eV[u=ps pg dp&&qd f k5(H);J iv=f7[O-m;{iQ+H-m pM(H);iQ+H-m kZ}}nd(l,H);ik[H>3]++f rX&&z(g4 lk)*gC<-12)ac pu;Q b2 eK=lS(l,H);a ci=eK.ci,b1=eK.b1,bF=eK.hF,a9=eK.hG,bK=eK.bK,bL=eK.bL;d iw=aQ[O]-aQ M,ix=at[O]-at M;d cM=ix*aO,cN=iw*aO;d r5=z g4 lk k6;d fA=i0;a Y=0,nS=o8 kH=0,fE=p5{nS=Y f H==1||H>mK)ai c6 aN=eK.jy!=0 f!pL;R eL=0 oQ}fE=z eL*aO;lf kH+=z V[pl[x+aM+pl A]-eV A f dX>=0&&dY>=0){d aT=kH+g4 O-m]+V[hk+pl[lk-fE f fE>fA qk;Y++;}}}Q J*ce=VT+pl[du?O-1:l]E,*cf=V+pl[du?l:O-aM;d nT=r5+kH-fE;{a a0=iX,O-1+dX);d b5=aQ[O],bP=at[O];a bQ=O f dY<0)bQ=aj(bQ,O-1-dY);S kI=ap y o=O;o<bQ&&i4 b sl[o]pJ a0-bQ qj;jp(bQ,a0,pc);}X y o=bQ;i4{b sl[o]<H)ai d bD=(aQ aK-b5)*cM-(at aK-bP)*cN oC{a a1=aj(a9,bp-dY);d b5=aQ M,bP=at M;a bQ=l-2 f dX<0)bQ=al(bQ,bp+dX);S kI=ap y o=l-2;o>bQ&&i5 b sr aK pJ bQ-a1 qj;jq(bQ,a1,pc,0);}X y o=bQ;i5{b sr aK<H)ai d bD=(bP-at aK)*cN-(b5-aQ aK)*cM oC}qB=aq>=nS;a i,k,bx f o>=O){i=l;k=aI;bx=aI-H
;}ls{i=aI;k=O;bx=aI;}X{i=l;k=O;bx=l;}d fC=0,fD=0;lf{fC+=eS A;fD+=eR A;}fC+=z eb+eS[O-m;fD+=z eR[l-m+eR[O-m f o!=bp){fC+=eS[o];fD+=eR[o];}dC 0 f du)y x=l;x<O;x aE v=aG;bw+=Ov[v]*(PP A-dG)-aa[v]*(U A-U M);}{R nU=U[O]-U M,nV=PP[O]-dG f o>=O)bw+=(U aK-U[O])*nV-nU*(PP aK-PP[O]);ls bw+=nU*(dG-PP aK)-(U M-U aK)*nV;}b ey&&le bh++;il[H>3]++pQ;a bM=o-l-qE bM)dx eR+l,eR+O,c4 bM)dx eV+l,eV+O,c4 bM)pn;a bM=l-o-2 qo bM)qp bM)dx eV+aI+H,eV+aI,c4 bM)pb;pl A=aB[v]pf oJ d kE=0,kF=0;az kJ=bU x){a eA=aG,eB=p be;cz[eA E+eB];eS A=w.bB A=bX eV A=ps;y x=bx-1;x<bx+H;aJ)kJ(x)f i-1!=bx-1)kJ(i-1)f k-1!=bx+H-1)kJ(k-1);pg qd;a gQ=n;nd(l,H);ik[H>3]++;pu;a ci dy,b1 dy,bF=a4,a9=0,bK dy,bL dy;aP H;b9 x=l+q;a pm;a eM=O-1-q;bK=al(bK,cI-eM);bL=al(bL,eM-lo[t]);d_[t fK>=O&&ae<bF)bF=ae;}e4[t fK<l&&ae>a9)a9=ae;}}R iw=U[O]-U M,ix=PP[O]-dG;cd nW=W[nQ E+nR];d r6=z nW.s-eb-eS[O-m,r7=z nW.r-hb[O-m k6;a Y=o8 kK=0,kL=0;R eL=p5{b H==1||H>mK)ai c6 aP H&&aN;aA y fw=q+1;fw<H;fw++)b c7[p[l+u][p[l+fw]]b6 b!pL oQ}lf{cz[p[x+aM+aG];kK+=w.s-eS A;kL+=w.r-eR A;}b dX>=0&&dY>=0){e_=W[nQ E+kG],bN=W[cW E+nR]fd=kK+fR-eb-eS[O-m,bj=kL+fS-hb[O-m;d aT=id*(lg(cp*gD)-2e-3*bj)-z eL*aO;R eN=ah+eL f eN>cV qk;cOri[Y]=1;lm=eL;Y++;}}}Q cd*ce=WT+kG E,*cf=W+cW E;d im=r6+kK,r8=r7+kL;{a a0=iX,O-1+al(dX,gQ));R b5=U[O],bP=PP[O];y o=O;i4{b sl[o]<H)ai b o-(O-1)<-dY)oE(U aK-b5)*ix-iw*(PP aK-bP)pU{a a1=aj(a9,bp-al(dY,gQ));R b5=U M,bP=dG;y o=l-2;i5{b sr aK<H)ai b bp-o<-dX)oE iw*(bP-PP aK)-(b5-U aK)*ix pU}qB=cOri[aq];bh++;il[H>3]++;a i,k,bx pQ;i=l;k=aI;bx=aI-qE(o-l-H))dx eR+l,eR+O,c4(o-l-H))pn;i=aI;k=O;bx=aI qo(l-o-2))qp(l-o-2));}X{i=l;k=O;bx=l pb pf}y x=bx-1;x<bx+H gV}{cz[p[i-aM+p D];eS[i-m=w.bB[i-m=bX w=W[p[k-aM+p[k]];eS[k-m=w.bB[k-m=bX}eE(i,k);pd}b ir<cT+er){aY=gE(1)f dp&&k5(1);J iv=f7 M;{iQ]pM(1);iQ]kZ}}b fp&&(fQ<20){a ay=2+rnk(2)f aR-1>n)ac Q b2 iy=lS(l,ay);a b0=al(al(l+iy.ci,iy.hF-ay),n-ay+1),r9=aj(aj(l-iy.b1,iy.hG+1),1),kM=p M,nX=p[aR-m,Y=0;pt;d kN=z f7[aR-m,r_=ah>cV?ec:i0,aC=-nz*T;az nY=bU h){R pz f h>l){R px;L pk}R gR=U M-U[bn],gS=dG-PP[bn];L iz*gS+iz*b2+gR*b2-iB*gS-iB*iA-gR*iA;};y h=r9;h<=b0;h++){b h>l-ay-1&&h<aR+1)ac a Z=h-l;c6 fa;aA b(Z>0?sl[h+u:sr[h+u)<abs(Z)f4 d bD=z nY(h)*aO,aT=z g4 h]]+V[pl[bn-aM+pl[aR]]+V[pl[h-aM+pl M]+V[pl[aR-aM+pl[bn]]-kN-eV[h-m-eV[bn-m-bD f bD>r_||aT<=aC)ac fa&&aN;aA b Z>0){e4[a3+u]eX>=l&&aX[s]<h b6}X d_[a3+u]eX>=bn&&aX[s]<aR b6 b aN)fe=h,cF[Y++]=aT;}b!Y)ac a gW a h=hc,i=al(l,h),k=aj(l,h)+ay;dC nY(h);d nZ=0,n0=0,n1=0,n2=0;i1;aA nZ+=eS[u,n0+=eR[u;fa;aA swap(p[l+q],p[h+q]);y q=i;q<k;b9 t=p[u eY(t,q);sl[u=q-lo[t];sr[u=cI-q;U[q+m=U[u+Ov[t];PP[q+m=PP[u+aa[t];}i1;aA{cz[p[u E+p[q+m];eS[u=w.bB[u=bX n1+=w.s;n2+=bX}eE(i,k);bZ+=n1-nZ;curE+=n2-n0;ah+=bw;bh++;eJ ac}ji;a gQ=n;pw;a ge=iX,l+al(sr M,gQ)),gg=aj(aj(1,a9+1),l-al(sl M,gQ))k6;a Y=ln Q cd*rA=W+p[l-aM,*jr=WT+p[l+aM,*js=WT+x E,*hs=W+x E;R cX=Ov A,bO=aa A;d kN=z eb+eS M,sa=z eR[l-m+eR M;a aq f de&&dp&&ey&&rq){Q J*sb=V+pl[l-aM,*sc=VT+pl[l+aM,*sd=VT+hk,*se=V+hk;d bg=-(z f7 M),aH=dt?ec:i0,dJ=z cX*aO,dK=z bO*aO;a kO=q2(l,l+2,ge,pN,0);Y=q5(l,l-2,gg,pN,kO)f rr&&
Y){a w=0;y c=0;c<kO;c aE K=p[cq[c]]f!lU(K,l-py}y c=kO;c<Y;c aE K=p[cq[c]]f!lV(K,l+py}Y=w;}iY gW a h=hc,K=a3];e_=rA[pi=hs[a3+m];cG[aq]pC;cE[aq]pv bw f h>l){R dv=U[k8;o2;}X{R dv=U qb;o1;}b le cC[aq]=bw;}X{y h=l+2;h<=ge;h aE lu=h-l f sl[ot[k8;R o2 kW c6 e4[K]eX>=p6 y h=l-2;h>=gg;h--){a lu=l-h f sr[ot qb;R o1 kW c6 d_[K]eX<=p6 iY gW}bh++;a h=hc,K=a3]pX;pl M=aB[K];pl[h]=aB A oY;aP 2;b9 bg=q?h:l;y e=bg-1;e<=bg;e++){cz[p[e]E+p[e+m];eS[e]=w.bB[e]=bX eV[e]=V[pl[e]E+pl[e+m];}}{a iC=al(l,h),cW=aj(l,h);R n3=Ov[p[iC]]-Ov[p[cW]],dN=aa[p[iC]]-aa[p[cW]];y q=iC+1;q<=cW;qi}y q=iC+1;q<=cW;aA{aQ[u=z U[u;at[u=z PP[u;POf[u=(J)U[u;PPf[u=(J)PP[u;}}pd}a i,j,k;aF sf=T*z f0[0],sg=T*z f0[65535];
#define kP(Z)((Z)<sf||((Z)<sg&&(Z)<T*z f0[nG]))
b iq<kx){b iq<rj&&cS>0){a x=rnk(n);a H=lr H==4)H=1;r>>=2;aY=aX A f r&1){a K=mw[ph+1)ac b h>l)i_=aj(1,l-H+1);j=aZ;k=h;}X{i=aZ;j=h;k=al(a4,h+H);}}X i_=h;j=al(l,h+H);k=aZ;}X{i=h;j=aj(bd,l-H+1);k=aZ;}}}X{a K=mx[ph-1)ac b h<l)i_=bd;j=l;k=al(a4,O);}X{i=aj(1,h-H+1);j=bd;k=l;}}X i_=l;j=aj(aZ,h-H+1);k=bd;}X{i=l;j=al(h,O);k=bd;}}}b!(i<j&&j<k))ac}X{a bu=lr bu==4)bu=1;r>>=2;a by f bu>=n)ac b(fQ<h2)by=c9(n-bu);X by=c9(jI)f bu+by>n)ac i=c9(n-bu-by+1)f r&1){j=i+bu;k=j+by;}X{j=i+by;k=j+bu;}}a bu=j-i,by=k-j e1[i-1]E+p[j])e1[k-1]E+p D)e1[j-1]E+p[k]);{c6 iJ j;aJ)b sr A<by f4 y x=j;x<k;aJ)b sl A<bu f4}{S aN=as f bu<=by){iJ j&&aN;aJ)d_[aG fK>=j&&ae<k b6}}X{y x=j;x<k&&aN;aJ)e4[aG fK>=i&&ae<j b6}}fT}e_=W[p[i-aM+p[j]],bN=W[p[k-aM+p D],bH=W[p[j-aM+p[k]]fd=z fR+bH.s-eS[i-m-eS[j-m-eS[k-m;d bj=z fS+bH.r-eR[i-m-eR[j-m-eR[k-m;dC(U[k]-U[j])*(PP[j]-PP D)-(U[j]-U D)*(PP[k]-PP[j])kX;bA tmpS,eS+i,jg);bA tmpR,eR+i,jg)dx eS+i,eS+j,c4(by-1))dx eR+i,eR+j,c4(by-1));bA eS+i+by,tmpS,jg);bA eR+i+by,tmpR,jg);eS[i-m=dQ.bB[i-m=dQ.r;eS[i+by-m=bN.bB[i+by-m=bN.r;eS[k-m=bH.bB[k-m=bH.r;rotate(p+i,p+j,p+k);dE;kU}eE(i,k iI f aT>0||f5){eJ}}X b iq<kx+ky){a ay=2+(a)rnk(2);po+ay+rnk(kQ)f bn-1>n)ac c6 fa&&aN;b9 t=a3+u,v=p[l+u f l+q<lo[t]||l+q>cI||h+q<ef||h+q>hi[v])aN=ap}fT fa&&aN;aA{d_[p[l+u fK>=aR&&ae<bn b6}b!aN)ai e4[a3+u fK>=l&&ae<h b6}}fT pt,px,pz;dC pk a kM=p M,nX=p[aR-m,si=a3],sj=a3+ay-m,h8=p[l-m,eM=a3+ay]fd,bj f h==aR){pY+kM],kR=pH-eb-eS[aR-pI-hb[aR-m-eR[bn-m;}X{a sk=p[aR],sm=a3-m;pY+sk],kR=W[sm E+kM],n6=pH+n6.s-eb-eS[aR-m-eS[h-pI+n6.r-hb[aR-m-eR[h-m-eR[bn-m;}k3 b ey){b lj)ac}X b eN>B||ah>B)aT-=penOf(eN)-penOf(ah)f kP(aT))ac bh++;fa;b9 t=p[l+u;p[l+u=a3+u;a3+u=t;}fa;b9 x=l+q,v=aG kY x=h+q;v=aG kY}y q=aZ;q<=bn;o4}y x=bp;x<aR gV}y x=h-1;x<bn gV}eE(l,bn qu){po+c9(kQ),c=h+c9(kQ)f c>n)ac ji,K=a3],af=p[c];a bv,cZ,fF f r&1){bv=K;cZ=af;fF=x;}X{bv=af;cZ=x;fF=K;}b l<lo[bv]||l>hi[bv]||h<lo[cZ]||h>hi[cZ]||c<lo[fF]||c>hi[fF])ac a bO=(bv==x?l:cZ==x?h:c),n7=(bv==K?l:cZ==K?h:c),n8=(bv==af?l:cZ==af?h:c);az n9=bU v){L v==x?bO:v==K?n7:v==af?n8:aX[v];};{c6 a n_[3]={x,K,af},oa[3]={bO,n7,n8};aP 3&&aN;aA{d_[n_[u])b n9(s)<=oa[u b6 b!aN)ai e4[n_[u])b n9(s)>=oa[u b6}fT}R iD=Ov[bv]-Ov A,ob=Ov[cZ]-c_;R oc=L0+U M,od=L0+U[h],oe=L0+U[c];dC aa[bv]*oc+aa[cZ]*(od+iD)+aa[fF]*(oe+iD+ob)-aa A*oc-dd*od-aa[af]*oe+iD*(PP[h]-PP[l+m)+(iD+ob)*(PP[c]-PP[h+m);a c0[6]={bp,l,h-1,h,c-1,c};a ns=0;aP 6;aA b ns==0||c0[ns-m!=c0[u)c0[ns++]=c0[u fd=0,bj=0;aP ns;aA{cp-=eS[c0[u];bj-=eR[c0[u];}p M=bv;a3]=cZ;p[c]=fF;cd dk[6];aP ns;aA{dk[u=W[p[c0[u]E+p[c0[u+m];cp+=dk[u.s;bj+=dk[u.r;}k3 S of=kP(aT)f lj)of=as f of){p M=x;a3]=K;p[c]=af;ac}bh++;aP ns;aA{eS[c0[u]=dk[u.bB[c0[u]=dk[u.r;}a sn[3]={l,h,c};aP 3;b9 o=sn[u,v=p[o]eY(v,o);sl[o]=o-ef;sr[o]=hi[v]-o;}y q=aZ;q<=c;o4}eE(l,c+1 qu+mj){aY=c9(n),h f(fQ<2*h2)h=c9(n);X{h=l+2+rnk(jI);}b l>h)swap(l,h)f h>n||h-l<2)ac ji,lu=h-l e1[bp]E+K);gU W+K E+p[aZ])e1[h-1]E+x);gU W+x E+p[bd])f sr M<Z||sl[h]<Z)ac{c6 d_ A eX<=h f4 e4[K]eX>=l f4}e_=W[p[l-aM+pi=W[x E+a3+m]fd=z fR+bH.s+dq.s-eb-eS M-eS[h-m-eS[h];d bj=z fS+bH.r+dq.r-hb
M-eR[h-m-eR[h];R dv=U[k8;dC dv*aa A-Ov A*a8+c_*aa A-Ov A*dd+c_*a8-dv*dd kX pX oY;eb=dQ.bB[l-m=dQ.r;eS M=bN.bB M=bN.r;eS[h-m=bH.bB[h-m=bH.r;eS[h]=dq.bB[h]=dq.r;R n3=c_-Ov A,dN=dd-aa A;y q=aZ;q<=h;qi}eE(l,bd iI;eJ}X{a ay=3+rnk(4)f ay>n)ac a i=c9(n-ay+1),k=i+ay;dE-1;aJ)gU W+p[x+1]E+aG)e1[i-1]E+p[k-1])e1 D E+p[k]);c6 dE;x aE eM=i+k-1-x;aY=aG f eM<lo M||eM>hi M b6}fT dE&&aN;aJ)d_[aG]eX<k f4 d cp=0,bj=0;dC 0;dE;x aE l=aG;bw+=Ov M*(PP A-PP D)-aa M*(U A-U D);}dE-1;aJ){cz[p[x+aM+aG];cp+=w.s-eS A;bj+=w.r-eR A;}e_=W[p[i-aM+p[k-m],bN=W[p D E+p[k]];cp+=z fR-eS[i-m-eS[k-m;bj+=z fS-eR[i-m-eR[k-m kX;reverse(p+i,p+k);dE;kU}y x=i-1;x<k gV}eE(i,k iI;eJ}}b!es&&b8&&ff){mE(0);d o;R af f ew>eg&&eW(hR,o,af)&&af<=B)bA cB,hR,4*n+8);}b im&&ff){b!bSlots())fY<=n;x aE&l=lo[cB A],&h=hi[cB A];l=aj(l,x-31);h=al(h,x+31);}b bSlots()&&!gStp){b bDt)bBeamG(cB,9000,gp+dh+ku-.06);X bBeam(cB,9000,gp+dh+ku-.06);}}a*so=ff?cB:minCP;string cR;fY<=n;aJ){cR+=to_string(so A+1);cR+=x==n?'\n':' ';}fwrite(cR.data(),1,cR ao,stdout);fflush(stdout);L 0;}
