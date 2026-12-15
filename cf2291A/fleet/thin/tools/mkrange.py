#!/usr/bin/env python3
# mkrange.py SRC OUT : for fast heat-bath insertion scans (len 1..3) log legal range widths, what limits them, P(move), and |c(y,z)|/T.
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old); assert c == cnt, (old, c); src = src.replace(old, new)
rep('#include <immintrin.h>\n', '#include <immintrin.h>\nstatic long long rgN[4],rgW[4][8],rgLim[4][2][5],rgP[4][8],rgNone[4];static double rgPs[4],rgWs[4];static long long rgC[8];static double rgCs;\n')
# right side
rep('{int qmax=min(min(n,succMin-1),a+len-1+rSr);\ndouble bo=POd[a+len],bp=PPd[a+len];\nint qstart=a+len;if(rSl<0)qstart=max(qstart,a+len-1-rSl);\n',
    '{int qmax=min(min(n,succMin-1),a+len-1+rSr);\nif(ori==0&&len<=3){int L=len;int w=qmax-(a+len-1);int lim=succMin-1<=min(n,a+len-1+rSr)?(succMin-1<n?0:1):(a+len-1+rSr<n?2:1);int bq=-1;for(int q=a+len;q<=qmax;q++)if(sl[q]<len){bq=q;break;}if(bq>=0){lim=3;w=bq-(a+len);}rgLim[L][0][lim]++;rgWs[L]+=w;int k=w<8?0:w<16?1:w<32?2:w<64?3:w<128?4:w<256?5:6;rgW[L][k]++;}\n'
    'double bo=POd[a+len],bp=PPd[a+len];\nint qstart=a+len;if(rSl<0)qstart=max(qstart,a+len-1-rSl);\n')
rep('{int qmin=max(predMax,a-1-rSl);\ndouble bo=POd[a],bp=PPd[a];\n',
    '{int qmin=max(predMax,a-1-rSl);\nif(ori==0&&len<=3){int L=len;int w=(a-2)-qmin+1;int lim=predMax>=a-1-rSl?(predMax>0?0:1):(a-1-rSl>0?2:1);int bq=-1;for(int q=a-2;q>=qmin;q--)if(sr[q+1]<len){bq=q;break;}if(bq>=0){lim=3;w=(a-2)-bq;}rgLim[L][1][lim]++;rgWs[L]+=w;int k=w<8?0:w<16?1:w<32?2:w<64?3:w<128?4:w<256?5:6;rgW[L][k]++;}\n'
    'double bo=POd[a],bp=PPd[a];\n')
rep('}}\n}\nif(nc==0)continue;\nint ch=sampleHB(nc,invTc,simd);\nif(ch<0)continue;\nint q=cq[ch],ori=ch>=ncO0;',
    '}}\n}\nif(len<=3){rgN[len]++;double Ps=0;if(nc){double mx=0;for(int c=0;c<nc;c++)mx=max(mx,cF[c]);double s=0;for(int c=0;c<nc;c++)s+=exp((cF[c]-mx)/T);Ps=s/(s+exp(-mx/T));}else rgNone[len]++;rgPs[len]+=Ps;int k=Ps<1e-4?0:Ps<1e-3?1:Ps<1e-2?2:Ps<0.03?3:Ps<0.1?4:Ps<0.3?5:6;rgP[len][k]++;\n'
    'if(len==1&&(rgN[1]&255)==0){int x=p[a];for(int t=0;t<16;t++){int z=p[1+rnk(n)];if(z==x)continue;double c=fabs((double)PIv[x]*Ov[z]-(double)Ov[x]*PIv[z])*invB/T;rgCs+=c;rgC[c<0.01?0:c<0.03?1:c<0.1?2:c<0.3?3:c<1?4:c<3?5:6]++;}}}\n'
    'if(nc==0)continue;\nint ch=sampleHB(nc,invTc,simd);\nif(ch<0)continue;\nint q=cq[ch],ori=ch>=ncO0;')
rep('if(verbose)fprintf(stderr,"rebuilds=%lld\\n",nRebuild);',
    'if(verbose)fprintf(stderr,"rebuilds=%lld\\n",nRebuild);\n'
    'for(int L=1;L<=3;L++){fprintf(stderr,"RG len%d scans %lld none %.3f meanP %.4f meanW/side %.1f\\n",L,rgN[L],(double)rgNone[L]/rgN[L],rgPs[L]/rgN[L],rgWs[L]/(2.0*rgN[L]));'
    'fprintf(stderr,"RG len%d width<8,16,32,64,128,256,more:",L);for(int k=0;k<7;k++)fprintf(stderr," %.3f",rgW[L][k]/(2.0*rgN[L]));fprintf(stderr,"\\n");'
    'for(int s=0;s<2;s++)fprintf(stderr,"RG len%d %s limit prec %.3f end %.3f ownwin %.3f 3rdwall %.3f\\n",L,s?"left ":"right",rgLim[L][s][0]/(double)rgN[L],rgLim[L][s][1]/(double)rgN[L],rgLim[L][s][2]/(double)rgN[L],rgLim[L][s][3]/(double)rgN[L]);'
    'fprintf(stderr,"RG len%d P<1e-4,1e-3,1e-2,.03,.1,.3,more:",L);for(int k=0;k<7;k++)fprintf(stderr," %.3f",rgP[L][k]/(double)rgN[L]);fprintf(stderr,"\\n");}'
    '{long long t=0;for(int k=0;k<7;k++)t+=rgC[k];fprintf(stderr,"RG |c(y,z)|/T mean %.3f  <.01,.03,.1,.3,1,3,more:",rgCs/t);for(int k=0;k<7;k++)fprintf(stderr," %.3f",rgC[k]/(double)t);fprintf(stderr,"\\n");}')
open(sys.argv[2], 'w').write(src)
