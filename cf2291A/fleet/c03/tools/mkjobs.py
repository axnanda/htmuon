#!/usr/bin/env python3
"""mkjobs.py BIN SEEDS INSTS... < settings  (settings lines: tag<TAB>env or '-') -> jobs on stdout, grouped by (inst,seed)"""
import sys
W="/tmp/claude-0/s/498143886067/scratchpad"
binp=sys.argv[1]; seeds=[int(s) for s in sys.argv[2].split(",")]; insts=sys.argv[3:]
sets=[l.rstrip("\n").split("\t") for l in sys.stdin if l.strip() and not l.startswith("#")]
for sd in seeds:
    for i in insts:
        for tag,env in sets:
            b=binp
            if "|" in tag: tag,b=tag.split("|")
            print("%s\t%s\t%s/inst/%s.txt\t%d\t%s"%(tag,b,W,i,sd,env))
