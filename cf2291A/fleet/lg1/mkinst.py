"""mkinst.py SRC DST: add position/edge statistics + thermal snapshots (env STATS=path) to the readable solver."""
import sys
src = open(sys.argv[1]).read()
anchor = "if(gS&&el>=gE2&&el<1.0-fU){"
assert src.count(anchor) == 1
hook = r'''if(stF){int bq=(int)(el*20);if(bq>19)bq=19;if(bq>=0&&(iters&4095)==0){for(int x=1;x<=n;x++){stP[bq*MAXN+p[x]]+=x;stP2[bq*MAXN+p[x]]+=(double)x*x;}stC[bq]++;for(int x=1;x<n;x++)stE[(size_t)bq*MAXN*MAXN+p[x]*MAXN+p[x+1]]++;}
int sq=(int)(el*10);if(sq>stLast&&sq<=10){stLast=sq;fprintf(stF,"snap %.3f %.6f %.9g %.6g %lld",el,T,curG,curE,(long long)curC);for(int x=1;x<=n;x++)fprintf(stF," %d",p[x]);fprintf(stF,"\n");}}
'''
src = src.replace(anchor, hook + anchor)
# declarations after reading TL
a2 = 'double TL=4.75;if(getenv("TL"))TL=atof(getenv("TL"));'
assert src.count(a2) == 1
src = src.replace(a2, a2 + r'''
FILE*stF=getenv("STATS")?fopen(getenv("STATS"),"w"):nullptr;static double stP[20*MAXN],stP2[20*MAXN];static ll stC[20];static unsigned*stE=nullptr;int stLast=0;if(stF)stE=(unsigned*)calloc((size_t)20*MAXN*MAXN,4);''')
a3 = "int*outP=haveBest?bestP:minCP;"
assert src.count(a3) == 1
src = src.replace(a3, a3 + r'''
if(stF){fprintf(stF,"iters %lld acc %lld\n",(long long)iters,(long long)acc);for(int b=0;b<20;b++){fprintf(stF,"pos %d %lld",b,(long long)stC[b]);for(int i=0;i<n;i++)fprintf(stF," %.2f",stC[b]?stP[b*MAXN+i]/stC[b]:0.0);fprintf(stF,"\n");fprintf(stF,"pos2 %d %lld",b,(long long)stC[b]);for(int i=0;i<n;i++)fprintf(stF," %.1f",stC[b]?stP2[b*MAXN+i]/stC[b]:0.0);fprintf(stF,"\n");}
for(int b=0;b<20;b++){fprintf(stF,"edges %d",b);for(int u=0;u<n;u++)for(int v=0;v<n;v++){unsigned c=stE[(size_t)b*MAXN*MAXN+u*MAXN+v];if(c)fprintf(stF," %d:%d:%u",u,v,c);}fprintf(stF,"\n");}
fprintf(stF,"final");for(int x=1;x<=n;x++)fprintf(stF," %d",outP[x]);fprintf(stF,"\n");fclose(stF);}''')
open(sys.argv[2], 'w').write(src)
