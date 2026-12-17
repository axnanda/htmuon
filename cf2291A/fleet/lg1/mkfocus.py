"""mkfocus.py SRC DST: in-run predicted focus. Edge counts of the thermal state at el in [FC0,FC1) (one sample per 1/200 of
the schedule, all families); for el in [FC1,FE) the segment-start tournament key becomes
eV[left]+eV[right] + FK*base*(freq(left edge)+freq(right edge)), so frequently seen (predicted-right) edges are cut less.
Env (defaults = off): FK, FC0 (.05), FC1 (.35), FE (1.0), FS2 (1 = also at the single-agent exchange tournament)."""
import sys
s = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global s
    assert s.count(old) == cnt, (old[:80], s.count(old))
    s = s.replace(old, new)
rep("static int MGk=0;", "static int MGk=0;static unsigned short fcC[MAXN*MAXN];static float fcF=0;")
rep('double TL=4.75;if(getenv("TL"))TL=atof(getenv("TL"));',
    'double TL=4.75;if(getenv("TL"))TL=atof(getenv("TL"));double FK=getenv("FK")?atof(getenv("FK")):0,FC0=getenv("FC0")?atof(getenv("FC0")):.05,FC1=getenv("FC1")?atof(getenv("FC1")):.35,FE=getenv("FE")?atof(getenv("FE")):1.0;int FS2=getenv("FS2")?atoi(getenv("FS2")):0;double FSt=getenv("FS")?atof(getenv("FS")):FC1;int FB=getenv("FB")?atoi(getenv("FB")):0;double FT=getenv("FT")?atof(getenv("FT")):0.05;bool fbDone=false;int fcN=0,fcL=-1;')
rep("if(gS&&el>=gE2&&el<1.0-fU){",
    "if(FK>0){if(el>=FC0&&el<FC1&&(int)(el*200)!=fcL){fcL=(int)(el*200);fcN++;for(int x=1;x<n;x++)fcC[p[x]*MAXN+p[x+1]]++;}if(FB&&!fbDone&&el>=FC1&&fcN){fbDone=true;vector<pair<int,int>>ce;for(int u=0;u<n;u++)for(int v=0;v<n;v++)if(fcC[u*MAXN+v])ce.push_back({-(int)fcC[u*MAXN+v],u*MAXN+v});sort(ce.begin(),ce.end());vector<char>hs(n,0),hp(n,0);memset(fcC,0,sizeof(fcC));int ch=0;for(auto&c:ce){int u=c.second/MAXN,v=c.second%MAXN;if(-c.first<FT*fcN)break;if(hs[u]||hp[v])continue;hs[u]=hp[v]=1;fcC[c.second]=1;ch++;}fcN=1;}fcF=(el>=FSt&&el<FE&&fcN)?(float)(FK*base/fcN):0.f;}\nif(gS&&el>=gE2&&el<1.0-fU){")
old = "if((int)(r>>16&127)<tourP){int a2=startAt(len);{const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}\nif(tourK>2){a2=startAt(len);const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}}"
new = ("if((int)(r>>16&127)<tourP){if(fcF!=0){auto ky=[&](int x){return eV[x-1]+eV[x+len-1]+fcF*(float)(fcC[p[x-1]*MAXN+p[x]]+fcC[p[x+len-1]*MAXN+p[x+len]]);};"
       "int a2=startAt(len);if(ky(a2)<ky(a))a=a2;if(tourK>2){a2=startAt(len);if(ky(a2)<ky(a))a=a2;}}else{"
       "int a2=startAt(len);{const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}\nif(tourK>2){a2=startAt(len);const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}}}")
rep(old, new)
old2 = "if(fast&&(int)(r>>16&127)<tourP){int a2=startAt(1);{const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}\nif(tourK>2){a2=startAt(1);const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}}"
new2 = ("if(fast&&(int)(r>>16&127)<tourP){if(FS2&&fcF!=0){auto ky=[&](int x){return eV[x-1]+eV[x]+fcF*(float)(fcC[p[x-1]*MAXN+p[x]]+fcC[p[x]*MAXN+p[x+1]]);};"
        "int a2=startAt(1);if(ky(a2)<ky(a))a=a2;if(tourK>2){a2=startAt(1);if(ky(a2)<ky(a))a=a2;}}else{"
        "int a2=startAt(1);{const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}\nif(tourK>2){a2=startAt(1);const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}}}")
rep(old2, new2)
open(sys.argv[2], 'w').write(s)
