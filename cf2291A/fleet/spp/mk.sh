#!/bin/bash
# mk.sh [STEPS...] : apply the spp step patches (default: all delivered steps, in order) to ../../sol_final_r3_readable.cpp
# -> sol_spp_readable.cpp (readable) ; then MIN=1 also minifies to sol_spp.cpp with tools/minify.py.
set -e
D=$(dirname "$(readlink -f "$0")"); cd "$D"
STEPS=${*:-"s1_logtab s3_harvest s4_rebuildv s5_nblists s7_glue s8_clock s9_metro_prefetch s10_assign s11_precb s12_precfilter"}
cp ../../sol_final_r3_readable.cpp /tmp/spp_mk_in.cpp
for s in $STEPS; do python3 steps/$s.py /tmp/spp_mk_in.cpp /tmp/spp_mk_out.cpp; mv /tmp/spp_mk_out.cpp /tmp/spp_mk_in.cpp; echo "applied $s"; done
mv /tmp/spp_mk_in.cpp sol_spp_readable.cpp
md5sum sol_spp_readable.cpp
if [ -n "$MIN" ]; then python3 ../../tools/minify.py sol_spp_readable.cpp sol_spp.cpp && md5sum sol_spp.cpp && wc -c sol_spp.cpp; fi
