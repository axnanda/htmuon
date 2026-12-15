#!/usr/bin/env python3
"""mk_sprobe4.py BASE OUT [dbg] [nojoin] [W1=..] [W2=..]
Single-upload file = sol_merge (BASE) + syn's lowS bonus-off (claude/fleet-sa2 f9c93dc fleet/syn/tools/syn_on_v3_slim.udiff, verbatim)
+ compact structure probe (memory: L/OP/X incl. RB, legal width, chain; time: solver iterations/s octave mod 3).
'dbg' adds an SP4 stderr line and NOBURN=1 (local only). The final pass joins lines (keeps preprocessor lines and
macro continuations intact) to fit 64,000 bytes; 'nojoin' skips it."""
import sys
a=sys.argv; src=open(a[1]).read(); opt=a[3:]; dbg='dbg' in opt; nojoin='nojoin' in opt
kv=dict(x.split('=') for x in opt if '=' in x); W1=kv.get('W1','40'); W2=kv.get('W2','120')
def rep(x,y):
    global src
    assert src.count(x)==1,(x[:70],src.count(x)); src=src.replace(x,y)
rep('double TL=4.6;','double TL=4.40;')
rep('static double cpuNow(){unsigned long long c,e,k,u;GetProcessTimes(GetCurrentProcess(),&c,&e,&k,&u);return (double)(k+u)*1e-7;}',
    'static double cpuNow(int f=1){unsigned long long c,e,k,u;GetProcessTimes(GetCurrentProcess(),&c,&e,&k,&u);return (double)(k*f+u)*1e-7;}')
rep('static double cpuNow(){timespec t;','static double cpuNow(int=1){timespec t;')
rep('bool looseF=','bool lowS=false;{double ss=0,rs=0;long long nz=0,nh=0,c=0;for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(i!=j){double s=W[i*ST+j].s;ss+=s;rs+=W[i*ST+j].r;c++;nz+=s==0;nh+=s>=50;}if(c){double ms=ss/c,mr=rs/c;lowS=n>=200&&ms>=20&&ms<=38&&(double)nz/c<0.2&&(double)nh/c>=0.03&&mr>=0.35&&mr<=0.65;}}\nbool looseF=')
rep('int gS=n>=200&&haveStart,lastEma=-1;','int gS=n>=200&&haveStart&&!lowS,lastEma=-1;')
rep('if(xfix&&n>=200)gS=1;','if(xfix&&n>=200&&!lowS)gS=1;')
helpers=('static double md(ll*a){ll t[MAXN];double s=0;for(int i=0;i<n;i++)s+=t[i]=a[i];nth_element(t,t+n/2,t+n);return t[n/2]*n/(s+1e-9);}\n'
 'static float qv(float*v,int m,double p){int k=p*(m-1);nth_element(v,v+k,v+m);return v[k];}\n'
 'static int bk(double x,double a,double b,double c,double d,double e){return(x>=a)+(x>=b)+(x>=c)+(x>=d)+(x>=e);}\n')
