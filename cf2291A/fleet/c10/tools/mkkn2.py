import sys,re
s=open(sys.argv[1]).read()
def rep(a,b,cnt=1):
    global s
    c=s.count(a)
    if c!=cnt: sys.exit("count %d!=%d %r"%(c,cnt,a))
    s=s.replace(a,b)
rep("double qg0=Qsum+60.0*(n-1);","double qg0=Qsum+KV(\"QG\",60.0)*(n-1);")
rep("static double KV(","static long long TA[12];static double KV(")
# number the acc++ sites
parts=s.split("acc++")
assert len(parts)==10, len(parts)
out=parts[0]
for i,p in enumerate(parts[1:]):
    out+="acc++,TA[%d]++"%i+p
s=out
rep("if(getenv(\"VERB\"))fprintf(stderr,\"iters","if(getenv(\"VERB\")){fprintf(stderr,\"acc by site:\");for(int t=0;t<9;t++)fprintf(stderr,\" %lld\",TA[t]);fprintf(stderr,\"\\n\");}if(getenv(\"VERB\"))fprintf(stderr,\"iters")
open(sys.argv[2],"w").write(s)
s=open(sys.argv[2]).read()
rep("int tries=(n<75?0:openRoute?24:mixed?(scanDef?5:9):0);","int tries=(int)KV(\"TRY\",(n<75?0:openRoute?24:mixed?(scanDef?5:9):0));")
rep("int tryMax=(openRoute?min(64,n/6):16);","int tryMax=(int)KV(\"TRM\",(openRoute?min(64,n/6):16));")
open(sys.argv[2],"w").write(s)
