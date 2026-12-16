#!/usr/bin/env python3
# mkrs.py SRC OUT : sol_merge_full.cpp (v3) + restart-study knobs (env-gated; unset = byte-identical):
#   RUNS=k (existing)  k independent anneals from the start order, time split evenly, global best kept
#   RSRESET=1          reset the persistence-bonus memory and schedule (gE2, ema, cand) at each restart
#                      (without it, runs 2..k get no bonus: gE2 stays past 0.87)
#   RSREC=1 RSX0=x     the last run starts from the best order so far and enters the schedule at fraction x
#                      (el runs from x to 1 in that run: controller target, bonus marks and quench follow)
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old); assert c == cnt, (old[:70], c); src = src.replace(old, new)
rep('double el=maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR;\n',
    'double el=maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR;if(rsOff>0)el=rsOff+(1-rsOff)*el;\n')
rep('memcpy(p,startP,sizeof(int)*(n+2));rebuildAll();invQG=1.0/(Qsum+curG+1e-6);\nfast=',
    'if(rsRec&&runsLeft==1&&haveBest){memcpy(p,bestP,sizeof(int)*(n+2));rsOff=rsX0;}else memcpy(p,startP,sizeof(int)*(n+2));rebuildAll();invQG=1.0/(Qsum+curG+1e-6);\n'
    'if(rsReset){gE2=rsOff>0.1?rsOff:0.1;lastEma=-1;for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}glueOn=false;}\nfast=')
rep('int gS=n>=200&&haveStart,lastEma=-1;',
    'int gS=n>=200&&haveStart,lastEma=-1;const bool rsReset=getenv("RSRESET")!=nullptr,rsRec=getenv("RSREC")!=nullptr;const double rsX0=getenv("RSX0")?atof(getenv("RSX0")):0.5;double rsOff=0;')
open(sys.argv[2], 'w').write(src)
