#!/usr/bin/env python3
"""mk_final.py SRC OUT [GBW] [cpu]: sol_final_r2 + c06 patch.
Detector (only when symC>0.3, i.e. only on symmetric S): top eigenvector of the double-centred S+S^T by 12 power
iterations (deterministic start, no RNG draw), split by sign; assortative two-community S (mean S within - between >
sd of S) -> scale the glue bonus GB by GBW (default 0.5). Nothing else changes; every other input is byte-identical."""
import sys
src = open(sys.argv[1]).read()
gbw = sys.argv[3] if len(sys.argv) > 3 else ".5"
def rep(a, b):
    global src
    assert src.count(a) == 1, (a[:60], src.count(a))
    src = src.replace(a, b)
if "cpu" in sys.argv[3:]:
    rep("wallSlack=3.75", "wallSlack=100")
DET = ("bool cW=0;if(!gpSym){vector<double>v(n),w(n);double g=0,M[2]={},C[2]={},q=0;"
       "for(int i=0;i<n;i++){v[i]=i*7919%13-6;for(int j=0;j<n;j++)g+=W[i*ST+j].s;}g/=n*(n-1.)/2;"
       "for(int t=0;t<12;t++){double a=0;for(double x:v)a+=x;for(int i=0;i<n;i++){double s=-g*a;for(int j=0;j<n;j++)s+=(W[i*ST+j].s+WT[i*ST+j].s)*v[j];w[i]=s;}v=w;}"
       "for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j){double s=W[i*ST+j].s;int k=v[i]>0==v[j]>0;M[k]+=s;C[k]++;q+=s*s;}"
       "double c=C[0]+C[1],m=(M[0]+M[1])/c;cW=M[1]/C[1]-M[0]/C[0]>sqrt(q/c-m*m);}")
rep("bool gpSym=symC<=0.3;", "bool gpSym=symC<=0.3;" + DET)
rep("if(sparseS)GB=(tl6?0.359994:0.45)*base;", "if(sparseS)GB=(tl6?0.359994:0.45)*base;if(cW)GB*=" + gbw + ";")
open(sys.argv[2], "w").write(src)
