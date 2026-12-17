# summary.py INST... : per instance, long (2 seeds) vs short (4 seeds): gain decomposition, agreement, displacement, relinking
import subprocess,re,sys,statistics as st
D='/home/user/htmuon/cf2291A/fleet/lg2/'
def rl(i,a,b):
    out=subprocess.run([D+'rl',D+'inst/%s.txt'%i,D+a,D+b,'1'],capture_output=True,text=True).stdout
    g=re.search(r'gain% total (\S+) = S (\S+)  E (\S+)  cost (\S+)',out)
    ce=re.search(r'common directed edges \(incl. sentinels\) (\d+)',out)
    d=re.search(r'>20 (\d+)',out)
    return [float(x) for x in g.groups()],int(ce.group(1)),int(d.group(1))
def lis(i,a,b):
    out=subprocess.run([D+'lis',D+'inst/%s.txt'%i,D+a,D+b],capture_output=True,text=True).stdout
    m=re.search(r'LISPATH moves (\d+) .* min (\S+)% maxdrop (\S+)% dist>20 (\d+)',out)
    return int(m.group(1)),float(m.group(3)),int(m.group(4))
pts=lambda f:float(open(D+f).read().split('points:')[1].split()[0])
print("inst    long_pts       short_pts(mean,sd)     gain%  [S     E     cost]  edges LL/LS/SS  disp>20 LL/LS/SS  LIS moves/drop%/far")
for i in sys.argv[1:]:
    L=['long/%s_%d.out'%(i,s) for s in (501,502)];Sh=['short/%s_%d.out'%(i,s) for s in (1001,1002,1003,1004)]
    lp=[pts(x.replace('.out','.score')) for x in L];sp=[pts(x.replace('.out','.score')) for x in Sh]
    dec=[];ls_e=[];ls_d=[];lm=[]
    for a in Sh:
        for b in L:
            g,ce,d=rl(i,a,b);dec.append(g);ls_e.append(ce);ls_d.append(d)
    _,ll_e,ll_d=rl(i,L[0],L[1])
    ss=[rl(i,Sh[k],Sh[k+1]) for k in range(3)]
    for a in Sh[:2]:
        lm.append(lis(i,a,L[0]))
    m=lambda k:st.mean(x[k] for x in dec)
    print("%s  %.3f %.3f  %.3f (sd %.3f)  %+.3f [%+.3f %+.3f %+.3f]  %d/%d/%d   %d/%d/%d   %d/%.1f/%d"%(i,lp[0],lp[1],st.mean(sp),st.stdev(sp),m(0),m(1),m(2),m(3),
        ll_e,round(st.mean(ls_e)),round(st.mean(x[1] for x in ss)),ll_d,round(st.mean(ls_d)),round(st.mean(x[2] for x in ss)),
        round(st.mean(x[0] for x in lm)),st.mean(x[1] for x in lm),round(st.mean(x[2] for x in lm))))
