import sys
exec(open('mk1.py').read().replace("open(sys.argv[1],'w').write(s)",""))
# position memory
rep("int GX=param0(\"GX\",0);","int GX=param0(\"GX\",0);static float pavg[MAXN+2],pvar[MAXN+2],pcen[MAXN+2];static char pact[MAXN+2];bool posOn=false,pInit=false;double PW=param0(\"PW\",0),PBAND=param0(\"PBAND\",5),PRAMP=param0(\"PRAMP\",20),PSD=param0(\"PSD\",6),pSl=0,pCap=0;int PMV=param0(\"PMV\",7);")
rep("auto gb=[&](int u,int v)->double{return an[u]==v?ab[u]:0.0;};",
"auto gb=[&](int u,int v)->double{return an[u]==v?ab[u]:0.0;};\npCap=PW*base;pSl=pCap/PRAMP;\nauto pen=[&](int u,int q)->double{if(!pact[u])return 0.0;double d=fabs((double)q-pcen[u])-PBAND;return d<=0?0.0:d*pSl<pCap?d*pSl:pCap;};")
rep("ema[p[n]]*=dk;}",
"ema[p[n]]*=dk;\nif(PW>0){if(!pInit){pInit=true;for(int x=1;x<=n;x++){pavg[p[x]]=x;pvar[p[x]]=4*PSD*PSD;}}\nint na=0;for(int x=1;x<=n;x++){int u=p[x];float d=x-pavg[u];pavg[u]+=ad*d;pvar[u]=dk*pvar[u]+ad*d*d;pcen[u]=pavg[u];pact[u]=pvar[u]<PSD*PSD;na+=pact[u];}\nposOn=fast&&el>=GE0&&el<1.0-fU;if(verbose&&lastEma%20==0){static float sd[MAXN];for(int u=0;u<n;u++)sd[u]=sqrtf(pvar[u]);sort(sd,sd+n);fprintf(stderr,\"pos el=%.3f active=%d on=%d sd q10=%.1f q25=%.1f q50=%.1f q75=%.1f q90=%.1f\\n\",el,na,(int)posOn,sd[n/10],sd[n/4],sd[n/2],sd[3*n/4],sd[9*n/10]);}}}")
rep("if(glueOn&&el>1.0-fU){glueOn=false;rebuildV();}","if(glueOn&&el>1.0-fU){glueOn=false;rebuildV();}\nif(el>1.0-fU)posOn=false;")
# a. skip path
rep("const float*rowT=VT+lab[x]*ST,*row=V+lab[x]*ST;\nint nc=0;double cut=-14.0*T;",
"const float*rowT=VT+lab[x]*ST,*row=V+lab[x]*ST;\nint nc=0;double cut=-14.0*T;const bool pa=posOn&&pact[x]&&(PMV&1);const double pp0=pa?pen(x,a):0.0;")
rep("double dF=Ls+rowT[lab[prevH]]+row[pl[h+1]]-Eq-ct;\n","double dF=Ls+rowT[lab[prevH]]+row[pl[h+1]]-Eq-ct;if(pa)dF+=pp0-pen(x,h);\n")
rep("double dF=Rs+row[lab[nextH]]+rowT[pl[h-1]]-Eq-ct;\n","double dF=Rs+row[lab[nextH]]+rowT[pl[h-1]]-Eq-ct;if(pa)dF+=pp0-pen(x,h);\n")
# b. fast block path
rep("if(q>=a+len){i=a;k=q+1;s0=q+1-len;}else if(q<=a-2){i=q+1;k=a+len;s0=q+1;}else{i=a;k=a+len;s0=a;}\n",
"if(q>=a+len){i=a;k=q+1;s0=q+1-len;}else if(q<=a-2){i=q+1;k=a+len;s0=q+1;}else{i=a;k=a+len;s0=a;}\nif(posOn&&(PMV&2)){double dP=0;for(int t=0;t<len;t++){int u=p[a+t];dP+=pen(u,ori?s0+len-1-t:s0+t)-pen(u,a+t);}if(dP>0&&-dP<thr)continue;}\n")
# d. heat-bath swap
rep("acc++;\nint b=cq[ch],y=p[b];\np[a]=y;p[b]=x;","if(posOn&&(PMV&2)){int b=cq[ch],y=p[b];double dP=pen(x,b)+pen(y,a)-pen(x,a)-pen(y,b);if(dP>0&&-dP<thr)continue;}\nacc++;\nint b=cq[ch],y=p[b];\np[a]=y;p[b]=x;")
# e. exact moves
rep("if(GX)dF+=gb(p[i-1],p[j])+gb(p[k-1],p[i])+gb(p[j-1],p[k])-gb(p[i-1],p[i])-gb(p[j-1],p[j])-gb(p[k-1],p[k]);\n",
"if(GX)dF+=gb(p[i-1],p[j])+gb(p[k-1],p[i])+gb(p[j-1],p[k])-gb(p[i-1],p[i])-gb(p[j-1],p[j])-gb(p[k-1],p[k]);\nif(posOn&&(PMV&4)&&dF>=thr){for(int x=i;x<j;x++)dF-=pen(p[x],x+lb)-pen(p[x],x);for(int x=j;x<k;x++)dF-=pen(p[x],x-la)-pen(p[x],x);}\n")
rep("-(double)dC*invB+dB;","-(double)dC*invB+dB;\nif(posOn&&(PMV&4))dF-=pen(na,a)+pen(nb,b)+pen(nc2,c)-pen(x,a)-pen(y,b)-pen(z,c);")
rep("-gb(p[b-1],y)-gb(y,p[b+1]);\n","-gb(p[b-1],y)-gb(y,p[b+1]);\nif(posOn&&(PMV&4))dF-=pen(x,b)+pen(y,a)-pen(x,a)-pen(y,b);\n")
rep("dF+=gb(p[i-1],p[k-1])+gb(p[i],p[k])-gb(p[i-1],p[i])-gb(p[k-1],p[k]);}","dF+=gb(p[i-1],p[k-1])+gb(p[i],p[k])-gb(p[i-1],p[i])-gb(p[k-1],p[k]);}\nif(posOn&&(PMV&4))for(int x=i;x<k;x++)dF-=pen(p[x],i+k-1-x)-pen(p[x],x);")
open(sys.argv[1],'w').write(s)
