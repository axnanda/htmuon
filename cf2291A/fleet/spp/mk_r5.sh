#!/bin/bash
# mk_r5.sh : sol_r5_readable.cpp = r4 (claude/ecstatic-knuth-o41fzi: cf2291A/sol_final_r4_readable.cpp)
#            + lg1 line (claude/fleet-lg1 @c1a422e: if(looseF&&gp60&&gpSym) -> if((looseF||c3F)&&gp60&&gpSym))
#            + spk steps ins,lay,dns (claude/fleet-spk @5c19b30: cf2291A/fleet/spk/mkspk.py, default steps)
#            + spp steps S1 S3 S4 S5 S7 S8 S9 S10 S11 S12 (steps/ here).  MIN=1 also writes sol_r5.cpp (tools/minify.py).
# Needs: git fetch origin claude/ecstatic-knuth-o41fzi claude/fleet-spk
set -e
D=$(dirname "$(readlink -f "$0")"); cd "$D"; T=$(mktemp -d)
git show origin/claude/ecstatic-knuth-o41fzi:cf2291A/sol_final_r4_readable.cpp > $T/r4.cpp
git show 5c19b30:cf2291A/fleet/spk/mkspk.py > $T/mkspk.py
git show 5c19b30:cf2291A/fleet/spk/mkspk_fus.py > $T/mkspk_fus.py
echo "r4 readable md5 $(md5sum < $T/r4.cpp | cut -c1-32) (expected 212312c923ad74d2b1859f74e2bcaad5)"
python3 - $T/r4.cpp $T/a.cpp <<'PY'
import sys
s = open(sys.argv[1]).read(); o = 'if(looseF&&gp60&&gpSym)'
assert s.count(o) == 1; open(sys.argv[2], 'w').write(s.replace(o, 'if((looseF||c3F)&&gp60&&gpSym)'))
PY
cp $T/a.cpp $T/ref_r4lg1.cpp
python3 $T/mkspk.py $T/a.cpp $T/b.cpp
for s in s1_logtab s3_harvest s4_rebuildv s5_nblists s7_glue s8_clock s9_metro_prefetch s10_assign s11_precb s12_precfilter; do
  python3 steps/$s.py $T/b.cpp $T/c.cpp; mv $T/c.cpp $T/b.cpp; done
cp $T/b.cpp sol_r5_readable.cpp; cp $T/ref_r4lg1.cpp ref_r4lg1_readable.cpp
md5sum sol_r5_readable.cpp ref_r4lg1_readable.cpp
if [ -n "$MIN" ]; then python3 ../../tools/minify.py sol_r5_readable.cpp sol_r5.cpp && md5sum sol_r5.cpp && wc -c sol_r5.cpp; fi
rm -rf $T
