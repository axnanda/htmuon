s=open('../../sol_g4.cpp').read()
def rep(a,b):
    global s
    assert s.count(a)==1,a
    s=s.replace(a,b)
rep("// value matrix from 10% of the schedule on, refreshed every 5%, removed for the final 13%.\nint gS=n>=200&&haveStart,lastEma=-1;",
"// value matrix from 10% of the schedule on, refreshed every 5%, removed for the final 13%.\n// For 100 <= n < 200 (several restarts) the memory is cleared at every restart.\nint gS=n>=100&&haveStart,lastEma=-1;")
rep("SA_START=tnow;SA_DUR=(TL-(SA_START-T_START))/runsLeft;if(SA_DUR<0.01)break;el=0;",
"SA_START=tnow;SA_DUR=(TL-(SA_START-T_START))/runsLeft;if(SA_DUR<0.01)break;el=0;\ngE2=.1;lastEma=-1;gS=n>=100;for(int u=0;u<=n;u++){cand[u]=-1;ema[u]=0;}\n")
open('../../sol_h2.cpp','w').write(s)
