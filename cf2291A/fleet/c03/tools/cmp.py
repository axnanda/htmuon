#!/usr/bin/env python3
"""cmp.py RES.tsv [BASETAG] : paired gain of every tag vs base per family, se over pairs"""
import sys, math, collections
rows=[l.rstrip("\n").split("\t") for l in open(sys.argv[1]) if l.strip()]
bt=sys.argv[2] if len(sys.argv)>2 else "base"
d=collections.defaultdict(dict); inv=collections.Counter()
for tag,inst,seed,pts,c,b,g,r,user,wall,rc in rows:
    d[(inst,seed)][tag]=float(pts)
    if float(pts)<=0: inv[tag]+=1
tags=[]
for tag,*_ in rows:
    if tag not in tags: tags.append(tag)
def ms(x):
    n=len(x)
    if n<2: return (sum(x)/max(n,1),float('nan'))
    m=sum(x)/n; return m, math.sqrt(sum((y-m)**2 for y in x)/(n-1)/n)
fams=sorted({k[0][:3] for k in d})
print("%-22s"%"tag"+"".join("%-20s"%f for f in fams)+"%-20s"%"all"+" inval")
for t in tags:
    if t==bt: continue
    s="%-22s"%t; allg=[]
    for f in fams:
        g=[100*math.log(v[t]/v[bt]) for k,v in d.items() if k[0][:3]==f and t in v and bt in v and v[t]>0 and v[bt]>0]
        allg+=g; m,se=ms(g); s+="%+.3f ± %.3f (%2d)  "%(m,se,len(g))
    m,se=ms(allg); s+="%+.3f ± %.3f (%3d)"%(m,se,len(allg)); s+="  %d"%inv[t]
    print(s)
