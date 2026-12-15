#!/usr/bin/env python3
# setB.py IN OUT B : copy instance IN to OUT with the budget replaced by B
import sys
src,dst,b=sys.argv[1],sys.argv[2],int(sys.argv[3])
with open(src) as f: first=f.readline().split(); rest=f.read()
first[2]=str(b)
with open(dst,'w') as f: f.write(' '.join(first)+'\n'+rest)
