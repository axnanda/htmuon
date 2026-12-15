#!/usr/bin/env python3
# mkdbg.py IN OUT : test-only build that checks spd's extra state every 1024 iterations (and at the end) and reports mismatches
import sys
s = open(sys.argv[1]).read()
chk = r'''{dbN++;int bad=0;
for(int x=0;x<=n+1;x++){if(POd[x]!=(double)PO[x]||PPd[x]!=(double)PP[x]||POf[x]!=(float)PO[x]||PPf[x]!=(float)PP[x])bad++;}
for(int x=1;x<=n;x++){if(pos[p[x]]!=x)bad++;if(sl[x]!=x-lo[p[x]]||sr[x]!=hi[p[x]]-x)bad++;if(pl[x]!=lab[p[x]])bad++;}
for(int v=0;v<n;v++)for(int k=refOff[v];k<refOff[v+1];k++)if(PPs[refIdx[k]]!=(short)pos[v])bad++;
{ll c=0,t=L0;for(int x=1;x<=n;x++){c+=PIv[p[x]]*t+POUTv[p[x]]*Ov[p[x]];t+=Ov[p[x]];}if(c!=curC)bad++;}
if(bad)dbBad++;if(dbFinal)fprintf(stderr,"SEAMCHECK checks=%lld bad=%lld\n",dbN,dbBad);}'''
anchor = 'if((iters&255)==0){\ndouble tnow=now();'
assert s.count(anchor) == 1
s = s.replace(anchor, 'if((iters&1023)==0){bool dbFinal=false;' + chk + '}\n' + anchor)
end = 'int*outP=haveBest?bestP:minCP;'
assert s.count(end) == 1
s = s.replace(end, '{bool dbFinal=true;' + chk + '}\n' + end)
gl = 'int main(int argc,char**argv){'
assert s.count(gl) == 1
s = s.replace(gl, 'static long long dbN=0,dbBad=0;\n' + gl)
open(sys.argv[2], 'w').write(s)
