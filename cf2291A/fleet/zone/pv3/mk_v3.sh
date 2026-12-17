#!/bin/bash
# proxy v3 (fleet/pv3): writes $OUT/pNN_s<seed>.txt (default cf2291A/proxy3/inst) for the 25 judge tests.
# Same file naming as proxy v2/v2.1 (fleet/pv2/mk.sh), so solvers and scripts can swap SPECS/OUT only.
# env: SEEDS (default "1 2 3 4 5 6 7 8"), TESTS (default all, e.g. "03 16"), SPECS (default specs_v3.txt next to this script),
#      P (parallel generators, default 4). Generator: gen6.py (gen5 superset: clc/plant/rank/cSR/qmean). numpy only.
D=$(dirname "$(readlink -f "$0")"); OUT=${OUT:-$D/../../proxy3/inst}; mkdir -p "$OUT"; SPECS=${SPECS:-$D/specs_v3.txt}
for s in ${SEEDS:-1 2 3 4 5 6 7 8}; do
  grep -v '^#' "$SPECS" | grep -v '^ *$' | while read t args; do
    [ -n "$TESTS" ] && ! echo " $TESTS " | grep -q " $t " && continue
    echo "python3 $D/gen6.py $OUT/p${t}_s$s.txt $args seed=$s"
  done
done | xargs -P ${P:-4} -I{} sh -c '{} > /dev/null'
ls "$OUT" | wc -l
