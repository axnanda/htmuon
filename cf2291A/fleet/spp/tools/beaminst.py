#!/usr/bin/env python3
# beaminst.py SRC OUT : print beam timing (annealer end, beam start/end, reserve, K and layer widths) to stderr
import sys
s = open(sys.argv[1]).read()
def rep(o, n, c=1):
    global s
    assert s.count(o) == c, (o[:60], s.count(o)); s = s.replace(o, n)
rep('struct BS{ull m;double v;int p;short l;};', 'static double bmT0,bmT1;static size_t bmMaxW,bmSumW;static double bmMaxK,bmMinK=1e18;static int bmCapped;\nstruct BS{ull m;double v;int p;short l;};')
rep('double t=now();if(cm.size()>99)cs=cs*.7+.3*(t-tS)/cm.size();tS=t;if(!bFx)K=min(3e4,max(1.,(tE-t)/(n-k)/cs));}',
    'double t=now();if(cm.size()>99)cs=cs*.7+.3*(t-tS)/cm.size();tS=t;bmMaxW=max(bmMaxW,cm.size());bmSumW+=cm.size();if(!bFx)K=min(3e4,max(1.,(tE-t)/(n-k)/cs));bmMaxK=max(bmMaxK,(double)K);bmMinK=min(bmMinK,(double)K);bmCapped+=K>=3e4;}')
rep('if(bG&&haveBest){if(!bSlots())', 'double lpEnd=now();if(bG&&haveBest){bmT0=now();if(!bSlots())')
rep('if(bSlots())bBeam(bestP,9000,T_START+TL+tBm-.06);}', 'if(bSlots())bBeam(bestP,9000,T_START+TL+tBm-.06);bmT1=now();fprintf(stderr,"BEAM n %d loopEnd %.3f beamStart %.3f beamEnd %.3f reserve %.3f used %.3f idle %.3f maxW %zu avgW %.0f K %.0f..%.0f capped %d\\n",n,lpEnd-T_START,bmT0-T_START,bmT1-T_START,tBm,bmT1-bmT0,(T_START+TL+tBm)-bmT1,bmMaxW,(double)bmSumW/n,bmMinK,bmMaxK,bmCapped);}')
open(sys.argv[2], 'w').write(s)
