#!/usr/bin/env python3
"""S6: move application of the insertion and swap heat-bath moves as shifted copies.
Base (insertion): after the rotate, every position x of the displaced range [i,k) is recomputed one by one:
pl[x]=lab[p[x]], pos/refs, sl, sr, prefix sums PO/PP (serial chain) and their double/float copies.
Now: positions that only shifted by +-len take their values from the old arrays at x-+len: pl is copied, sl/sr move by
-+len, PO/PP move by the constant -+(PO/PP of the segment) (integers: exact), POd/PPd are the exact double of the new
integers (values < 2^52, magic-number conversion) and POf/PPf their float rounding (one rounding of the exact value, as
the base's int64->float conversion); 8/4-lane AVX2 loops, ascending for a left shift, descending for a right shift, run
before the moved segment is recomputed with the base code. pos/refs are still written per node (setPos).
Swap move: PO/PP += constant over (l1,l2] and the copies, in the same vector form.
All stored values are identical to the base. -DBKCHECK verifies every derived array against p after each move."""
import sys, os; sys.path.insert(0, os.path.dirname(__file__)); from common import *
s = load()
helpers = r'''
#define BKCV(o) _mm256_sub_pd(_mm256_castsi256_pd(_mm256_or_si256(o,_mm256_castpd_si256(bkMg))),bkMg)
static void bkShift(int a,int D,int len,int dir,ll dO,ll dP){
const __m256d bkMg=_mm256_set1_pd(4503599627370496.0);
const int e=a+D,sh=dir*len;
if(dir>0){
const __m256i vl=_mm256_set1_epi32(len);int x=a;
for(;x+8<=e;x+=8){const __m256i P=_mm256_loadu_si256((const __m256i*)(pl+x+len)),L=_mm256_loadu_si256((const __m256i*)(sl+x+len)),R=_mm256_loadu_si256((const __m256i*)(sr+x+len));
_mm256_storeu_si256((__m256i*)(pl+x),P);_mm256_storeu_si256((__m256i*)(sl+x),_mm256_sub_epi32(L,vl));_mm256_storeu_si256((__m256i*)(sr+x),_mm256_add_epi32(R,vl));}
for(;x<e;x++){pl[x]=pl[x+len];sl[x]=sl[x+len]-len;sr[x]=sr[x+len]+len;}
const __m256i vO=_mm256_set1_epi64x(dO),vP=_mm256_set1_epi64x(dP);int y=a+1;const int ye=e+1;
for(;y+4<=ye;y+=4){const __m256i o=_mm256_add_epi64(_mm256_loadu_si256((const __m256i*)(PO+y+len)),vO),q=_mm256_add_epi64(_mm256_loadu_si256((const __m256i*)(PP+y+len)),vP);
_mm256_storeu_si256((__m256i*)(PO+y),o);_mm256_storeu_si256((__m256i*)(PP+y),q);const __m256d od=BKCV(o),qd=BKCV(q);
_mm256_storeu_pd(POd+y,od);_mm256_storeu_pd(PPd+y,qd);_mm_storeu_ps(POf+y,_mm256_cvtpd_ps(od));_mm_storeu_ps(PPf+y,_mm256_cvtpd_ps(qd));}
for(;y<ye;y++){PO[y]=PO[y+len]+dO;PP[y]=PP[y+len]+dP;POd[y]=(double)PO[y];PPd[y]=(double)PP[y];POf[y]=(float)PO[y];PPf[y]=(float)PP[y];}
}else{
const __m256i vl=_mm256_set1_epi32(len);int x=e;
for(;x-8>=a;x-=8){const __m256i P=_mm256_loadu_si256((const __m256i*)(pl+x-8-len)),L=_mm256_loadu_si256((const __m256i*)(sl+x-8-len)),R=_mm256_loadu_si256((const __m256i*)(sr+x-8-len));
_mm256_storeu_si256((__m256i*)(pl+x-8),P);_mm256_storeu_si256((__m256i*)(sl+x-8),_mm256_add_epi32(L,vl));_mm256_storeu_si256((__m256i*)(sr+x-8),_mm256_sub_epi32(R,vl));}
while(x>a){x--;pl[x]=pl[x-len];sl[x]=sl[x-len]+len;sr[x]=sr[x-len]-len;}
const __m256i vO=_mm256_set1_epi64x(dO),vP=_mm256_set1_epi64x(dP);int y=e+1;const int ys=a+1;
for(;y-4>=ys;y-=4){const __m256i o=_mm256_add_epi64(_mm256_loadu_si256((const __m256i*)(PO+y-4-len)),vO),q=_mm256_add_epi64(_mm256_loadu_si256((const __m256i*)(PP+y-4-len)),vP);
_mm256_storeu_si256((__m256i*)(PO+y-4),o);_mm256_storeu_si256((__m256i*)(PP+y-4),q);const __m256d od=BKCV(o),qd=BKCV(q);
_mm256_storeu_pd(POd+y-4,od);_mm256_storeu_pd(PPd+y-4,qd);_mm_storeu_ps(POf+y-4,_mm256_cvtpd_ps(od));_mm_storeu_ps(PPf+y-4,_mm256_cvtpd_ps(qd));}
while(y>ys){y--;PO[y]=PO[y-len]+dO;PP[y]=PP[y-len]+dP;POd[y]=(double)PO[y];PPd[y]=(double)PP[y];POf[y]=(float)PO[y];PPf[y]=(float)PP[y];}
}
(void)sh;
for(int x=a;x<e;x++)setPos(p[x],x);
}
static void bkAddPre(int y0,int y1,ll dO,ll dP){
const __m256d bkMg=_mm256_set1_pd(4503599627370496.0);const __m256i vO=_mm256_set1_epi64x(dO),vP=_mm256_set1_epi64x(dP);int y=y0;
for(;y+4<=y1+1;y+=4){const __m256i o=_mm256_add_epi64(_mm256_loadu_si256((const __m256i*)(PO+y)),vO),q=_mm256_add_epi64(_mm256_loadu_si256((const __m256i*)(PP+y)),vP);
_mm256_storeu_si256((__m256i*)(PO+y),o);_mm256_storeu_si256((__m256i*)(PP+y),q);const __m256d od=BKCV(o),qd=BKCV(q);
_mm256_storeu_pd(POd+y,od);_mm256_storeu_pd(PPd+y,qd);_mm_storeu_ps(POf+y,_mm256_cvtpd_ps(od));_mm_storeu_ps(PPf+y,_mm256_cvtpd_ps(qd));}
for(;y<=y1;y++){PO[y]+=dO;PP[y]+=dP;POd[y]=(double)PO[y];PPd[y]=(double)PP[y];POf[y]=(float)PO[y];PPf[y]=(float)PP[y];}
}
#ifdef BKCHECK
static void bkCheck(const char*w){
for(int x=0;x<=n+1;x++)if(pl[x]!=lab[p[x]]){fprintf(stderr,"BKCHECK %s pl %d\n",w,x);abort();}
for(int x=1;x<=n;x++){int v=p[x];if(pos[v]!=x||sl[x]!=x-lo[v]||sr[x]!=hi[v]-x){fprintf(stderr,"BKCHECK %s pos/sl/sr %d\n",w,x);abort();}
for(int k=refOff[v];k<refOff[v+1];k++)if(PPs[refIdx[k]]!=(short)x){fprintf(stderr,"BKCHECK %s refs %d\n",w,x);abort();}}
ll o=0,q=0;for(int x=1;x<=n+1;x++){if(PO[x]!=o||PP[x]!=q){fprintf(stderr,"BKCHECK %s PO %d\n",w,x);abort();}
double od=(double)o,qd=(double)q;float of=(float)o,qf=(float)q;
if(memcmp(&POd[x],&od,8)||memcmp(&PPd[x],&qd,8)||memcmp(&POf[x],&of,4)||memcmp(&PPf[x],&qf,4)){fprintf(stderr,"BKCHECK %s conv %d\n",w,x);abort();}
if(x<=n){o+=Ov[p[x]];q+=PIv[p[x]];}}}
#define BKCHK(w) bkCheck(w);
#else
#define BKCHK(w)
#endif
'''
s = rep(s, 'static inline void precBounds(int a,int len){', helpers + 'static inline void precBounds(int a,int len){')
old = '''if(q>=a+len){rotate(p+a,p+a+len,p+q+1);int cnt=q-a-len;
memmove(eS+a,eS+a+len,sizeof(float)*cnt);memmove(eR+a,eR+a+len,sizeof(float)*cnt);memmove(eV+a,eV+a+len,sizeof(float)*cnt);}
else if(q<=a-2){rotate(p+q+1,p+a,p+a+len);int cnt=a-q-2;
memmove(eS+q+1+len,eS+q+1,sizeof(float)*cnt);memmove(eR+q+1+len,eR+q+1,sizeof(float)*cnt);memmove(eV+q+1+len,eV+q+1,sizeof(float)*cnt);}
if(ori)reverse(p+s0,p+s0+len);
for(int x=i;x<k;x++){int v=p[x];pl[x]=lab[v];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];POd[x+1]=(double)PO[x+1];PPd[x+1]=(double)PP[x+1];POf[x+1]=(float)PO[x+1];PPf[x+1]=(float)PP[x+1];}'''
new = '''{const ll sgO_=PO[a+len]-PO[a],sgP_=PP[a+len]-PP[a];
if(q>=a+len){rotate(p+a,p+a+len,p+q+1);int cnt=q-a-len;
memmove(eS+a,eS+a+len,sizeof(float)*cnt);memmove(eR+a,eR+a+len,sizeof(float)*cnt);memmove(eV+a,eV+a+len,sizeof(float)*cnt);
bkShift(a,q-len-a+1,len,1,-sgO_,-sgP_);}
else if(q<=a-2){rotate(p+q+1,p+a,p+a+len);int cnt=a-q-2;
memmove(eS+q+1+len,eS+q+1,sizeof(float)*cnt);memmove(eR+q+1+len,eR+q+1,sizeof(float)*cnt);memmove(eV+q+1+len,eV+q+1,sizeof(float)*cnt);
bkShift(q+len+1,a-q-1,len,-1,sgO_,sgP_);}}
if(ori)reverse(p+s0,p+s0+len);
for(int x=s0;x<s0+len;x++){int v=p[x];pl[x]=lab[v];setPos(v,x);sl[x]=x-lo[v];sr[x]=hi[v]-x;PO[x+1]=PO[x]+Ov[v];PP[x+1]=PP[x]+PIv[v];POd[x+1]=(double)PO[x+1];PPd[x+1]=(double)PP[x+1];POf[x+1]=(float)PO[x+1];PPf[x+1]=(float)PP[x+1];}'''
s = rep(s, old, new)
# check hook after the insertion move's bookkeeping is complete
s = rep(s, '''curG+=newG-oldG;curE+=newE-oldE;curC+=dC;
CB
continue;
}
if(typ2<pHB){''', '''curG+=newG-oldG;curE+=newE-oldE;curC+=dC;
BKCHK("ins")
CB
continue;
}
if(typ2<pHB){''')
old2 = '''{int l1=min(a,b),l2=max(a,b);ll dO=Ov[p[l1]]-Ov[p[l2]],dP=PIv[p[l1]]-PIv[p[l2]];for(int t=l1+1;t<=l2;t++){PO[t]+=dO;PP[t]+=dP;}for(int t=l1+1;t<=l2;t++){POd[t]=(double)PO[t];PPd[t]=(double)PP[t];POf[t]=(float)PO[t];PPf[t]=(float)PP[t];}}'''
new2 = '''{int l1=min(a,b),l2=max(a,b);ll dO=Ov[p[l1]]-Ov[p[l2]],dP=PIv[p[l1]]-PIv[p[l2]];bkAddPre(l1+1,l2,dO,dP);}
BKCHK("swap")'''
s = rep(s, old2, new2)
save(s)
