#!/usr/bin/env python3
"""mk_ab_all.py OUT : A/B source with the whole loop duplicated (abinst2) where arm 'new' = all delivered spp steps.
In-loop steps use NEWV (compile-time), harvest/rebuildV use the runtime arm flag abArm (function level)."""
import re, subprocess, sys
S = '/tmp/claude-0/s/624953554141/scratchpad'; ST = '/home/user/htmuon/cf2291A/fleet/spp/steps/'
s = open(S + '/ab2_null.cpp').read()
def rep(o, n, c=1):
    global s
    assert s.count(o) == c, (o[:70], s.count(o))
    s = s.replace(o, n)
def strs(f, names):
    src = open(ST + f).read(); d = {}
    for nm in names:
        m = re.search(r"\n" + nm + r" = '''(.*?)'''", src, re.S); d[nm] = m.group(1)
    return d
# S1
rep('int i,j,k;const double thr=T*logtab[thrI];', 'int i,j,k;double thrE=0;if constexpr(!NEWV){thrE=T*logtab[thrI];}const double thrLo=T*(double)logtab[0],thrHi=T*(double)logtab[65535];\n#define MREJ(d) (NEWV?((d)<thrLo||((d)<thrHi&&(d)<T*(double)logtab[thrI])):((d)<thrE))')
rep('if(dF<thr)continue;', 'if(MREJ(dF))continue;', 4)
rep('bool rej=dF<thr;', 'bool rej=MREJ(dF);')
open(S + '/ab_tmp1.cpp', 'w').write(s)
# S3 (apply the step, then add the base path under !abArm)
subprocess.run(['python3', ST + 's3_harvest.py', S + '/ab_tmp1.cpp', S + '/ab_tmp2.cpp'], check=True)
s = open(S + '/ab_tmp2.cpp').read()
rep('if(c>63){\nauto ts=', 'if(!abArm){\nauto ts=[&](unsigned m){int v=hA[n],k=0;while(v!=n&&k<n)hC[++k]=v,v=hA[v];double q;ll z;if(k==n&&v==n&&(hE++,evaluateOrder(hC,q,z))&&z<=B&&q>f)f=q,b=m;};\nif(c>8)for(int j=0;j<c;j++)tg(j),ts(j+1),tg(j);\nelse if(c){for(unsigned i=1;i<1u<<c;i++){tg(__builtin_ctz(i));unsigned m=i^i>>1;if(m+1<1u<<c)ts(m);}tg(c-1);}\n}else if(c>63){\nauto ts=')
# S4
d = strs('s4_rebuildv.py', ['old', 'new'])
rep(d['old'], 'if(!abArm){\n' + d['old'] + '\n}else{\n' + d['new'] + '\n}')
open(S + '/ab_tmp3.cpp', 'w').write(s)
# S5 is set-up only (applied to both arms)
subprocess.run(['python3', ST + 's5_nblists.py', S + '/ab_tmp3.cpp', S + '/ab_tmp4.cpp'], check=True)
s = open(S + '/ab_tmp4.cpp').read()
# S7 (NEWV forms)
s7 = open(S + '/ab2_s7.cpp').read()
base = open(S + '/ab2_null.cpp').read()
import difflib
# re-apply S7 edits by replaying the exact replacements used for ab2_s7.cpp
exec(open(S + '/s7_ab_edits.py').read())
# S8
rep('double tnow=now();', 'double tnow;if constexpr(NEWV){if((clkK++&3)==0){tnow=now();clkC=tnow;clkW=wallNow();}else tnow=clkC+(wallNow()-clkW);}else tnow=now();')
rep('ll iters=0,acc=0;', 'll iters=0,acc=0;unsigned clkK=0;double clkC=0,clkW=0;')
# S9
rep('''int la=j-i,lb=k-j;
{bool ok=true;for(int x=i;x<j;x++)if(sr[x]<lb){ok=false;break;}if(!ok)continue;''', '''int la=j-i,lb=k-j;
if constexpr(NEWV){__builtin_prefetch(W+p[i-1]*ST+p[j]);__builtin_prefetch(W+p[k-1]*ST+p[i]);__builtin_prefetch(W+p[j-1]*ST+p[k]);}
{bool ok=true;for(int x=i;x<j;x++)if(sr[x]<lb){ok=false;break;}if(!ok)continue;''')
rep('''if(sr[a]<d||sl[b]<d)continue;''', '''if constexpr(NEWV){__builtin_prefetch(W+p[a-1]*ST+y);__builtin_prefetch(W+y*ST+p[a+1]);__builtin_prefetch(W+p[b-1]*ST+x);__builtin_prefetch(W+x*ST+p[b+1]);}
if(sr[a]<d||sl[b]<d)continue;''')
rep('''int i=1+rnk(n-L+1),k=i+L;
bool ok=true;''', '''int i=1+rnk(n-L+1),k=i+L;
if constexpr(NEWV){for(int x=i;x<k-1;x++)__builtin_prefetch(W+p[x+1]*ST+p[x]);__builtin_prefetch(W+p[i-1]*ST+p[k-1]);__builtin_prefetch(W+p[i]*ST+p[k]);}
bool ok=true;''')
open(S + '/ab_tmp5.cpp', 'w').write(s)
# S10 (set-up only, both arms) and S11 (NEWV at the call sites)
subprocess.run(['python3', ST + 's10_assign.py', S + '/ab_tmp5.cpp', S + '/ab_tmp6.cpp'], check=True)
subprocess.run(['python3', ST + 's11_precb.py', S + '/ab_tmp6.cpp', S + '/ab_tmp7.cpp'], check=True)
s = open(S + '/ab_tmp7.cpp').read()
rep('const PB pb1=precB1(a);int succMin=pb1.sMin,predMax=pb1.pMax;','int succMin,predMax;if constexpr(NEWV){const PB pb1=precB1(a);succMin=pb1.sMin;predMax=pb1.pMax;}else{precBounds(a,1);succMin=precOut[0];predMax=precOut[1];}',2)
rep('const PB pbv=precBv(a,len);','PB pbv;if constexpr(NEWV)pbv=precBv(a,len);else{precBounds(a,len);pbv=PB{precOut[0],precOut[1],precOut[2],precOut[3],precOut[4],precOut[5],precOut[6]};}')
rep('const PB pbc=precBv(a,L);','PB pbc;if constexpr(NEWV)pbc=precBv(a,L);else{precBounds(a,L);pbc=PB{precOut[0],precOut[1],precOut[2],precOut[3],precOut[4],precOut[5],precOut[6]};}')
open(S + '/ab_tmp8.cpp', 'w').write(s)
subprocess.run(['python3', ST + 's12_precfilter.py', S + '/ab_tmp8.cpp', S + '/ab_tmp9.cpp'], check=True)
s = open(S + '/ab_tmp9.cpp').read()
rep('''for(int c=0;c<nR;c++){int y=p[cq[c]];if(!anyPredGt(y,a-1)){cq[w]=cq[c];cF[w]=cF[c];w++;}}
for(int c=nR;c<nc;c++){int y=p[cq[c]];if(!anySuccLt(y,a+1)){cq[w]=cq[c];cF[w]=cF[c];w++;}}''','''if constexpr(NEWV){for(int c=0;c<nR;c++){int y=p[cq[c]];if(!anyPredGt(y,a-1)){cq[w]=cq[c];cF[w]=cF[c];w++;}}
for(int c=nR;c<nc;c++){int y=p[cq[c]];if(!anySuccLt(y,a+1)){cq[w]=cq[c];cF[w]=cF[c];w++;}}}else{
for(int c=0;c<nR;c++){int y=p[cq[c]];bool ok=true;for(int s:pred[y])if(pos[s]>=a){ok=false;break;}if(ok){cq[w]=cq[c];cF[w]=cF[c];w++;}}
for(int c=nR;c<nc;c++){int y=p[cq[c]];bool ok=true;for(int s:succ[y])if(pos[s]<=a){ok=false;break;}if(ok){cq[w]=cq[c];cF[w]=cF[c];w++;}}}''')
rep('if(can&&nsk)can=!anyPredGt(m,h);','if(can&&nsk){if constexpr(NEWV)can=!anyPredGt(m,h);else{for(int s:pred[m])if(pos[s]>h){can=false;break;}}}')
rep('if(can&&nsk)can=!anySuccLt(m,h);','if(can&&nsk){if constexpr(NEWV)can=!anySuccLt(m,h);else{for(int s:succ[m])if(pos[s]<h){can=false;break;}}}')
open(sys.argv[1], 'w').write(s)
print('written', sys.argv[1])
