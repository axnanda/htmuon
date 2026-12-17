#!/usr/bin/env python3
"""mk_trace.py SRC OUT: instrumented copy of the solver that prints (stderr) every 1/100 of el:
el T curG curE curC/B crossings(cur) crossings(best) bestF"""
import sys
src = open(sys.argv[1]).read()
def rep(a, b, cnt=1):
    global src
    assert src.count(a) == cnt, (a, src.count(a))
    src = src.replace(a, b)
# community labels after symC
rep("bool gpSym=symC<=0.3;",
    "bool gpSym=symC<=0.3;\n"
    "static int cmL[MAXN];{vector<double>v(n,1),w(n);for(int i=0;i<n;i++)v[i]=(i*7919%13)-6.0;"
    "vector<double>rm(n,0);double gm2=0;for(int i=0;i<n;i++){for(int j=0;j<n;j++)if(j!=i)rm[i]+=W[i*ST+j].s+W[j*ST+i].s;rm[i]/=n;gm2+=rm[i]/n;}"
    "for(int it=0;it<60;it++){double vs=0,rv=0;for(int i=0;i<n;i++)vs+=v[i],rv+=rm[i]*v[i];for(int i=0;i<n;i++){double s=0;for(int j=0;j<n;j++)if(j!=i)s+=(W[i*ST+j].s+W[j*ST+i].s)*v[j];"
    "w[i]=s-rm[i]*vs-rv+gm2*vs;}double nn=0;for(int i=0;i<n;i++)nn+=w[i]*w[i];nn=sqrt(nn)+1e-30;for(int i=0;i<n;i++)v[i]=w[i]/nn;}"
    "for(int i=0;i<n;i++)cmL[i]=v[i]>0;}\n"
    "auto crs=[&](const int*P){int c=0;for(int x=1;x<n;x++)c+=cmL[P[x]]!=cmL[P[x+1]];return c;};int trL=-1;")
rep("if(n>=200&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);",
    "if(n>=200&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);\n"
    "if((int)(el*100)!=trL){trL=(int)(el*100);fprintf(stderr,\"TR %.3f %.3e %.1f %.2f %.5f %d %d %.6f %lld\\n\",el,T,curG,curE,(double)curC/B,crs(p),haveBest?crs(bestP):-1,bestF,iters);}")
open(sys.argv[2], "w").write(src)
