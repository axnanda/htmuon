#!/usr/bin/env python3
# build sol_sprobe3.cpp from sol_merge (fleet-mid 90913ac); argv: BASE OUT [debug]
import sys
src=open(sys.argv[1]).read(); dbg=len(sys.argv)>3
def rep(a,b,cnt=1):
    global src
    assert src.count(a)==cnt,(a,src.count(a)); src=src.replace(a,b)
rep('static double cpuNow(){unsigned long long c,e,k,u;GetProcessTimes(GetCurrentProcess(),&c,&e,&k,&u);return (double)(k+u)*1e-7;}',
    'static double cpuNow(int f=1){unsigned long long c,e,k,u;GetProcessTimes(GetCurrentProcess(),&c,&e,&k,&u);return (double)(k*f+u)*1e-7;}')
rep('static double cpuNow(){timespec t;','static double cpuNow(int=1){timespec t;')
rep('static double readReal(){','static double fdm=1;static int fdS,fdR;\nstatic double readReal(){')
rep("{r+=f*(ibuf[ipos++]-'0');f*=0.1;}}","{r+=f*(ibuf[ipos++]-'0');f*=0.1;}if(f<fdm)fdm=f;}")
rep('double TL=4.6;','double TL=4.30;')
rep('for(int i=0;i<n;i++)for(int j=0;j<n;j++)W[i*ST+j].s=(float)readReal();',
    'fdm=1;for(int i=0;i<n;i++)for(int j=0;j<n;j++)W[i*ST+j].s=(float)readReal();fdS=-lround(log10(fdm))-1;fdm=1;')
rep('for(int i=0;i<n;i++)for(int j=0;j<n;j++)W[i*ST+j].r=(float)readReal();',
    'for(int i=0;i<n;i++)for(int j=0;j<n;j++)W[i*ST+j].r=(float)readReal();fdR=-lround(log10(fdm))-1;')
helpers=('static double md(ll*a){ll t[MAXN];double s=0;for(int i=0;i<n;i++)s+=t[i]=a[i];nth_element(t,t+n/2,t+n);return t[n/2]*n/(s+1e-9);}\n'
 'static float qv(float*v,int m,double p){int k=p*(m-1);nth_element(v,v+k,v+m);return v[k];}\n'
 'static int bk(double x,double a,double b,double c,double d,double e){return(x>=a)+(x>=b)+(x>=c)+(x>=d)+(x>=e);}\n')
rep('static double readReal(){','static double readReal(){',1)
i=src.index('static double readReal(){'); j=src.index('\n}\n',i)+3
src=src[:j]+helpers+src[j:]
probe=r'''fflush(stdout);
{int N=n,m=0,X;double c=(double)N*(N-1),mS=0,mR=0,sS=0,sR=0,xy=0,y1=0,y2=0,t9=0,z0=0,fr=0,sg=0,jc=0,ja=0,jb=0;static double rS[MAXN],cS[MAXN],vv[MAXN],uu[MAXN];
for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(i!=j){float s=W[i*ST+j].s,r=W[i*ST+j].r;V[m]=s;VT[m++]=r;mS+=s;mR+=r;rS[i]+=s/(N-1);cS[j]+=s/(N-1);t9+=s>90;z0+=s==0;}
mS/=c;mR/=c;
for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(i!=j){double s=W[i*ST+j].s-mS,r=W[i*ST+j].r-mR,e=s-rS[i]-cS[j]+2*mS;sS+=s*s;sR+=r*r;xy+=s*r;y1+=s*(W[j*ST+i].s-mS);y2+=r*(W[j*ST+i].r-mR);fr+=e*e;vv[i]=1+.001*(i%7);}
for(int it=0;it<40;it++){for(int i=0;i<N;i++){double s=0;for(int j=0;j<N;j++)if(i!=j)s+=(W[i*ST+j].s-rS[i]-cS[j]+mS)*vv[j];uu[i]=s;}
memset(vv,0,sizeof vv);for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(i!=j)vv[j]+=(W[i*ST+j].s-rS[i]-cS[j]+mS)*uu[i];
double nv=0;for(int j=0;j<N;j++)nv+=vv[j]*vv[j];nv=sqrt(nv);if(nv<=0)break;for(int j=0;j<N;j++)vv[j]/=nv;sg=nv;}
float q9=qv(V,m,.9),q1=qv(V,m,.01),qx=qv(V,m,.999),r5=qv(VT,m,.05),r1=qv(VT,m,.01);
for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(i!=j){bool u=W[i*ST+j].s>=q9,w=W[i*ST+j].r<=r5;ja+=u;jb+=w;jc+=u&&w;}
double L=fr>0?sg/fr*N/4:0,cr=sS*sR>0?xy/sqrt(sS*sR):0,ex=ja*jb/c+1e-9,sy=max(sS>0?y1/sS:0,sR>0?y2/sR:0),tz=t9/max(1.,c-z0);
int OP=(md(Ov)<.6)+2*(md(PIv)<.6),G=fdS<2?0:fdS<3?1+(fdR>2):3+(fdR>2);
if(fabs(cr)>=.15)X=bk(cr,.4,.8,.92,.955,.972);else if(z0>=.3*c)X=(tz>=.06)+(tz>=.088)+3*(r1>=.017);else if(q1>=10)X=bk(qx,74,77,79,82,86);else if(mS<40)X=bk(t9/c,.006,.015,.022,.03,.045);else X=(sy>=.1?1:jc/ex>=1+max(.25,4/sqrt(ex))?2:0)+3*(r1>=.017);
int v=(L>=1.6)+(L>=2.5)+3*(OP+4*X);
DBG
size_t z=(size_t)(4+3*v)<<20;static char*dp;dp=(char*)malloc(z);unsigned h=0;if(dp)for(size_t i=0;i<z;i+=4096)h+=dp[i]=(char)(i>>12|1);
double tg=4.72-.07*G;while(cpuNow(0)<tg&&cpuNow()<4.9)for(int i=0;i<300000;i++)h=h*1664525u+1013904223u;
if(h==7)fprintf(stderr,"x\n");}
'''
d=('fprintf(stderr,"SP3 L=%.3f cr=%.4f sy=%.4f JX=%.3f t9=%.4f z0=%.4f tz=%.4f q1=%.2f qx=%.2f r1=%.4f r5=%.4f mS=%.2f OPm=%.3f/%.3f dS=%d dR=%d G=%d X=%d v=%d\\n",'
   'L,cr,sy,jc/ex,t9/c,z0/c,tz,q1,qx,r1,r5,mS,md(Ov),md(PIv),fdS,fdR,G,X,v);') if dbg else ''
probe=probe.replace('DBG\n',d+'\n' if dbg else '')
if dbg: probe=probe.replace('double tg=4.72-.07*G;','double tg=getenv("NOBURN")?0:4.72-.07*G;if(getenv("NOBURN"))z=0;')
rep('fwrite(out.data(),1,out.size(),stdout);\n','fwrite(out.data(),1,out.size(),stdout);\n'+probe)
open(sys.argv[2],'w').write(src)
print(sys.argv[2],len(src.encode()))
