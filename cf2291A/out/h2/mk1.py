import sys
s=open('../../sol_g4.cpp').read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a,s.count(a))
    s=s.replace(a,b)
# state
rep("bool glueOn=false;float GB=0;","bool glueOn=false;float GB=0;static int an[MAXN+2];static double ab[MAXN+2];int GX=param0(\"GX\",0);")
rep("double TL=4.6;","auto param0=[](const char*key,double val){return getenv(key)?atof(getenv(key)):val;};\ndouble TL=4.6;")
rep("if(glueOn)for(int u=0;u<n;u++)if(gn[u]>=0){float b=GB*gw[u];V[lab[u]*ST+lab[gn[u]]]+=b;VT[lab[gn[u]]*ST+lab[u]]+=b;}",
"for(int u=0;u<=n;u++)an[u]=-1;\nif(glueOn)for(int u=0;u<n;u++)if(gn[u]>=0){float b=GB*gw[u];V[lab[u]*ST+lab[gn[u]]]+=b;VT[lab[gn[u]]*ST+lab[u]]+=b;if(GX){an[u]=gn[u];ab[u]=b;}}")
rep("int gS=n>=200&&haveStart,lastEma=-1;\ndouble gE2=.1,fU=.13;GB=.3*base;",
"int GN=param(\"GN\",200),GRST=param(\"GRST\",0),GP0=param(\"GP0\",0),GNS=param(\"GNS\",200);double GE0=param(\"GE2\",.1),GST=param(\"GST\",.05),GTH=param(\"GTH\",.4),GRT=param(\"GRT\",.15),GDK=param(\"GDK\",.9);\nint gS=n>=GN&&haveStart,lastEma=-1;\ndouble gE2=GE0,fU=param(\"GFU\",.13);GB=param(\"GBM\",.3)*base;\nauto gb=[&](int u,int v)->double{return an[u]==v?ab[u]:0.0;};")
rep("memcpy(startP,p,sizeof(int)*(n+2));haveStart=true;SA_DUR/=runsLeft;lastReb=0;",
    "memcpy(startP,p,sizeof(int)*(n+2));haveStart=true;SA_DUR/=runsLeft;lastReb=0;if(GP0)gS=n>=GN;")
rep("SA_START=tnow;SA_DUR=(TL-(SA_START-T_START))/runsLeft;if(SA_DUR<0.01)break;el=0;",
    "SA_START=tnow;SA_DUR=(TL-(SA_START-T_START))/runsLeft;if(SA_DUR<0.01)break;el=0;if(GRST){gE2=GE0;lastEma=-1;gS=n>=GN;if(GRST==1)for(int u=0;u<=n;u++){cand[u]=-1;ema[u]=0;}}")