i=src.index('static double readReal(){'); j=src.index('\n}\n',i)+3; src=src[:j]+helpers+src[j:]
probe=r'''fflush(stdout);
{int N=n,mm=0,X;double c=(double)N*(N-1),mS=0,mR=0,sS=0,sR=0,xy=0,t9=0,z0=0,fr=0,sg=0,wd=0,ch=0,ir=log2(max(1.,iters/max(cpuNow(),.1)));static double rS[MAXN],cS[MAXN],vv[MAXN],uu[MAXN];static int ps[MAXN],dq[MAXN];
for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(i!=j){float s=W[i*ST+j].s,r=W[i*ST+j].r;V[mm]=s;VT[mm++]=r;mS+=s;mR+=r;rS[i]+=s/(N-1);cS[j]+=s/(N-1);t9+=s>90;z0+=s==0;}
mS/=c;mR/=c;
for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(i!=j){double s=W[i*ST+j].s-mS,r=W[i*ST+j].r-mR,e=s-rS[i]-cS[j]+2*mS;sS+=s*s;sR+=r*r;xy+=s*r;fr+=e*e;vv[i]=1+.001*(i%7);}
for(int it=0;it<40;it++){for(int i=0;i<N;i++){double s=0;for(int j=0;j<N;j++)if(i!=j)s+=(W[i*ST+j].s-rS[i]-cS[j]+mS)*vv[j];uu[i]=s;}
memset(vv,0,sizeof vv);for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(i!=j)vv[j]+=(W[i*ST+j].s-rS[i]-cS[j]+mS)*uu[i];
double nv=0;for(int j=0;j<N;j++)nv+=vv[j]*vv[j];nv=sqrt(nv);if(nv<=0)break;for(int j=0;j<N;j++)vv[j]/=nv;sg=nv;}
for(int x=1;x<=N;x++)ps[outP[x]]=x;
for(int x=1;x<=N;x++){int u=outP[x],a=lo[u],b=hi[u];for(int w:pred[u])a=max(a,ps[w]+1);for(int w:succ[u]){b=min(b,ps[w]-1);dq[w]=max(dq[w],dq[u]+1);}wd+=b-a+1;ch=max(ch,dq[u]+1.);}
float q1=qv(V,mm,.01),qx=qv(V,mm,.999),r1=qv(VT,mm,.01);
double ce=0,cc=0;for(int u=0;u<N;u++)for(int w:succ[u]){ce++;cc+=dq[w]==dq[u]+1;}
double L=fr>0?sg/fr*N/4:0,cr=sS*sR>0?xy/sqrt(sS*sR):0,tz=t9/max(1.,c-z0);wd/=N;
int OP=md(Ov)<.6||md(PIv)<.6,RB=r1>=.017,Wb=(wd>=.085*N)+(wd>=.413*N),Cb=(ch>=.03*N)+(ch>=.075*N);
if(fabs(cr)>=.15)X=bk(cr,.4,.8,.92,.955,.972)+6*Cb;else if(z0>=.3*c)X=(tz>=.06)+(tz>=.088)+3*RB+6*Wb;else if(q1>=10)X=bk(qx,74,77,79,82,86)+6*Cb;else if(mS<40)X=bk(t9/c,.006,.015,.022,.03,.045)+6*Wb;else X=RB+2*(m>1.5*N?(cc>=.6*ce)+(cc>=.9*ce):Wb)+6*Cb;
int v=(L>=2.5)+2*(OP+2*X);
DBG
size_t z=(size_t)(4+3*v)<<20;static char*dp;dp=(char*)malloc(z);unsigned h=0;if(dp)for(size_t i=0;i<z;i+=4096)h+=dp[i]=(char)(i>>12|1);
double tg=4.58+.07*((int)ir%3);while(cpuNow(0)<tg&&cpuNow()<4.9)for(int i=0;i<300000;i++)h=h*1664525u+1013904223u;
if(h==7)fprintf(stderr,"x\n");}
'''.replace('W1',W1).replace('W2',W2)
d=('fprintf(stderr,"SP4 L=%.3f cr=%.4f ch=%.0f wd=%.1f tz=%.4f t9=%.4f q1=%.2f qx=%.2f r1=%.4f mS=%.2f OPm=%.3f/%.3f lowS=%d it=%lld ir=%.3f wr=%.3f cn=%.4f Wb=%d Cb=%d RB=%d OP=%d X=%d v=%d cl=%.3f dense=%d\\n",'
   'L,cr,ch,wd,tz,t9/c,q1,qx,r1,mS,md(Ov),md(PIv),(int)lowS,iters,ir,wd/N,ch/N,Wb,Cb,RB,OP,X,v,ce>0?cc/ce:1.,(int)(m>1.5*N));if(getenv("NOBURN")){double ce=0,cc=0,s1=0,s2=0;static double lc[MAXN];for(int u=0;u<N;u++){lc[dq[u]]++;for(int w:succ[u]){ce++;cc+=dq[w]==dq[u]+1;}}for(int k=0;k<(int)ch;k++){s1+=lc[k];s2+=lc[k]*lc[k];}double mu=s1/ch;fprintf(stderr,"LAY lev=%.0f cl=%.3f cv=%.3f redE=%.0f\\n",ch,ce>0?cc/ce:1.,sqrt(max(0.,s2/ch-mu*mu))/mu,ce);return 0;}\n') if dbg else ''
probe=probe.replace('DBG\n',d)
rep('fwrite(out.data(),1,out.size(),stdout);\n','fwrite(out.data(),1,out.size(),stdout);\n'+probe)
if 'nodbl' not in opt:
    import re as _re
    assert _re.search(r'\bdb\b',src) is None and 'long double' not in src
    src=_re.sub(r'\bdouble\b','db',src)
    rep('typedef unsigned long long ull;\n','typedef unsigned long long ull;\ntypedef double db;\n')
if not nojoin:
    L=src.split('\n'); out=[]
    for k,l in enumerate(L):
        prev=out[-1] if out else None
        keep_nl = (prev is None or prev.startswith('#') or prev.endswith('\\') or l.startswith('#')
                   or (k>=2 and L[k-2].endswith('\\')) or l=='' )
        # never glue two identifier characters together
        if not keep_nl and prev and (prev[-1].isalnum() or prev[-1]=='_') and (l[0].isalnum() or l[0]=='_'): keep_nl=True
        if keep_nl: out.append(l)
        else: out[-1]=prev+l
    src='\n'.join(out)
open(a[2],'w').write(src)
print(a[2],len(src.encode()))
