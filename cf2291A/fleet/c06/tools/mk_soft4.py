#!/usr/bin/env python3
"""mk_soft4.py SRC OUT [cpu]: hybrid soft phase on top of mk_soft2.
Env SOFT=1 enables; SP = percent of soft-phase iterations that use the exact soft move (default 15), the rest are r2's
own fast hard moves. The violation amount is recounted exactly every 256 iterations (hard moves can lengthen existing
inversions, so the running total is only exact between recounts). No records, no harvest while the soft phase runs.
At el >= SE every iteration is a soft move until the recount reads 0, then hard mode (fallback to the feasible record
after SE+SX)."""
import sys, subprocess, os
here = os.path.dirname(os.path.abspath(__file__))
tmp = sys.argv[2] + '.s2.cpp'
subprocess.run([sys.executable, os.path.join(here, 'mk_soft2.py'), sys.argv[1], tmp] + sys.argv[3:], check=True)
src = open(tmp).read(); os.remove(tmp)
def rep(a, b, cnt=1):
    global src
    assert src.count(a) == cnt, (a[:70], src.count(a))
    src = src.replace(a, b)
rep("const int sR=(int)knS(\"SR\",64),sL=(int)knS(\"SL\",4);double wP=base*sW0;",
    "const int sR=(int)knS(\"SR\",64),sL=(int)knS(\"SL\",4);double wP=base*sW0;const int sP=(int)knS(\"SP\",15);bool sOnly=false;")
# records and harvest only outside the soft phase
rep("#define CB if(curC<=B&&!vio){", "#define CB if(curC<=B&&!vio&&!softOnG){")
rep("static long long vio=0;", "static long long vio=0;static bool softOnG=false;")
rep("bool softOn=knS(\"SOFT\",0)>0;", "bool softOn=knS(\"SOFT\",0)>0;softOnG=softOn;")
rep("if(n>=200&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);",
    "if(n>=200&&!softOn&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);")
# el block: exact recount every check while soft; soft-only finishing after SE; switch when 0
rep("if(softOn){if(el<sE)wP=base*sW0*pow(sW1/sW0,el/sE);else{long long vc=vioCount();if(vc!=vio){if(getenv(\"STR\"))fprintf(stderr,\"SOFT vio mismatch %lld vs %lld\\n\",vio,vc);vio=vc;}"
    "if(!vio){softOn=false;rebuildAll();rebuildV();PF}",
    "if(softOn){vio=vioCount();if(el<sE)wP=base*sW0*pow(sW1/sW0,el/sE);else{sOnly=true;"
    "if(!vio){softOn=false;softOnG=false;rebuildAll();rebuildV();PF}")
rep("else if(el>sE+sX){if(haveBest)memcpy(p,bestP,sizeof(int)*(n+2));softOn=false;rebuildAll();vio=0;rebuildV();PF}else wP*=1.5;}",
    "else if(el>sE+sX){if(haveBest)memcpy(p,bestP,sizeof(int)*(n+2));softOn=false;softOnG=false;rebuildAll();vio=0;rebuildV();PF}else wP*=1.5;}")
rep("\nif(softOn&&!phase0){int len=min(lenSel,sL);", "\nif(softOn&&!phase0&&(sOnly||(int)rnk(100)<sP)){int len=min(lenSel,sL);")
open(sys.argv[2], "w").write(src)
