s=open('sol_g3.cpp').read()
def rep(a,b,cnt=1):
    global s
    assert s.count(a)==cnt,(a,s.count(a))
    s=s.replace(a,b)
rep("bool glueOn=false;const float GB=1.0f,GH=0.5f;","bool glueOn=false;float GB=1.0f;const float GH=0.5f;")
rep("if(nPar)SA_DUR*=fP;","if(nPar)SA_DUR*=fP;\nif(getenv(\"GBM\"))GB=atof(getenv(\"GBM\"))*base;int gW=param(\"GW\",0);")
rep("if(sb[p[x]]==p[x+1]){gn[p[x]]=p[x+1];ng++;}}","if(sb[p[x]]==p[x+1]){int u=p[x],v=p[x+1];if(gW&&(hi[u]-lo[u]+1<.7*n||hi[v]-lo[v]+1<.7*n)&&(gW==1||hi[u]-lo[u]<gW||hi[v]-lo[v]<gW))continue;gn[u]=v;ng++;}}")
rep("if(glueOn&&eV[a-1]+eV[a]>GH)continue;\nint x=p[a];\nint succMin=n+1,predMax=0;\nfor(int s:succ[x]){int ps=pos[s];if(ps<succMin)succMin=ps;}\nfor(int s:pred[x]){int ps=pos[s];if(ps>predMax)predMax=ps;}\ndouble ox=",
"if(glueOn&&eV[a-1]+eV[a]>GH)goto fastMv;\n{int x=p[a];\nint succMin=n+1,predMax=0;\nfor(int s:succ[x]){int ps=pos[s];if(ps<succMin)succMin=ps;}\nfor(int s:pred[x]){int ps=pos[s];if(ps>predMax)predMax=ps;}\ndouble ox=")
rep("continue;\n}\nif(fast&&typ2<pHB){","continue;}\n}\nfastMv:\nif(fast&&typ2<pHB){")
rep("int la=j-i,lb=k-j;\nif(glueOn&&eV[i-1]+eV[j-1]+eV[k-1]>GH)continue;","if(glueOn){while(eV[i-1]>GH)i--;while(eV[j-1]>GH)j--;while(eV[k-1]>GH)k++;if(i>=j)continue;}\nint la=j-i,lb=k-j;")
open('sol_g3.cpp','w').write(s)
