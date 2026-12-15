#!/usr/bin/env python3
"""modB.py IN OUT F : copy instance with budget B*F (changes the cost weight 1/B and the budget)"""
import sys
inp,out,f=sys.argv[1],sys.argv[2],float(sys.argv[3])
s=open(inp).read(); first,rest=s.split('\n',1); N,L0,B=first.split()
open(out,'w').write(f"{N} {L0} {int(int(B)*f)}\n"+rest)