rep("if(gS&&(int)(el*200)!=lastEma){lastEma=(int)(el*200);\nfor(int x=1;x<n;x++){int u=p[x],v=p[x+1];if(cand[u]==v)ema[u]=ema[u]*.9f+.1f;else{ema[u]*=.9f;if(ema[u]<.15f){cand[u]=v;ema[u]=.1f;}}}\nema[p[n]]*=.9f;}",
"if(gS&&(int)(el*GNS)!=lastEma){lastEma=(int)(el*GNS);float dk=GDK,ad=1-dk,rt=GRT;\nfor(int x=1;x<n;x++){int u=p[x],v=p[x+1];if(cand[u]==v)ema[u]=ema[u]*dk+ad;else{ema[u]*=dk;if(ema[u]<rt){cand[u]=v;ema[u]=ad;}}}\nema[p[n]]*=dk;}")
rep("for(int u=0;u<n;u++){gn[u]=-1;if(cand[u]>=0&&ema[u]>=.4f){gn[u]=cand[u];gw[u]=(ema[u]-.4f)/.6f*.999f+.001f;}}\nglueOn=true;rebuildV();gE2+=.05;",
"{float th=GTH;int cg=0;for(int u=0;u<n;u++){gn[u]=-1;if(cand[u]>=0&&ema[u]>=th){gn[u]=cand[u];gw[u]=(ema[u]-th)/(1-th)*.999f+.001f;cg++;}}if(verbose)fprintf(stderr,\"glue el=%.3f marked=%d\\n\",el,cg);}\nglueOn=true;rebuildV();gE2+=GST;")
# exact moves
# block exchange
rep("double xg=dG*invQG;\ndouble dF=gm*(lg(xg)-0.002*dE)-(double)dC*invB;\nll nC=curC+dC;\nif(hard){if(nC>Bw&&curC<=Bw)continue;}else if(nC>B||curC>B)dF-=penOf(nC)-penOf(curC);\nif(dF<thr)continue;\nacc++;\nmemcpy(tmpS",
"double xg=dG*invQG;\ndouble dF=gm*(lg(xg)-0.002*dE)-(double)dC*invB;\nif(GX)dF+=gb(p[i-1],p[j])+gb(p[k-1],p[i])+gb(p[j-1],p[k])-gb(p[i-1],p[i])-gb(p[j-1],p[j])-gb(p[k-1],p[k]);\nll nC=curC+dC;\nif(hard){if(nC>Bw&&curC<=Bw)continue;}else if(nC>B||curC>B)dF-=penOf(nC)-penOf(curC);\nif(dF<thr)continue;\nacc++;\nmemcpy(tmpS")
# 3-cycle
rep("double dG=0,dE=0;for(int t=0;t<ns;t++){dG-=eS[slots[t]];dE-=eR[slots[t]];}\np[a]=na;p[b]=nb;p[c]=nc2;\nSR nw[6];for(int t=0;t<ns;t++){nw[t]=W[p[slots[t]]*ST+p[slots[t]+1]];dG+=nw[t].s;dE+=nw[t].r;}\ndouble xg=dG*invQG;\ndouble dF=gm*(lg(xg)-0.002*dE)-(double)dC*invB;",
"double dG=0,dE=0,dB=0;for(int t=0;t<ns;t++){dG-=eS[slots[t]];dE-=eR[slots[t]];if(GX)dB-=gb(p[slots[t]],p[slots[t]+1]);}\np[a]=na;p[b]=nb;p[c]=nc2;\nSR nw[6];for(int t=0;t<ns;t++){nw[t]=W[p[slots[t]]*ST+p[slots[t]+1]];dG+=nw[t].s;dE+=nw[t].r;if(GX)dB+=gb(p[slots[t]],p[slots[t]+1]);}\ndouble xg=dG*invQG;\ndouble dF=gm*(lg(xg)-0.002*dE)-(double)dC*invB+dB;")
# swap
rep("double xg=dG*invQG;\ndouble dF=gm*(lg(xg)-0.002*dE)-(double)dC*invB;\nll nC=curC+dC;\nif(hard){if(nC>Bw&&curC<=Bw)continue;}else if(nC>B||curC>B)dF-=penOf(nC)-penOf(curC);\nif(dF<thr)continue;\nacc++;\np[a]=y;p[b]=x;",
"double xg=dG*invQG;\ndouble dF=gm*(lg(xg)-0.002*dE)-(double)dC*invB;\nif(GX)dF+=gb(p[a-1],y)+gb(y,p[a+1])+gb(p[b-1],x)+gb(x,p[b+1])-gb(p[a-1],x)-gb(x,p[a+1])-gb(p[b-1],y)-gb(y,p[b+1]);\nll nC=curC+dC;\nif(hard){if(nC>Bw&&curC<=Bw)continue;}else if(nC>B||curC>B)dF-=penOf(nC)-penOf(curC);\nif(dF<thr)continue;\nacc++;\np[a]=y;p[b]=x;")
# reversal
rep("dG+=(double)w1.s+w2.s-eS[i-1]-eS[k-1];dE+=(double)w1.r+w2.r-eR[i-1]-eR[k-1];\ndouble xg=dG*invQG;\ndouble dF=gm*(lg(xg)-0.002*dE)-(double)dC*invB;",
"dG+=(double)w1.s+w2.s-eS[i-1]-eS[k-1];dE+=(double)w1.r+w2.r-eR[i-1]-eR[k-1];\ndouble xg=dG*invQG;\ndouble dF=gm*(lg(xg)-0.002*dE)-(double)dC*invB;\nif(GX){for(int x=i;x<k-1;x++)dF+=gb(p[x+1],p[x])-gb(p[x],p[x+1]);dF+=gb(p[i-1],p[k-1])+gb(p[i],p[k])-gb(p[i-1],p[i])-gb(p[k-1],p[k]);}")
open(sys.argv[1],'w').write(s)
