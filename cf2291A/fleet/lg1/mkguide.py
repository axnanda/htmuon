"""mkguide.py SRC DST: env GUIDE=file ("u v w" lines, 0-indexed) -> bonus GK*base*w in V during el in [GE0,GE1) and/or
focus GF*base*w added to the tournament key of segment starts (lower key = chosen) during el in [GE0,GF1)."""
import sys
s = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global s
    assert s.count(old) == cnt, (old, s.count(old))
    s = s.replace(old, new)
# globals
rep("static int MGk=0;", "static int MGk=0;static float*Gm=nullptr;static float guB=0;static bool guOn=false;static float guF=0;")
# read guide after TL
rep('double TL=4.75;if(getenv("TL"))TL=atof(getenv("TL"));',
    'double TL=4.75;if(getenv("TL"))TL=atof(getenv("TL"));double GK=getenv("GK")?atof(getenv("GK")):0,GFk=getenv("GF")?atof(getenv("GF")):0,GE0=getenv("GE0")?atof(getenv("GE0")):0,GE1=getenv("GE1")?atof(getenv("GE1")):0.87,GF1=getenv("GF1")?atof(getenv("GF1")):1.0;')
# load matrix after reading input (after lo/hi read)
rep('int fullW=0;for(int i=0;i<n;i++)if(lo[i]<=1&&hi[i]>=n)fullW++;',
    'if(getenv("GUIDE")){Gm=(float*)calloc((size_t)MAXN*MAXN,4);FILE*gf=fopen(getenv("GUIDE"),"r");int u,v;float w;while(gf&&fscanf(gf,"%d %d %f",&u,&v,&w)==3)if(u>=0&&v>=0&&u<n&&v<n)Gm[u*MAXN+v]=w;if(gf)fclose(gf);}\nint fullW=0;for(int i=0;i<n;i++)if(lo[i]<=1&&hi[i]>=n)fullW++;')
# bonus in rebuildV (after thOn line)
rep('for(int x=0;x<=n;x++)eV[x]=V[pl[x]*ST+pl[x+1]];\nvMaxAbs=',
    'if(guOn&&Gm)for(int u=0;u<n;u++)for(int v=0;v<n;v++){float w=Gm[u*MAXN+v];if(w!=0){float b=guB*w;V[lab[u]*ST+lab[v]]+=b;VT[lab[v]*ST+lab[u]]+=b;}}\nfor(int x=0;x<=n;x++)eV[x]=V[pl[x]*ST+pl[x+1]];\nvMaxAbs=')
rep('+(thOn?thB:0.0))*1.001f', '+(thOn?thB:0.0)+(guOn?fabs((double)guB):0.0))*1.001f')
# toggles in periodic block (next to the stats/glue hook)
rep("if(gS&&el>=gE2&&el<1.0-fU){",
    "if(Gm&&GK!=0){bool w=el>=GE0&&el<GE1;if(w!=guOn){guOn=w;guB=(float)(GK*base);rebuildV();}}\nguF=(Gm&&GFk!=0&&el>=GE0&&el<GF1)?(float)(GFk*base):0.f;\nif(gS&&el>=gE2&&el<1.0-fU){")
# focus: tournament key in the fast segment move
old = "if((int)(r>>16&127)<tourP){int a2=startAt(len);{const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}\nif(tourK>2){a2=startAt(len);const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}}"
new = ("if((int)(r>>16&127)<tourP){if(guF!=0){auto ky=[&](int x){return eV[x-1]+eV[x+len-1]+guF*(Gm[p[x-1]*MAXN+p[x]]+Gm[p[x+len-1]*MAXN+p[x+len]]);};"
       "int a2=startAt(len);if(ky(a2)<ky(a))a=a2;if(tourK>2){a2=startAt(len);if(ky(a2)<ky(a))a=a2;}}else{"
       "int a2=startAt(len);{const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}\nif(tourK>2){a2=startAt(len);const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}}}")
rep(old, new)
open(sys.argv[2], 'w').write(s)
