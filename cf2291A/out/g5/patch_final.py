import sys
# builds sol_g5.cpp from sol_g3.cpp ; args: GBM_ns GBM_sp FU_sp
gn,gs,fs=sys.argv[1:4]
s=open('../../sol_g3.cpp').read()
def rep(a,b):
    global s
    assert s.count(a)==1,a
    s=s.replace(a,b)
rep('{double sS=0,sR=0;int cnt=0;for(int t=0;t<2000;t++){int a=rnk(n),b=rnk(n);if(a==b)continue;sS+=W[a*ST+b].s;sR+=W[a*ST+b].r;cnt++;}',
    'bool spS=false;\n{double sS=0,sR=0;int cnt=0,zS=0;for(int t=0;t<2000;t++){int a=rnk(n),b=rnk(n);if(a==b)continue;sS+=W[a*ST+b].s;sR+=W[a*ST+b].r;zS+=W[a*ST+b].s==0;cnt++;}\nspS=zS*2>cnt;')
rep('// soft backbone: edges that persist over a schedule window get a score bonus (loose instances only)',
    '// soft backbone: edges that persist over a schedule window get a score bonus (loose instances only);\n// sparse-synergy instances (most S zero) take a stronger bonus and keep it longer')
rep('double gRoll=param("GR",.1),gE1=param("E1",.25),gE2=param("E2",.35),fU=param("FU",.13);GB=param("GBM",.3)*base;',
    'double gRoll=param("GR",.1),gE1=param("E1",.05),gE2=param("E2",.15),fU=param("FU",spS?%s:.13);GB=param("GBM",spS?%s:%s)*base;'%(fs,gs,gn))
open('g5cand.cpp','w').write(s)
