#!/usr/bin/env python3
"""mksoftmix.py SRC DST (SRC = mksoftavx.py output): env SOFTMIX=1 runs the full r2 move mix while the penalty weight is 0
(no recording: curViol is poisoned), then rebuilds and recounts violations exactly when the ramp starts."""
import sys
s = open(sys.argv[1]).read()
def rep(old, new):
    global s
    assert s.count(old) == 1, old[:80]
    s = s.replace(old, new)
rep('int typ2=(int)rnk(100);if(softOn){if(!fast)continue;typ2=0;}', 'int typ2=(int)rnk(100);if(softOn&&(wPen>0||!SOFTMIX)){if(!fast)continue;typ2=0;}')
old = 'wPen=el<SE0?0.0:SW0*base*pow(SW1/SW0,min(1.0,(el-SE0)/(SE1-SE0)));'
rep(old, '{double w0_=wPen;' + old + 'if(SOFTMIX&&wPen==0)curViol=1LL<<40;if(SOFTMIX&&w0_==0&&wPen>0){rebuildAll();invQG=1.0/(Qsum+curG+1e-6);{rebuildV();PF}curViol=0;for(int x=1;x<=n;x++)curViol+=vioA(p[x],x);}}')
rep('const bool SOFTAVX=EV("SOFTAVX",1)>0;', 'const bool SOFTAVX=EV("SOFTAVX",1)>0;const bool SOFTMIX=EV("SOFTMIX",0)>0;')
open(sys.argv[2], 'w').write(s); print('ok', len(s))
