#!/usr/bin/env python3
"""mkc03b.py SRC OUT : c03 patch (mkc03.py) + heat-bath exchange of equal-length segments (L=2,3) in the swap branch,
20 % of swap moves, swap share 34 %; all behind c3F."""
import sys, subprocess, os
D = os.path.dirname(os.path.abspath(__file__))
subprocess.run([sys.executable, os.path.join(D, "mkc03.py"), sys.argv[1], sys.argv[2]], check=True)
s = open(sys.argv[2]).read()
def rep(old, new):
    global s
    assert s.count(old) == 1, old
    s = s.replace(old, new)
rep("if(c3F)pHB=72,pHS=28;}", "if(c3F)pHB=66,pHS=34;}")
blk = ("if(c3F&&(int)rnk(100)<20){int L=2+rnk(2);if(a+L-1>n)continue;precBounds(a,L);"
"int b1=min(min(a+precOut[2],precOut[0]-L),n-L+1),b0=max(max(a-precOut[3],precOut[1]+1),1),A0=p[a],A1=p[a+L-1],nc=0;"
"ll OA=PO[a+L]-PO[a],PA=PP[a+L]-PP[a];double eA=(double)eV[a-1]+eV[a+L-1],sB=curC>Bw?1e300:(double)(Bw-curC)*invB,cut=-cutK*T;\n"
"auto dCf=[&](int b){ll OB=PO[b+L]-PO[b],PB=PP[b+L]-PP[b];if(b>a){ll OM=PO[b]-PO[a+L],PM=PP[b]-PP[a+L];return OB*PM+OB*PA+OM*PA-OA*PM-OA*PB-OM*PB;}"
"ll OM=PO[a]-PO[b+L],PM=PP[a]-PP[b+L];return OA*PM+OA*PB+OM*PB-OB*PM-OB*PA-OM*PA;};\n"
"for(int b=b0;b<=b1;b++){if(b>a-L-1&&b<a+L+1)continue;int d=b-a;bool ok=true;for(int t=0;t<L;t++)if((d>0?sl[b+t]:sr[b+t])<abs(d)){ok=false;break;}if(!ok)continue;\n"
"double ct=(double)dCf(b)*invB,dF=(double)V[lab[p[a-1]]*ST+lab[p[b]]]+V[lab[p[b+L-1]]*ST+lab[p[a+L]]]+V[lab[p[b-1]]*ST+lab[A0]]+V[lab[A1]*ST+lab[p[b+L]]]-eA-eV[b-1]-eV[b+L-1]-ct;\n"
"if(ct>sB||dF<=cut)continue;\n"
"for(int t=0;t<L&&ok;t++)if(d>0){for(int s:pred[p[b+t]])if(pos[s]>=a&&pos[s]<b){ok=false;break;}}else for(int s:succ[p[b+t]])if(pos[s]>=b+L&&pos[s]<a+L){ok=false;break;}\n"
"if(ok)cq[nc]=b,cF[nc++]=dF;}\n"
"if(!nc)continue;int ch=sampleHB(nc,invTc,simd);if(ch<0)continue;int b=cq[ch],i=min(a,b),k=max(a,b)+L;ll dC=dCf(b);double oG=0,oE=0,nG=0,nE=0;\n"
"for(int t=i-1;t<k;t++)oG+=eS[t],oE+=eR[t];for(int t=0;t<L;t++)swap(p[a+t],p[b+t]);\n"
"for(int t=i;t<k;t++){int u=p[t];setPos(u,t);sl[t]=t-lo[u];sr[t]=hi[u]-t;PO[t+1]=PO[t]+Ov[u];PP[t+1]=PP[t]+PIv[u];}\n"
"for(int t=i-1;t<k;t++){SR w=W[p[t]*ST+p[t+1]];eS[t]=w.s;eR[t]=w.r;nG+=w.s;nE+=w.r;}syncFast(i,k);\n"
"curG+=nG-oG;curE+=nE-oE;curC+=dC;acc++;CB continue;}\n")
rep("if(tourK>2){a2=startAt(1);const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}}\nint x=p[a];",
    "if(tourK>2){a2=startAt(1);const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}}\n" + blk + "int x=p[a];")
open(sys.argv[2], "w").write(s)
