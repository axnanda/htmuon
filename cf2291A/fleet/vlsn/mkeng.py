#!/usr/bin/env python3
# builds vlsn_eng.cpp = sol_final_full.cpp + VLSN module + hooks (VMODE 0 baseline, 1 annealer then VLSN, 2 VLSN from startup)
import sys
src=open('sol_final_full.cpp').read()
mod=open('vlsn_mod.inc').read()
def rep(a,b,cnt=1):
    global src
    assert src.count(a)==cnt,(a,src.count(a))
    src=src.replace(a,b)
src=src.replace('static double wallSlack=3.75;','static double wallSlack=100.0;')
rep('int main(int argc,char**argv){',mod+'\nint main(int argc,char**argv){')
rep('double TL=4.75;if(getenv("TL"))TL=atof(getenv("TL"));',
    'double TL=4.75;if(getenv("TL"))TL=atof(getenv("TL"));const double TLtot=TL;const int vmode=getenv("VMODE")?atoi(getenv("VMODE")):0;if(vmode==1)TL=TLtot*(getenv("VFRAC")?atof(getenv("VFRAC")):0.8);')
rep('for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}\nwhile(true){',
    'for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}\n'
    'if(vmode==2&&curC<=B){VL::run(p,now(),T_START+TLtot,base,verbose);memcpy(bestP,p,sizeof(int)*(n+2));haveBest=true;\n'
    'string out;for(int x=1;x<=n;x++){out+=to_string(bestP[x]+1);out+=x==n?\'\\n\':\' \';}fwrite(out.data(),1,out.size(),stdout);return 0;}\n'
    'while(true){')
rep('if(verbose){double g=curG,e=curE;ll c=curC;rebuildAll();',
    'if(vmode==1&&haveBest){if(verbose)fprintf(stderr,"annealer end %.3f best=%.6f\\n",now()-T_START,bestF);VL::run(bestP,now(),T_START+TLtot+(getenv("VEXTRA")?atof(getenv("VEXTRA")):0.0),base,verbose);}\n'
    'if(verbose){double g=curG,e=curE;ll c=curC;rebuildAll();')
rep('if(verbose&&(int)(el*20)!=dbgLast){dbgLast=(int)(el*20);',
    'if(vmode==3&&!phase0&&el<vEnd&&(int)(el*vNB)!=vLast){vLast=(int)(el*vNB);\n'
    'VL::slice(p,T*vTm,invB,Bw,now()+vSl*SA_DUR/vNB);\n'
    'rebuildAll();invQG=1.0/(Qsum+curG+1e-6);rebuildV();for(int x=0;x<=n+1;x++){POd[x]=(double)PO[x];PPd[x]=(double)PP[x];POf[x]=(float)PO[x];PPf[x]=(float)PP[x];}consider();}\n'
    'if(verbose&&(int)(el*20)!=dbgLast){dbgLast=(int)(el*20);')
rep('for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}\n',
    'for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}\nint vNB=getenv("VNB")?atoi(getenv("VNB")):50,vLast=-1;double vSl=getenv("VSL")?atof(getenv("VSL")):0.1,vEnd=getenv("VEND")?atof(getenv("VEND")):0.97,vTm=getenv("VTM")?atof(getenv("VTM")):1.0;\n')
rep('if(verbose)fprintf(stderr,"rebuilds=%lld\\n",nRebuild);','if(verbose)fprintf(stderr,"rebuilds=%lld vlsnT=%.3f sweeps=%lld evals=%lld accNb=%lld accMoves=%lld rejB=%lld\\n",nRebuild,VL::tEng,VL::nSweep,VL::nEval,VL::nAccNb,VL::nAccMoves,VL::nRejBudget);')
open('vlsn_eng.cpp','w').write(src)
print(len(src))
