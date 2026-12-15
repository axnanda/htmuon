#!/usr/bin/env python3
# mkv4.py SRC DST : v3 + skip move with AVX2 prefix (SKAVX=1; default off). The part of each skip scan before the first
# immovable agent is a plain shift and is scanned with filtInsR/filtInsL; the scalar skip logic continues from the blocker.
import sys, subprocess
subprocess.run(['python3', 'mkv3.py', sys.argv[1], sys.argv[2]], check=True)
s = open(sys.argv[2]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a, s.count(a)); s = s.replace(a, b)
rep("int skCap=getenv(\"SKCAP\")?atoi(getenv(\"SKCAP\")):1<<20;", "int skCap=getenv(\"SKCAP\")?atoi(getenv(\"SKCAP\")):1<<20;const bool skAvx=getenv(\"SKAVX\")&&atoi(getenv(\"SKAVX\"))!=0;")
# right scan
rep("""int h=a,prevH=p[a-1],nsk=0;double Ls=0,Eq=(double)eV[a-1]+eV[a],jump=0,skO=0,skP=0,skE=0;
double bo=POd[a+1],bp=PPd[a+1];
for(int q=a+1;q<=qmax;q++){""",
"""int h=a,prevH=p[a-1],nsk=0;double Ls=0,Eq=(double)eV[a-1]+eV[a],jump=0,skO=0,skP=0,skE=0;
double bo=POd[a+1],bp=PPd[a+1];
int q0=a+1;
if(skAvx&&simd){int qb=a+1;while(qb<=qmax&&sl[qb]>=1)qb++;
if(qb-a>=10){double bV=(double)V[lab[p[a-1]]*ST+lab[p[a+1]]]-eV[a-1]-eV[a],kk=bo*px-bp*ox;
nc=filtInsR(a+1,qb-1,1,rowT,row,bV+kk,px,ox,overNow?1e300:slackB+kk,cut,nc);
memcpy(naR+a,p+a+1,sizeof(int)*(qb-1-a));h=qb-1;prevH=p[qb-1];Ls=(double)V[lab[p[a-1]]*ST+lab[p[a+1]]];Eq=(double)eV[a-1]+eV[a]+eV[qb-1];q0=qb;}}
for(int q=q0;q<=qmax;q++){""")
# left scan
rep("""int h=a,nextH=p[a+1],nsk=0;double Rs=0,Eq=(double)eV[a-1]+eV[a],jump=0,skO=0,skP=0,skE=0;
double bo=POd[a],bp=PPd[a];
for(int q=a-1;q>=qmin;q--){""",
"""int h=a,nextH=p[a+1],nsk=0;double Rs=0,Eq=(double)eV[a-1]+eV[a],jump=0,skO=0,skP=0,skE=0;
double bo=POd[a],bp=PPd[a];
int q0=a-1;
if(skAvx&&simd){int qb=a-1;while(qb>=qmin&&sr[qb]>=1)qb--;
if(a-qb>=10){double bV=(double)V[lab[p[a-1]]*ST+lab[p[a+1]]]-eV[a-1]-eV[a],kk=bo*px-bp*ox;int nc0=nc;
nc=filtInsL(a-2,qb,1,rowT,row,bV+kk,px,ox,overNow?1e300:slackB+kk,cut,nc);
for(int c=nc0;c<nc;c++)cq[c]++;
memcpy(naL+qb+2,p+qb+1,sizeof(int)*(a-qb-1));h=qb+1;nextH=p[qb+1];Rs=(double)V[lab[p[a-1]]*ST+lab[p[a+1]]];Eq=(double)eV[a-1]+eV[a]+eV[qb];q0=qb;}}
for(int q=q0;q>=qmin;q--){""")
open(sys.argv[2], 'w').write(s)
