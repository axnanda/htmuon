#!/usr/bin/env python3
# mkv2.py SRC DST : v1 knobs + skip-scan distance cap (SKCAP, default off)
import sys, subprocess
subprocess.run(['python3', 'mkv1.py', sys.argv[1], sys.argv[2]], check=True)
s = open(sys.argv[2]).read()
def rep(a, b, cnt=1):
    global s
    assert s.count(a) == cnt, (a, s.count(a)); s = s.replace(a, b)
rep("int skipRate=26;", "int skCap=getenv(\"SKCAP\")?atoi(getenv(\"SKCAP\")):1<<20;int skipRate=26;")
rep("int qmax=min(min(n,succMin-1),hi[x]);", "int qmax=min(min(n,succMin-1),min(hi[x],a+skCap));")
rep("int qmin=max(max(1,predMax+1),lo[x]);", "int qmin=max(max(1,predMax+1),max(lo[x],a-skCap));")
open(sys.argv[2], 'w').write(s)
