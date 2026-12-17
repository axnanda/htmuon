#!/usr/bin/env python3
"""run1.py BIN INST [core] [KEY=VAL ...] -> prints 'user sys maxrss_mb md5' ; stdout of BIN hashed.
Runs BIN < INST with the given env, pinned to `core`, via fork/exec + wait4 rusage."""
import os, sys, hashlib
b, inst = sys.argv[1], sys.argv[2]
core = int(sys.argv[3]) if len(sys.argv) > 3 and sys.argv[3].isdigit() else None
envs = [a for a in sys.argv[3:] if '=' in a]
env = dict(os.environ)
for e in envs:
    k, v = e.split('=', 1); env[k] = v
r, w = os.pipe()
pid = os.fork()
if pid == 0:
    os.close(r)
    if core is not None: os.sched_setaffinity(0, {core})
    fd = os.open(inst, os.O_RDONLY); os.dup2(fd, 0); os.dup2(w, 1)
    os.execve(b, [b], env)
os.close(w)
out = b''
while True:
    c = os.read(r, 1 << 16)
    if not c: break
    out += c
_, st, ru = os.wait4(pid, 0)
print(f"{ru.ru_utime:.4f} {ru.ru_stime:.4f} {ru.ru_maxrss/1024:.1f} {hashlib.md5(out).hexdigest()} rc={os.waitstatus_to_exitcode(st)}")
