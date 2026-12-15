#!/usr/bin/env python3
"""Mechanism table: mean Cost/B, S/edge, R/edge per variant for a run directory and a class file list.
usage: mech.py RUNDIR TL CLASSNAME FILE... (variants are read from the output file names)"""
import sys, os, re, glob, subprocess, statistics as st, collections
H = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
rd, tl, cname, files = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:]
def parts(inst, out):
    r = subprocess.run([os.path.join(H, 'scorer'), inst, out], capture_output=True, text=True).stdout
    d = {l.split(':')[0]: l.split(':', 1)[1].strip() for l in r.splitlines() if ':' in l}
    if d.get('valid') != 'yes': return None
    c, b = d['cost'].split('/'); n = int(open(inst).readline().split()[0])
    return int(c) / int(b), float(d['gain']) / (n - 1), float(d['risk']) / (n - 1)
acc = collections.defaultdict(list)
for f in files:
    b = os.path.basename(f)[:-4]
    for o in glob.glob(f'{rd}/{b}__*_{tl}_s*.out'):
        v = re.match(rf'{re.escape(b)}__(.+)_{re.escape(tl)}_s\d+\.out', os.path.basename(o)).group(1)
        r = parts(f, o)
        if r: acc[v].append(r)
for v, L in sorted(acc.items()):
    c = list(zip(*L))
    print(f"{cname:4s} {v:8s} n={len(L):3d}  C/B {st.mean(c[0]):.4f}  S/e {st.mean(c[1]):.2f}  R/e {st.mean(c[2]):.4f}")
