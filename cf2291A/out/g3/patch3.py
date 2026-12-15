s=open('sol_g3.cpp').read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a,s.count(a))
    s=s.replace(a,b)
i=s.index("static int sb[MAXN+1];for(int u=0;u<=n;u++)gn[u]=sb[u]=-1;")
j=s.index("glueOn=gMode!=0;EL0=gEL;")
body=s[i:j]
body2=body.replace("if(nPar>1){","if(o){").replace("parP[1-b]","o").replace("parF[0],nPar>1?parF[1]:0.","bestF,0.")
s=s[:i]+"mkGlue(nPar>1?parP[1-b]:nullptr);\n"+s[j:]
rep("if(getenv(\"GBM\"))","int gS=nPar?0:gGate?(int)param(\"GS\",0):0;double gE1=param(\"E1\",.25),gE2=param(\"E2\",.45);\nauto mkGlue=[&](const int*o){\n"+body2+"};\nif(getenv(\"GBM\"))")
rep("if(glueOn&&el>1.0-fU)","if(gS==1&&el>=gE1){memcpy(parP[1],p,sizeof(int)*(n+2));gS=2;}\nelse if(gS==2&&el>=gE2){gS=3;if(fast){mkGlue(parP[1]);glueOn=true;rebuildV();}}\nif(glueOn&&el>1.0-fU)")
open('sol_g3.cpp','w').write(s)
