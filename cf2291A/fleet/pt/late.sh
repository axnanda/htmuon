#!/bin/bash
# late.sh OUTDIR INST... : baseline VERB traces (4 at a time, one per core); prints per instance
# 100*(best F at el>=0.95 - best F at el=0.40) and the same for the current F, i.e. how much the baseline still gains late.
D=$(dirname "$(readlink -f "$0")"); O=$1; shift; mkdir -p $O
i=0; for f in "$@"; do b=$(basename $f .txt); ( VERB=1 SEED=5 taskset -c $((i%4)) $D/basefull < $f > $O/$b.out 2> $O/$b.err ) & i=$((i+1)); [ $((i%4)) = 0 ] && wait; done; wait
for f in "$@"; do b=$(basename $f .txt); python3 - "$O/$b.err" "$b" <<'PY'
import sys,re
el={};fin=None
for l in open(sys.argv[1]):
    m=re.match(r'el=([0-9.]+) T/base=([0-9.]+) accRate=([0-9.]+) cur=([0-9.-]+) best=([0-9.-]+)',l)
    if m: el[m.group(1)]=(float(m.group(4)),float(m.group(5)),float(m.group(2)))
    m=re.search(r'iters=\d+ acc=\d+ best=([0-9.-]+)',l)
    if m: fin=float(m.group(1))
a=el.get('0.40'); b=el.get('0.85')
if a and fin: print(f"{sys.argv[2]} late_best_gain={100*(fin-a[1]):.3f} cur_0.40->0.85={100*(b[0]-a[0]):.3f} T/base@0.4={a[2]:.3f}")
PY
done
