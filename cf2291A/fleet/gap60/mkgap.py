#!/usr/bin/env python3
# mkgap.py: sol_gap60.cpp = sol_merge.cpp + thermal candidate set (loose family only, gate looseF):
# sample the current path's edges every 0.5% of the schedule during el 0.05..0.35; from 0.35 to 0.87 every edge seen in >= 5% of
# the samples gets a bonus 0.2*base*frequency in the annealer's value matrix V/VT (heat-bath moves), like the persistence bonus.
import sys
s=open('sol_merge.cpp').read()
def rep(old,new,cnt=1):
    global s
    k=s.count(old); assert k==cnt,(old,k); s=s.replace(old,new)
rep("bool glueOn=false;float GB=0;","bool glueOn=false;float GB=0;static unsigned short thC[MAXN*MAXN];int thN=0,thL=-1;bool thOn=false;double thB=0;")
rep("GB=.3*base;","GB=.3*base;thB=.2*base;")
rep("if(glueOn)for(int u=0;u<n;u++)if(gn[u]>=0){float b=GB*gw[u];V[lab[u]*ST+lab[gn[u]]]+=b;VT[lab[gn[u]]*ST+lab[u]]+=b;}",
    "if(glueOn)for(int u=0;u<n;u++)if(gn[u]>=0){float b=GB*gw[u];V[lab[u]*ST+lab[gn[u]]]+=b;VT[lab[gn[u]]*ST+lab[u]]+=b;}\nif(thOn)for(int u=0;u<n;u++)for(int v=0;v<n;v++){unsigned c=thC[u*MAXN+v];if(c&&c*20>=(unsigned)thN){float b=(float)(thB*c/thN);V[lab[u]*ST+lab[v]]+=b;VT[lab[v]*ST+lab[u]]+=b;}}")
rep("+(glueOn?(double)GB:0.0))*1.001f","+(glueOn?(double)GB:0.0)+(thOn?thB:0.0))*1.001f")
rep("if(glueOn&&el>1.0-fU){glueOn=false;rebuildV();}",
    "if(glueOn&&el>1.0-fU){glueOn=false;rebuildV();}\nif(looseF){if(el>=.05&&el<.35&&(int)(el*200)!=thL){thL=(int)(el*200);thN++;for(int x=1;x<n;x++)thC[p[x]*MAXN+p[x+1]]++;}if(!thOn&&el>=.35&&el<.87&&thN){thOn=true;rebuildV();}if(thOn&&el>=.87){thOn=false;rebuildV();}}")
s=s.replace("// sol_merge:","// sol_gap60 = sol_merge + thermal candidate set (loose family). sol_merge:",1)
open('sol_gap60.cpp','w').write(s)
print(len(s.encode()),'bytes')
