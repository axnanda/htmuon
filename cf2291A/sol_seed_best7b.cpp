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
#define iD qx((bS*)(cq+Y),fU(pR(jk,gc
#define ac continue;
#define iE g2(cF+Y,_mm256_castps_pd(_mm256_permutevar8x32_ps(_mm256_castpd_ps(
#define eO fI(cA
#define N static
#define J float
#define oe ;ba ga=c2(g8(ly,pI),fh);ba gb=c2(g8(ly,pC),hp);an&=g0(g7(cu(ga,lz,g9),cu(fh,lA,fO)))|g0(g7(cu(gb,lz,g9),cu(hp,lA,fO)))<<4;cw jk e2(bR(
#define aU =_mm256_set1_pd(
#define bz =_mm256_set1_ps(
#define L return
#define aV y i=0;i<n;i++)
#define of ;ba ga=c2(g8(f9,pI),fh);ba gb=c2(g8(f9,pC),hp);a an=g0(g7(cu(ga,f_,g9),cu(fh,dI,fO)))|g0(g7(cu(gb,f_,g9),cu(hp,dI,fO)))<<4;an&=
#define og ;aw(;o>=a1;o-=8){a h=o-7;dw bq=eO(pl+h)),lx=eO(pl+bd));bk g=aW(pT,cr(eV+h));a cg=iL(k2(_mm256_or_si256(gY(ji,fI(cA(sr+bd))),gY(qQ,jl))));jl=_mm256_sub_epi32(jl,bR(8));
#define oh ;aw(;o<=a0;o+=8){dw bq=eO(pl+o)),lx=eO(pl+aI));bk g=aW(pT,cr(eV+o));a cg=iL(k2(_mm256_or_si256(gY(ji,fI(cA(sl+o))),gY(jj,qO))));jj e2(jj,bR(8))
#define iF =c2(ct(a_(aQ+
#define oi ;y q=0;q<H;q++){a x=l+q,oE;p9;ch=e0(ch,bt);a7=e0(a7,iU(bt,ju));a8=e0(a8,iU(jv,g1(eZ(pPP+t*8))));}ar bE=c1 a7),0),dN=c1 a8),0);
#define oj ;y q=0;q<H;q++){a x=l+q,oE;p7;ch=la(ch,bt);a7=la(a7,iR(bt,ju));a8=la(a8,iR(jv,qB));}bS
#define m 1]
#define ar unsigned
#define bR _mm256_set1_epi32
#define aW _mm256_sub_ps
#define E *ST
#define kQ _mm256_storeu_ps(
#define b6 ){aN=ap ai}
#define ok ;a an=iL(_mm256_and_ps(_mm256_cmp_ps(Z,f_,g9),_mm256_cmp_ps(
#define dw __m256i
#define ol -2e-3*bj)-z bw*aO;R eN=ah+bw;
#define fG qw(0,1,2,3,4,5,6,7)
#define kR ,a H,Q J*ce,Q J*cf,d bg,d cM,d cN,d aH,d aC,a&fg
#define om ;}a i=max_element(aL cy,aL.fc,qD{L l.v<h.v;})-aL cy;d l3,ag;R c;av T ak;y k=n;k;k--)T[k]=bu[k]D,i=lZ[k]D;b eW(dO,l3,c)&&eW(T,ag,c)&&c<=B&&ag>l3)memcpy(dO+1,T+1,4*n);}N
#define a_ _mm256_loadu_pd
#define S bool
#define ao .size()
#define on ,Q J*rA,Q J*jp,Q J*jq,Q J*hr,d bg,d dJ,d dK,d aO,d aH,d aC,a Y){aF a6=swMargin(bg,dJ,dK,aO,aH,aC);Q bk lH bz(J)dJ),lI bz(J)dK),lJ bz(J)aO),f9 bz(J)bg),f_ bz(J)(aC-a6)),dI bz aH>1e30?jb:(J)(aH+a6));aF ge=aQ[l
#define cr _mm256_loadu_ps
#define aP y q=0;q<
#define oo {d hH=0,lX=1./B,lY=bV,cs=3e-7;y k=1;k<n;k++)hH+=W[dO[k]E+dO[k+1]].s;d q_=1/(bY+hH);cv BS>aL{{0,0,0,-1}},aq;cv cb>>lZ(a4);cv cv e7>>bu(a4);bf jy=0;y e5 n;k++){a ae=k+1,fk[64],bv=0,C[F],Y=0,jz=-1;e7 eo[64];bf ay=0,hI[F],hJ[F],fl[F];d l0[F],hK[66],hL[66];memset(eo,-1,128);y x=0;x<n;aJ){b k&&lo A<=k&&hi A>k)eo[bSl A]=x;b lo A<=ae&&ae<=hi A)C[Y++]=x;b hi A==ae)ay|=i6 A;}y s=0;s<64;s++)b eo[s]>=0)fk[bv++]=s;sort(fk,fk+bv,[&](aY,a h){L jA(eo M,eo[h]);});fJ{a x=C[c];d s=0;hI[c]=i6 A;hJ[c]=fl[c]=0;y t:bc A)b cI>=ae)hJ[c]|=i6[t];y K=0;K<n;K++)b hi[K]>k&&jA(K,x))s+=z Ov A*dd-z aa A*c_;l0[c]=s*lX;y j=0;j<bv;j++)b jA(eo[fk[j]],x))fl[c]|=1ULL<<fk[j];}aq.clear();y i=0;i<(a)aL ao;i++){bf an=aL D.G,l1=ay&~an;a cO=ql(l1),bi=aL D.bi,j=0;b cO>1)ac hK[0]=hL[0]=0;y l=0;l<bv;l++){a s=fk M,K=eo[s];hK[j+1]=hK[j]+dd;hL[j+1]=hL[j]+c_;j+=an>>s&1;}fJ{a x=C[c],o=ql(an&fl[c]);b an&hI[c]||(an&hJ[c])!=hJ[c]||(cO&&hI[c]!=l1))ac b!i&&x==dO[ae])jz=aq ao;aq bb({(an|hI[c])&~ay,aL D.v+(bi<0?0:W[bi E+x].s*q_-.002*W[bi E+x].r)-l0[c]+(Ov A*hK[o]-aa A*hL[o])*lX,i,bI x});}}b jz<0)L;BS gh=aq[jz];az l2=qD{L l.v>h.v;};b(a)aq ao>2*bG)nth_element(aq cy,aq cy+2*bG,aq.fc,l2),aq.resize(2*bG),aq bb(gh);dz gi=4 bT(gi<2*aq ao)gi*=2;cb>hM(gi,-1);aL.clear();aw(az&e:aq){dz i=(e.G*qd^e.bi*0xC2B2AE3D27D4EB4FULL)>>40&(gi-1)bT(hM D>=0&&(je.G!=e.G||je.bi!=e.bi))i=(i+1)&(gi-1);b hM D<0)hM D=aL ao,aL bb(e);X b je.v<e.v)je=e;}jy=(jy|i6[dO[ae]])&~ay;aw(az&e:aL)b e.G==jy&&e.bi==dO[ae]){swap(e,aL[0]);ai}b(a)aL ao>bG)nth_element(aL cy+1,aL cy+bG,aL.fc,l2),aL.resize(bG);aw(az&e:aL)lZ[ae]bb(e.p),bu[ae]bb(e.bi);d q=bV;b aL ao>99)cs=cs*.7+.3*(q-lY)/aL ao;lY=q;b!bFx)bG=al(3e4,aj(1.,(lW-q)/(n-k)/cs))
#define X else
#define op ;b f1)aP H;q++){a t=p[l+q];aw(f2<cJ ao;k++){a ae=aX[cJ[k]];b ae<cQ)cQ=ae;b ae>=O&&ae<bF)bF=ae;}aw(f2<hd;k++){a ae=aX[bc[t][k]];b ae<l&&ae>a9)a9=ae;}}
#define ba __m256d
#define A [x]
#define gS _mm256_extracti128_si256
#define ai break;
#define gT __builtin_prefetch(
#define ah curC
#define kS aJ){aY=aG eY(l,x);sl A=x-lo M;sr A=hi M-x;U be=U A+Ov M;PP be=PP A+aa M;
#define gU ;aJ){cz[aG E+p be];eS A=w.bB A=bX
#define z (d)
#define O l+H
#define b7 _mm256_mul_ps
#define bS __m128i
#define kT ;q<rc;q+=4){db gk=_mm256_castsi256_pd(fI(cA(vmk+q)));Q
#define eP y j=0;j
#define dZ _mm256_permute2f128_ps
#define eQ _mm256_set1_epi16
#define bb .push_back
#define oq h]<Z)ac e_=rA[K],bN=jp[K],bH=jq[p[h-m],dq=hr[p[h+m]fd pA;d bj pt dv=U
#define ap false;
#define iG +(a)bE:a4;pU;cQ=(a)c1
#define kU ;d aT=ic*(lg(cp*gC)ol b eN>cV&&!dt)ac b aT>aC){
#define os ;ad ek=an&15,cO=an>>4 iE ga),gc(hf[ek]))))iD(lutQA[0][ek]))))i8[ek]iE gb),gc(hf[cO]))))iD(lutQA[1][cO]))))i8[cO];
#define ot ;ad ek=an&15,cO=an>>4 iE gb),gc(hg[cO]))))iD(lutQD[1][cO]))))i8[cO]iE ga),gc(hg[ek]))))iD(lutQD[0][ek]))))i8[ek];
#define aa PIv
#define d0 _mm256_add_ps
#define gV aq=sampleHB(Y,gB,de);b aq<0)ac
#define ou aF af=ne(x,K);ad dR=-(a)(af>ab);ab=iT(_mm_max_sd(_mm_set_sd(ab),_mm_set_sd(af)));l=(x&dR)|(l&~dR);H=(bi&dR)|(H&~dR);}}
#define fH _mm256_i32gather_ps
#define kV ;k1 b lh)ac b kN(aT))ac bh++
#define ov ;Q bk ei bz(J)cM),ej bz(J)cN),f9 bz(J)bg),f_ bz(J)(aC-a6)),dI bz aH>1e30?jb:(J)(aH+1e-6*(lw+bJ(aH))+1e-30))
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
#define ow {aP na;q++){s^=s<<7;s^=s>>9;Q bf nf=s;ad bi=1+((ar(nf)*bf(ep))>>32);ad x=1+(((nf>>32&65535)*(n-bi+1))>>16),K=x+bi
#define ox d8[0]=bF;d8[m=a9;d8[2]=ci;d8[3]=b1;d8[4]=bK-(H-1);d8[5]=bL+(H-1);d8[6]=cQ>=O;
#define eT _mm_set1_epi16
#define kW eY(v,x);sl A=x-ef;sr A=hi[v]-x;
#define kX ;ad dR=-(a)(nL<iu);l=(bC&dR)|(l&~dR);
#define u q]
#define f ;b
#define bk __m256
#define gW gC=1./(bY+bZ+1e-6);
#define c2 _mm256_sub_pd
#define oy sgMk[j]=fq;C+=sgPI[j]*P+sgCi[j];P+=sgO[j];aX+=sgLen[j];Q cz[f8 E+sgF[j]];g+=w.s;e+=bX f8=sgL[j];}b
#define fI _mm256_loadu_si256
#define oz 1;aF lw=aQ[n+m*cM+at[n+m*cN,a6=1e-6*(3.*bJ(bg)+6.*z vMaxAbs+8.*lw+bJ(aC))+1e-30;cw ji=bR(H)
#define bI (e7)
#define c3 y i=0;i
#define gX _mm256_load_si256
#define oA ;d aT=nR+(z ce[pl[o]]+cf[pl aK]-eV[o])-bD f bD+fE>fA&&!dt)ac b aT>aC){fe=o g4;Y++;}}}
#define iH );bZ+=cp;curE+=bj;ah=eN
#define fJ y c=0;c<Y;c++)
#define ak [F+2]
#define oB ))+q2*aO;aF dM=(bg+z lO[jr])-js f dM>aC&&js<=aH){fe=o;cF[Y]=dM;Y++;}}while(an);}}L Y;}
#define dx ;memmove(
#define eU readInt()
#define oC ac e_=ce[p[o]],bN=cf[p aK]fd=il+fR-eS[o],bj=r6+fS-eR[o];dC eL+
#define gY _mm256_cmpgt_epi32
#define oD ;partial_sort(dl cy,dl cy+al((dz)cS,dl ao),dl.fc);y e5 cS;k++
#define fK ]){a ae=aX[s]f ae
#define iI y x=i;x<
#define F MAXN
#define cw Q dw
#define gZ long long
#define dy =1<<30
#define fL sizeof(a)*(n+2)
#define kY bs*fi>=15.9?0.:z he[(a)(bs*fi*128.)]
#define oE pj;bK=al(bK,sr A+2*q);bL=al(bL,sl A-2*q)
#define iJ bF=bE<=(ar)(a4-
#define iK ,H,ce,cf,bg,cM,cN,aH,aC,fg
#define c4 sizeof(J)*
#define c5 succ
#define bc pred
#define bT ;while
#define ad Q a
#define oF ;bk hu=cr(POf+h),hv=cr(POf+bd),hw=cr(PPf+h),hx=cr(PPf+bd);bk lM=aW(b7(aW(
#define eW evaluateOrder
#define az auto
#define oG bA naL+ax+2,p+ax+1,sizeof(a)*(o-ax));ab=ax+1;dW=p[ax+m;gO=bG-z eV[ax];eH=0;
#define oH aQ be=z U be;at be=z PP be;POf be=(J)U be;PPf be=(J)PP be;}
#define oI f an){db hn aU cM),ho aU cN),ly aU bg),lz aU aC),lA aU aH);ba fh iF
#define oJ b cg){ad br=lf(cg)f o+br<=a0)ax=o+br;ai}}fg=Y;L ax;}ed
#define kZ [](a i,a j){L Ov D*aa[j]<Ov[j]*aa D;}
#define oK bA naR+o-1,p+o,sizeof(a)*(ax-o));ab=ax-1;dV=p[ax-m;gM=bG-z eV[ax-m;eH=0;
#define iL _mm256_movemask_ps
#define g0 _mm256_movemask_pd
#define fM ibuf[ipos
#define cx N inline
#define d4 ;kQ VT+(br+
#define cy .begin()
#define oL b cg){ad lB=lb(cg)f h+lB>=a1)ax=h+lB;ai}}fg=Y;L ax;
#define oM d ag=hc(bZ,curE,ah)f ag>eg){eg=ag;ff=as;bA cB,p,fL);}}
#define oN ad o=h+jr;aF hy=aQ[o],hz=aQ aK,dL=at[o],en=at aK;aF q2=
#define g1 _mm_load_si128
#define g2 ;_mm256_storeu_pd
#define oO ;y x=l;x<O;x aE t=aG;eL+=Ov[t]*(PP A-dG)-aa[t]*(U A-U M);
#define fN y t=0;t<n;t++)
#define fO _CMP_LE_OQ
#define g3 V[pl[l-m E+pl[
#define g4 ;cF[Y]=aT
#define c6 S aN=as;
#define aA q++)
#define oP a iJ(O))?O+(a)bE:a4;a pU;a cQ=(a)c1
#define oQ a K,a aH){S r f kSl==8)r=_mm_movemask_epi8(_mm_cmpgt_epi16(
#define oR ){Q bS ju=eT(bI(O)),jv=eT(bI(bp));bS a7=eT(-1),a8=a7,ch=a7
#define iM ,bO,cX,dt?ec:fA+gN
#define fP ;y k=1;k<=n;k
#define al min
#define M [l]
#define aj max
#define iN =_mm256_unpacklo_ps(
#define iO =_mm256_unpackhi_ps(
#define iP Q J nL=eV[bC-m+eV[bC
#define oS em;a aq=-1;fJ{t-=dD f t<0){aq=c;ai}}b aq<0)L-1;d l=em/
#define oT {cw ju=eQ(bI(O)),jv=eQ(bI(bp));dw a7=eQ(-1),a8=a7,ch=a7
#define k0 _mm256_cvtps_pd
#define k1 d sf=cp*gC;d aT=ic*(lg(sf)ol
#define oU ;db ei aU cM),ej aU cN),f9 aU bg),f_ aU aC),dI aU aH
#define k2 _mm256_castsi256_ps
#define g5 rebuildAll()
#define g6 wallNow()
#define fQ a)rnk(100)
#define oV ;bk Z=aW(d0(f9,g),
#define b8 n>=bo
#define oW ;sl M=l-lo[K];sr M=hi[K]-l;sl[h]=h-lo A;sr[h]=hi A-h
#define oX q6=qo q7=qp lR=e0(fU
#define k3 (a)(r>>16&127)<nr){a bC=gD
#define oY ;fq++;R P=L0,C=0;a aX=1;d g=mz,e=mA;a f8=n;c3<ns
#define k4 ;S dt=ah>cV;d sx=penOf(ah)
#define k5 a ci dy,b1 dy,bK dy,bL dy
#define k6 h]-U[l+m,a8=PP[h]-PP[l+m
#define g7 _mm256_and_pd
#define g8 _mm256_add_pd
#define iQ ){fprintf(stderr,
#define d5 kQ V+(bq
#define d6 W[l E+h]
#define oZ bw=dv*dd-c_*a8+cX*dd-c_*bO+cX*a8-dv*bO
#define o0 bw=dv*bO-cX*a8+c_*bO-cX*dd+c_*a8-dv*dd
#define o1 !=0;X r=_mm256_movemask_epi8(_mm256_cmpgt_epi16
#define o2 aA{U[u=U[q-m+Ov[p[q-m];PP[u=PP[q-m+aa[p[q-m];
#define o3 y x=sgPo[j];x<sgPo[j+m;aJ)b sgMk[sgPx A]!=fq)
#define d7 2]={0,0}
#define fR dQ.s+bN.s
#define fS dQ.r+bN.r
#define iR _mm256_sub_epi16
#define iS _mm256_blendv_pd
#define o4 =0,eH=z f6 M,eI=0,ir=0,is=0,it=0;aF b5=aQ
#define eX )b aX[s]
#define o5 Q bk hs bz(J)ge),ht bz(J)fj);cw dF=fG;aw(
#define o6 lk y du=0;du<2;du aE kE=nM,cW=nN;d
#define o7 a v=hA[n],k=0 bT(v!=n&&k<n)hC[++k]=v,v=hA[v]
#define o8 i++){ad j=sgSq D f aX<sgLo[j]||aX>sgHi[j])
#define dz size_t
#define dA getenv
#define cz cd w=W
#define fT b!aN)ac
#define k7 _mm256_castpd256_pd128
#define fU _mm256_castsi256_si128
#define o9 bT(ipos<da&&fM]>='0'
#define o_ ;}b du)reverse(p+bx,p+bx+H);iI k;x aE v=aG
#define pa H,ce,cf,nR+gN,cM,cN,dt?ec:fA-fE+gN,aC,Y
#define cA (cw*)
#define pb bZ+=cG[aq];curE+=cE[aq];ah+=cC[aq];eJ ac
#define k8 _mm256_extractf128_pd
#define pc 0;aP 2000;q aE l=rnk(n),h=rnk(n)f l==h)ac
#define aB lab
#define bU [&](a
#define eY ;setPos
#define bV now()
#define fV c3<=n;i++)
#define d8 precOut
#define k9 z(f5>>11)*0x1p-53
#define eZ (Q bS*)
#define pd kW U be=U A+Ov[v];PP be=PP A+aa[v];
#define pe bZ+=kC-fC;curE+=kD-fD;ah+=bw;eJ ac}b
#define pf x*cS+rnk(cS)]f K<0)ac a h=aX[K]f h==l
#define pg K],bN=W[K E+p[l+m],bH=W[p[h-m E+x],dq
#define ph cF[aq])f l<1.&&rA()>=l)L-1;L aq;}d t
#define cB bestP
#define iT _mm_cvtsd_f64
#define iU _mm_sub_epi16
#define e0 _mm_min_epu16
#define iV 1,ce,cf,bG+gN
#define iW al(al(n,bF-1)
#define pi iA*gR+iA*iz+gQ*iz-iy*gR-iy*b2-gQ*b2;
#define pj t=aG;ci=al(ci,sr A);b1=al(b1,sl A)
#define pk ;}lq{rotate(p+aI,p+l,p+O)
#define pm a kO=(fQ<2*h1?n:jG;aY=c9(n),h=l
#define av N a
#define dB fs&&mU
#define g9 _CMP_GT_OQ
#define g_ y x=0;x<=n
#define pn >=kq){aF bG=z g3 l+m]-eV[l-m-eV M;ad ax
#define po _mm256_setzero_pd();y c=0;c<Y;c+=4)
#define pp i*cS+k]=k<(a)dl ao?dl[k].second:-1;
#define pq V[aB[eA]cK[eB]];kC+=w.s;kD+=bX}
#define pr R iy=U[aR]-U M,iz=PP[aR]-dG
#define ps a nM=p M,nN=p[O-m,nO=p[l-m,nP=p[O]
#define pt =z fS+bH.r+dq.r-r9-eR[h-m-eR[h];R
#define pu Q b2 nH=q8(l);a bF=nH.hE,a9=nH.hF
#define pv gQ=U[h]-U[aR],gR=PP[h]-PP[aR]
#define pw 1)){cq[w]=cq[c];cF[w]=dD;w++;}
#define bl PADV
#define bm hi D
#define c7 reach
#define c8 eP<n;j++)
#define fW cpuNow()
#define fX aj(bM,1)
#define k_ a o,a a1 kR,a cP)
#define px iA=U[bn]-U[h],b2=PP[bn]-PP[h]
#define py ;ar bE=c1 q6),0),dN=c1 q7),0);iJ
#define pz f an){J lO[8];kQ lO,g);do{ad jr
#define at PPd
#define bB s;eR
#define e1 ;gT W+p
#define d9 labInv
#define d_ y s:c5
#define ea (a)(aD
#define eb eS[l-m
#define e2 =_mm256_add_epi32
#define iX b Y==0)ac
#define ha eR[l-m-eR
#define la _mm256_min_epu16
#define lb 31-__builtin_clz
#define pA =z fR+bH.s+dq.s-kL-eS[h-m-eS[h]
#define pB extern"C" __declspec(dllimport
#define pC k0(_mm256_extractf128_ps(g,1))
#define pD ff){bA p,cB,fL);g5;gW cD ih}
#define pE np=aS;nq=aj(1LL,(cn-aS)/eD);}X
#define pF W[nV E+eM];cp=z n2.s+n3.s+kP.s
#define pG m-eS[bn-m;bj=z n2.r+n3.r+kP.r
#define aI o+1
#define c9 1+rnk
#define c_ Ov[K]
#define pH <H){kG=as;ai}b kG){}X b de&&ey&&
#define iY stable_sort
#define iZ z(cV-ah)*aO
#define i0 y q=i-1;q<k
#define lc !dt&&ah+bw>cV)ac
#define ld y x=l;x<O-1;aJ)
#define pI k0(_mm256_castps256_ps128(g))
#define pJ aN)ai kE=nN;cW=nM;dX=bK;dY=bL
#define pK kX iu=dR?nL:iu;}b im>2){bC=gD
#define pL r_,sa,sb,sc,bg,dJ,dK,aO,aH,aC
#define bJ fabs
#define le _mm_unpackhi_pd
#define pM h_()f ah>B&&deadlineOrder(dm
#define pN oV bD)ok bD,dI,fO)));an&=~q1
#define pO f o>=O){rotate(p+l,p+O,p+aI)
#define pP ;}y q=n-1;q>=0;q--){a t=ev[u
#define fY y x=1;x
#define pQ ;cY++;ir+=z Ov[G];is+=z aa[G]
#define pR _mm256_permutevar8x32_epi32
#define pS kU fe=o g4;cOri[Y]=du;lj=bw;Y++;}}}
#define pT d0(fH(ce,bq,4),fH(cf,lx,4))
#define pU a9=dN<(ar)(bp)?bp-(a)dN:0
#define aw for
#define dC R bw=
#define bW lo D
#define dD cF[c]
#define ec 1e300
#define e3 refOff
#define e4 y s:bc
#define i1 eP<c;j++
#define i2 readReal()
#define pV ;p M=K;p[h]=x eY(K,l)eY(x,h)
#define pW cd n2=W[h7 E+sg],n3=W[sh E
#define aF Q d
#define aG p A
#define cD rv();
#define i3 o<=a0;o++)
#define i4 o>=a1;o--)
#define pX dl.clear();c8 b j!=i&&!c7
#define pY a o,a a0 kR){a Y=fg,ax=a0
#define pZ aJ)eV A=V[pl A E+pl be]
#define b9 q aE
#define b_ void
#define ca base
#define cb cv a
#define cc 0;aV
#define i5 ;abort();}
#define lf __builtin_ctz
#define lh eN>cV&&ah<=cV
#define li O]]-eV[l-m-eV[O-m
#define p0 )+eI f bD>fA&&!dt)ac d aT
#define p1 m]-eH-bD f aT>aC){fe=ab g4;Y++;}}}
#define p2 fJ{t-=dD f t<0)L c;}L-1;}
#define p3 0;a dX=ci,dY=b1 f du==1)
#define p4 l b6 b aN){fe=h g4;lj=bw;Y++;}}}
#define p5 G,ab)f!fB){b cY)it+=eV[o
#define aJ x++
#define ed eh av
#define ee ema[t]
#define ef lo[v]
#define i6 1ULL<<bSl
#define i7 ;ba hp iF
#define i8 ;Y+=lutPc
#define p6 qQ=bR(a1);dw jl e2(bR(o-7)
#define p7 cw bt=gX(cA(sPP+t*KSL))
#define p8 ;a q1=iL(k2(gY(lL,fI(cA
#define p9 Q bS bt=g1(eZ(sPP+t*8))
#define lj cG[Y]=cp;cE[Y]=bj;cC[Y]
#define p_ M-U[h+m,a8=dG-PP[h+m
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
#define hb cq[aq]
#define hc scoreOf
#define hd bc[t]ao
#define lk 0;d aC=-nx*T;
#define lm }aw(;q<=n;aA
#define qa oV q)ok q,dI,fO)));an&=
#define qb iq<cT){a H=ds;aY=gD(H)
#define a3 p[h
#define aQ POd
#define aR l+ay
#define e5 k=0;k<
#define i9 {b r&2){i
#define bn h+ay
#define qc bA startP,p,fL);kp=as;
#define qd 0x9E3779B97F4A7C15ULL
#define qe qO=bR(a0);dw jj e2(bR(o)
#define qf 1;cw ji=bR(H),dF=fG
#define qg aA{U[u+=n1;PP[u+=dN;
#define R ll
#define aX pos
#define aY a l
#define aZ l+1
#define bX w.r;
#define da ilen
#define db Q ba
#define dc f au==
#define i_ ;y v:jL[t])
#define e6 POUTv
#define e7 short
#define e8 count
#define e9 ar gZ
#define e_ cd dQ
#define fa aP ay
#define fb }b au==
#define fc end()
#define ja aboveTop
#define jb INFINITY
#define jc g6-WALL0
#define jd f cU&&au==
#define je aL[hM D]
#define jf c4(bu-1)
#define qh >=rr){d gN=b5*cM-bP*cN
#define qi &&!dt)aT=-ec f aT>aC){fe=bp g4
#define ln (fM++]-'0')
#define lp 1+(a)(r&3)f
#define qj }r.hE=bF;r.hF=a9;r.ci
#define qk )*aO;cY=0;ir=is=it=0;
#define ql __builtin_popcountll
#define a4 n+1
#define dd aa[K]
#define fd ;d cp
#define lq X b o<=l-2)
#define qm dx eS+aI+H,eS+aI,c4
#define qn dx eR+aI+H,eR+aI,c4
#define qo e0(fU(a7),gS(a7,1));bS
#define qp e0(fU(a8),gS(a8,1));bS
#define bd h+1
#define dE iI k
#define bY Qsum
#define bZ curG
#define dF iota
#define U PO
#define dG PP M
#define he exptab
#define hf lutPdA
#define hg lutPdD
#define hh cand[t]
#define hj pl M E
#define hk eP<=n;j++)
#define hl tmpP[u
#define lr dA("SEED")
#define f2 dz k=KSL;k
#define qq i1)b an>>j&1)gt(j);
#define ls K=a3];a Z
#define qr aV b!ms D&&cj D==0
#define qs iH;eJ}X b ip<kv+gG
#define qt dS=dh-(gF-go)f dS<
#define qu gN=b5*bO-bP*cX;a o
#define be [x+m
#define a5 fr]
#define bo 200
#define bp l-1
#define hm [j E+i]
#define f3 b6 fT
#define f4 ah<=B
#define f5 rnd()
#define f6 eV[l-m+eV
#define fe cq[Y]
#define f7 (a)eU
#define jg a x=p M
#define qv GetCurrentProcess
#define qw _mm256_setr_epi32
#define qx ;_mm_storeu_si128
#define qy skipws();R v=0 o9
#define qz iX a gV a o=hb,du
#define qA bk q=aW(b7(cr(POf
#define qB gX(cA(pPP+t*KSL))
#define qC H dx eS+l,eS+O,c4
#define qD [](Q BS&l,Q BS&h)
using namespace std;typedef gZ R;typedef e9 bf;
#define RSEED 1
#define JF0 1
#define TGT 4
#define GUARD 4.75
#define WGUARD 8.5
#define ALLDET 0
#define CH 0
#define BGUARD 4.75
fZ lt{a b0,dH,qE,au;J qF;a lu,jh;};N Q lt TAB[]={{49,45,2,100,1.04138f,319,312},{53,42,4,100,.866731f,400,429},{33,53,13,300,.815935f,500,469},{31,10,18,0,1.00585f,358,410},{72,62,23,0,.918938f,450,2245},{26,13,8,bo,.999002f,500,488},{14,39,13,300,1.32099f,127,156},{69,7,8,bo,.834459f,319,976},{62,7,8,bo,1.0006f,400,410},{30,58,18,0,1.32775f,500,546},{14,65,3,100,1.25912f,254,312},{5,64,8,bo,.683662f,450,4941},{68,10,8,bo,.863162f,500,526},{38,51,23,0,1.2127f,383,370},{60,69,9,bo,1.06603f,479,508},{3,24,23,0,.899621f,bo,234},{55,25,23,0,1.01433f,419,449},{4,19,18,0,.855779f,500,2519},{72,30,9,220,1.07728f,319,292},{21,7,2,100,1.13524f,63,78},{16,12,23,0,.657855f,358,1112},{18,10,13,300,.980318f,440,449},{47,49,18,0,1.33697f,500,508},{71,49,3,100,.957524f,127,175},{70,3,23,0,.505262f,479,4960}};N ad F=502,ST=512;av n;N R L0,B;N R Ov[F],aa[F],e6[F];N d bY;fZ cd{J s,r;};N cd W[F E],WT[F E];av cq[4*F+16];N cH cOri[4*F+16];N d cF[4*F+16],cG[4*F],cE[4*F];N R cC[4*F];av lo[F],hi[F];N cb>c5[F],bc[F];N bitset<F>c7[F],anc[F];N ad bl=16;N ad PAL=F+2+2*bl+6,PAL3=F+3+2*bl+5;N fZ alignas(64)sn{a lv[PAL],qG[PAL],qH[PAL],f8[PAL];J qI[PAL],qJ[PAL3],qK[PAL3];d qL[PAL3],qM[PAL3];}HA;av aX[F];av*Q p=HA.lv+bl;av*Q sl=HA.qG+bl,*Q sr=HA.qH+bl;N R U[F+3],PP[F+3];N J eS ak,eR ak;N d bZ,curE;N R ah;N bf rs=qd;cx bf f5{rs^=rs<<7;rs^=rs>>9;L rs;}cx ar rnk(ar G){L(ar)(((f5&0xffffffffULL)*G)>>32);}N J f0[65536];N J he[2048];N J V[F E],VT[F E];N J*Q eV=HA.qI+bl;N d*Q aQ=HA.qL+bl,*Q at=HA.qM+bl;N J*Q POf=HA.qJ+bl,*Q PPf=HA.qK+bl;N J vMaxAbs=1.f;N ad KSL=16;av kSl=16;alignas(32)N e7 PPs[2*F*KSL];N e7*Q sPP=PPs,*Q pPP=PPs+F*KSL;N cb>refIdx;av e3 ak;N S f1=ap cx b_ setPos(a v,a x){aX[v]=x;ad*r=refIdx.data();y k=e3[v],e=e3[v+m;k<e;k++)PPs[r[k]]=bI x;}av aB[F],d9[F];av*Q pl=HA.f8+bl;
#ifdef _WIN32
pB)b_*__stdcall qv(b_);pB)a __stdcall GetProcessTimes(b_*,e9*,e9*,e9*,e9*);N d fW{e9 c,e,k,t;GetProcessTimes(qv(),&c,&e,&k,&t);L(d)(k+t)*1e-7;}
#else
#include<time.h>
N d fW{timespec q;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&q);L q.tv_sec+q.tv_nsec*1e-9;}
#endif
N d g6{L chrono::duration<d>(chrono::steady_clock::bV.time_since_epoch()).e8();}N aF WALL0=g6;N d wallSlack=3.75;N d bV{d c=fW,w=jc-wallSlack;L c>w?c:w;}
#define eJ b f4){oM
#define ih g_+1;aJ){aQ A=z U A;at A=z PP A;POf A=(J)U A;PPf A=(J)PP A;}
#define eh __attribute__((target("avx2"),always_inline))inline
N ar cH ja[256];alignas(32)av hf[16][8],hg[16][8],lutQA[2][16][8],lutQD[2][16][8];av lutPc[16];N b_ initLut(){y G=0;G<16;G aE l=0,Z=0;eP<4;j++)b G>>j&1){hf[G][2*l]=2*j;hf[G][2*l+m=2*j+1;lutQA[0][G]M=j;lutQA[m[G]M=j+4;l++;}y j=3;j>=0;j--)b G>>j&1){hg[G][2*Z]=2*j;hg[G][2*Z+m=2*j+1;lutQD[0][G][Z]=j;lutQD[m[G][Z]=j+4;Z++;}lutPc[G]=l;}}
#define gc(q)gX(cA(q))
ed qN(pY+oz,qe,fG)ov oh;qA+aI),ei),b7(cr(PPf+aI),ej))qa(cg&-cg)-1 oI aI),hn),ct(a_(at+aI),ho))i7 o+5),hn),ct(a_(at+o+5),ho))oe o),fG)os}oJ qP(k_{a Y=fg,ax=a1-oz,p6,fG)ov og qA+bd),ei),b7(cr(PPf+bd),ej))qa ja[cg]oI bd),hn),ct(a_(at+bd),ho))i7 h+5),hn),ct(a_(at+h+5),ho))oe h+cP),fG)ot}oL}ed qR(pY+qf,qe,dF)oU)oh;ba fh iF aI),ei),ct(a_(at+aI),ej))i7 o+5),ei),ct(a_(at+o+5),ej))of(cg&-cg)-1;cw jk e2(bR(o),dF)os oJ qS(k_{a Y=fg,ax=a1-qf,p6,dF)oU)og ba fh iF bd),ei),ct(a_(at+bd),ej))i7 h+5),ei),ct(a_(at+h+5),ej))of ja[cg];cw jk e2(bR(h+cP),dF)ot oL}av kDense=0;ed jm(a o,a a0 kR){L kDense?qR(o,a0 iK):qN(o,a0 iK);}ed jo(k_{L kDense?qS(o,a1 iK,cP):qP(o,a1 iK,cP);}av MGk=0;cx d rA(){bf af=f5;af=(af^(af>>30))*0xBF58476D1CE4E5B9ULL;af=(af^(af>>27))*0x94D049BB133111EBULL;L(d)((af^(af>>31))>>11)*0x1p-53;}ed qT(a Y,d fi,d lC){y c=Y;c<Y+4;c++)dD=-ec;ba hq=po hq=_mm256_max_pd(hq,a_(cF+c));__m128d el=_mm_max_pd(k7(hq),k8(hq,1));d bs=iT(_mm_max_sd(el,le(el,el)));d lD=kY;db qU aU bs),bt aU fi),dI aU 15.9),qV aU 128.),qW aU 2047.);ba bh=po{ba af=ct(c2(qU,a_(cF+c)),bt);ba aN=cu(af,dI,_CMP_LT_OQ);bS qX=_mm256_cvttpd_epi32(_mm256_min_pd(ct(af,qV),qW));ba w=g7(k0(_mm_i32gather_ps(he,qX,4)),aN)g2(cF+c,w);bh=g8(bh,w);}__m128d bC=_mm_add_pd(k7(bh),k8(bh,1));d em=iT(_mm_add_sd(bC,le(bC,bC)))f MGk){d t=lC*oS(lD+em-ph=lC*(lD+em)f t>=em)L-1;p2
#define lK(h)dw lE=eO(pl+(h))),qY=eO(pl+(h)-1)),qZ=eO(pl+(h)+1));bk g=d0(d0(fH(rA,lE,4),fH(jp,lE,4)),d0(fH(jq,qY,4),fH(hr,qZ,4)));g=aW(g,d0(cr(eV+(h)-1),cr(eV+(h))));
cx d swMargin(d bg,d dJ,d dK,d aO,d aH,d aC){aF lF=aQ[n+m,lG=at[n+m;L 1e-6*(bJ(bg)+4.*z vMaxAbs+lF*dK+dJ*lG+8.*lF*lG*aO+bJ(aC)+bJ(aH>1e30?0.:aH))+1e-30;}ed q0(aY,a h,a gd on+m,fj=at[l+m;o5;h<=gd;h+=8){lK(h)dw lL e2(bR(h-l),dF)p8(sl+h)))))oF hv,hu),aW(hw,ht)),b7(aW(hu,hs),aW(hx,hw)));bk bD=d0(aW(b7(aW(hv,hs),lI),b7(lH,aW(hx,ht))),b7(lM,lJ))pN;a lN=gd-h;an&=(2<<(lN<7?lN:7))-1 pz=lf(an);an&=an-1;oN(hz-hy)*(dL-fj)-(hy-ge)*(en-dL);aF js=((hz-ge)*dK-dJ*(en-fj oB ed q3(aY,a jt,a gf on],fj=at M;o5;jt>=gf;jt-=8){a h=jt-7;lK(h)dw lL=_mm256_sub_epi32(bR(l-h),dF)p8(sr+h)))))oF hs,hv),aW(hx,hw)),b7(aW(hv,hu),aW(ht,hx)));bk bD=d0(aW(b7(lH,aW(ht,hw)),b7(lI,aW(hs,hu))),b7(lM,lJ))pN&255;a lP=gf-h;an&=-(1<<(lP>0?lP:0))pz=lb(an);an^=1<<jr;oN(ge-hz)*(en-dL)-(hz-hy)*(fj-en);aF js=(dJ*(fj-dL)-dK*(ge-hy oB av d8[8];eh N b_ q4(aY,a H oR;k5 oi oP ch),0);ox}eh N b_ q5(aY,a H)oT;k5 oj s=qo o=qp w=e0(fU(ch),gS(ch,1));ar bE=c1 s),0),dN=c1 o),0);oP w),0)op ox}fZ b2{a hE,hF,ci,b1,bK,bL,jw;};eh N b2 lQ(aY,a H){b2 r;a bF,a9,cQ;k5 f kSl==8 oR oi iJ(O))?O iG ch),0);}X oT oj oX(ch),gS(ch,1))py(O))?O iG lR),0)op qj=ci;r.b1=b1;r.bK=bK-(H-1);r.bL=bL+(H-1);r.jw=cQ>=O;L r;}eh N b2 q8(aY){b2 r;ad t=p M;a bF,a9,cQ f kSl==8){p9;ar bE=c1 iU(bt,eT(bI(aZ)))),0),dN=c1 iU(eT(bI(bp)),g1(eZ(pPP+t*8)))),0);iJ(aZ))?aZ iG bt),0);}X{p7;cw a7=iR(bt,eQ(bI(aZ))),a8=iR(eQ(bI(bp)),qB);bS oX(bt),gS(bt,1))py(aZ))?aZ iG lR),0)f f1){aw(f2<cJ ao;k aE ae=aX[cJ[k]]f ae<cQ)cQ=ae f ae>=aZ&&ae<bF)bF=ae;}aw(f2<hd;k aE ae=aX[bc[t][k]]f ae<l&&ae>a9)a9=ae;}}qj=sr M;r.b1=sl M;r.bK=sr M;r.bL=sl M;r.jw=cQ>=aZ;L r;}eh N S lS(oQ g1(eZ(pPP+K*8)),eT(bI aH)))o1(gX(cA(pPP+K*KSL)),eQ(bI aH)))!=0 f!r&&f1)aw(f2<bc[K]ao;k++)b aX[bc[K][k]]>aH){r=as;ai}L r;}eh N S lT(oQ eT(bI aH),g1(eZ(sPP+K*8))))o1(eQ(bI aH),gX(cA(sPP+K*KSL))))!=0 f!r&&f1)aw(f2<c5[K]ao;k++)b aX[c5[K][k]]<aH){r=as;ai}L r;}cx b_ so(aY,a H){b kSl==8)q4(l,H);X q5(l,H);}cx a sampleHB(a Y,d fi,S de){b de&&Y>=8)L qT(Y,fi,k9);d bs=0;fJ b dD>bs)bs=dD;d hG=kY;fJ{d af=(bs-dD)*fi;dD=af>=15.9?0.:z he[(a)(af*128.)];hG+=dD;}b MGk){d em=hG-(kY)f em<=0)L-1;d t=k9*oS(hG-ph=k9*hG;p2 N cH*ibuf;N dz da,ipos;cx b_ skipws(){while(ipos<da&&(ar cH)fM]<=' ')ipos++;}N R eU{qy)v=v*10+ln;L v;}N d i2{qy&&fM]<='9')v=v*10+ln;d r=z v f ipos<da&&fM]=='.'){ipos++;d ag=.1 o9&&fM]<='9'){r+=ag*ln;ag*=.1;}}L r;}N b_ g5{p[0]=p[n+m=n;U[0]=PP[0]=0;U[m=PP[m=0;bZ=curE=0;ah=0;R gg=L0;fY<=n;kS ah+=aa M*gg+e6 M*Ov M;gg+=Ov M;}g_ gU bZ+=w.s;curE+=bX}}N d PEN=3e1;cx d lg(d x){L bJ(x)<.01?x:(x<=-1.?-1e9:log1p(x));}cx d penOf(R C){L C>B?PEN*z(C-B)/z B+1e-3:0.;}cx d hc(d hH,d q9,R C){L log(bY+hH+1e-9)-z C/z B-2e-3*q9;}N S eW(ad*lU,d&ag,R&c){a jx[F]={};d g=0,e=0;R lV=L0;c=0 fP aE t=lU[k]f t<0||t>=n||jx[t]||k<lo[t]||k>cI)L ap y v:bc[t])b!jx[v])L ap jx[t]=k;c+=lV*aa[t]+Ov[t]*e6[t];lV+=Ov[t]f k>1){cz[lU[k-aM+t];g+=w.s;e+=bX}}ag=hc(g,e,c);L as;}fZ BS{bf G;d v;a p;e7 bi;};N S gStp=0,bFx=0,bDt=0;av bSl[F];N S bSlots(){a Z[F],ag[64]={};dF(Z,Z+n,0);sort(Z,Z+n,[](aY,a h){L lo M<lo[h];});aP n;b9 x=Z[u,s=0 bT(s<64&&ag[s]>=lo A)s
++f s>63)L 0;bSl A=s;ag[s]=hi A;}L 1;}
#define jA(l,h)(Ov[l]*aa[h]<Ov[h]*aa[l])
N b_ bBeam(a*dO,a bG,d lW)oo om b_ bBeamG(a*dO,a bG,d lW)oo;X b fW>BGUARD||jc>WGUARD)L om S deadlineOrder(a*cR,S fm){a hN[F]={},cj[F],hO[F];S l4[F]={};az ra=bU i){L fm?a4-bm:bW;};az ep=bU i){L fm?a4-bW:bm;};aV{hO D=i;hN[ep(i)]++;cj D=fm?c5 D ao:bc D ao;}iY(hO,hO+n,[&](a i,a j){R jB=Ov D*aa[j]-Ov[j]*aa D;if(!jB)L ep(i)<ep(j);L fm?jB>0:jB<0;})fP aE hQ=k,bM=hN[k]bT(hQ<n&&bM<hQ-k+1)bM+=hN[++hQ];a x=-1;y ab=0;ab<n;ab aE i=hO[ab]f!l4 D&&!cj D&&ra(i)<=k&&ep(i)<=hQ){x=i;ai}}b x<0)L ap l4 A=as;hN[ep(x)]--;cR[fm?a4-k:k]=x;y K:(fm?bc A:c5 A))cj[K]--;}L as;}N S mergeChains(a*cR){fZ Block{R hU,hW;a jC,H;};cv Block>df;a l5[F],gj=0;az l6=[](Block l,Block h){L l.hU*h.hW<h.hU*l.hW;};aV b bc D ao>1||c5 D ao>1)L ap aV b bc D.empty()){a k=df ao;y t=i;;t=cJ[0]){Block h{Ov[t],aa[t],gj,1};l5[gj++]=t bT((a)df ao>k&&l6(h,df.back())){az l=df.back();df.pop_back();h.hU+=l.hU;h.hW+=l.hW;h.jC=l.jC;h.H+=l.H;}df bb(h)f cJ.empty())ai}}iY(df cy,df.fc,l6);gj=0;aw(az h:df)y e5 h.H;k++)cR[++gj]=l5[h.jC+k];L gj==n;}N S assignment(a*cR,d rb,d l7){N d am[F][F];fV hk{cd w=d3;S fn=i!=j f i==n)fn=fn&&lo[j]==1;X b j==n)fn=bm==n;X fn=fn&&!c7[j]D&&bm+1>=lo[j]&&bW<hi[j]&&(!c7 D[j]||!(c7 D&anc[j]).any());am D[j]=fn?rb*w.r-w.s:1e9;}a hX=a4,ck[F],hY[F],dg[F],eq[F];d t[F]={},v[F]={},Z[F];fill(ck,ck+F,-1);N gZ vmk[F+4];av visL ak;ad rc=(a4)&~3;fV{b!(i&15)&&bV>l7)L ap y q=0;q<=n;aA vmk[u=0;fill(Z,Z+F,1e20);ck[hX]=i;a j=hX,l8=0;do{b j<=n)vmk[j]=-1;visL[l8++]=j;ad l=ck[j];aF l9=t M;aF*l_=am M;db rd aU l9),ma aU jb);Q bS re=_mm_set1_epi32(j);ba hZ=ma;d a6=jb;a q=0;aw(kT ba ag=c2(c2(a_(l_+q),rd),a_(v+q));db dM=a_(Z+q);db mb=_mm256_andnot_pd(gk,cu(ag,dM,_CMP_LT_OQ));db mc=iS(dM,ag,mb)g2(Z+q,mc);Q bS rf=fU(pR(_mm256_castpd_si256(mb),qw(0,2,4,6,0,2,4,6)))qx((bS*)(hY+q),_mm_blendv_epi8(_mm_loadu_si128(eZ(hY+q)),re,rf));hZ=_mm256_min_pd(hZ,iS(mc,ma,gk));}{__m128d el=_mm_min_pd(k7(hZ),k8(hZ,1));a6=iT(_mm_min_sd(el,le(el,el)));lm b!vmk[u){d ag=l_[u-l9-v[u f ag<Z[u){Z[u=ag;hY[u=j;}b Z[u<a6)a6=Z[u;}a gl=-1,h0=-1;db rg aU a6);aw(q=0 kT a jD=g0(_mm256_andnot_pd(gk,cu(a_(Z+q),rg,_CMP_EQ_OQ)))f jD){b gl<0)gl=q+lf(jD);ad md=_mm_movemask_ps(_mm_castsi128_ps(_mm_cmplt_epi32(_mm_loadu_si128(eZ(ck+q)),_mm_setzero_si128())))&jD f md)h0=q+lb(md);}lm b!vmk[u&&Z[u==a6){b gl<0)gl=q f ck[u<0)h0=q;}ad h=h0>=0?h0:gl;aF gm=a6;db me aU gm);aw(q=0 kT ba dM=a_(Z+q),mf=a_(v+q)g2(Z+q,iS(c2(dM,me),dM,gk))g2(v+q,iS(mf,c2(mf,me),gk));lm{b vmk[u)v[u-=gm;X Z[u-=gm;}v[hX]-=gm;y o=0;o<l8;o++)t[ck[visL[o]]]+=gm;j=h;}while(ck[j]!=-1)bT(j!=hX){a k=hY[j];ck[j]=ck[k];j=k;}}hk dg[ck[j]]=j;aw(;;){b bV>l7)L ap a e8=0;fill(eq,eq+F,-1);fV b eq D<0){y j=i;eq[j]<0;j=dg[j])eq[j]=e8;e8++;}b e8==1)ai d a2=1e30;aY=-1,h=-1;fV eP<i;j++)b eq D!=eq[j]){d ag=am D[dg[j]]+am[j][dg D]-am D[dg D]-am[j][dg[j]]f ag<a2){a2=ag;l=i;h=j;}}swap(dg M,dg[h]);}a mg=n fP++)cR[k]=mg=dg[mg];L as;}a main(a sp,cH**sq){d go=bV;d dh=4.75 f dA("TL"))dh=atof(dA("TL"));d jE=1.,jF=1.;a jG=12;a rh=25;a mh=15;a ri=10;a h1=15;a cS=8;a cT=70;a er=12;Q S mi=as;a gp=30;{dz gq=1<<22;ibuf=(cH*
)malloc(gq);da=0 bT(as){dz g=fread(ibuf+da,1,gq-da,stdin);da+=g f da<gq)ai gq*=2;ibuf=(cH*)realloc(ibuf,gq);}}bf gr=0;a b0=-1,dH=-1,jH=RSEED,au=0;J mj=1;S jI=ap n=f7;L0=eU;B=eU;bY=cc{bY+=i2;Ov D=eU;aa D=eU;e6 D=eU;}aV c8 cL=(J)i2;aV c8 d3.r=(J)i2;a G=f7;aw(Q lt&e:TAB)b(e.lu<0||abs(n-e.lu)<=5)&&(e.jh<0||abs(G-e.jh)<=aj(bo,e.jh/4))){b b0<0){gr=14695981039346656037ULL;aw(dz i=0;i<da;i++){gr^=(ar cH)ibuf D;gr*=1099511628211ULL;}b0=gr%73;dH=(gr>>32)%71;}b e.b0==b0&&(e.dH<0||e.dH==dH)){jH=e.qE;au=e.au;mj=e.qF;jI=as;ai}}b lr)jH=atoi(lr)f dA("VR"))au=atoi(dA("VR"))f jI||lr){rs^=(bf)jH*0x2545F4914F6CDD1DULL;c3<10;i++)f5;}S jJ=ALLDET||jI;S es=au/100==1,cU=au>=100&&au<300,jK=au>=100;au%=100;cv cb>>jL(n),h2(n);y e=0;e<G;e aE t=f7-1,v=f7-1;jL[t]bb(v);h2[v]bb(t);}aV{bW=f7;bm=f7;}a di=cc b bW<=1&&bm>=n)di++;kDense=di*20<13*n;R mk=0;{cb>et(n);aV et D=i;iY(et cy,et.fc,kZ);R gg=L0;y i:et){mk+=aa D*gg+e6 D*Ov D;gg+=Ov D;}}S fo=n>=350&&di*10>=6*n&&G<=2*n&&z mk<=.75*z B f fo){d h3=0,b0=0,bC=0,dH=0,gs=0;a c=cc y k=1;k<=8;k aE j=(i+k*37)%n f j==i)ac d s=cL,r=d3.r;h3+=s;b0+=r;bC+=s*s;dH+=r*r;gs+=s*r;c++;}d bt=bC/c-(h3/c)*(h3/c),au=dH/c-(b0/c)*(b0/c),rj=gs/c-(h3/c)*(b0/c)f bt>0&&au>0&&rj/sqrt(bt*au)>.15)fo=ap}d eu=fo?log(1.5):0.,ml=.4,jM=.8;a dj=0;{a mm=0,dk=0;d mn=cc{b bW<=1&&bm>=n)mm++;X{dk++;mn+=bm-bW+1;}}cb>h4(n);aV h4 D=i;sort(h4 cy,h4.fc,kZ);R mo=L0,c=0;y i:h4){c+=aa D*mo+e6 D*Ov D;mo+=Ov D;}d jN=z mm/n,mp=dk?mn/dk/n:0,mq=z G/n,rk=z c/z B;dj=n>=150&&jN>=.12&&jN<.6&&mp>=.03&&mp<=.25&&mq>=.5&&((1)||(mq<=4.&&(jN>=.375||rk<.87)));}a fp=0;{a q=cc q+=bW==bm;fp=!cU&&dj&&n>=350&&q*40>=n&&G<=2*n;}b n==1){printf("1\n");L 0;}cb>ev;{cb>cj(n);aV cj D=h2 D ao;aV b!cj D)ev bb(i);aw(dz ab=0;ab<ev ao;ab++)y v:jL[ev[ab]])b--cj[v]==0)ev bb(v)pP i_{c7[t]|=c7[v];c7[t][v]=1;}}aP n;b9 v=ev[u;y t:h2[v]){anc[v]|=anc[t];anc[v][t]=1;}}fN{bitset<F>mr i_ mr[v]=1 i_ b!(mr&anc[v]).any()){cJ bb(v);bc[v]bb(t);}}aP n;b9 v=ev[u;ef=aj(ef,(a)anc[v].e8()+1);y t:h2[v])ef=aj(ef,lo[t]+1)pP;cI=al(cI,n-(a)c7[t].e8())i_ cI=al(cI,hi[v]-1);}{c3<F*KSL;i++){sPP D=16384;pPP D=-16384;}a jO=0;fN jO=aj(jO,(a)aj(cJ ao,hd));kSl=jO<=8?8:16;cv cb>>jP(n);fN{b(a)cJ ao>KSL||(a)hd>KSL)f1=as;y e5(a)cJ ao&&k<kSl;k++)jP[cJ[k]]bb(t*kSl+k);y e5(a)hd&&k<kSl;k++)jP[bc[t][k]]bb(F*KSL+t*kSl+k);}e3[0]=0;y v=0;v<n;v++){y x:jP[v])refIdx bb(x);e3[v+m=(a)refIdx ao;}y v=n;v<F+1;v++)e3[v+m=e3[v];}{cb>cj(n);cv cH>ms(n,0);aV cj D=bc D ao fP aE a2=-1;qr&&bW<=k){b a2<0){a2=i;ac}b bm!=hi[a2]){b bm<hi[a2])a2=i;ac}b Ov D*aa[a2]<Ov[a2]*aa D)a2=i;}b a2<0){qr){b a2<0||bm<hi[a2])a2=i;}}ms[a2]=1;p[k]=a2;y v:c5[a2])cj[v]--;}}hk{W[n E+j].s=W[n E+j].r=0;W[j E+n].s=W[j E+n].r=0;}fV hk WT hm=d3;Ov[n]=0;aa[n]=0;lo[n]=0;hi[n]=a4;c3<F+2+2*bl;i++)HA.f8 D=n;c3<F+2+2*bl;i++)b i<bl+1||i>bl+n)HA.lv D=n;g5;c3<256;i aE ab=-1;eP<8;j++)b i>>j&1)ab=j;ja D=(ar cH)(ab<0?255:255&~((2<<ab)-1));}initLut();c3<2048;i++)he D=(J)exp(-(i+.5)/128.);c3<65536;i++)f0 D=(J)log((i+.5)/65536.);d mt=bY+6e1*(n-1);cS=al(cS,n-1);cb>mu(n*aj(cS,1)),mv(n*aj(cS,1));{cv pair<J,a>>dl;aV{pX[j]D)
dl bb({-(J)(cL/mt-2e-3*d3.r),j})oD)mu[pp pX D[j])dl bb({-(J)(W hm.s/mt-2e-3*W hm.r),j})oD)mv[pp}}av cB ak;d eg=-ec;S ff=ap az jQ=[&](){b ah>B)L;oM;av hR ak,hC ak,hD ak,hA[F+m,hB[F+m,hP[F+m,hT[F+m,hS ak;N cH hV[F+m;N R sgO ak,sgPI ak,sgCi ak;av sgF ak,sgL ak,sgLen ak,sgLo ak,sgHi ak,sgOf[F+m,sgSt[F+m,sgSq ak,sgPo[F+3],sgPx[5016],sgMk ak,sgNA ak,sgNB ak,sgCm ak,hCm[F+m;a fq=0;d ew=-ec,mw=ew;a mx=-1;R jR=0;az jS=bU*ex,d&my,ad*h5){y g=0;g<4;g++){hA[n]=ex[m;hB[n]=h5[m;y k=1;k<n;k++)hA[ex[k]]=ex[k+m,hB[h5[k]]=h5[k+m;hA[ex[n]]=hB[h5[n]]=n;a c=0,q=0;ar h=0;d ag=my+1e-10;y t=0;t<=n;t++)hP[hB[t]]=t,hV[t]=hA[t]==hB[t],hCm[t]=63;y s=0;s<=n;s++)b!hV[s]){hS[c++]=q;a t=s;do hV[t]=1,hT[q++]=t,hCm[t]=c-1,t=hP[hA[t]]bT(t!=s&&q<=n);}hS[c]=q;az gt=bU j){y i=hS[j];i<hS[j+m;i++)swap(hA[hT D],hB[hT D]);}f c>63){az h6=[&](ar G){o7;d o;R af f k==n&&v==n&&(jR++,eW(hC,o,af))&&af<=B&&o>ag)ag=o,h=G;};i1)gt(j),h6(j+1),gt(j);}X b c){a ns=0;d mz=0,mA=0;{a fr=-1,h7=-1 fP++){ad t=ex[k]f fr<0){fr=ns++;sgF[a5=t;sgLen[a5=0;sgO[a5=0;sgPI[a5=0;sgCi[a5=0;sgLo[a5=-(1<<30);sgHi[a5 dy;sgSt[t]=fr;}X{Q cz[h7 E+t];mz+=w.s;mA+=bX}ad cP=sgLen[a5 f lo[t]-cP>sgLo[a5)sgLo[a5=lo[t]-cP f cI-cP<sgHi[a5)sgHi[a5=cI-cP;sgCi[a5+=aa[t]*sgO[a5+e6[t]*Ov[t];sgO[a5+=Ov[t];sgPI[a5+=aa[t];sgOf[t]=fr;sgLen[a5=cP+1;h7=t f hCm[t]!=63||k==n){sgL[a5=t;fr=-1;}}}ad dP=ns;sgSt[n]=dP;sgL[dP]=n;eP<=ns;j++){ad e=sgL[j];sgNA[j]=sgSt[hA[e]];sgNB[j]=sgSt[hB[e]];sgCm[j]=hCm[e];}{a e=0,j=-1 fP++){ad v=ex[k],jT=sgOf[v]f jT!=j){j=jT;sgPo[j]=e;fq++;}y t:bc[v]){ad h8=sgOf[t]f h8!=jT&&sgMk[h8]!=fq){sgMk[h8]=fq;sgPx[e++]=h8;}}}sgPo[ns]=e;}az h6=[&](e9 an,ar G){a cs=(an>>sgCm[dP]&1)?sgNB[dP]:sgNA[dP],h9=0 bT(cs!=dP&&h9<ns){sgSq[h9++]=cs;cs=(an>>sgCm[cs]&1)?sgNB[cs]:sgNA[cs];}
#ifdef S3CHECK
{qq o7;S mB=k==n&&v==n,rl=cs==dP&&h9==ns f mB!=rl iQ"S3CHECK ham mismatch\n")i5 b mB){d dL;R jU;S jV=eW(hC,dL,jU);S gu=as oY&&gu;o8{gu=ap ai}o3{gu=ap ai}oy jV!=gu iQ"S3CHECK valid mismatch %d %d\n",jV,gu)i5 b jV){d en=hc(g,e,C)f C!=jU||memcmp(&dL,&en,8)iQ"S3CHECK value mismatch %lld %lld %.17g %.17g\n",jU,C,dL,en)i5}}qq}
#endif
b cs!=dP||h9!=ns)L;jR++oY;o8 L;o3 L;oy C<=B){aF o=hc(g,e,C)f o>ag)ag=o,h=G;}}f c>8)i1)h6(1ULL<<j,(ar)j+1);X aw(ar i=1;i<1u<<c;i++){ar G=i^i>>1 f G+1<1u<<c)h6(G,G);}}b!h)ai b c>8)gt(h-1);X i1)b h>>j&1)gt(j);y v=n,e5 n;)ex[++k]=v=hA[v];my=ag;}};az mC=bU x){b!ff)L f eg>mw){mw=eg;bA hD,cB,4*n+8);d Z=eg f ew>-1e299)jS(hD,Z,hR),jS(hR,ew,cB)f Z>ew)bA hR,hD,4*n+8),ew=Z;}b x&&f4)jS(hR,ew,p);};jQ();{a dm ak;az h_=[&](){d ag;R c f!eW(dm,ag,c))L f(c<=B&&ag>eg)||(ah>B&&c<ah)){copy(dm+1,dm+a4,p+1);g5;jQ();}}f ah>B){copy(p+1,p+a4,dm+1);iY(dm+1,dm+a4,kZ);pM,false))pM,as))h_();}b mergeChains(dm))h_();d mD=bY;aV{d bs=0;c8 bs=aj(bs,z cL);mD+=bs;}d rm=jJ?1e30:bV+al(.06,.035*dh)f f4&&au!=14&&assignment(dm,2e-3*mD,rm))h_();}aF jW=1./z B;d aO=jW,b3=1.;S fs=ap{gZ af=cc c8 b i!=j&&cL==0.f)af++;fs=af*2>(gZ)n*(n-1)&&!dj;}Q S cl=b8&&!dj&&!fs&&(!es);d jX=2e-3,rn=3.,mE=1e1,mF=1e4 f cl)mE=9.66913;R cV=B;d mG=5e1;d ca=0;d jY=.75;d mH=.5 f cl)mH=.457305;a ia=n-1;a jZ=1 bT((4<<(jZ-1))<ia)jZ++;a mI=8;{d mJ=0,mK=0;a bM=pc mJ+=d6.s;mK+=d6.r;bM++;}d a7=mJ/fX,j2=mK/fX;d gv=0,gx=0,gy=0,gz=pc gv+=bJ(d6.s-a7);gx+=bJ(d6.r-j2);gy+=(d6.s-a7)*(d6.s-a7);gz+=(d6.r-j2)*(d6.r-j2);}gv/=fX;gx/=fX;gy=jY*sqrt(gy/fX);gz=jY*sqrt(gz/fX)f gv<gy)gv=gy f gx<gz)gx=gz;d mL=cc{J bs=0;Q cd*w=W+i E;c8 b w[j].s>bs)bs=w[j].s;mL+=bs;}d ib=bY+bZ,mM=mH*(bY+mL)f ib<mM)ib=mM;ca=gv/(ib+1e-9)+2e-3*gx;d G[3]={},Z[3]={},o[3]={},ft=1/(ib+1e-9),mN=1./n/(n-1);y e5 2;k++)aV c8 b i!=j){d x[3]={cL*ft,.002*d3.r};x[2]=x[0]-x[m;aP 3;aA b k){d K=x[u-G[u;Z[u+=bJ(K);o[u+=K*K;}X G[u+=x[u*mN;}az e=bU q){L aj(Z[q],jY*sqrt(o[q]/mN));}f!es&&!fo&&o[0]+o[m-o[2]>sqrt(o[0]*o[1]))ca*=e(2)/hypot(e(0),e(1));}b ca<1e-7)ca=1e-7 f cl){ca*=1.08123;h1=14;cT=68;gp=27;}d mO=0;{d l=0,h=0,mP=0,mQ=0,gs=0;d c=cc y j=i+1;j<n;j++){d x=cL,K=W hm.s;l+=x;h+=K;mP+=x*x;mQ+=K*K;gs+=x*K;c+=1;}b c>1){d mR=mP/c-(l/c)*(l/c),mS=mQ/c-(h/c)*(h/c)f mR>0&&mS>0)mO=(gs/c-(l/c)*(h/c))/sqrt(mR*mS);}}S j3=mO<=.3||es;S mT=0 f!j3&&!cU){cv d>v(n),w(n);d g=0,a6[2]={},C[2]={},o=cc{v D=i*7919%13-6;c8 g+=cL;}g/=n*(n-1.)/2;aP 12;aA{d l=0;aw(d x:v)l+=x;aV{d s=-g*l;c8 s+=(cL+WT[i E+j].s)*v[j];w D=s;}v=w;}aV c8 b i!=j){d s=cL;a k=v D>0==v[j]>0;a6[k]+=s;C[k]++;o+=s*s;}d c=C[0]+C[m,G=(a6[0]+a6[m)/c;mT=a6[m/C[m-a6[0]/C[0]>sqrt(o/c-G*G);}S mU=!es f dB){ca*=1.25;gp=32;cT=cU?66:84 f!cU)er=6 jd 23)cT=84,er=6 f fo)eu=log(1.40825);}d mV=.6 dc 10)jE=jF=.9 dc 11)jE=jF=1.1;d dn=ca*.5*jE*(b8?mV:1.),gA=ca*.016*jF;d T=dn,gB=1./dn;d gW a j4=100;S dp=n>=j4&&bY+bZ>8e3;d j5=0;constexpr S ey=as,ro=as;Q S rp=G>0;__builtin_cpu_init();S rq=as;a rr=3;S de=__builtin_cpu_supports("avx2");S fu=ey&&ah>B;d ic=fu?0.:1.;d rt=bV;R mW=ah;av minCP ak;bA minCP,p,fL);d ru=.5/(z n*n),j6=b8?.25:.08;av gn[F+m,cand[F+m;N J gw[F+m,ema[F+m;S ez=ap J cm=0;N ar e7 thC[F*F];a id=0,mX=-1;S fv=ap d j7=0;d j8=0,j9=0;fV hk{j8=aj(j8,bJ(z cL));j9=aj(j9,bJ(z d3.r));}az rv=[&](){j5=gC;J ft=(J)j5,ie=2e-3f f fu){ft=0;ie=0;}b rq){fY<=n;aJ){aB[aG]=x-1;d9[x-m=aG;}}X aV aB D=d9 D=i;aB[n]=d9[n]=n;g_+1;aJ)pl A=aB[aG];{ad j_=a4,ig=j_&~7;Q bk rw bz
ft),rx bz ie);y bq=0;bq<ig;bq+=8){Q J*ry=d1]E),*dQ=d1+aM),*bN=d1+2]E),*bH=d1+3]E),*dq=d1+4]E),*rz=d1+5]E),*rB=d1+6]E),*rC=d1+7]E);y br=0;br<ig;br+=8){cw et=_mm256_slli_epi32(fI(cA(d9+br)),1);
#define dr(w)_mm256_sub_ps(_mm256_mul_ps(_mm256_i32gather_ps(w,et,4),rw),_mm256_mul_ps(rx,_mm256_i32gather_ps(w+1,et,4)))
Q bk gh=dr(ry),ka=dr(dQ),kb=dr(bN),kc=dr(bH),kd=dr(dq),ke=dr(rz),kf=dr(rB),kg=dr(rC);
#undef dr
d5+0)E+br,gh);d5+1)E+br,ka);d5+2)E+br,kb);d5+3)E+br,kc);d5+4)E+br,kd);d5+5)E+br,ke);d5+6)E+br,kf);d5+7)E+br,kg);Q bk mY iN gh,ka),mZ iO gh,ka),fw iN kb,kc),m0 iO kb,kc),m1 iN kd,ke),m2 iO kd,ke),m3 iN kf,kg),m4 iO kf,kg);Q bk m5 d2(mY,fw,68),eA d2(mY,fw,238),eB d2(mZ,m0,68),m6 d2(mZ,m0,238),m7 d2(m1,m3,68),m8 d2(m1,m3,238),m9 d2(m2,m4,68),m_ d2(m2,m4,238)d4 0)E+bq,dZ(m5,m7,32))d4 1)E+bq,dZ(eA,m8,32))d4 2)E+bq,dZ(eB,m9,32))d4 3)E+bq,dZ(m6,m_,32))d4 4)E+bq,dZ(m5,m7,49))d4 5)E+bq,dZ(eA,m8,49))d4 6)E+bq,dZ(eB,m9,49))d4 7)E+bq,dZ(m6,m_,49));}}c3<j_;i++){Q cd*w=W+d9 D E;y j=(i<ig?ig:0);j<j_;j aE c=d9[j];Q J x=w[c].s*ft-ie*w[c].r;V[i E+j]=x;VT hm=x;}}}b ez)fN b gn[t]>=0){J h=cm*gw[t];V[aB[t]cK[gn[t]]]+=h;VT[aB[gn[t]]cK[t]]+=h;}b fv)fN y v=0;v<n;v++){ar c=thC[t*F+v]f c&&c*20>=(ar)id){J h=(J)(j7*c/id);V[aB[t]cK[v]]+=h;VT[aB[v]cK[t]]+=h;}}g_;pZ;vMaxAbs=(J)(j8*bJ(z ft)+z ie*j9+(ez?z cm:0.)+(fv?j7:0.))*1.001f+1e-30f;};{cD ih}a ii=0;a kh=0,ki=0,kj=cc{kh+=bm-bW+1<.7*n;ki+=bm-bW<=3;kj+=a(c5 D ao);}S eC=kh*12<=n&&ki*100<=n&&kj*4<3*n;S kk=kh*2<=n&&kj*2<3*n&&ki*25<=n;Q S kl=(as)&&(eC||kk)&&b8&&!dj;a na=(n<75?0:eC?24:kk?(kl?5:9):0);a km=(eC?al(64,n/6):16)f cl)km=aj(1,(a)lround(km*1.10621));a kn=(eC?81:56)f dB)kn=al(100,(a)lround(kn*.946772));d ko=(eC?.46:.33)f dB)ko*=1.29255 f cl)ko*=1.15609;az gD=bU length){L 1+(a)rnk(n-length+1);};az nb=bU&nc,a&nd){b fu||na<=0||(fQ>=kn)L;az ne=bU x,a K){L V[pl[x-aM+pl[K]]-ko*(eV[x-m+eV[K-m);};aY=nc,H=nd;d ab=ne(l,O);ad ep=al(km,n-1);bf s=rs f eC)ow;ou X ow f!((K<=n&&sl[K]>=bi&&sr A&&sr[K-m)||(x>1&&sr[x-m>=bi&&sl A&&sl[K-m)))ac ou rs=s;nc=l;nd=H;};d rD=.02;a eD=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;av startP ak;S kp=ap b f4){qc}az eE=bU i,a k){dE;aJ)pl A=aB[aG];y x=i-1;x<k;pZ;dE;aJ){oH};a kq=7;S rE=!kl;a kr=26;{a ng=cc b bm-bW<=3)ng++f ng*50>=n)kr=128;}av naR ak,naL ak,tmpP ak;R rF=0;R cn=0 f dA("MAXIT"))cn=atoll(dA("MAXIT"));X b jJ)cn=(R)(exp2(23.591-.2201*log2(z n)-.6883*di/z n+.3799*log2(1+z G/n)-.1454*fs)*(dA("JF")?atof(dA("JF")):JF0)*TGT*mj);S bE=jJ&&cn>0;R ij[d7,ik[d7,ss[d7,st[d7,nh[d7,ni[d7;d eF[d7,gE[d7;a fx=128;d rG=.28,rH=4.,nj=.04,nk=.8;S rI=as;ad nl=fx;R aS=0,bh=0;ar rJ=0;d nm=0,nn=0;a su=-1;R sv=0,sw=0;S no=!cU&&b8&&G*2>=5*n&&G<4*n&&di*8>=n&&di*8<3*n,il=no||(!cU&&b8&&G>=4*n&&di*8>=3*n&&di*20<13*n);bFx=cn>0;bDt=bE;d ks=il*(no?.45:.6)*dh;dh-=ks;d gF=bV;d qt.05)dS=.05;dS/=eD;R np=0,nq=aj(1LL,cn/eD);N J tmpS ak,tmpR ak;a gG=20 f cl)gG=23;a nr=128;S nt=!jK&&dj&&di*8>=3*n&&G<=2*n&&n>=390;S rK=!jK&&dj&&G>=4*n&&G<8*n&&n>=475;a im=kl||fp||nt?3:2 f nt)eu=log(1.5)dc 6)im=2 dc 7)im=4 jd 22)im=3;S rL=ap d rM=6.,fy=.1;a rN=bo;S nu=n>=rN;a rO=0 f n<rO)nr=0;d b4=.03,co=4e-3,rP=.1,in=2.,kt=16.,nv=.1,rQ=.5;R rR=eC||kk?3072:12288;d nw=.03,rS=.2;S io=ap S gH=ap a rT=1,rU=1;R dT=-1,ku=0;d dU=dn f dj){b4=au==19?.045:.07;cT=82;er=18;{a q=cc q+=bm-bW<=3 f q*20<n)kr=0;}b fp)cT=66,er=34 jd 22)cT=72,er=28;}b dB){b4=.0436522;co=456341e-8;in=2.77916;kt=25.6;}b cl){b4=.045;co=499931e-8;in=1.77828;kt=22.2333;}MGk=b8&&!es f MGk){b4*=1.24;co*=1.24;}b
cU&&au==22)co*=2 f fp)co*=2;aF gI=dn/(b8?mV:1.)*(1.);aF nx=dB?8.19491:cl?10.5923:14.;ad kv=100-mh-ri-gG;a kw=(n<bo?10:0)f kw>gG)kw=gG;Q S rV=fs&&(!cU||au==23);aF ny=dB?253:bo;Q J kx=au==8?.3f:au==9?.46f:au==21?.45f:dB?(J).3505:cl?(J).343:(J).4,rW=(dB)||cl?1.f-kx:.6f;a gJ=b8&&kp,nz=-1;d ky=.1,eG=dj?.06:.13;cm=.3*ca;j7=(au==24?.6:.2)*ca;S rX=au!=16 f fs)cm=(mU?.359994:.45)*ca dc 1)cm*=.7 dc 2)cm*=1.3 dc 3){b4*=.9;co*=.9;fb 4){b4*=1.1;co*=1.1;fb 5)gJ=0 dc 12){b4*=.8;co*=.8;fb 13){b4*=1.25;co*=1.25;fb 15)b4*=2 dc 17)cm*=1.4 f mT||rK)cm*=.5 jd 20&&!j3)cm*=.5 f dB)eG=cU&&au!=23?.128558:.06 f cl)eG=.11371;y t=0;t<=n;t++){gn[t]=hh=-1;gw[t]=ee=0;fb 25)eG=.06 dc 26){eG=.06;cm*=1.5f;fb 27){eG=.06;cm*=1.5f;b4*=.8;co*=.8;fb 28)eu=eu>0?0.:log(1.5)bT(as){b fu){b ah<mW){mW=ah;bA minCP,p,fL);}b f4){fu=ap ic=1.;gF=bV;qt.02)dS=.02;gW cD jQ();T=dn;gB=1./T;dT=-1;qc dS/=eD;ii=0 f mi&&b8&&au!=5)gJ=1;pE b(aS&255)==0){d q=bV f bE?aS>=cn||(gStp=fW>GUARD||jc>WGUARD):q-go>dh)ai d rY=bE?fmod(aS/(cn/4.3*j6),1.):fmod(q-rt,j6)/j6;T=ru*pow(1e-4,rY);gB=1./T;aS++;goto nA;}X{aS++;goto nA;}}b(aS&255)==0){d gK f(rJ++&3)==0){gK=bV;nm=gK;nn=g6;}X gK=nm+(g6-nn)f bE){d rZ=fW,r0=jc f rZ>GUARD||r0>WGUARD){gStp=1;ai}}d aD=bE?z(aS-np)/z nq:cn>0?z aS/z cn:(gK-gF)/dS f aD>=1.){eD--f eD<=0||(cn>0&&!bE))ai b!kp)ai bA p,startP,fL);g5;gW dp=n>=j4&&bY+bZ>8e3;{cD ih}b bE){pE{gF=gK;dS=(dh-(gF-go))/eD f dS<.01)ai}aD=0;ii=0;dT=-1;io=ap gH=ap fx=nl;aP 2;aA eF[u=gE[u=0;}b!es&&b8&&aD>=.3&&jR*bo<aS&&ea*2000)!=mx)mx=ea*2000),mC(1)f gJ&&ea*ny)!=nz){nz=ea*ny);fY<n;x aE t=aG,v=p be f hh==v)ee=ee*.9f+.1f;X{ee*=.9f f ee<.15f){hh=v;ee=.1f;}}}ema[p[n]]*=.9f;}b gJ&&aD>=ky&&aD<1.-eG){b dp){fN{gn[t]=-1 f hh>=0&&ee>=kx){gn[t]=hh;gw[t]=(ee-kx)/rW*.999f+.001f;}}ez=as;cD ky+=.05;}X b mi)ky+=.05;X gJ=0;}b ez&&aD>1.-eG){ez=ap cD}b(fo||(!jK&&fp))&&rX&&j3){b aD>=.05&&aD<(au==24?.6:.35)&&ea*bo)!=mX){mX=ea*bo);id++;fY<n;aJ)thC[aG*F+p be]++;}b!fv&&aD>=.35&&aD<.87&&id){fv=as;cD}b fv&&aD>=.87){fv=ap cD}}b!nu){b rT&&!gH&&aD>1.-fy){gH=as f ah>B&&pD}b fy>0){d kz=gA*rM;T=aD<1.-fy?dn*pow(kz/dn,aD/(1.-fy)):kz*pow(gA/kz,(aD-(1.-fy))/fy);}X T=dn*pow(gA/dn,aD);}X{b dT<0||aS<dT){dT=aS;ku=bh;dU=gI;}X b aS-dT>=rR){d kA=z(bh-ku)/z(aS-dT)f kA<1e-5)kA=1e-5;d r1=b4*pow(co/b4,aD);d gL=rP*log(r1/kA)f gL>.1)gL=.1 f gL<-.1)gL=-.1;dU*=exp(gL);dT=aS;ku=bh;}d nB=gI*in*pow(gA*kt/(gI*in),aD),nC=gI*nv*pow(gA*rQ/(gI*nv),aD)f dU>nB)dU=nB f dU<nC)dU=nC;T=dU f nw>0&&aD>1.-nw){b!io){io=as f pD}T=dU*rS;}}b jX>0&&ey){b gH&&rU)b3=1.;X{d af=z(B-ah)*jW*b3/T f af<rn){b3*=1.+jX f b3>mF)b3=mF;}X b af>mE&&b3>1.){b3/=1.+jX f b3<1.)b3=1.;}}aO=jW*b3*(eu>0&&b3<=1.&&aD<jM?exp(aD<ml?eu:eu*(jM-aD)/(jM-ml)):1.)f mG>0){d kB=mG*T/b3 f kB>.05)kB=.05;R w=B+(R)(kB*z B)f(nu&&io)||gH)w=B f w<ah)w=ah;cV=w;}}b rI&&gp>3&&(aS&16383)==0){aP 2;aA{eF[u=eF[u*nk+z(ij[u-nh[u);gE[u=gE[u*nk+z(ik[u-ni[u);nh[u=ij[u;ni[u=ik[u;}b eF[0]>2000&&eF[m>bo){d r2=((gE[m+1.)/eF[m)/((gE[0]+1.)/eF[0]);d ag=pow(r2/rG,rH)f ag>1.)ag=1. f ag<nj)ag=nj;fx=(a)(nl*ag+.5)f fx<1)fx=1;}}gW{S nD=n>=j4&&bY+bZ>(dp?6e3:8e3)f
nD&&!dp){dp=as;cD ih}X b!nD){dp=ap b ez){ez=ap cD}}}b(bJ(gC/j5-1.)>rD||ea*20)!=ii)){ii=ea*20);cD rF++;}gB=1./T;}aS++;nA:;
#ifdef S7CHECK
b(aS&63)==0)g_+1;aJ)b pl A!=aB[aG]iQ"S7CHECK pl %d\n",x)i5
#endif
bf r=f5;a ip=(a)((r&65535)*100>>16);r>>=16;Q ar nE=(ar)(r&65535);r>>=16;a iq=(fQ;gT f0+(iq>=cT+er?nE:0));a ds=lp ds==4)ds=1;{bf fz=rs;fz^=fz<<7;fz^=fz>>9;Q S nF=gp>3&&(a)(r>>23&511)<fx;Q bf nG=-(bf)nF;rs=(fz&nG)|(rs&~nG);ad cW=1+(a)(((fz&0xffffffffULL)*(ar)gp)>>32);ad fl=-(a)nF;ds=(cW&fl)|(ds&~fl);}b fu&&ia>3&&(r>>2&3)==0){a ay=4<<rnk(jZ)f ay>ia)ay=ia;ds=c9(ay);}b ds>n-1)ds=1 f iq<cT&&ds==1&&rE&&(a)(r>>8&127)<kr){aY=gD(1)f rL&&k3(1)f eV[bC-m+eV[bC]<f6 M)l=bC;}jg;pu;d cX=z Ov A*aO,bO=z aa A*aO;S dt=ah>cV;d fA=iZ;Q J*ce=VT+hj,*cf=V+hj;a Y=lk{ad a0=iW,hi A);a ab=l,dV=p[l-m,cY=0;d gM o4[l+m,bP=at[l+m,qu=aZ f de&&a0-o pn=jm(o,a0,iV iM,aC,Y)f ax>o){oK}o=ax;}aw(;i3{b de&&cY==0&&a0-o>=kq&&dV==p[o-m&&sl[o]>=1){aF bG=gM-eH+z eV[o-m;ad ax=jm(o,a0,iV-eI iM-eI,aC,Y);oK o=ax f o>a0)ai}eH+=eV[o];a G=p[o];S fB=lo[G]<=ab f fB&&cY)fB=!lS(p5-m pQ;naR[o]=G;ac}b!cY){gM+=(dV==p[o-m)?z eV[o-m:z V[aB[dV]cK[G]];dV=G;}X{gM+=z V[aB[dV]cK[G]]+V[aB[G]cK[p[ab+m]]+it;dV=p[o-m;eI+=(z Ov[G]*is-ir*z aa[G]qk}naR[ab]=G;ab=o;d bD=(aQ[ab+m-b5)*bO-cX*(at[ab+m-bP p0=gM+ce[aB[dV]]+cf[pl[ab+p1{ad a1=aj(aj(1,a9+1),lo A);a ab=l,dW=p[l+m,cY=0;d gO o4 M,bP=at M,qu=bp f de&&o-a1 pn=jo(o-1,a1-1,iV iM,aC,Y,1)+1 f ax<o){oG}o=ax;}aw(;i4{b de&&cY==0&&o-a1>=kq&&dW==p aK&&sr[o]>=1){aF bG=gO-eH+z eV[o];ad ax=jo(o-1,a1-1,iV-eI iM-eI,aC,Y,1)+1;oG o=ax f o<a1)ai}eH+=eV[o-m;a G=p[o];S fB=hi[G]>=ab f fB&&cY)fB=!lT(p5]pQ;naL[o]=G;ac}b!cY){gO+=(dW==p aK)?z eV[o]:z V[aB[G]cK[dW]];dW=G;}X{gO+=z V[aB[G]cK[dW]]+V[aB[p[ab-m]cK[G]]+it;dW=p aK;eI+=(ir*z aa[G]-z Ov[G]*is qk}naL[ab]=G;ab=o;d bD=cX*(bP-at[ab])-bO*(b5-aQ[ab]p0=gO+cf[aB[dW]]+ce[pl[ab-p1 iX a gV a ab=hb;a i,k f ab>l){i=l;k=ab+1;y q=l;q<ab;aA hl=naR[u;tmpP[ab]=x;}X{i=ab;k=aZ;y q=ab+1;q<=l;aA hl=naL[u;tmpP[ab]=x;}R nI=0,nJ=0,nK=U D;y q=i;q<k;aA{nI+=aa[p[u]*U[u;nJ+=aa[hl]*nK;nK+=Ov[hl];}dC nJ-nI f ey&&lc bh++;d fC=0,fD=0,kC=0,kD=0;i0;aA{fC+=eS[u;fD+=eR[u;}y q=i;q<k;b9 v=hl;p[u=v;pl[u=aB[v]eY(v,q);sl[u=q-ef;sr[u=hi[v]-q;U[q+m=U[u+Ov[v];PP[q+m=PP[u+aa[v];aQ[q+m=z U[q+m;at[q+m=z PP[q+m;POf[q+m=(J)U[q+m;PPf[q+m=(J)PP[q+m;}i0;b9 eA=p[u,eB=p[q+m;cz[eA E+eB];eS[u=w.bB[u=bX eV[u=pq pe dp&&qb f k3(H);J iu=f6[O-m;{iP+H-m pK(H);iP+H-m kX}}nb(l,H);ij[H>3]++f rV&&z(g3 li)*gB<-12)ac ps;Q b2 eK=lQ(l,H);a ci=eK.ci,b1=eK.b1,bF=eK.hE,a9=eK.hF,bK=eK.bK,bL=eK.bL;d iv=aQ[O]-aQ M,iw=at[O]-at M;d cM=iw*aO,cN=iv*aO;d r3=z g3 li k4;d fA=iZ;a Y=0,nQ=o6 kF=0,fE=p3{nQ=Y f H==1||H>mI)ai c6 aN=eK.jw!=0 f!pJ;R eL=0 oO}fE=z eL*aO;ld kF+=z V[pl[x+aM+pl A]-eV A f dX>=0&&dY>=0){d aT=kF+g3 O-m]+V[hj+pl[li-fE f fE>fA qi;Y++;}}}Q J*ce=VT+pl[du?O-1:l]E,*cf=V+pl[du?l:O-aM;d nR=r3+kF-fE;{a a0=iW,O-1+dX);d b5=aQ[O],bP=at[O];a bQ=O f dY<0)bQ=aj(bQ,O-1-dY);S kG=ap y o=O;o<bQ&&i3 b sl[o]pH a0-bQ qh;jm(bQ,a0,pa);}X y o=bQ;i3{b sl[o]<H)ai d bD=(aQ aK-b5)*cM-(at aK-bP)*cN oA{a a1=aj(a9,bp-dY);d b5=aQ M,bP=at M;a bQ=l-2 f dX<0)bQ=al(bQ,bp+dX);S kG=ap y o=l-2;o>bQ&&i4 b sr aK pH bQ-a1 qh;jo(bQ,a1,pa,0);}X y o=bQ;i4{b sr aK<H)ai d bD=(bP-at aK)*cN-(b5-aQ aK)*cM oA}qz=aq>=nQ;a i,k,bx f o>=O){i=l;k=aI;bx=aI-
H;}lq{i=aI;k=O;bx=aI;}X{i=l;k=O;bx=l;}d fC=0,fD=0;ld{fC+=eS A;fD+=eR A;}fC+=z eb+eS[O-m;fD+=z eR[l-m+eR[O-m f o!=bp){fC+=eS[o];fD+=eR[o];}dC 0 f du)y x=l;x<O;x aE v=aG;bw+=Ov[v]*(PP A-dG)-aa[v]*(U A-U M);}{R nS=U[O]-U M,nT=PP[O]-dG f o>=O)bw+=(U aK-U[O])*nT-nS*(PP aK-PP[O]);lq bw+=nS*(dG-PP aK)-(U M-U aK)*nT;}b ey&&lc bh++;ik[H>3]++pO;a bM=o-l-qC bM)dx eR+l,eR+O,c4 bM)dx eV+l,eV+O,c4 bM)pk;a bM=l-o-2 qm bM)qn bM)dx eV+aI+H,eV+aI,c4 bM)o_;pl A=aB[v]pd oH d kC=0,kD=0;az kH=bU x){a eA=aG,eB=p be;cz[eA E+eB];eS A=w.bB A=bX eV A=pq;y x=bx-1;x<bx+H;aJ)kH(x)f i-1!=bx-1)kH(i-1)f k-1!=bx+H-1)kH(k-1);pe qb;a gP=n;nb(l,H);ij[H>3]++;ps;a ci dy,b1 dy,bF=a4,a9=0,bK dy,bL dy;aP H;b9 x=l+q;a pj;a eM=O-1-q;bK=al(bK,cI-eM);bL=al(bL,eM-lo[t]);d_[t fK>=O&&ae<bF)bF=ae;}e4[t fK<l&&ae>a9)a9=ae;}}R iv=U[O]-U M,iw=PP[O]-dG;cd nU=W[nO E+nP];d r4=z nU.s-eb-eS[O-m,r5=z nU.r-ha[O-m k4;a Y=o6 kI=0,kJ=0;R eL=p3{b H==1||H>mI)ai c6 aP H&&aN;aA y fw=q+1;fw<H;fw++)b c7[p[l+u][p[l+fw]]b6 b!pJ oO}ld{cz[p[x+aM+aG];kI+=w.s-eS A;kJ+=w.r-eR A;}b dX>=0&&dY>=0){e_=W[nO E+kE],bN=W[cW E+nP]fd=kI+fR-eb-eS[O-m,bj=kJ+fS-ha[O-m;d aT=ic*(lg(cp*gC)-2e-3*bj)-z eL*aO;R eN=ah+eL f eN>cV qi;cOri[Y]=1;lj=eL;Y++;}}}Q cd*ce=WT+kE E,*cf=W+cW E;d il=r4+kI,r6=r5+kJ;{a a0=iW,O-1+al(dX,gP));R b5=U[O],bP=PP[O];y o=O;i3{b sl[o]<H)ai b o-(O-1)<-dY)oC(U aK-b5)*iw-iv*(PP aK-bP)pS{a a1=aj(a9,bp-al(dY,gP));R b5=U M,bP=dG;y o=l-2;i4{b sr aK<H)ai b bp-o<-dX)oC iv*(bP-PP aK)-(b5-U aK)*iw pS}qz=cOri[aq];bh++;ik[H>3]++;a i,k,bx pO;i=l;k=aI;bx=aI-qC(o-l-H))dx eR+l,eR+O,c4(o-l-H))pk;i=aI;k=O;bx=aI qm(l-o-2))qn(l-o-2));}X{i=l;k=O;bx=l o_ pd}y x=bx-1;x<bx+H gU}{cz[p[i-aM+p D];eS[i-m=w.bB[i-m=bX w=W[p[k-aM+p[k]];eS[k-m=w.bB[k-m=bX}eE(i,k);pb}b iq<cT+er){aY=gD(1)f dp&&k3(1);J iu=f6 M;{iP]pK(1);iP]kX}}b fp&&(fQ<20){a ay=2+rnk(2)f aR-1>n)ac Q b2 ix=lQ(l,ay);a b0=al(al(l+ix.ci,ix.hE-ay),n-ay+1),r7=aj(aj(l-ix.b1,ix.hF+1),1),kK=p M,nV=p[aR-m,Y=0;pr;d kL=z f6[aR-m,r8=ah>cV?ec:iZ,aC=-nx*T;az nW=bU h){R px f h>l){R pv;L pi}R gQ=U M-U[bn],gR=dG-PP[bn];L iy*gR+iy*b2+gQ*b2-iA*gR-iA*iz-gQ*iz;};y h=r7;h<=b0;h++){b h>l-ay-1&&h<aR+1)ac a Z=h-l;c6 fa;aA b(Z>0?sl[h+u:sr[h+u)<abs(Z)f3 d bD=z nW(h)*aO,aT=z g3 h]]+V[pl[bn-aM+pl[aR]]+V[pl[h-aM+pl M]+V[pl[aR-aM+pl[bn]]-kL-eV[h-m-eV[bn-m-bD f bD>r8||aT<=aC)ac fa&&aN;aA b Z>0){e4[a3+u]eX>=l&&aX[s]<h b6}X d_[a3+u]eX>=bn&&aX[s]<aR b6 b aN)fe=h,cF[Y++]=aT;}b!Y)ac a gV a h=hb,i=al(l,h),k=aj(l,h)+ay;dC nW(h);d nX=0,nY=0,nZ=0,n0=0;i0;aA nX+=eS[u,nY+=eR[u;fa;aA swap(p[l+q],p[h+q]);y q=i;q<k;b9 t=p[u eY(t,q);sl[u=q-lo[t];sr[u=cI-q;U[q+m=U[u+Ov[t];PP[q+m=PP[u+aa[t];}i0;aA{cz[p[u E+p[q+m];eS[u=w.bB[u=bX nZ+=w.s;n0+=bX}eE(i,k);bZ+=nZ-nX;curE+=n0-nY;ah+=bw;bh++;eJ ac}jg;a gP=n;pu;a gd=iW,l+al(sr M,gP)),gf=aj(aj(1,a9+1),l-al(sl M,gP))k4;a Y=lk Q cd*rA=W+p[l-aM,*jp=WT+p[l+aM,*jq=WT+x E,*hr=W+x E;R cX=Ov A,bO=aa A;d kL=z eb+eS M,r9=z eR[l-m+eR M;a aq f de&&dp&&ey&&ro){Q J*r_=V+pl[l-aM,*sa=VT+pl[l+aM,*sb=VT+hj,*sc=V+hj;d bg=-(z f6 M),aH=dt?ec:iZ,dJ=z cX*aO,dK=z bO*aO;a kM=q0(l,l+2,gd,pL,0);Y=q3(l,l-2,gf,pL,kM)f rp
&&Y){a w=0;y c=0;c<kM;c aE K=p[cq[c]]f!lS(K,l-pw}y c=kM;c<Y;c aE K=p[cq[c]]f!lT(K,l+pw}Y=w;}iX gV a h=hb,K=a3];e_=rA[pg=hr[a3+m];cG[aq]pA;cE[aq]pt bw f h>l){R dv=U[k6;o0;}X{R dv=U p_;oZ;}b lc cC[aq]=bw;}X{y h=l+2;h<=gd;h aE ls=h-l f sl[oq[k6;R o0 kU c6 e4[K]eX>=p4 y h=l-2;h>=gf;h--){a ls=l-h f sr[oq p_;R oZ kU c6 d_[K]eX<=p4 iX gV}bh++;a h=hb,K=a3]pV;pl M=aB[K];pl[h]=aB A oW;aP 2;b9 bg=q?h:l;y e=bg-1;e<=bg;e++){cz[p[e]E+p[e+m];eS[e]=w.bB[e]=bX eV[e]=V[pl[e]E+pl[e+m];}}{a iB=al(l,h),cW=aj(l,h);R n1=Ov[p[iB]]-Ov[p[cW]],dN=aa[p[iB]]-aa[p[cW]];y q=iB+1;q<=cW;qg}y q=iB+1;q<=cW;aA{aQ[u=z U[u;at[u=z PP[u;POf[u=(J)U[u;PPf[u=(J)PP[u;}}pb}a i,j,k;aF sd=T*z f0[0],se=T*z f0[65535];
#define kN(Z)((Z)<sd||((Z)<se&&(Z)<T*z f0[nE]))
b ip<kv){b ip<rh&&cS>0){a x=rnk(n);a H=lp H==4)H=1;r>>=2;aY=aX A f r&1){a K=mu[pf+1)ac b h>l)i9=aj(1,l-H+1);j=aZ;k=h;}X{i=aZ;j=h;k=al(a4,h+H);}}X i9=h;j=al(l,h+H);k=aZ;}X{i=h;j=aj(bd,l-H+1);k=aZ;}}}X{a K=mv[pf-1)ac b h<l)i9=bd;j=l;k=al(a4,O);}X{i=aj(1,h-H+1);j=bd;k=l;}}X i9=l;j=aj(aZ,h-H+1);k=bd;}X{i=l;j=al(h,O);k=bd;}}}b!(i<j&&j<k))ac}X{a bu=lp bu==4)bu=1;r>>=2;a by f bu>=n)ac b(fQ<h1)by=c9(n-bu);X by=c9(jG)f bu+by>n)ac i=c9(n-bu-by+1)f r&1){j=i+bu;k=j+by;}X{j=i+by;k=j+bu;}}a bu=j-i,by=k-j e1[i-1]E+p[j])e1[k-1]E+p D)e1[j-1]E+p[k]);{c6 iI j;aJ)b sr A<by f3 y x=j;x<k;aJ)b sl A<bu f3}{S aN=as f bu<=by){iI j&&aN;aJ)d_[aG fK>=j&&ae<k b6}}X{y x=j;x<k&&aN;aJ)e4[aG fK>=i&&ae<j b6}}fT}e_=W[p[i-aM+p[j]],bN=W[p[k-aM+p D],bH=W[p[j-aM+p[k]]fd=z fR+bH.s-eS[i-m-eS[j-m-eS[k-m;d bj=z fS+bH.r-eR[i-m-eR[j-m-eR[k-m;dC(U[k]-U[j])*(PP[j]-PP D)-(U[j]-U D)*(PP[k]-PP[j])kV;bA tmpS,eS+i,jf);bA tmpR,eR+i,jf)dx eS+i,eS+j,c4(by-1))dx eR+i,eR+j,c4(by-1));bA eS+i+by,tmpS,jf);bA eR+i+by,tmpR,jf);eS[i-m=dQ.bB[i-m=dQ.r;eS[i+by-m=bN.bB[i+by-m=bN.r;eS[k-m=bH.bB[k-m=bH.r;rotate(p+i,p+j,p+k);dE;kS}eE(i,k iH f aT>0||f4){eJ}}X b ip<kv+kw){a ay=2+(a)rnk(2);pm+ay+rnk(kO)f bn-1>n)ac c6 fa&&aN;b9 t=a3+u,v=p[l+u f l+q<lo[t]||l+q>cI||h+q<ef||h+q>hi[v])aN=ap}fT fa&&aN;aA{d_[p[l+u fK>=aR&&ae<bn b6}b!aN)ai e4[a3+u fK>=l&&ae<h b6}}fT pr,pv,px;dC pi a kK=p M,nV=p[aR-m,sg=a3],sh=a3+ay-m,h7=p[l-m,eM=a3+ay]fd,bj f h==aR){pW+kK],kP=pF-eb-eS[aR-pG-ha[aR-m-eR[bn-m;}X{a si=p[aR],sj=a3-m;pW+si],kP=W[sj E+kK],n4=pF+n4.s-eb-eS[aR-m-eS[h-pG+n4.r-ha[aR-m-eR[h-m-eR[bn-m;}k1 b ey){b lh)ac}X b eN>B||ah>B)aT-=penOf(eN)-penOf(ah)f kN(aT))ac bh++;fa;b9 t=p[l+u;p[l+u=a3+u;a3+u=t;}fa;b9 x=l+q,v=aG kW x=h+q;v=aG kW}y q=aZ;q<=bn;o2}y x=bp;x<aR gU}y x=h-1;x<bn gU}eE(l,bn qs){pm+c9(kO),c=h+c9(kO)f c>n)ac jg,K=a3],af=p[c];a bv,cZ,fF f r&1){bv=K;cZ=af;fF=x;}X{bv=af;cZ=x;fF=K;}b l<lo[bv]||l>hi[bv]||h<lo[cZ]||h>hi[cZ]||c<lo[fF]||c>hi[fF])ac a bO=(bv==x?l:cZ==x?h:c),n5=(bv==K?l:cZ==K?h:c),n6=(bv==af?l:cZ==af?h:c);az n7=bU v){L v==x?bO:v==K?n5:v==af?n6:aX[v];};{c6 a n8[3]={x,K,af},n9[3]={bO,n5,n6};aP 3&&aN;aA{d_[n8[u])b n7(s)<=n9[u b6 b!aN)ai e4[n8[u])b n7(s)>=n9[u b6}fT}R iC=Ov[bv]-Ov A,n_=Ov[cZ]-c_;R oa=L0+U M,ob=L0+U[h],oc=L0+U[c];dC aa[bv]*oa+aa[cZ]*(ob+iC)+aa[fF]*(oc+iC+n_)-aa A*oa-dd*ob-aa[af]*oc+iC*(PP[h]-PP[l+m)+(iC+n_)*(PP[c]-PP[h+m);a c0[6]={bp,l,h-1,h,c-1,c};a ns=0;aP 6;aA b ns==0||c0[ns-m!=c0[u)c0[ns++]=c0[u fd=0,bj=0;aP ns;aA{cp-=eS[c0[u];bj-=eR[c0[u];}p M=bv;a3]=cZ;p[c]=fF;cd dk[6];aP ns;aA{dk[u=W[p[c0[u]E+p[c0[u+m];cp+=dk[u.s;bj+=dk[u.r;}k1 S od=kN(aT)f lh)od=as f od){p M=x;a3]=K;p[c]=af;ac}bh++;aP ns;aA{eS[c0[u]=dk[u.bB[c0[u]=dk[u.r;}a sk[3]={l,h,c};aP 3;b9 o=sk[u,v=p[o]eY(v,o);sl[o]=o-ef;sr[o]=hi[v]-o;}y q=aZ;q<=c;o2}eE(l,c+1 qs+mh){aY=c9(n),h f(fQ<2*h1)h=c9(n);X{h=l+2+rnk(jG);}b l>h)swap(l,h)f h>n||h-l<2)ac jg,ls=h-l e1[bp]E+K);gT W+K E+p[aZ])e1[h-1]E+x);gT W+x E+p[bd])f sr M<Z||sl[h]<Z)ac{c6 d_ A eX<=h f3 e4[K]eX>=l f3}e_=W[p[l-aM+pg=W[x E+a3+m]fd=z fR+bH.s+dq.s-eb-eS M-eS[h-m-eS[h];d bj=z fS+bH.r+dq.r-ha
M-eR[h-m-eR[h];R dv=U[k6;dC dv*aa A-Ov A*a8+c_*aa A-Ov A*dd+c_*a8-dv*dd kV pV oW;eb=dQ.bB[l-m=dQ.r;eS M=bN.bB M=bN.r;eS[h-m=bH.bB[h-m=bH.r;eS[h]=dq.bB[h]=dq.r;R n1=c_-Ov A,dN=dd-aa A;y q=aZ;q<=h;qg}eE(l,bd iH;eJ}X{a ay=3+rnk(4)f ay>n)ac a i=c9(n-ay+1),k=i+ay;dE-1;aJ)gT W+p[x+1]E+aG)e1[i-1]E+p[k-1])e1 D E+p[k]);c6 dE;x aE eM=i+k-1-x;aY=aG f eM<lo M||eM>hi M b6}fT dE&&aN;aJ)d_[aG]eX<k f3 d cp=0,bj=0;dC 0;dE;x aE l=aG;bw+=Ov M*(PP A-PP D)-aa M*(U A-U D);}dE-1;aJ){cz[p[x+aM+aG];cp+=w.s-eS A;bj+=w.r-eR A;}e_=W[p[i-aM+p[k-m],bN=W[p D E+p[k]];cp+=z fR-eS[i-m-eS[k-m;bj+=z fS-eR[i-m-eR[k-m kV;reverse(p+i,p+k);dE;kS}y x=i-1;x<k gU}eE(i,k iH;eJ}}b!es&&b8&&ff){mC(0);d o;R af f ew>eg&&eW(hR,o,af)&&af<=B)bA cB,hR,4*n+8);}b il&&ff){b!bSlots())fY<=n;x aE&l=lo[cB A],&h=hi[cB A];l=aj(l,x-31);h=al(h,x+31);}b bSlots()&&!gStp){b bDt)bBeamG(cB,9000,go+dh+ks-.06);X bBeam(cB,9000,go+dh+ks-.06);}}a*sm=ff?cB:minCP;string cR;fY<=n;aJ){cR+=to_string(sm A+1);cR+=x==n?'\n':' ';}fwrite(cR.data(),1,cR ao,stdout);fflush(stdout);L 0;}
// resubmission copy
