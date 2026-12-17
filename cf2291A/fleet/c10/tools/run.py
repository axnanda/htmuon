#!/usr/bin/env python3
# run.py BIN OUTDIR "ENV" inst... : runs BIN on each inst with env, 4 at a time pinned to cores 0-3; scores; prints components
import os, sys, subprocess, time, re
binp, outdir, envs = sys.argv[1], sys.argv[2], sys.argv[3]
insts = sys.argv[4:]
os.makedirs(outdir, exist_ok=True)
E = dict(os.environ); E.pop("TL",None); E.pop("MAXIT",None)
for kv in envs.split():
    k,v = kv.split("=",1); E[k]=v
free = [0,1,2,3]; running = {}
queue = list(insts)
def finish(p):
    core, inst, op, fin, fo = running.pop(p)
    fin.close(); fo.close(); free.append(core)
    r = subprocess.run(["./scorer", inst, op], capture_output=True, text=True).stdout
    d = dict(re.findall(r"(\w+):\s*(\S+)", r))
    print("%s pts %s gain %s risk %s cost %s" % (os.path.basename(inst), d.get("points"), d.get("gain"), d.get("risk"), d.get("cost")), flush=True)
while queue or running:
    while queue and free:
        inst = queue.pop(0); core = free.pop(0)
        op = os.path.join(outdir, os.path.basename(inst)+".out")
        fin = open(inst,"rb"); fo = open(op,"wb")
        p = subprocess.Popen(["taskset","-c",str(core),binp], stdin=fin, stdout=fo, stderr=subprocess.DEVNULL, env=E)
        running[p] = (core, inst, op, fin, fo)
    time.sleep(0.05)
    for p in list(running):
        if p.poll() is not None: finish(p)
