# Patch 6 (exact): branch-free tournament selection of the segment start.
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
rep("""if((int)(r>>16&127)<tourP){int a2=startAt(len);if(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1])a=a2;
if(tourK>2){a2=startAt(len);if(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1])a=a2;}}""",
"""if((int)(r>>16&127)<tourP){int a2=startAt(len);{const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}
if(tourK>2){a2=startAt(len);const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}}""")
rep("""if(fast&&(int)(r>>16&127)<tourP){int a2=startAt(1);if(eV[a2-1]+eV[a2]<eV[a-1]+eV[a])a=a2;
if(tourK>2){a2=startAt(1);if(eV[a2-1]+eV[a2]<eV[a-1]+eV[a])a=a2;}}""",
"""if(fast&&(int)(r>>16&127)<tourP){int a2=startAt(1);{const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}
if(tourK>2){a2=startAt(1);const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}}""")
open(sys.argv[2], 'w').write(src)
print('ok')
