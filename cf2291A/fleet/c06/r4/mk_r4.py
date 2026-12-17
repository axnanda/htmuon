#!/usr/bin/env python3
"""mk_r4.py SRC OUT [cpu] [only=A,B]: r4 base patch from the c06 knob study, applied to sol_final_r3_readable.cpp
(md5 e17d80e084e08c0c961f0aa26f6435a1).  Every change is behind a structural gate; outside the gates the program is
byte-identical in behaviour to r3 at fixed MAXIT (checked with ident.sh on all reference families + 60 small files).
  A  g17 = midF && fullW >= 0.375 n && m <= 2n && n >= 390: test 17 only.  The first three conditions select exactly
     p04 + p17 (24/24 of their stand-ins, 0/200 others: all 25 families' stand-ins + 60 small files; nearest outsiders
     p16 fullW/n <= 0.32, p12/p25 m/n ~ 10); n >= 390 drops p04 (n 358; p17 n 419), where the change is null.  On g17: tourK 3 (one more tournament draw in the block-move start pick) AND the cost-weight
     schedule lamL = log 1.5 (as on looseF): neither alone replicates, the pair does.
  cpu: wallSlack 3.75 -> 100 (CPU-clock build for local paired tests)."""
import sys, hashlib
src = open(sys.argv[1]).read()
opts = sys.argv[3:]
only = None
for o in opts:
    if o.startswith('only='): only = set(o[5:].split(','))
if hashlib.md5(src.encode()).hexdigest() != 'e17d80e084e08c0c961f0aa26f6435a1':
    print('warning: source is not sol_final_r3_readable.cpp (md5 differs)', file=sys.stderr)
def rep(a, b, cnt=1):
    global src
    assert src.count(a) == cnt, (a[:70], src.count(a))
    src = src.replace(a, b)
on = lambda k: only is None or k in only
if 'cpu' in opts:
    rep("wallSlack=3.75", "wallSlack=100")
if on('A'):
    rep("int tourK=scanDef||c3F?3:2;",
        "bool g17=midF&&fullW*8>=3*n&&m<=2*n&&n>=390;int tourK=scanDef||c3F||g17?3:2;if(g17)lamL=log(1.5);")
open(sys.argv[2], "w").write(src)
