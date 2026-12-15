s=open('sol_g3.cpp').read()
def rep(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a)); s=s.replace(a,b)
rep("static int gn[MAXN+1],snapP[MAXN+2];bool glueOn=false;float GB=0;",
    "static int gn[MAXN+1],cand[MAXN+1];static float gw[MAXN+1],ema[MAXN+1];bool glueOn=false;float GB=0;")
rep("V[lab[u]*ST+lab[gn[u]]]+=GB;VT[lab[gn[u]]*ST+lab[u]]+=GB;}",
    "float b=GB*gw[u];V[lab[u]*ST+lab[gn[u]]]+=b;VT[lab[gn[u]]*ST+lab[u]]+=b;}")
i=s.index("// soft backbone:");j=s.index("while(true){",i)
s=s[:i]+'''// soft backbone: each agent tracks one candidate successor and an exponential moving presence of that edge
// (sampled 200 times per run); edges with presence >= 0.4 get a graded bonus (up to 0.3*base) in the annealer's
// value matrix from 10% of the schedule on, refreshed every 5%, removed for the final 13%.
int gS=n>=200&&haveStart,lastEma=-1;
double gE2=.1,fU=.13;GB=.3*base;
for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}
'''+s[j:]
i=s.index("if(gS==1&&el>=gE1)");j=s.index("if(glueOn&&el>1.0-fU)",i)
s=s[:i]+'''if(gS&&(int)(el*200)!=lastEma){lastEma=(int)(el*200);
for(int x=1;x<n;x++){int u=p[x],v=p[x+1];if(cand[u]==v)ema[u]=ema[u]*.9f+.1f;else{ema[u]*=.9f;if(ema[u]<.3f){cand[u]=v;ema[u]=.1f;}}}
ema[p[n]]*=.9f;}
if(gS&&el>=gE2&&el<1.0-fU){
if(fast){
for(int u=0;u<n;u++){gn[u]=-1;if(cand[u]>=0&&ema[u]>=.4f){gn[u]=cand[u];gw[u]=(ema[u]-.4f)/.6f*.999f+.001f;}}
glueOn=true;rebuildV();gE2+=.05;
}else gS=0;
}
'''+s[j:]
open('sol_g4.cpp','w').write(s)
