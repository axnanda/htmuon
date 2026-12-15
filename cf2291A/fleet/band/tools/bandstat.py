#!/usr/bin/env python3
# bandstat.py INST ORDER... : per order: cost excess/B over Smith, |pos - Smith rank| stats, |rank jump| per edge,
# excess share by inversion distance (<=8, 9-32, 33-128, >128), S/edge, R/edge, points
import sys,numpy as np,math
sys.path.insert(0,'/home/user/htmuon/cf2291A/fleet/band/tools')
from inst import load,cost,score
d=load(sys.argv[1]); n=d['n']; O=d['O'].astype(np.float64); P=d['pin'].astype(np.float64); B=d['B']
smith=np.argsort((d['O']+1e-9)/d['pin'],kind='stable'); sr=np.empty(n,int); sr[smith]=np.arange(n)
cs=cost(d,list(smith))
for f in sys.argv[2:]:
    order=np.array([int(x)-1 for x in open(f).read().split()])
    pos=np.empty(n,int); pos[order]=np.arange(n)
    disp=np.abs(pos-sr); jump=np.abs(np.diff(sr[order]))
    Oa=O[order];Pa=P[order];M=np.outer(Oa,Pa);W=M-M.T;W=np.triu(W,1);W[W<0]=0
    u,v=np.nonzero(W);dist=v-u;w=W[u,v];tot=w.sum()
    sh=[w[(dist>=lo)&(dist<=hi)].sum()/max(tot,1e-300) for lo,hi in ((1,8),(9,32),(33,128),(129,n))]
    sc,G,E,C=score(d,list(order))
    print('%-22s pts %.3f exc/B %.4f |disp| mean %5.1f med %4.0f p90 %4.0f | jump mean %5.1f med %4.0f | exc share d<=8 %.2f 9-32 %.2f 33-128 %.2f >128 %.2f | S/e %.1f R/e %.3f'%(
        f.split('/')[-1][:22],sc,(C-cs)/B,disp.mean(),np.median(disp),np.percentile(disp,90),jump.mean(),np.median(jump),*sh,G/(n-1),E/(n-1)))
