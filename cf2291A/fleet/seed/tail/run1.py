import sys, os, subprocess, resource
# run1.py BIN INST OUT [ENV=VAL ...] -> prints "user_s score"
b, f, o = sys.argv[1:4]
env = dict(os.environ); env.update(kv.split('=', 1) for kv in sys.argv[4:])
r0 = resource.getrusage(resource.RUSAGE_CHILDREN)
with open(f) as fi, open(o, 'w') as fo: subprocess.run([b], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=env)
r1 = resource.getrusage(resource.RUSAGE_CHILDREN)
sc = subprocess.run(['/home/user/htmuon/cf2291A/scorer', f, o], capture_output=True, text=True).stdout
pts = [l.split()[1] for l in sc.splitlines() if l.startswith('points')]
print('%.3f %s' % (r1.ru_utime - r0.ru_utime, pts[0] if pts else 'NA'))
